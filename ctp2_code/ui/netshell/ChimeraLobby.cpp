#include "c3.h"
#include "allinonewindow.h"
#include "netshell.h"
#include "profileDB.h"
#include "aui_listbox.h"
#include "ns_item.h"
#include "ns_playersetup.h"
#include <vector>

namespace
{
// Player data keys 0, 2 and 3 are used by player setup, GUIDs and scenarios.
const int kChimeraRosterKey = 4;

NETFunc::Player *FindChimeraPeer(dpid_t id)
{
	for (NETFunc::Player *player : g_netfunc->players)
		if (player->GetId() == id) return player;
	return NULL;
}

dpid_t ChimeraHost()
{
	dpid_t host;
	return dpGetCurrentHostId(g_netfunc->GetDP(), &host) == dp_RES_OK ? host : dp_ID_NONE;
}

void LobbyText(const char *text)
{
	g_netfunc->PushChatMessage(const_cast<char *>(text));
}

bool SameRoster(const ChimeraRoster &first, const ChimeraRoster &second)
{
	uint8 a[ChimeraRoster::kPacketSize], b[ChimeraRoster::kPacketSize];
	first.Encode(a);
	second.Encode(b);
	return memcmp(a, b, sizeof(a)) == 0;
}
}

static_assert(ChimeraRoster::kPacketSize + 1 + sizeof(NETFunc::Message::CODE) + sizeof_dp_envelope_t
              <= dpio_MAXLEN_UNRELIABLE, "Ready request must fit an ANet message");

void AllinoneWindow::UpdateChimeraButton()
{
	RememberLoadedChimera(m_chimeraRoster);
	aui_Control *button = m_controls[CONTROL_CHIMERABUTTON];
	if (!button) return;
	const char *text = IsChimeraLobby() ? "Chimera: ON" : "Chimera: OFF";
	if (!button->GetText() || strcmp(button->GetText(), text)) button->SetText(text);
	button->Enable(m_joinedGame && g_netfunc && g_netfunc->IsHost() &&
	               (m_mode == CREATE || (m_mode == CONTINUE_CREATE && IsLoadedChimera())) &&
	               !g_playersetup.IsReadyToLaunch() && !ChimeraSetupPending());
	if (IsLoadedChimera())
		m_controls[CONTROL_OKBUTTON]->Enable(!g_playersetup.IsReadyToLaunch() && !ChimeraSetupPending());
	const bool showSeats = m_joinedGame && IsChimeraLobby();
	for (int i = 0; i < ChimeraRoster::kGroups; ++i)
	{
		aui_Control *seat = m_controls[CONTROL_CHIMERASEAT1 + i];
		if (!seat) continue;
		if (showSeats) seat->Show();
		else seat->Hide();
		bool enabled = showSeats && g_netfunc;
		if (enabled && m_chimeraRoster.IsRestored())
		{
			const ChimeraRoster::Group &group = m_chimeraRoster.GetGroup(i);
			enabled = group.seats && (group.peer == ChimeraRoster::kUnbound ||
			                         group.peer == g_netfunc->GetPlayer()->GetId());
		}
		seat->Enable(enabled);
	}
}

int AllinoneWindow::ChimeraCapacity()
{
	int limit = ChimeraRoster::kSeats;
	if (m_scenInfo.isScenario && m_scenInfo.m_startInfoType != STARTINFOTYPE_NONE &&
	    m_scenInfo.m_startInfoType != STARTINFOTYPE_NOLOCS)
		limit = std::min<int>(limit, m_scenInfo.m_numStartPositions);
	return limit - CurNumAiPlayers();
}

