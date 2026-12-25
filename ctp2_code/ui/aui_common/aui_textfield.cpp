#include "c3.h"
#include "Utf8.h"
#include "Graphemes.h"
#include "textutils.h"
#include "aui_textfield.h"

#include "aui_ui.h"
#include "aui_window.h"
#include "aui_surface.h"
#include "aui_ldl.h"
#include "aui_action.h"

#include "soundmanager.h"
#include "gamesounds.h"
#include "chatbox.h"

#include "ldl_data.hpp"
#include <string>

#if defined(__AUI_USE_SDL__)
#include "aui_sdlsurface.h"
#include <algorithm>
#endif

#if defined(__AUI_USE_DIRECTX__)
static WNDPROC SetFieldWindowProc(HWND hwnd, WNDPROC proc)
{
	LONG_PTR value = reinterpret_cast<LONG_PTR>(proc);
	return reinterpret_cast<WNDPROC>(SetWindowLongPtrW(hwnd, GWLP_WNDPROC, value));
}

#endif

extern aui_Win* g_winFocus;

aui_TextField::aui_TextField(
	AUI_ERRCODE *retval,
	uint32 id,
	const MBCHAR *ldlBlock,
	ControlActionCallback *ActionFunc,
	Cookie cookie )
	:
	aui_ImageBase( ldlBlock ),
	aui_TextBase( ldlBlock, (const MBCHAR *)NULL ),
	aui_Win( retval, id, ldlBlock, ActionFunc, cookie ),
#ifndef __AUI_USE_DIRECTX__
	m_Font( NULL ),
#endif
	m_holdfont( NULL )
{
	Assert( AUI_SUCCESS(*retval) );
	if ( !AUI_SUCCESS(*retval) ) return;

	*retval = InitCommonLdl( ldlBlock );
	Assert( AUI_SUCCESS(*retval) );
}


aui_TextField::aui_TextField(
	AUI_ERRCODE *retval,
	uint32 id,
	sint32 x,
	sint32 y,
	sint32 width,
	sint32 height,
	const MBCHAR * text,
	ControlActionCallback *ActionFunc,
	Cookie cookie )
	:
	aui_ImageBase( (sint32)0 ),
	aui_TextBase( NULL ),
	aui_Win( retval, id, x, y, width, height, ActionFunc, cookie ),
#ifndef __AUI_USE_DIRECTX__
	m_Text( NULL ),
	m_Font( NULL ),
#endif
	m_holdfont( NULL )
{
	Assert( AUI_SUCCESS(*retval) );
	if ( !AUI_SUCCESS(*retval) ) return;

	*retval = InitCommon( text, NULL, 0, FALSE );
	Assert( AUI_SUCCESS(*retval) );
}


AUI_ERRCODE aui_TextField::InitCommonLdl( const MBCHAR *ldlBlock )
{
	ldl_datablock * block = aui_Ldl::FindDataBlock(ldlBlock);
	Assert( block != NULL );
	if ( !block ) return AUI_ERRCODE_LDLFINDDATABLOCKFAILED;

	const MBCHAR *text = block->GetString( k_AUI_TEXTFIELD_LDL_TEXT );
	BOOL multiLine = block->GetBool( k_AUI_TEXTFIELD_LDL_MULTILINE );
	BOOL autovscroll =
		block->GetAttributeType( k_AUI_TEXTFIELD_LDL_AUTOVSCROLL ) == ATTRIBUTE_TYPE_BOOL ?
		block->GetBool( k_AUI_TEXTFIELD_LDL_AUTOVSCROLL ) :
		TRUE;
	BOOL autohscroll =
		block->GetAttributeType( k_AUI_TEXTFIELD_LDL_AUTOHSCROLL ) == ATTRIBUTE_TYPE_BOOL ?
		block->GetBool( k_AUI_TEXTFIELD_LDL_AUTOHSCROLL ) :
		TRUE;
	BOOL isfilename = block->GetBool( k_AUI_TEXTFIELD_LDL_ISFILENAME );
	BOOL passwordReady = block->GetBool( k_AUI_TEXTFIELD_LDL_PASSWORD );
	const MBCHAR *font = block->GetString( k_AUI_TEXTFIELD_LDL_FONT );
	sint32 fontheight = block->GetInt( k_AUI_TEXTFIELD_LDL_FONT );

	size_t maxFieldLen =
		block->GetAttributeType( k_AUI_TEXTFIELD_LDL_MAXFIELDLEN ) == ATTRIBUTE_TYPE_INT ?
		block->GetInt( k_AUI_TEXTFIELD_LDL_MAXFIELDLEN ) :
		1024;

	AUI_ERRCODE errcode = InitCommon(
		text, font, fontheight,
		multiLine,
		autovscroll,
		autohscroll,
		isfilename,
		maxFieldLen,
		passwordReady );
	Assert( AUI_SUCCESS(errcode) );
	return errcode;
}

