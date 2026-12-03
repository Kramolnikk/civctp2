#include "c3.h"
#include "network.h"
#include "ChimeraDiplomacy.h"
#include "net_info.h"
#include "aui_uniqueid.h"
#include "aui_window.h"
#include "c3_button.h"
#include "c3ui.h"
#include "primitives.h"
#include "player.h"
#include "UnitDynArr.h"
#include "SelItem.h"
#include "director.h"
#include "tiledmap.h"
#include "radarmap.h"
#include "screenutils.h"
#include "gamefile.h"
#include "loadsavewindow.h"
#include "GameEventManager.h"
#include "Events.h"
#include "newturncount.h"

extern C3UI *g_c3ui;
extern TiledMap *g_tiledMap;
extern RadarMap *g_radarMap;

namespace
{
aui_Window *s_cover = NULL;
c3_Button *s_ready = NULL;
c3_Button *s_save = NULL;
uint32 s_displayedSerial = 0;
bool s_canConfirm = false;
bool s_saving = false;

struct ChimeraView
{
	bool valid = false;
	RECT rect = {};
	sint32 zoomLevel = 0;
	sint32 smoothX = 0;
	sint32 smoothY = 0;
};
ChimeraView s_primaryView;

void SaveGame(aui_Control *, uint32 action, uint32, Cookie)
{
	if (action == AUI_BUTTON_ACTION_EXECUTE && s_cover && g_network.ChimeraScreenCovered() &&
	    g_network.IsHost() && g_network.ReadyToStart())
	{
		s_cover->SetType(AUI_WINDOW_TYPE_STANDARD);
		s_cover->SetStronglyModal(false);
		g_isScenario = FALSE;
		loadsavescreen_displayMyWindow(LSS_SAVE_MP);
		s_saving = g_loadsaveWindow && g_c3ui->GetWindow(g_loadsaveWindow->Id());
		if (s_saving) g_c3ui->BringWindowToTop(g_loadsaveWindow);
		else
		{
			s_cover->SetType(AUI_WINDOW_TYPE_POPUP);
			s_cover->SetStronglyModal(true);
		}
	}
}

void Confirm(aui_Control *, uint32 action, uint32, Cookie cookie)
{
	if (action == AUI_BUTTON_ACTION_EXECUTE)
		g_network.AcceptChimeraTurn(static_cast<uint32>(cookie.m_sin32Type));
}
}

bool Network::ChimeraScreenCovered() const
{
	// This is the single gate for creation, stale callbacks and bridge observation.
	// Allocated AI/dead seats do not make an ordinary LAN player a shared PC.
	if (!IsChimera() || !m_readyToStart) return false;
	const uint32 humans = ChimeraHumanMask();
	if (!ChimeraHandoff::Shared(humans)) return false;
	const uint32 now = GetTickCount();
	if (!m_chimeraSerial) return m_chimeraHandoff.SkipMask(humans, now) != humans;
	return m_chimeraHandoff.RequiresReady(humans, m_chimeraTurn, now) &&
	       (m_chimeraAccepted != m_chimeraSerial || m_chimeraEndPending);
}

uint32 Network::ChimeraHumanMask() const
{
	uint32 humans = 0;
	if (IsChimera() && g_player)
		for (int player = 1; player <= ChimeraRoster::kSeats; ++player)
			if (OwnsChimeraPlayer(player) && g_player[player] && !g_player[player]->IsRobot())
				humans |= 1U << player;
	return humans;
}

bool Network::SetChimeraHandoff(uint32 skip)
{
	if (!IsChimera() || !m_readyToStart || !m_chimeraHandoff.SetManual(skip, ChimeraHumanMask())) return false;
	UpdateChimeraScreen();
	return true;
}

void Network::RefreshChimeraAgentHandoff(uint32 skip, uint32 lease)
{
	if (!IsChimera() || !m_readyToStart) return;
	m_chimeraHandoff.RefreshAgent(skip & ChimeraHumanMask(), GetTickCount(), lease);
	UpdateChimeraScreen();
}

void Network::AcceptChimeraTurn(uint32 serial)
{
	if (m_readyToStart && serial && serial == m_chimeraSerial &&
	    !m_chimeraEndPending && OwnsChimeraPlayer(m_chimeraTurn))
		m_chimeraAccepted = serial;
	// Remove the window in the game loop after the button callback returns.
}

