#include "ctp2_config.h"
#include "c3.h"

#ifdef __AUI_USE_SDL__

#include "aui_ui.h"
#include "aui_control.h"
#include "aui_uniqueid.h"
#include "aui_sdl.h"

SDL_Surface *aui_SDL::m_lpdd = 0;
uint32 aui_SDL::m_SDLClassId = aui_UniqueId();
sint32 aui_SDL::m_SDLRefCount = 0;

// SDL2 has a single text input context even when focus moves between
// game controls. A reset can deliver a commit asynchronously, after the
// next field has focus. A key press or a new preedit starts fresh input.
static bool s_compositionCancelled = false;

void aui_SDL::CancelComposition()
{
	if (!SDL_IsTextInputActive()) return;
	s_compositionCancelled = true;
	// X11 resets IBus on StopTextInput and has no ClearComposition callback.
	SDL_StopTextInput();
	SDL_StartTextInput();
}

// Deliver the preedit synchronously, in order with the text input watch.
// Nothing else consumes this preview. In particular an extended event must
// not leave a heap string for the independent movie and UI queues to free.
static void PreviewText(const char *text, int start, int length)
{
	if (text && *text) s_compositionCancelled = false;
	aui_Control *focus = aui_Control::GetKeyboardFocus();
	if (focus && g_ui && focus->GetParentWindow() == g_ui->TopWindow())
		focus->PreviewText(text, start, length);
}

int FilterEvents(void* userData, SDL_Event *event)
{
	switch(event->type)
	{
		case SDL_TEXTEDITING:
			PreviewText(event->edit.text, event->edit.start, event->edit.length);
			return 0;
#if SDL_VERSION_ATLEAST(2, 0, 22)
		case SDL_TEXTEDITING_EXT:
			PreviewText(event->editExt.text, event->editExt.start, event->editExt.length);
			SDL_free(event->editExt.text);
			return 0;
#endif
		case SDL_KEYDOWN:
			s_compositionCancelled = false;
			return 1;
		case SDL_TEXTINPUT:
			return s_compositionCancelled ? 0 : 1;
		case SDL_QUIT:
		case SDL_KEYUP:
		// Mouse events
		case SDL_MOUSEMOTION:
		case SDL_MOUSEBUTTONDOWN:
		case SDL_MOUSEBUTTONUP:
		case SDL_MOUSEWHEEL:
		// Window event
		case SDL_WINDOWEVENT:
			return 1;
		default:
			return 0;
	}
}

AUI_ERRCODE aui_SDL::InitCommon(BOOL useExclusiveMode)
{
	m_exclusiveMode = useExclusiveMode;

//	SDL Init is done in CivApp::InitializeApp
/*	int rc = SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTTHREAD |
	                  SDL_INIT_AUDIO | SDL_INIT_TIMER);

	if (0 != rc) {
		fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
		return AUI_ERRCODE_CREATEFAILED;
	}
*/

#if SDL_VERSION_ATLEAST(2, 0, 22)
	SDL_SetHint(SDL_HINT_IME_SUPPORT_EXTENDED_TEXT, "1");
#endif
	SDL_SetEventFilter(FilterEvents, NULL);

	return AUI_ERRCODE_OK;
}

aui_SDL::~aui_SDL()
{
	if (! --m_SDLRefCount) {
		SDL_Quit();
		m_lpdd = 0;
	}
}

#endif