void AllinoneWindow::ShowChimeraRoster() const
{
	if (!IsChimeraLobby())
	{
		LobbyText(IsLoadedChimera() ? "Chimera OFF: extra seats are game AI. Each PC keeps its saved main nation. The host can turn ON before Ready." :
		          "Chimera is off. The host can type /chimera on in a new game room.");
		return;
	}
	if (m_chimeraRoster.IsRestored()) LobbyText("Choose your saved PC with buttons 1-4 or /chimera group 1, then press Ready.");
	else LobbyText("Buttons 1-4 choose human seats on your PC. Reducing the count gives extra seats to game AI. Use /chimera type SEAT ai|human for one seat. Confirm with Ready.");
	for (int slot = 1; slot <= ChimeraRoster::kSeats; ++slot)
	{
		for (int i = 0; i < ChimeraRoster::kGroups; ++i)
		{
			const ChimeraRoster::Group &group = m_chimeraRoster.GetGroup(i);
			if (!(group.seats & (1 << (slot - 1)))) continue;
			NETFunc::Player *player = FindChimeraPeer(group.peer);
			char line[96];
			snprintf(line, sizeof(line), "Seat %d %s - PC %d (%.*s)%s", slot,
			         m_chimeraRoster.GetName(slot), i + 1, dp_PNAMELEN,
			         player ? player->GetName() : "?", m_chimeraRoster.IsAI(slot) ? " [AI]" : (m_chimeraRoster.IsReady(i) ? " [ready]" : ""));
			LobbyText(line);
		}
	}
	if (ChimeraCanLaunch())
		LobbyText("All computers confirmed the seats. Starting the game.");
}

bool AllinoneWindow::StoreChimeraRoster(const ChimeraRoster &requestedRoster, bool force)
{
	RememberLoadedChimera(requestedRoster);
	ChimeraRoster roster = requestedRoster;
	if (roster.IsEnabled() && !roster.IsRestored())
	{
		const uint8 request[] = { ChimeraRoster::REQUEST_COUNT, ChimeraRoster::kVersion, 1 };
		for (NETFunc::Player *player : g_netfunc->players)
		{
			if (roster.PrimaryPlayer(player->GetId()) > 0) continue;
			if (!roster.ApplyRequest(player->GetId(), request, sizeof(request),
			                         ChimeraCapacity(), CurNumHumanPlayers()))
			{
				LobbyText("Chimera: not enough space for one seat per computer.");
				return false;
			}
		}
	}
	if (!force && SameRoster(roster, m_chimeraRoster)) return true;
	uint8 data[ChimeraRoster::kPacketSize];
	roster.Encode(data);
	if (dpSetPlayerData(g_netfunc->GetDP(), g_netfunc->GetPlayer()->GetId(),
	                    kChimeraRosterKey, data, sizeof(data), 0) != dp_RES_OK)
	{
		LobbyText("Chimera: could not publish the new seats.");
		return false;
	}
	uint8 previous[ChimeraRoster::kPacketSize], next[ChimeraRoster::kPacketSize];
	m_chimeraRoster.EncodeForReady(previous);
	roster.EncodeForReady(next);
	if (memcmp(previous, next, sizeof(previous))) g_netfunc->UnLaunchAll();
	const bool capacityChanged = m_chimeraRoster.IsEnabled() != roster.IsEnabled();
	m_chimeraRoster = roster;
	if (capacityChanged && g_netfunc->IsHost() && !IsLoadedChimera() && !g_gamesetup.IsClosed())
	{
		g_gamesetup.SetSize(static_cast<sint16>(HumanCapacity(CurNumAiPlayers())));
		UpdateGameSetup();
	}
	ShowChimeraRoster();
	return true;
}

void AllinoneWindow::ReadChimeraRoster()
{
	const dpid_t host = ChimeraHost();
	if (host == dp_ID_NONE) return;
	uint8 data[ChimeraRoster::kPacketSize];
	size_t size = sizeof(data);
	if (dpGetPlayerData(g_netfunc->GetDP(), host, kChimeraRosterKey,
	                    data, &size, 0) != dp_RES_OK) return;
	ChimeraRoster roster;
	if (!roster.Decode(data, size) || SameRoster(roster, m_chimeraRoster)) return;
	RememberLoadedChimera(roster);
	const bool capacityChanged = m_chimeraRoster.IsEnabled() != roster.IsEnabled();
	m_chimeraRoster = roster;
	if (capacityChanged && g_netfunc->IsHost() && !IsLoadedChimera() && !g_gamesetup.IsClosed())
	{
		g_gamesetup.SetSize(static_cast<sint16>(HumanCapacity(CurNumAiPlayers())));
		UpdateGameSetup();
	}
	ShowChimeraRoster();
}