void Network::UpdateChimeraScreen()
{
	if (m_readyToStart && m_chimeraSerial) m_chimeraOpening = false;
	if (m_readyToStart && m_chimeraSerial && !m_chimeraEndPending &&
	    OwnsChimeraPlayer(m_chimeraTurn) &&
	    (m_chimeraHandoff.SkipMask(ChimeraHumanMask(), GetTickCount()) & (1U << m_chimeraTurn)))
		m_chimeraAccepted = m_chimeraSerial;
	// Removing a bot restores manual Ready on the next handoff, not mid-turn.
	if ((!m_readyToStart && !m_chimeraOpening) || !ChimeraScreenCovered())
	{
		if (s_cover)
		{
			if (g_c3ui) g_c3ui->RemoveWindow(s_cover->Id());
			if (s_save)
			{
				s_cover->RemoveControl(s_save->Id());
				delete s_save;
				s_save = NULL;
			}
			s_cover->RemoveControl(s_ready->Id());
			delete s_ready;
			delete s_cover;
			s_ready = NULL;
			s_cover = NULL;
			s_displayedSerial = 0;
			s_saving = false;
		}
		return;
	}
	if ((!m_initialized && !m_launchFromNetFunc) || !g_c3ui || !g_player || !g_tiledMap) return;
	if (s_saving && (!g_loadsaveWindow || !g_c3ui->GetWindow(g_loadsaveWindow->Id())))
	{
		s_saving = false;
		s_cover->SetType(AUI_WINDOW_TYPE_POPUP);
		s_cover->SetStronglyModal(true);
		g_c3ui->BringWindowToTop(s_cover);
	}
	const bool canConfirm = !m_chimeraOpening && OwnsChimeraPlayer(m_chimeraTurn) && !m_chimeraEndPending;
	if (!s_cover)
	{
		AUI_ERRCODE error;
		const int width = g_c3ui->Width(), height = g_c3ui->Height();
		s_cover = new aui_Window(&error, aui_UniqueId(), 0, 0, width, height, 16, AUI_WINDOW_TYPE_POPUP);
		RECT rect = { 0, 0, width, height };
		primitives_PaintRect16(s_cover->TheSurface(), &rect, 0);
		s_ready = new c3_Button(&error, aui_UniqueId(), (width - 380) / 2, (height - 48) / 2,
		                        380, 48, NULL, Confirm);
		s_ready->SetTextColor(RGB(255, 255, 255));
		s_cover->AddControl(s_ready);
		if (IsHost() || (m_launchFromNetFunc && m_launchHost))
		{
			s_save = new c3_Button(&error, aui_UniqueId(), (width - 180) / 2, height / 2 + 42,
			                       180, 34, NULL, SaveGame);
			s_save->SetText("Save game");
			s_save->SetTextColor(RGB(255, 255, 255));
			s_cover->AddControl(s_save);
		}
		s_cover->SetStronglyModal(true);
		g_c3ui->AddWindow(s_cover);
	}
	else if (s_displayedSerial == m_chimeraSerial && s_canConfirm == canConfirm &&
	         (!s_save || s_save->IsDisabled() == m_chimeraOpening)) return;
	if (s_save) s_save->Enable(!m_chimeraOpening);
	char text[160];
	if (canConfirm && g_player[m_chimeraTurn])
		snprintf(text, sizeof(text), "Ready - %s", g_player[m_chimeraTurn]->GetLeaderName());
	else
		strcpy(text, "Waiting for another civilization");
	// This button has no background. Erase the waiting message before
	// drawing the next player's name on the same handoff screen.
	RECT button = { 0, 0, s_ready->Width(), s_ready->Height() };
	OffsetRect(&button, s_ready->X(), s_ready->Y());
	primitives_PaintRect16(s_cover->TheSurface(), &button, 0);
	s_ready->SetText(text);
	s_ready->Enable(canConfirm);
	s_ready->SetActionFuncAndCookie(Confirm, static_cast<sint32>(m_chimeraSerial));
	s_displayedSerial = m_chimeraSerial;
	s_canConfirm = canConfirm;
}

