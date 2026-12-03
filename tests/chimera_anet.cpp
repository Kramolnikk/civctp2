// Windows ANet transport check. Run host, dual and single in the same fresh test directory.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "anet.h"
#include "../ctp2_code/ui/netshell/ChimeraRoster.h"

static dp_session_t s_session;
static bool s_open;
static dpid_t s_peer = dp_ID_NONE;

static void Check(bool condition, const char *step)
{
	if (!condition) { fprintf(stderr, "Failed: %s\n", step); exit(1); }
}

static sint32 dp_PASCAL Opened(dp_session_t *session, long *, long, void *)
{
	Check(session != NULL, "open session callback");
	s_session = *session;
	s_open = true;
	return TRUE;
}

static void dp_PASCAL PlayerCreated(dpid_t peer, char *, long, void *)
{
	Check(peer != dp_ID_NONE, "create player callback");
	s_peer = peer;
}

static void Publish(dp_t *dp, const ChimeraRoster &room)
{
	uint8_t data[ChimeraRoster::kPacketSize];
	room.Encode(data);
	Check(dpSetPlayerData(dp, s_peer, 4, data, sizeof(data), 0) == dp_RES_OK, "publish roster");
}

template<size_t N>
static void Send(dp_t *dp, dpid_t destination, const uint8_t (&message)[N])
{
	// ANet writes its envelope after the application payload.
	uint8_t packet[dpio_MAXLEN_UNRELIABLE];
	static_assert(N + sizeof_dp_envelope_t <= sizeof(packet), "ANet packet capacity");
	memcpy(packet, message, N);
	Check(dpSend(dp, s_peer, destination, dp_SEND_RELIABLE, packet, N) == dp_RES_OK, "send reliable packet");
}

static void AllowJoin(const char *path)
{
	FILE *file = fopen(path, "wb");
	Check(file != NULL, "create rendezvous");
	Check(fwrite(&s_session, sizeof(s_session), 1, file) == 1, "write rendezvous");
	fclose(file);
}