bool AllinoneWindow::ApplyChimeraRequest(dpid_t peer, NETFunc::Message &message)
{
	if (!IsChimeraLobby() || !FindChimeraPeer(peer)) return false;
	ChimeraRoster next = m_chimeraRoster;
	// Reclaim places from a disconnected computer even if its earlier update failed.
	for (int i = 0; i < ChimeraRoster::kGroups; ++i)
	{
		const ChimeraRoster::Group &group = next.GetGroup(i);
		if (group.seats && group.peer != ChimeraRoster::kUnbound && !FindChimeraPeer(group.peer)) next.Remove(group.peer);
	}
	const uint8 *data = static_cast<const uint8 *>(message.GetBody());
	if (!next.ApplyRequest(peer, data, message.GetBodySize(), ChimeraCapacity(), CurNumHumanPlayers()))
		return false;
	return StoreChimeraRoster(next);
}

bool AllinoneWindow::ChimeraCanLaunch() const
{
	const int minimumPeers = g_theProfileDB->IsAllowSinglePlayerLAN() ? 1 : 2;
	return !ChimeraSetupPending() && m_chimeraRoster.AllReady(static_cast<int>(g_netfunc->players.size()), minimumPeers);
}

void AllinoneWindow::ConfirmChimeraSeats()
{
	uint8 data[ChimeraRoster::kPacketSize];
	m_chimeraRoster.EncodeForReady(data);
	SubmitChimeraRequest(ChimeraRoster::REQUEST_READY, data, sizeof(data));
}

void AllinoneWindow::SubmitChimeraRequest(ChimeraRoster::Request code, const uint8 *data, size_t size)
{
	if (!IsChimeraLobby())
	{
		LobbyText("Enable Chimera before setting up seats.");
		return;
	}
	uint8 request[1 + ChimeraRoster::kPacketSize];
	if (size > sizeof(request) - 1) return;
	request[0] = static_cast<uint8>(code);
	memcpy(request + 1, data, size);
	NETFunc::Message message(CUSTOMCODE_CHIMERAREQUEST, request, size + 1);
	if (g_netfunc->IsHost())
	{
		if (!ApplyChimeraRequest(g_netfunc->GetPlayer()->GetId(), message))
			LobbyText("Chimera: request declined. Check /chimera list and try again.");
	}
	else
	{
		const dpid_t host = ChimeraHost();
		if (host == dp_ID_NONE || g_netfunc->Send(g_netfunc->GetDP(), &message, host) != NETFunc::OK)
			LobbyText("Chimera: could not send the request to the host.");
	}
}