AUI_ERRCODE aui_TextField::InitCommon(
	const MBCHAR *text,
	const MBCHAR *font,
	sint32 fontheight,
	BOOL multiLine,
	BOOL autovscroll,
	BOOL autohscroll,
	BOOL isfilename,
	size_t maxFieldLen,
	BOOL passwordReady )
{
	m_blink = FALSE;
	m_blinkThisFrame = FALSE;
	m_multiLine = multiLine;
	m_isFileName = isfilename;
	m_maxFieldLen = std::max<size_t>(1, maxFieldLen);
	if (!text) text = "";
	const size_t initialLength = Utf8::Prefix(text, m_maxFieldLen - 1);
	if (!Utf8::Valid(text, initialLength)) return AUI_ERRCODE_INVALIDPARAM;
	m_passwordReady = passwordReady;
#if defined(__AUI_USE_DIRECTX__)
	m_textHeight = 0;
	m_hfont = NULL;
	m_holdfont = NULL;
#else
	m_textHeight = 12;
	m_Font = NULL;
	m_holdfont = NULL;
#endif

	if (font) strcpy(m_desiredFont, font);
#if defined(__AUI_USE_DIRECTX__)
	else strcpy(m_desiredFont, "\0");
#else
	else strcpy(m_desiredFont, "times.ttf");
#endif

#if defined(__AUI_USE_DIRECTX__)
	if ( !m_registered ) return AUI_ERRCODE_INVALIDPARAM;

	uint32 style = WS_CHILD;
	if ( m_multiLine )
	{
		style |= ES_MULTILINE;
		if ( autovscroll )
			style |= ES_AUTOVSCROLL;
	}
	else if ( autohscroll )
	{
		style |= ES_AUTOHSCROLL;
	}

	if ( m_passwordReady )
		style |= ES_PASSWORD;

	std::wstring initial;
	if (!Utf8::ToWide(text, initialLength, initial)) return AUI_ERRCODE_INVALIDPARAM;
	m_hwnd = CreateWindowExW(0, L"EDIT", initial.c_str(),
		style, m_offscreen.x, m_offscreen.y, m_width, m_height,
		g_ui->TheHWND(), NULL, g_ui->TheHINSTANCE(), NULL);
	Assert( m_hwnd != NULL );
	if ( !m_hwnd ) return AUI_ERRCODE_MEMALLOCFAILED;

	g_ui->AddWin( m_hwnd );

	SetWindowLongPtr(m_hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
	m_windowProc = SetFieldWindowProc(m_hwnd, TextFieldWindowProc);
	if (m_maxFieldLen > 1)
		SendMessage(m_hwnd, EM_SETLIMITTEXT, m_maxFieldLen - 1, 0);

	UpdateWindow( m_hwnd );

	ShowWindow( m_hwnd, SW_SHOWNORMAL );

	HDC hdc = GetDC( m_hwnd );
	TEXTMETRIC tm;
	GetTextMetrics( hdc, &tm );

	SetBkColor(hdc, RGB(255, 255, 255));
	::SetTextColor(hdc, RGB(20, 20, 20));

	if (fontheight) m_textHeight = fontheight;
	else m_textHeight = tm.tmHeight + tm.tmExternalLeading;

	if (font) EnumFonts( hdc, font, (FONTENUMPROC) EnumTextFontsProc, (LPARAM)this);

	if (m_hfont)
	{

		m_holdfont = (HFONT)SendMessage( m_hwnd, WM_GETFONT, NULL, NULL );

		SendMessage( m_hwnd, WM_SETFONT, (WPARAM)m_hfont, MAKELPARAM(TRUE,0));

		::SetTextColor(hdc, RGB(20, 20, 20));
	}

	ReleaseDC( m_hwnd, hdc );
#else
	m_Text = new MBCHAR[m_maxFieldLen];
	memcpy(m_Text, text, initialLength);
	m_Text[initialLength] = '\0';
	m_selStart = m_selEnd = initialLength;
	m_viewStart = 0;

	m_Font = g_ui->LoadBitmapFont(m_desiredFont, k_AUI_TEXTBASE_DEFAULT_FONTSIZE);
	Assert(m_Font);
	if (!m_Font) return AUI_ERRCODE_MEMALLOCFAILED;
	if (fontheight)
		m_textHeight = fontheight;
	else
		m_textHeight = m_Font->GetMaxHeight(); //well, let's set at least the box height to something
#endif

	sint32 newHeight = m_height - Mod(m_height,m_textHeight);
	if ( newHeight > 0 )
		Resize( m_width, m_height - Mod(m_height,m_textHeight) );
	else
		Resize( m_width, m_textHeight );

	return AUI_ERRCODE_OK;
}

aui_TextField::~aui_TextField()
{
#ifdef __AUI_USE_DIRECTX__
	if ( m_hfont )
	{
		SendMessage( m_hwnd, WM_SETFONT, (WPARAM)m_holdfont, MAKELPARAM(TRUE,0));

		DeleteObject( m_hfont );
		m_hfont = NULL;
	}

	if (m_windowProc)
	{
		SetFieldWindowProc(m_hwnd, m_windowProc);
		SetWindowLongPtr(m_hwnd, GWLP_USERDATA, 0);
	}

	g_ui->RemoveWin(m_hwnd);
#else
	if (m_Font )
	{
		g_ui->UnloadBitmapFont(m_Font);;
		m_Font = NULL;
	}
	if(m_Text)
		delete[] m_Text;
#endif
}

#ifdef __AUI_USE_DIRECTX__
std::wstring aui_TextField::WideText() const
{
	std::wstring text(GetWindowTextLengthW(m_hwnd) + 1, L'\0');
	const int count = GetWindowTextW(m_hwnd, &text[0], static_cast<int>(text.size()));
	text.resize(count);
	return text;
}
#endif

std::string aui_TextField::GetFieldText()
{
#ifdef __AUI_USE_DIRECTX__
	const std::wstring value = WideText();
	std::string bytes;
	Utf8::FromWide(value.data(), value.size(), bytes);
	return bytes;
#else
	return m_Text;
#endif
}

size_t aui_TextField::GetFieldText(MBCHAR *text, size_t maxCount)
{
	if (!text || !maxCount) return 0;
	return Utf8::Copy(text, maxCount, GetFieldText().c_str());
}

BOOL aui_TextField::SetFieldText(const MBCHAR *text, size_t caretPos)
{
	m_draw |= m_drawMask & k_AUI_REGION_DRAWFLAG_UPDATE;

#ifdef __AUI_USE_DIRECTX__
	std::wstring value;
	if (!text || !Utf8::ToWide(text, Utf8::Prefix(text, m_maxFieldLen - 1), value))
		return FALSE;
	const BOOL success = SetWindowTextW(m_hwnd, value.c_str());
	if ( GetKeyboardFocus() == this ) SetFocus( m_hwnd );
	return success;
#else
	if (!text || !Utf8::Valid(text, strlen(text))) return FALSE;
	const size_t length = Utf8::Copy(m_Text, m_maxFieldLen, text);
	// Inserting a joiner or a mark can merge adjacent clusters.
	m_selStart = m_selEnd = Utf8::Graphemes(m_Text).Ceil(std::min(caretPos, length));
	m_viewStart = 0;

	if ( GetKeyboardFocus() == this ) g_winFocus = this;

	UpdateView();

	return TRUE;
#endif
}

#ifdef __AUI_USE_DIRECTX__
BOOL aui_TextField::SetMultiLine( BOOL multiLine )
{
	BOOL wasMultiLine = m_multiLine;

	if ( (m_multiLine = multiLine) != wasMultiLine )
	{
		uint32 style = GetWindowLong( m_hwnd, GWL_STYLE );
		SetWindowLong( m_hwnd, GWL_STYLE, style ^ ES_MULTILINE );
	}

	return wasMultiLine;
}

BOOL aui_TextField::SetPasswordReady( BOOL passwordReady )
{
	BOOL wasPasswordReady = m_passwordReady;

	if ( (m_passwordReady = passwordReady) != wasPasswordReady )
	{
		uint32 style = GetWindowLong( m_hwnd, GWL_STYLE );
		SetWindowLong( m_hwnd, GWL_STYLE, style ^ ES_PASSWORD );
	}

	return wasPasswordReady;
}
#endif // __AUI_USE_DIRECTX__

BOOL aui_TextField::SetIsFileName( BOOL isFileName )
{
	BOOL wasFileName = m_isFileName;

	if ( (m_isFileName = isFileName) != wasFileName )
	{

	}

	return wasFileName;
}

size_t aui_TextField::SetMaxFieldLen( size_t maxFieldLen )
{
	size_t prevMaxFieldLen = m_maxFieldLen;

	if (!maxFieldLen) return prevMaxFieldLen;
	m_maxFieldLen = maxFieldLen;

	if (m_maxFieldLen != prevMaxFieldLen)
	{
#if defined(__AUI_USE_DIRECTX__)
		if (maxFieldLen > 1)
			SendMessage(m_hwnd, EM_SETLIMITTEXT, maxFieldLen - 1, 0);
#else
		char *newText = new char[maxFieldLen];
		const size_t length = Utf8::Copy(newText, maxFieldLen, m_Text);
		delete[] m_Text;
		m_Text = newText;
		m_selStart = m_selEnd = length;
		m_viewStart = 0;
		UpdateView();
#endif
	}

	return prevMaxFieldLen;
}

aui_Control *aui_TextField::SetKeyboardFocus( void )
{
	if ( !IsDisabled() )
	{
		m_blink = TRUE;
		m_blinkThisFrame = FALSE;
		m_startWaitTime = 0;
	}
	return aui_Win::SetKeyboardFocus();
}

AUI_ERRCODE aui_TextField::ReleaseKeyboardFocus( void )
{
	m_blink = FALSE;
	m_blinkThisFrame = FALSE;
	m_draw |= m_drawMask & k_AUI_REGION_DRAWFLAG_UPDATE;

	return aui_Win::ReleaseKeyboardFocus();
}

void aui_TextField::HitEnter()
{
#ifdef __AUI_USE_DIRECTX__
	if (IsMultiLine()) return;
#endif
	if (GetActionFunc())
		GetActionFunc()(this, AUI_TEXTFIELD_ACTION_EXECUTE, 0, GetCookie());
	else if (GetAction())
		GetAction()->Execute(this, AUI_TEXTFIELD_ACTION_EXECUTE, 0);
}

AUI_ERRCODE aui_TextField::DrawThis( aui_Surface *surface, sint32 x, sint32 y )
{
	if ( IsHidden() ) return AUI_ERRCODE_OK;

	if ( !surface ) surface = m_window->TheSurface();

	RECT rect = { 0, 0, m_width, m_height };
#ifdef __AUI_USE_DIRECTX__
	RECT srcRect = rect;
#endif
	OffsetRect( &rect, m_x + x, m_y + y );
	ToWindow( &rect );

#ifdef __AUI_USE_DIRECTX__
	if ( m_hwnd && m_memdc )
	{

		FillRect( m_memdc, &srcRect, (HBRUSH)(COLOR_WINDOW + 1) );

		SendMessage( m_hwnd, WM_PRINTCLIENT, (WPARAM)m_memdc, PRF_CLIENT );

		static POINT point = { 0, 0 };
		if ( GetKeyboardFocus() == this && GetCaretPos( &point ) )
		{
			static POINT lastPoint = point;

			if ( m_blink || memcmp( &point, &lastPoint, sizeof( point ) ) )
			{
				BitBlt(
					m_memdc,
					point.x,
					point.y,
					2,
					m_textHeight,
					m_memdc,
					0,
					0,
					PATINVERT );
			}

			memcpy( &lastPoint, &point, sizeof( lastPoint ) );
		}

		HDC destDC = NULL;
		AUI_ERRCODE errcode = surface->GetDC( &destDC );
		Assert( errcode == AUI_ERRCODE_OK );

		if ( destDC )
		{
			::SetTextColor(destDC, RGB(20, 20, 20));

			BitBlt(
				destDC,
				rect.left,
				rect.top,
				rect.right - rect.left,
				rect.bottom - rect.top,
				m_memdc,
				0,
				0,
				SRCCOPY );

			errcode = surface->ReleaseDC( destDC );
			Assert( errcode == AUI_ERRCODE_OK );
		}
	}
#elif defined(__AUI_USE_SDL__)

#if defined(WIN32)
	COLORREF winColor              = GetSysColor(COLOR_WINDOW);
	COLORREF winTextColor          = GetSysColor(COLOR_WINDOWTEXT);
	COLORREF winHighLightColor     = GetSysColor(COLOR_HIGHLIGHT);
	COLORREF winHighLightTextColor = GetSysColor(COLOR_HIGHLIGHTTEXT);
#else
	// Maybe there is also a method on Linux for getting the colorefs by name
	COLORREF winColor              = RGB(0xff, 0xff, 0xff);
	COLORREF winTextColor          = RGB(20, 20, 20);
	COLORREF winHighLightColor     = RGB(0x00, 0x78, 0xd7);
	COLORREF winHighLightTextColor = RGB(0xff, 0xff, 0xff);
#endif

	SDL_Surface* SDLsurf = static_cast<aui_SDLSurface*>(surface)->DDS();

	MBCHAR* text     =  m_Text     + m_viewStart;
	size_t  selStart = (m_selStart > m_viewStart) ? m_selStart - m_viewStart : 0;
	size_t  selEnd   = (m_selEnd   > m_viewStart) ? m_selEnd   - m_viewStart : 0;

	// Fill background
	SDL_Rect r1 = { rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top };
	SDL_FillRect(SDLsurf, &r1, SDL_MapRGB(SDLsurf->format, GetRValue(winColor), GetGValue(winColor), GetBValue(winColor)));

	m_Font->DrawString(surface, &rect, &rect, text,
		k_AUI_BITMAPFONT_DRAWFLAG_JUSTLEFT,
		winTextColor, 0, selStart, selEnd, winHighLightTextColor, winHighLightColor);

	// Calculate caret position
	// ToDo: Implement multiline
	char save    = text[selEnd];
	text[selEnd] = '\0';
	int offset   = m_Font->GetStringWidth(text);
	text[selEnd] = save;

	// Draw blinking caret
	if (m_blink && GetKeyboardFocus() == this)
	{
		SDL_Rect r2 = { rect.left + offset - 1, rect.top + 2, 2, rect.bottom - rect.top - 4 };
		SDL_FillRect(SDLsurf, &r2, SDL_MapRGB(SDLsurf->format, GetRValue(winTextColor), GetGValue(winTextColor), GetBValue(winTextColor)));
	}
#endif

	if ( surface == m_window->TheSurface() )
		m_window->AddDirtyRect( &rect );

	return AUI_ERRCODE_OK;
}

#if defined(__AUI_USE_SDL__)
void aui_TextField::UpdateView()
{
	// A count of bytes hidden on the right cannot be added to the left
	// offset. Advance by complete characters until the caret fits.
	if (m_viewStart > m_selEnd) m_viewStart = m_selEnd;
	const char *end = m_Text + m_selEnd;
	const Utf8::Graphemes stops(m_Text);
	while (m_viewStart < m_selEnd)
	{
		const char *start = m_Text + m_viewStart;
		const char *visible = start;
		RECT rect = { 0, 0, m_width - 1, m_height };
		POINT pen = { 0, 0 };
		m_Font->GetLineInfo(&rect, &pen, NULL, NULL, &visible, end, true, true);
		if (visible == end) break;
		m_viewStart = stops.Right(m_viewStart);
	}
	m_blink = TRUE;
}
#endif

void aui_TextField::PostChildrenCallback( aui_MouseEvent *mouseData )
{
	if ( !mouseData->framecount
	&&   GetKeyboardFocus() == this )
	{
#ifdef __AUI_USE_DIRECTX__
		if ( GetFocus() != m_hwnd ) SetFocus( m_hwnd );
#else
		g_winFocus = this;
#endif

		m_blinkThisFrame = TRUE;
		m_draw |= m_drawMask & k_AUI_REGION_DRAWFLAG_UPDATE;
	}

	if ( m_blinkThisFrame && mouseData->time - m_startWaitTime > m_timeOut )
	{
		m_blinkThisFrame = FALSE;
		m_startWaitTime = mouseData->time;
		m_blink = !m_blink;
	}
}

#if defined(__AUI_USE_SDL__)
void aui_TextField::MouseLDragInside(aui_MouseEvent * mouseData)
{
	if ( IsDisabled() ) return;
	aui_Win::MouseLDragInside(mouseData);
	POINT mousePos = mouseData->position;
	ToWindow(&mousePos);

	RECT  rect   = { 0, 0, mousePos.x, m_height };
	POINT penPos = { 0, 0 };

	const MBCHAR* start = m_Text + m_viewStart;
	const MBCHAR*  stop = m_Text + GetTextLength();

	m_Font->GetLineInfo(&rect, &penPos, NULL, NULL, &start, stop, true, true);

	m_selEnd = Utf8::Graphemes(m_Text).Floor(start - m_Text);

	UpdateView();
}

void aui_TextField::MouseLDragOutside(aui_MouseEvent * mouseData)
{
	if ( IsDisabled() ) return;
	aui_Win::MouseLDragOutside(mouseData);
	POINT mousePos = mouseData->position;
	ToWindow(&mousePos);

	RECT  rect   = { 0, 0, mousePos.x, m_height };
	POINT penPos = { 0, 0 };

	const MBCHAR* start = m_Text + m_viewStart;
	const MBCHAR*  stop = m_Text + GetTextLength();

	m_Font->GetLineInfo(&rect, &penPos, NULL, NULL, &start, stop, true, true);

	m_selEnd = Utf8::Graphemes(m_Text).Floor(start - m_Text);

	UpdateView();
}

void aui_TextField::MouseLGrabInside(aui_MouseEvent * mouseData)
{
	if ( IsDisabled() ) return;
	aui_Win::MouseLGrabInside(mouseData);
	POINT mousePos = mouseData->position;
	ToWindow(&mousePos);

	RECT  rect   = { 0, 0, mousePos.x, m_height };
	POINT penPos = { 0, 0 };

	const MBCHAR* start = m_Text + m_viewStart;
	const MBCHAR*  stop = m_Text + GetTextLength();

	m_Font->GetLineInfo(&rect, &penPos, NULL, NULL, &start, stop, true, true);

	m_selEnd = Utf8::Graphemes(m_Text).Floor(start - m_Text);

	if(!mouseData->IsSetLeftShift()
	&& !mouseData->IsSetRightShift())
	{
		m_selStart = m_selEnd;
	}

	UpdateView();
}

size_t aui_TextField::FindBoundary(size_t offset, TextStep step) const
{
	const bool left = step == TextStep::Left || step == TextStep::WordLeft;
	const bool word = step == TextStep::WordLeft || step == TextStep::WordRight;
	const Utf8::Graphemes stops(m_Text);
	return left ? stops.Left(offset, word) : stops.Right(offset, word);
}

void aui_TextField::MouseLDoubleClickInside(aui_MouseEvent * mouseData)
{
	if ( IsDisabled() ) return;
	aui_Win::MouseLGrabInside(mouseData);
	POINT mousePos = mouseData->position;
	ToWindow(&mousePos);

	RECT  rect   = { 0, 0, mousePos.x, m_height };
	POINT penPos = { 0, 0 };

	const MBCHAR* start = m_Text + m_viewStart;
	const MBCHAR*  stop = m_Text + GetTextLength();

	m_Font->GetLineInfo(&rect, &penPos, NULL, NULL, &start, stop, true, true);

	const Utf8::Graphemes stops(m_Text);
	m_selStart = start == stop ? stops.Left(start - m_Text) : stops.Floor(start - m_Text);
	m_selEnd = stops.Right(m_selStart);
	if (stops.IsWord(m_selStart))
	{
		m_selEnd = stops.Right(m_selStart, true);
		m_selStart = stops.Left(m_selEnd, true);
	}

	if (m_selStart < m_viewStart)
		m_viewStart = m_selStart;
	UpdateView();
}

#endif

void aui_TextField::MouseLGrabOutside( aui_MouseEvent *mouseData )
{
	if ( IsDisabled() ) return;
	aui_Win::MouseLGrabOutside( mouseData );

	if ( GetActionFunc() )
		GetActionFunc()(
			this,
			AUI_TEXTFIELD_ACTION_DISMISS,
			0,
			GetCookie() );
	else if ( GetAction() )
		GetAction()->Execute(
			this,
			AUI_TEXTFIELD_ACTION_DISMISS,
			0 );
}

void aui_TextField::SetSelection(size_t start, size_t end)
{
#ifdef __AUI_USE_DIRECTX__
	SendMessage( m_hwnd, EM_SETSEL, (WPARAM)start, (LPARAM)end);
	UpdateWindow( m_hwnd );
#else
	const Utf8::Graphemes stops(m_Text);
	m_selStart = stops.Floor(start);
	m_selEnd = stops.Floor(end);
	UpdateView();
#endif
}

void aui_TextField::GetSelection(size_t *start, size_t *end)
{
#ifdef __AUI_USE_DIRECTX__
	// Native selection offsets are UTF-16 units. EM_GETSEL writes DWORDs,
	// even on platforms where size_t is wider.
	DWORD first = 0, last = 0;
	SendMessageW(m_hwnd, EM_GETSEL, (WPARAM)&first, (LPARAM)&last);
	*start = first;
	*end = last;
#else
	*start = m_selStart;
	*end = m_selEnd;
#endif
}

size_t aui_TextField::GetTextLength()
{
#ifdef __AUI_USE_DIRECTX__
	return GetWindowTextLengthW(m_hwnd);
#else
	return strlen(m_Text);
#endif
}

void aui_TextField::SelectAll(void)
{
	SetSelection(0, GetTextLength());
}

bool aui_TextField::AllowsCharacter(uint32 codePoint) const
{
	if (!m_multiLine && (codePoint == '\r' || codePoint == '\n')) return false;
	return !m_isFileName || (codePoint >= ' ' &&
		(codePoint >= 128 || !strchr("\\*\"/:|?<>", static_cast<int>(codePoint))));
}

#ifdef __AUI_USE_DIRECTX__
// Build the candidate in the native coordinate space, then test the byte
// budget of the whole result before the control discards its selection.
bool aui_TextField::AllowsInsertion(const wchar_t *text, size_t count)
{
	if (!count || count >= m_maxFieldLen) return false;
	for (size_t i = 0; i < count; ++i)
		if (!AllowsCharacter(text[i])) return false;

	std::wstring value = WideText();
	size_t start, end;
	GetSelection(&start, &end);
	if (start > end || end > value.size()) return false;
	value.replace(start, end - start, text, count);
	std::string bytes;
	return Utf8::FromWide(value.data(), value.size(), bytes) && bytes.size() < m_maxFieldLen;
}

bool aui_TextField::AcceptsPaste()
{
	if (!OpenClipboard(m_hwnd)) return false;
	HANDLE data = GetClipboardData(CF_UNICODETEXT);
	const WCHAR *text = data ? static_cast<const WCHAR *>(GlobalLock(data)) : NULL;
	bool valid = text != NULL;
	if (text)
	{
		const size_t count = wcslen(text);
		valid = AllowsInsertion(text, count);
		GlobalUnlock(data);
	}
	CloseClipboard();
	return valid;
}

LRESULT CALLBACK aui_TextField::TextFieldWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	aui_TextField *field = reinterpret_cast<aui_TextField *>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
	WNDPROC original = field->m_windowProc;

	// Keep native undo, repeat, mouse selection and shortcuts. Select the
	// whole cluster for the EDIT control's normal deletion operation.
	const bool backspace = message == WM_CHAR && wParam == VK_BACK;
	const bool forward = message == WM_KEYDOWN && wParam == VK_DELETE;
	if ((backspace || forward) && !(GetKeyState(VK_CONTROL) & 0x8000))
	{
		size_t start, end;
		field->GetSelection(&start, &end);
		const Utf8::Graphemes stops(field->WideText());
		if (start == end && stops.Floor(start) == start)
		{
			if (backspace) start = stops.Left(start);
			else end = stops.Right(end);
		}
		if (start != end || stops.Floor(start) != start)
			field->SetSelection(stops.Floor(start), stops.Ceil(end));
	}

	if (message == WM_KEYDOWN && (wParam == VK_LEFT || wParam == VK_RIGHT))
	{
		size_t before, last;
		field->GetSelection(&before, &last);
		const LRESULT ret = CallWindowProcW(original, hwnd, message, wParam, lParam);
		size_t start, end;
		field->GetSelection(&start, &end);
		const Utf8::Graphemes stops(field->WideText());
		const bool movingStart = start != before && end == last;
		const size_t caret = movingStart ? start : end;
		const size_t snap = wParam == VK_LEFT ? stops.Floor(caret) : stops.Ceil(caret);
		if (snap != caret)
			field->SetSelection(start == end ? snap : (movingStart ? end : start), snap);
		return ret;
	}

	switch (message)
	{
	case WM_CHAR:
		// Native WM_CHAR supplies one UTF-16 code unit. Commit both halves
		// of a pair together, including when replacing a selection.
		if (wParam >= 0xd800 && wParam <= 0xdbff)
		{
			field->m_highSurrogate = static_cast<wchar_t>(wParam);
			return 0;
		}
		if (wParam >= 0xdc00 && wParam <= 0xdfff)
		{
			const wchar_t pair[] = {field->m_highSurrogate, static_cast<wchar_t>(wParam), 0};
			field->m_highSurrogate = 0;
			if (pair[0] && field->AllowsInsertion(pair, 2))
				SendMessageW(hwnd, EM_REPLACESEL, TRUE, reinterpret_cast<LPARAM>(pair));
			return 0;
		}
		field->m_highSurrogate = 0;
		if (wParam >= ' ' || wParam == VK_RETURN)
		{
			const wchar_t character = static_cast<wchar_t>(wParam);
			if (!field->AllowsInsertion(&character, 1)) return 0;
		}
		break;
	case WM_KILLFOCUS:
		field->m_highSurrogate = 0;
		break;
	case WM_PASTE:
		if (!field->AcceptsPaste()) return 0;
		break;
	case WM_KEYDOWN:
		switch ( wParam )
		{
		// Have to handle the enter key here so that buffered input will
		// be handled correctly with the Windows message queue.
		case VK_RETURN:
			field->HitEnter();
			break;
		// No tags allowed, they are for "tabbing focus" between controls.
		case VK_TAB:
			return 0;
		}
		break;

	case WM_KEYUP:
		g_soundManager->AddGameSound(GAMESOUNDS_EDIT_TEXT);
		break;
	case WM_RBUTTONDOWN:
	case WM_RBUTTONUP:
		// Disable the popup window that normally occurs over Windows edit fields.
		return 0;
	}

	return CallWindowProcW(original, hwnd, message, wParam, lParam);
}