int main(int argc, char **argv)
{
	Check(argc == 2, "role: host, dual or single");
	const bool host = !strcmp(argv[1], "host");
	const bool dual = !strcmp(argv[1], "dual");
	Check(host || dual || !strcmp(argv[1], "single"), "unknown role");
	const char *fileName = dual ? "dual.room" : "single.room";
	dp_transport_t transport = {};
	strcpy(transport.fname, "wloop2.dll");
	commInitReq_t init = {};
	init.reqLen = sizeof(init);
	init.sessionId = GetCurrentProcessId();
	dp_t *dp = NULL;
	dp_result_t result = dpCreate(&dp, &transport, &init, NULL);
	if (result != dp_RES_OK) fprintf(stderr, "dpCreate returned %d\n", result);
	Check(result == dp_RES_OK, "load ANet loopback driver");
	dp_session_t descriptor = {};
	if (host)
	{
		descriptor.sessionType = 0x5531;
		descriptor.maxPlayers = 4;
		descriptor.flags = dp_SESSION_FLAGS_CREATESESSION | dp_SESSION_FLAGS_ENABLE_PLAYERVARS;
		strcpy(descriptor.sessionName, "Chimera offline test");
	}
	else
	{
		DWORD start = GetTickCount();
		for (;;)
		{
			FILE *file = fopen(fileName, "rb");
			if (file)
			{
				bool complete = fread(&descriptor, sizeof(descriptor), 1, file) == 1;
				fclose(file);
				if (complete) break;
			}
			Check(GetTickCount() - start < 25000, "wait for published room");
			Sleep(15);
		}
		descriptor.flags &= ~dp_SESSION_FLAGS_CREATESESSION;
	}
	Check(dpOpen(dp, &descriptor, Opened, NULL) == dp_RES_OK, "open room");
	bool creating = false, published = false, sent = false, acknowledged = false;
	bool firstRead = true, sentReady = false, sentControl = false;
	ChimeraRoster room;
	unsigned confirmations = 0;
	DWORD drain = 0, start = GetTickCount();
	while (GetTickCount() - start < 30000)
	{
		dpid_t from, to;
		uint8_t message[512];
		size_t length = sizeof(message);
		dp_result_t received = dpReceive(dp, &from, &to, 0, message, &length);
		if (s_open && !creating)
		{
			Check(dpCreatePlayer(dp, PlayerCreated, NULL, argv[1]) == dp_RES_OK, "create player");
			creating = true;
		}
		if (s_peer == dp_ID_NONE) { Sleep(1); continue; }
		if (host)
		{
			if (!published)
			{
				size_t size = sizeof(s_session);
				Check(dpGetSessionDesc(dp, &s_session, &size) == dp_RES_OK, "room descriptor");
				room.SetEnabled(true);
				Check(room.SetSeats(s_peer, 0x09, 8, 1), "host seats");
				Check(room.SetName(s_peer, 4, "Host B"), "host second name");
				Check(room.SetAI(s_peer, 4, true), "host additional seat to AI");
				Publish(dp, room);
				AllowJoin("dual.room");
				published = true;
			}
			if (received == dp_RES_OK && length >= 3 && message[0] == 's' && message[1] == 4)
			{
				const bool claim = message[2] == ChimeraRoster::REQUEST_SEATS;
				Check(room.ApplyRequest(from, message + 2, length - 2, 8, room.GroupCount() + (claim ? 1 : 0)),
				      "apply remote request");
				if (room.GroupCount() == 3 && !room.IsReady(0))
				{
					uint8_t layout[ChimeraRoster::kPacketSize];
					room.EncodeForReady(layout);
					Check(room.SetReady(s_peer, layout, sizeof(layout)), "host Ready");
				}
				Publish(dp, room);
				if (room.GroupCount() == 2) AllowJoin("single.room");
			}
			if (received == dp_RES_OK && length == 3 && message[0] == 'X' && message[1] == 'C')
				confirmations |= message[2];
			if (confirmations == 3 && !drain) drain = GetTickCount();
			if (drain && GetTickCount() - drain > 1800) break;
		}
		else
		{
			dpid_t owner;
			uint8_t data[ChimeraRoster::kPacketSize];
			size_t size = sizeof(data);
			bool read = firstRead;
			firstRead = false;
			dp_packetType_t type = 0;
			if (received == dp_RES_OK && length >= sizeof(type))
				memcpy(&type, message, sizeof(type));
			if (type == dp_USER_PLAYERDATA_PACKET_ID && length >= sizeof(type) + sizeof(dp_user_playerData_packet_t))
			{
				dp_user_playerData_packet_t change;
				memcpy(&change, message + sizeof(type), sizeof(change));
				read = change.key == 4;
			}
			if (!acknowledged && read && dpGetCurrentHostId(dp, &owner) == dp_RES_OK &&
			    dpGetPlayerData(dp, owner, 4, data, &size, 0) == dp_RES_OK)
			{
				Check(room.Decode(data, size), "decode published roster");
				Check(!strcmp(room.GetName(4), "Host B"), "host seat name");
				Check(room.IsAI(4), "published AI control mask");
				if (!sent)
				{
					Check(room.GroupCount() == (dual ? 1 : 2), "initial snapshot for late join");
					uint8_t request[] = { 's', 4, ChimeraRoster::REQUEST_SEATS, ChimeraRoster::kVersion,
					                      static_cast<uint8_t>(dual ? 0x12 : 0x04) };
					Send(dp, owner, request);
					sent = true;
				}
				if (dual && !sentControl && room.GroupForSeat(5) >= 0)
				{
					uint8_t request[] = { 's', 4, ChimeraRoster::REQUEST_TYPE, ChimeraRoster::kVersion, 5, 1 };
					Send(dp, owner, request);
					sentControl = true;
				}
				if (!sentReady && room.GroupCount() == 3 && room.IsAI(5))
				{
					uint8_t layout[ChimeraRoster::kPacketSize];
					room.EncodeForReady(layout);
					uint8_t request[3 + sizeof(layout)] = { 's', 4, ChimeraRoster::REQUEST_READY };
					memcpy(request + 3, layout, sizeof(layout));
					Send(dp, owner, request);
					sentReady = true;
				}
				if (!acknowledged && room.AllReady(3))
				{
					Check(room.SeatCount() == 5 && room.GetGroup(dual ? 1 : 2).peer == s_peer, "confirmed 2+2+1");
					Check(room.IsAI(4) && room.IsAI(5) && !room.Shared(s_peer), "single human plus native AI");
					uint8_t ack[] = { 'X', 'C', static_cast<uint8_t>(dual ? 1 : 2) };
					Send(dp, owner, ack);
					drain = GetTickCount();
					acknowledged = true;
				}
			}
			if (acknowledged && GetTickCount() - drain > 1200) break;
		}
		Sleep(1);
	}
	Check(host ? confirmations == 3 : acknowledged, "all three peers converged");
	printf("%s: three computers, five seats, AI control requests, late join and Ready passed\n", argv[1]);
	fflush(stdout);
	dpClose(dp);
	dpDestroy(dp, 0);
	return 0;
}