bool AllinoneWindow::HandleChimeraCommand(const char *text)
{
	if (strncmp(text, "/chimera", 8) || (text[8] && text[8] != ' ')) return false;
	if (!m_joinedGame || ((m_mode == CONTINUE_CREATE || m_mode == CONTINUE_JOIN) && !IsLoadedChimera()))
	{
		LobbyText("Chimera setup is available in a new LAN game room.");
		return true;
	}
	const char *args = text + 8;
	while (*args == ' ') ++args;
	if (!*args || !strcmp(args, "list"))
		ShowChimeraRoster();
	else if (!strcmp(args, "on") || !strcmp(args, "off"))
	{
		const bool enable = !strcmp(args, "on");
		if (IsLoadedChimera())
		{
			if (!ToggleLoadedChimera(enable)) LobbyText("Only the host can change the saved setup before Ready; wait for AI seats to finish updating.");
		}
		else if (!g_netfunc->IsHost() || g_playersetup.IsReadyToLaunch())
			LobbyText("Only the host can change the mode before marking Ready.");
		else if (IsChimeraLobby() != enable)
		{
			ChimeraRoster next;
			next.SetEnabled(enable);
			StoreChimeraRoster(next);
		}
		else
			ShowChimeraRoster();
	}
	else if (!strncmp(args, "type ", 5))
	{
		int seat = 0; char type[16] = {}, extra[2] = {};
		if (sscanf(args + 5, "%d %15s %1s", &seat, type, extra) == 2 && seat >= 1 && seat <= 8 &&
		    (!strcmp(type, "ai") || !strcmp(type, "human")))
		{
			uint8 request[] = { ChimeraRoster::kVersion, static_cast<uint8>(seat), static_cast<uint8>(!strcmp(type, "ai")) };
			SubmitChimeraRequest(ChimeraRoster::REQUEST_TYPE, request, sizeof(request));
		}
		else LobbyText("Use /chimera type SEAT ai|human. Keep the primary seat human.");
	}
	else if (!strncmp(args, "group ", 6) && m_chimeraRoster.IsRestored())
	{
		const char *number = args + 6;
		if (*number >= '1' && *number <= '4' && !number[1])
		{
			uint8 request[] = { ChimeraRoster::kVersion, m_chimeraRoster.GetGroup(*number - '1').seats };
			SubmitChimeraRequest(ChimeraRoster::REQUEST_SEATS, request, sizeof(request));
		}
		else LobbyText("Choose your saved PC with /chimera group 1 (through 4).");
	}
	else if (!strncmp(args, "players ", 8))
	{
		const char *number = args + 8;
		if (*number < '1' || *number > '8' || number[1])
			LobbyText("Use /chimera players 2 (from 1 to 8 local players).");
		else
		{
			uint8 request[] = { ChimeraRoster::kVersion, static_cast<uint8>(*number - '0') };
			SubmitChimeraRequest(ChimeraRoster::REQUEST_COUNT, request, sizeof(request));
		}
	}
	else if (!strncmp(args, "seats ", 6))
	{
		uint8 seats = 0;
		if (!IsChimeraLobby() || !ChimeraRoster::ParseSeats(args + 6, seats))
			LobbyText("Enable Chimera, then use /chimera seats 1,4 (positions 1 through 8).");
		else
		{
			uint8 request[] = { ChimeraRoster::kVersion, seats };
			SubmitChimeraRequest(ChimeraRoster::REQUEST_SEATS, request, sizeof(request));
		}
	}
	else if (!strncmp(args, "name ", 5))
	{
		const char *value = args + 5;
		if (*value < '1' || *value > '8' || value[1] != ' ' || !value[2] ||
		    strlen(value + 2) >= ChimeraRoster::kNameSize)
			LobbyText("Use /chimera name 4 Alice (up to 23 bytes).");
		else
		{
			uint8 request[2 + ChimeraRoster::kNameSize] = { ChimeraRoster::kVersion };
			request[1] = static_cast<uint8>(*value - '0');
			const size_t length = strlen(value + 2);
			memcpy(request + 2, value + 2, length);
			SubmitChimeraRequest(ChimeraRoster::REQUEST_NAME, request, length + 3);
		}
	}
	else
		LobbyText("/chimera on|off|list, /chimera players 2, /chimera seats 1,4, /chimera name 4 Alice. Press Ready to confirm.");
	return true;
}

void AllinoneWindow::HandleChimeraMessage(NETFunc::Message &message)
{
	if (m_mode != CREATE && m_mode != JOIN && m_mode != CONTINUE_CREATE && m_mode != CONTINUE_JOIN) return;
	if (g_netfunc->IsHost())
	{
		if (!IsChimeraLobby()) return;
		if (message.GetCode() == NETFunc::Message::GAMELAUNCH && !ChimeraCanLaunch())
		{
			g_netfunc->UnLaunchAll();
		}
		else if (message.GetCode() == NETFunc::Message::GAMEHOST)
		{
			ChimeraRoster next = m_chimeraRoster;
			for (int i = 0; i < ChimeraRoster::kGroups; ++i)
			{
				const ChimeraRoster::Group &group = next.GetGroup(i);
				if (group.seats && group.peer != ChimeraRoster::kUnbound && !FindChimeraPeer(group.peer)) next.Remove(group.peer);
			}
			StoreChimeraRoster(next, true);
		}
		else if (message.GetCode() == CUSTOMCODE_CHIMERAREQUEST)
		{
			if (!FindChimeraPeer(message.GetSender())) return;
			if (!ApplyChimeraRequest(message.GetSender(), message))
			{
				NETFunc::Message denied(CUSTOMCODE_CHIMERADENIED);
				g_netfunc->Send(g_netfunc->GetDP(), &denied, message.GetSender());
			}
		}
		else if (message.GetCode() == dp_OBJECTDELTA_PACKET_ID)
		{
			const dp_objectDelta_packet_t *delta = static_cast<const dp_objectDelta_packet_t *>(message.GetBody());
			if (delta->key[0] == dp_KEY_PLAYERS && (delta->flags & dp_OBJECTDELTA_FLAG_INOPENSESS))
			{
				ChimeraRoster next = m_chimeraRoster;
				if (delta->status == dp_RES_DELETED) next.Remove(delta->data.p.id);
				else if (delta->status == dp_RES_CREATED) next.ClearReady();
				else return;
				StoreChimeraRoster(next);
			}
		}
		return;
	}
	if (message.GetCode() == CUSTOMCODE_CHIMERADENIED)
	{
		if (message.GetSender() == ChimeraHost())
			LobbyText("Chimera: request declined. Check /chimera list and try again.");
	}
	else if (message.GetCode() == dp_USER_PLAYERDATA_PACKET_ID)
	{
		const dp_user_playerData_packet_t *change = static_cast<const dp_user_playerData_packet_t *>(message.GetBody());
		if (change->key == kChimeraRosterKey && change->id == ChimeraHost()) ReadChimeraRoster();
	}
	else if (message.GetCode() == NETFunc::Message::ENTERGAME ||
	         message.GetCode() == dp_OBJECTDELTA_PACKET_ID)
	{
		// The host player record may arrive after its published player data.
		if (message.GetCode() == dp_OBJECTDELTA_PACKET_ID)
		{
			const dp_objectDelta_packet_t *delta = static_cast<const dp_objectDelta_packet_t *>(message.GetBody());
			if (delta->key[0] != dp_KEY_PLAYERS || !(delta->flags & dp_OBJECTDELTA_FLAG_ISHOST))
				return;
		}
		ReadChimeraRoster();
	}
}