// Font enumeration proc
int CALLBACK EnumTextFontsProc( LOGFONT *lplf, TEXTMETRIC *lptm, DWORD dwType, LPARAM lParam )
{
	double fraction;

	// get the textfield info
	aui_TextField *tf = (aui_TextField *)lParam;

	// if no text field is given, use the system fonts
	if (!tf)
	{
		// reset the font to NULL
		tf->m_hfont = NULL;
		return 0;
	}

	// if the desired font is found set the hfont
	if ( stricmp( lplf->lfFaceName, tf->m_desiredFont ) == 0 )
	{
		fraction = (double)tf->m_textHeight / (double)lplf->lfHeight;
		lplf->lfHeight = tf->m_textHeight;
		lplf->lfWidth = LONG(lplf->lfWidth * fraction);
		lplf->lfCharSet = textutils_GetFontCharset(lplf->lfCharSet);
		tf->m_hfont = CreateFontIndirect( lplf );
		tf->m_textHeight = lplf->lfHeight;
		return 0;
	}

	return TRUE;
}
#elif defined(__AUI_USE_SDL__)
bool aui_TextField::HandleText(const char *text)
{
	if (GetKeyboardFocus() != this || IsDisabled()) return false;
	const size_t start = std::min(m_selStart, m_selEnd);
	const size_t end = std::max(m_selStart, m_selEnd);
	const size_t count = strlen(text);
	if (!count || count >= m_maxFieldLen - (GetTextLength() - (end - start)))
		return true;

	const char *cursor = text;
	const char *stop = text + count;
	while (cursor < stop)
	{
		uint32_t code;
		if (!Utf8::Read(cursor, stop, code) || !AllowsCharacter(code)) return true;
	}
	if (ReplaceRange(start, end, text))
		g_soundManager->AddGameSound(GAMESOUNDS_EDIT_TEXT);
	return true;
}