void Network::SetChimeraTurn(sint32 player, uint32 serial)
{
	if (!IsChimera() || player < 0 || player >= k_MAX_PLAYERS || !serial ||
	    (m_chimeraSerial && static_cast<sint32>(serial - m_chimeraSerial) <= 0)) return;
	if (!m_chimeraSerial) s_primaryView.valid = false;
	m_chimeraSerial = serial;
	GetChimeraDiplomacy().SetTurnSerial(serial);
	m_chimeraTurn = player;
	m_chimeraEndPending = false;
	m_chimeraAccepted = 0;
	// Spectate from the primary local seat while another computer or the AI acts.
	const sint32 primary = m_chimeraRoster.PrimaryPlayer(m_chimeraPeer);
	const sint32 viewer = OwnsChimeraPlayer(player) ? player : primary;
	const bool changeViewer = viewer > 0 && m_playerIndex != viewer;
	if (changeViewer)
	{
		if (m_readyToStart && g_tiledMap && m_playerIndex == primary)
		{
			s_primaryView.rect = g_tiledMap->GetMapViewRect();
			s_primaryView.zoomLevel = g_tiledMap->GetZoomLevel();
			g_tiledMap->GetSmoothScrollOffsets(s_primaryView.smoothX, s_primaryView.smoothY);
			s_primaryView.valid = true;
		}
		m_playerIndex = viewer;
		RestoreChimeraChat(viewer);
		if (m_readyToStart && g_director && g_tiledMap && g_radarMap)
		{
			close_AllScreens();
			g_director->NextPlayer();
			g_tiledMap->NextPlayer();
			g_tiledMap->CopyVision();
			if (!OwnsChimeraPlayer(player))
			{
				if (s_primaryView.valid)
				{
					while (g_tiledMap->GetZoomLevel() < s_primaryView.zoomLevel && g_tiledMap->ZoomIn()) {}
					while (g_tiledMap->GetZoomLevel() > s_primaryView.zoomLevel && g_tiledMap->ZoomOut()) {}
					g_tiledMap->UpdateAndClipMapViewRect(s_primaryView.rect);
					g_tiledMap->SetSmoothScrollOffsets(s_primaryView.smoothX, s_primaryView.smoothY);
				}
				else if (viewer < k_MAX_PLAYERS && g_player[viewer])
				{
					// A restored game may start at an extra seat before the primary view was saved.
					Player *owner = g_player[viewer];
					MapPoint pos(-1, -1);
					if (owner->m_all_units->Num() > 0)
						pos = owner->m_all_units->Access(0).RetPos();
					else if (owner->m_all_cities->Num() > 0)
						pos = owner->m_all_cities->Access(0).RetPos();
					if (pos.x >= 0) g_director->AddCenterMap(pos);
				}
			}
			g_tiledMap->InvalidateMix();
			g_tiledMap->InvalidateMap();
			g_tiledMap->Refresh();
			g_radarMap->Update();
		}
	}
	UpdateChimeraScreen();
}

void Network::AdvanceChimeraTurn(sint32 player)
{
	uint32 serial = m_chimeraSerial + 1;
	if (!serial) serial = 1;
	SetChimeraTurn(player, serial);
	QueuePacketToAll(new NetInfo(NET_INFO_CODE_CHIMERA_TURN, player, serial));
}

bool Network::SetChimeraControl(sint32 player, bool robot, bool announce)
{
	if (!IsChimera() || !m_readyToStart || (announce && !IsHost()) ||
	    player < 1 || player >= k_MAX_PLAYERS || !g_player[player]) return false;
	const sint32 current = g_selected_item->GetCurPlayer();
	const bool wasRobot = g_player[player]->IsRobot();
	const int seat = m_chimeraRoster.SeatForPlayer(player);
	const int group = m_chimeraRoster.GroupForSeat(seat);
	if (group < 0) return false;
	if (m_chimeraRoster.IsAI(seat) == robot) return true;
	// Do not interrupt the AI event chain or leave its queued orders behind.
	if (announce && (g_gevManager->EventsPending() || (!robot && wasRobot && current == player))) return false;
	if (!m_chimeraRoster.SetAI(m_chimeraRoster.GetGroup(group).peer, seat, robot)) return false;
	g_player[player]->SetPlayerType(robot ? PLAYER_TYPE_ROBOT :
	    OwnsChimeraPlayer(player) ? PLAYER_TYPE_HUMAN : PLAYER_TYPE_NETWORK, PlayerTypeChange::ResumeLocally);
	m_chimeraHandoff.Prune(ChimeraHumanMask());
	SetMyTurn(OwnsChimeraPlayer(current) || (IsHost() && g_player[current] && g_player[current]->IsRobot()));
	if (announce)
	{
		QueuePacketToAll(new NetInfo(NET_INFO_CODE_CHIMERA_CONTROL, player, robot));
		AdvanceChimeraTurn(current);
		if (robot && !wasRobot && current == player)
		{
			if (NewTurnCount::GetStopPlayer() == player)
				NewTurnCount::SetStopPlayer(m_playerIndex);
			// The human begin-turn chain has already run. Start only AI orders,
			// as /attach does, without repeating production or turn accounting.
			g_gevManager->AddEvent(GEV_INSERT_Tail, GEV_BeginScheduler,
			                       GEA_Player, player, GEA_End);
		}
	}
	UpdateChimeraScreen();
	return true;
}