void AllinoneWindow::RememberLoadedChimera(const ChimeraRoster &roster)
{
	if (!m_savedChimeraRoster.IsRestored() && roster.IsRestored() &&
	    g_gamesetup.GetSavedId() == nf_GameSetup::k_ChimeraSavedId)
	{
		m_savedChimeraRoster = roster;
		memcpy(m_savedChimeraSlots, g_gamesetup.GetSavedTribeSlots(), sizeof(m_savedChimeraSlots));
	}
}

bool AllinoneWindow::ChimeraSetupPending() const
{
	// The saved tribe table and AI-record preparation belong to the host.
	// Guests confirm the published roster; ChimeraCanLaunch still gates the host.
	if (!IsLoadedChimera() || !g_netfunc->IsHost()) return false;
	if (m_shouldUpdateGame) return true;
	const TribeSlot *slots = IsChimeraLobby() ? m_savedChimeraSlots : g_gamesetup.GetSavedTribeSlots();
	int expected = 0;
	for (int i = 0; i < ChimeraRoster::kSeats; ++i)
		if (slots[i].tribe > 1 && slots[i].isAI) ++expected;
	return CurNumAiPlayers() != expected;
}

bool AllinoneWindow::ToggleLoadedChimera(bool enabled)
{
	if (!g_netfunc->IsHost() || m_mode != CONTINUE_CREATE || !IsLoadedChimera() ||
	    g_playersetup.IsReadyToLaunch() || ChimeraSetupPending()) return false;
	if (IsChimeraLobby() == enabled) return true;
	if (enabled)
	{
		ChimeraRoster restored = m_savedChimeraRoster;
		for (int group = 0; group < ChimeraRoster::kGroups; ++group)
			if (restored.GetGroup(group).peer != ChimeraRoster::kUnbound)
				restored.Remove(restored.GetGroup(group).peer);
		for (NETFunc::Player *peer : g_netfunc->players)
		{
			const int tribe = FindTribe(peer->GetId(), false);
			for (int player = 1; player <= restored.SeatCount(); ++player)
				if (restored.IsPrimaryPlayer(player) && m_civGuids[player].civIndex + 1 == tribe)
					restored.SetSeats(peer->GetId(), restored.GetGroup(restored.GroupForSeat(restored.SeatForPlayer(player))).seats,
					                  ChimeraRoster::kSeats, static_cast<int>(g_netfunc->players.size()));
		}
		restored.ClearReady();
		if (!StoreChimeraRoster(restored)) return false;
		std::vector<nf_AIPlayer*> removed;
		aui_ListBox *list = static_cast<aui_ListBox*>(m_controls[CONTROL_HPLAYERSLISTBOX]);
		for (int i = 0; i < list->NumItems(); ++i)
		{
			ns_HPlayerItem *item = static_cast<ns_HPlayerItem*>(list->GetItemByIndex(i));
			if (!item->IsAI()) continue;
			nf_AIPlayer *ai = item->GetAIPlayer();
			bool originalAI = false;
			for (int slot = 0; slot < ChimeraRoster::kSeats; ++slot)
				if (m_savedChimeraSlots[slot].tribe == ai->GetTribe() && m_savedChimeraSlots[slot].isAI) originalAI = true;
			if (originalAI) continue;
			for (int player = 1; player <= restored.SeatCount(); ++player)
				if (!restored.IsPrimaryPlayer(player) && m_civGuids[player].civIndex + 1 == ai->GetTribe())
					removed.push_back(ai);
		}
		memcpy(g_gamesetup.GetSavedTribeSlots(), m_savedChimeraSlots, sizeof(m_savedChimeraSlots));
		g_gamesetup.SetSavedId(nf_GameSetup::k_ChimeraSavedId);
		g_gamesetup.SetSize(ChimeraRoster::kGroups);
		for (nf_AIPlayer *ai : removed)
		{
			DeleteAIPlayer(ai);
			g_netfunc->DeleteAIPlayer(ai);
		}
	}
	else
	{
		TribeSlot slots[ChimeraRoster::kSeats];
		memcpy(slots, g_gamesetup.GetSavedTribeSlots(), sizeof(slots));
		for (int player = 1; player <= m_chimeraRoster.SeatCount(); ++player)
		{
			const int tribe = m_civGuids[player].civIndex + 1;
			bool found = false;
			for (TribeSlot &slot : slots)
				if (slot.tribe == tribe && tribe > 1)
				{
					slot.isAI = !m_chimeraRoster.IsPrimaryPlayer(player);
					found = true;
				}
			if (!found && tribe > 1)
				for (TribeSlot &slot : slots)
					if (slot.tribe <= 1)
					{
						memset(&slot, 0, sizeof(slot));
						slot.tribe = tribe;
						slot.isAI = !m_chimeraRoster.IsPrimaryPlayer(player);
						found = true;
						break;
					}
			if (!found && m_chimeraRoster.IsPrimaryPlayer(player)) return false;
		}
		std::vector<std::pair<uint16, int> > primaries;
		for (NETFunc::Player *peer : g_netfunc->players)
		{
			const int player = m_chimeraRoster.PrimaryPlayer(peer->GetId());
			int tribe = player > 0 ? m_civGuids[player].civIndex + 1 : FindTribe(peer->GetId(), false);
			bool allowed = false;
			for (const TribeSlot &slot : slots)
				if (slot.tribe == tribe && tribe > 1 && !slot.isAI) allowed = true;
			primaries.push_back(std::make_pair(peer->GetId(), allowed ? tribe : 0));
		}
		m_savedChimeraRoster = m_chimeraRoster;
		if (!StoreChimeraRoster(ChimeraRoster())) return false;
		memcpy(g_gamesetup.GetSavedTribeSlots(), slots, sizeof(slots));
		g_gamesetup.SetSavedId(nf_GameSetup::k_ChimeraLanSavedId);
		g_gamesetup.SetSize(static_cast<sint16>(g_gamesetup.GetSavedHumanCount()));
		for (int i = 0; i < ChimeraRoster::kSeats; ++i)
			if (!g_gamesetup.GetTribeSlots()[i].isAI)
				memset(g_gamesetup.GetTribeSlots() + i, 0, sizeof(TribeSlot));
		for (const auto &primary : primaries)
		{
			int tribe = primary.second ? primary.second : FindTribe(0, false);
			if (tribe > 1) AssignTribe(tribe, primary.first, false, false, false);
		}
		int expected = 0;
		for (const TribeSlot &slot : slots)
			if (slot.tribe > 1 && slot.isAI) ++expected;
		const int added = expected - CurNumAiPlayers();
		for (int i = 0; i < added; ++i) AddAIPlayer();
	}
	g_netfunc->UnLaunchAll();
	UpdateTribeSwitches();
	UpdateGameSetup();
	UpdateChimeraButton();
	return true;
}