bool aui_TextField::ReplaceRange(size_t start, size_t end, const std::string &bytes)
{
	std::string result(m_Text);
	result.replace(start, end - start, bytes);
	return SetFieldText(result.c_str(), start + bytes.size()) != FALSE;
}

bool aui_TextField::HandleKey(uint32 wParam)
{
	if ( GetKeyboardFocus() == this )
	{
		// That's a bit hacky, but works
		// We simply translate what we get for Ctrl+c, Ctrl+x, and Ctrl+v
		// from SDLMessageHandler in civ3_main.cpp.
		switch(wParam)
		{
			case 'a' - 'a' + 1:
				wParam = SDLK_SELECT;
				break;
			case 'c' - 'a' + 1:
				wParam = SDLK_COPY;
				break;
			case 'x' - 'a' + 1:
				wParam = SDLK_CUT;
				break;
			case 'v' - 'a' + 1:
				wParam = SDLK_PASTE;
				break;
			case VK_BACK:
			case '\t' + 128:
				break;
			default:
				if(wParam < ' ')
					return true;
				break;
		}

		switch ( wParam )
		{
			// Have to handle the enter key here so that buffered input will
			// be handled correctly with the Windows message queue.
			case VK_RETURN + 128: // Set to VK_RETURN + 128 to hit escape rules in keymap
				aui_TextField::HitEnter();
				break;
			// No tags allowed, they are for "tabbing focus" between controls.
			case '\t' + 128:
			//	fprintf(stderr, "%s L%d: Tab ignored in TextField!\n", __FILE__, __LINE__);
				return false;
			case VK_BACK:
			case SDLK_DELETE:
			{
				size_t start = std::min(m_selStart, m_selEnd);
				size_t end = std::max(m_selStart, m_selEnd);
				if (start == end)
				{
					if (wParam == VK_BACK)
						start = FindBoundary(start, TextStep::Left);
					else
						end = FindBoundary(end, TextStep::Right);
				}
				if (start != end)
					ReplaceRange(start, end, "");
				break;
			}
			case SDLK_UP    + 256:
			case SDLK_DOWN  + 256:
			case SDLK_UP    + 512:
			case SDLK_DOWN  + 512:
			case SDLK_UP    + 768:
			case SDLK_DOWN  + 768:
			case SDLK_UP    + 1024:
			case SDLK_DOWN  + 1024:
				break; // Multiline editing is not implemented.
			case SDLK_HOME + 256:
			case SDLK_HOME + 512:
			case SDLK_END + 256:
			case SDLK_END + 512:
				m_selEnd = (wParam == SDLK_HOME + 256 || wParam == SDLK_HOME + 512)
				           ? 0 : GetTextLength();
				if (wParam == SDLK_HOME + 256 || wParam == SDLK_END + 256)
					m_selStart = m_selEnd;
				UpdateView();
				break;
			case SDLK_LEFT  + 256:
				m_selEnd = m_selStart == m_selEnd ? FindBoundary(m_selEnd, TextStep::Left)
				                                  : std::min(m_selStart, m_selEnd);
				m_selStart = m_selEnd;
				UpdateView();
				break;
			case SDLK_RIGHT + 256:
				m_selEnd = m_selStart == m_selEnd ? FindBoundary(m_selEnd, TextStep::Right)
				                                  : std::max(m_selStart, m_selEnd);
				m_selStart = m_selEnd;
				UpdateView();
				break;
			case SDLK_LEFT  + 512:
			case SDLK_RIGHT + 512:
				m_selEnd = FindBoundary(m_selEnd, wParam == SDLK_LEFT + 512 ? TextStep::Left : TextStep::Right);
				UpdateView();
				break;
			case SDLK_LEFT  + 768:
			case SDLK_LEFT  + 1024:
				m_selEnd = FindBoundary(m_selEnd, TextStep::WordLeft);
				if (wParam == SDLK_LEFT + 768) m_selStart = m_selEnd;
				UpdateView();
				break;
			case SDLK_RIGHT + 768:
			case SDLK_RIGHT + 1024:
				m_selEnd = FindBoundary(m_selEnd, TextStep::WordRight);
				if (wParam == SDLK_RIGHT + 768) m_selStart = m_selEnd;
				UpdateView();
				break;
			case SDLK_SELECT:
				SelectAll();
				break;
			case SDLK_COPY:
			case SDLK_CUT:
			{
				const size_t start = std::min(m_selStart, m_selEnd);
				const size_t end = std::max(m_selStart, m_selEnd);
				if (start == end || SDL_SetClipboardText(std::string(m_Text + start, end - start).c_str()) != 0)
					break;
				if (wParam == SDLK_CUT)
					ReplaceRange(start, end, "");
				break;
			}
			case SDLK_PASTE:
			{
				char *pasted = SDL_GetClipboardText();
				if (pasted) HandleText(pasted);
				SDL_free(pasted);
				break;
			}
			default:
			{
				// Keypad digits can arrive through the key dispatcher.
				if (wParam >= 32 && wParam < 127)
				{
					const char key[] = { static_cast<char>(wParam), 0 };
					HandleText(key);
				}
				break;
			}
		}
		return true;
	}
	else
	{
		return false;
	}
}
#endif
