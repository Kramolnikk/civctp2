// Headless tests for the seat requests and snapshots used by the LAN lobby.
#include "../ctp2_code/ui/netshell/ChimeraRoster.h"
#include "../ctp2_code/ui/netshell/ChimeraHandoff.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(expr) do { if (!(expr)) { fprintf(stderr, "line %d: %s\n", __LINE__, #expr); exit(1); } } while (0)

typedef uint8_t Snapshot[ChimeraRoster::kPacketSize];
const uint16_t host = 40, client = 0x1234, single = 0x2345;

static bool Claim(ChimeraRoster &room, uint16_t peer, const char *list, int capacity = 8, int computers = 3)
{
	uint8_t request[] = { ChimeraRoster::REQUEST_SEATS, ChimeraRoster::kVersion, 0 };
	CHECK(ChimeraRoster::ParseSeats(list, request[2]));
	return room.ApplyRequest(peer, request, sizeof(request), capacity, computers);
}

static bool Name(ChimeraRoster &room, uint16_t peer, int seat, const char *name)
{
	uint8_t request[3 + ChimeraRoster::kNameSize] = {
		ChimeraRoster::REQUEST_NAME, ChimeraRoster::kVersion, static_cast<uint8_t>(seat) };
	size_t length = strlen(name) + 1;
	CHECK(length <= ChimeraRoster::kNameSize);
	memcpy(request + 3, name, length);
	return room.ApplyRequest(peer, request, 3 + length, 8, 3);
}

static bool Ready(ChimeraRoster &room, uint16_t peer, const ChimeraRoster &view)
{
	uint8_t request[1 + ChimeraRoster::kPacketSize] = { ChimeraRoster::REQUEST_READY };
	Snapshot snapshot;
	view.EncodeForReady(snapshot);
	memcpy(request + 1, snapshot, sizeof(snapshot));
	return room.ApplyRequest(peer, request, sizeof(request), 8, 3);
}

static void Sync(const ChimeraRoster &source, ChimeraRoster &target)
{
	Snapshot snapshot, copy;
	source.Encode(snapshot);
	CHECK(target.Decode(snapshot, sizeof(snapshot)));
	target.Encode(copy);
	CHECK(!memcmp(snapshot, copy, sizeof(copy)));
}

static void TestMixedLobby()
{
	ChimeraRoster room, second, third;
	CHECK(!Claim(room, host, "1,4"));
	room.SetEnabled(true);
	CHECK(Claim(room, host, "1,4"));
	CHECK(Claim(room, client, "2,5"));
	CHECK(Claim(room, single, "3"));
	CHECK(room.GroupCount() == 3 && room.SeatCount() == 5);
	CHECK(room.GetGroup(1).peer == client && room.GetGroup(1).seats == 0x12);
	CHECK(!Claim(room, single, "3,4"));
	CHECK(!Name(room, host, 2, "wrong owner"));
	CHECK(Name(room, host, 4, "B"));
	CHECK(Name(room, client, 5, "D"));
	Sync(room, second);
	Sync(room, third);

	CHECK(Ready(room, host, room));
	CHECK(Ready(room, single, third));
	CHECK(!room.AllReady(3));
	CHECK(Ready(room, client, second));
	CHECK(room.AllReady(3) && !room.AllReady(4));
	CHECK(Claim(room, client, "2,5")); // Retried request.
	CHECK(room.AllReady(3));
	CHECK(Name(room, host, 4, "B II"));
	CHECK(!room.AllReady(3));
	CHECK(!Ready(room, client, second)); // The client saw the old name.
	Sync(room, second);
	CHECK(Ready(room, client, second));
	CHECK(Claim(room, host, "1,4,6"));
	CHECK(!room.IsReady(1));
	CHECK(!Ready(room, single, third)); // Stale seat allocation.
	room.Remove(client);
	CHECK(room.SeatCount() == 4 && room.GroupCount() == 2);
	CHECK(!*room.GetName(5) && !strcmp(room.GetName(4), "B II"));
	CHECK(Claim(room, 0x4321, "2,5"));
	CHECK(room.GetGroup(1).peer == 0x4321);
	CHECK(!Ready(room, client, room));
	Sync(room, third);
	room.SetEnabled(false);
	Sync(room, third);
	CHECK(!third.IsEnabled() && !third.SeatCount() && !*third.GetName(4));
}

static void TestLimits()
{
	ChimeraRoster room;
	room.SetEnabled(true);
	CHECK(!Claim(room, host, "1,2,3,4", 5, 3)); // Two computers still need a seat.
	CHECK(Claim(room, host, "1,4", 5, 3));
	CHECK(Claim(room, client, "2,5", 5, 3));
	CHECK(Claim(room, single, "3", 5, 3));
	CHECK(!Claim(room, client, "2,5,6", 5, 3));
	CHECK(!Claim(room, 123, "6", 8, 3));
	CHECK(Claim(room, 123, "6,7,8", 8, 4));
	CHECK(room.SeatCount() == 8);
	CHECK(!Claim(room, 124, "8", 8, 5));
	CHECK(Claim(room, host, "1", 8, 4)); // Resize an existing group in a full room.
	room.Remove(host);
	CHECK(Claim(room, client, "2,4,5", 8, 3)); // Preserve the group past an empty entry.
	CHECK(room.GetGroup(1).peer == client && !room.GetGroup(0).seats);
	uint8_t seats = 99;
	const char *invalid[] = { "", "0", "9", "1,1", "1,", "1, 2", "-1", "11" };
	for (const char *value : invalid)
		CHECK(!ChimeraRoster::ParseSeats(value, seats) && seats == 99);
	CHECK(ChimeraRoster::ParseSeats("8,1", seats) && seats == 129);
}

static void TestChooseCount()
{
	ChimeraRoster room;
	room.SetEnabled(true);
	uint8_t request[] = { ChimeraRoster::REQUEST_COUNT, ChimeraRoster::kVersion, 2 };
	CHECK(room.ApplyRequest(host, request, sizeof(request), 6, 3));
	CHECK(room.ApplyRequest(client, request, sizeof(request), 6, 3));
	request[2] = 1;
	CHECK(room.ApplyRequest(single, request, sizeof(request), 6, 3));
	CHECK(room.SeatCount() == 5 && room.GroupCount() == 3);
	CHECK(room.GetGroup(0).seats == 3 && room.GetGroup(1).seats == 12 && room.GetGroup(2).seats == 16);
	CHECK(Name(room, client, 3, "C"));
	request[2] = 3;
	CHECK(room.ApplyRequest(client, request, sizeof(request), 6, 3));
	CHECK(room.GetGroup(1).seats == 44 && !strcmp(room.GetName(3), "C"));
	request[2] = 4;
	CHECK(!room.ApplyRequest(client, request, sizeof(request), 6, 3));
	CHECK(room.GetGroup(1).seats == 44);
	request[2] = 1;
	CHECK(room.ApplyRequest(client, request, sizeof(request), 6, 3));
	CHECK(room.GetGroup(1).seats == 44 && room.IsAI(4) && room.IsAI(6) && !room.Shared(client) && !strcmp(room.GetName(3), "C"));
}

static void TestSavedGroups()
{
	ChimeraRoster room, loaded;
	room.SetEnabled(true);
	CHECK(Claim(room, 0, "1,6"));
	CHECK(Claim(room, client, "3,7"));
	CHECK(Claim(room, single, "5"));
	CHECK(Name(room, 0, 6, "D"));
	CHECK(room.PrimaryPlayer(0) == 1 && room.SeatForPlayer(4) == 6);
	CHECK(room.Owns(0, 4) && room.Shared(0) && !room.Shared(single));
	CHECK(room.PlayerMask(0) == ((1u << 1) | (1u << 4)));
	CHECK(room.PlayerMask(single) == (1u << 3));
	CHECK(room.PlayerMask(ChimeraRoster::kUnbound) == 0);
	Snapshot data;
	const char *leaders[ChimeraRoster::kSeats] = {"First", "Second", "Third", "Fourth", "Fifth"};
	room.SaveLayout(data, leaders);
	CHECK(loaded.LoadLayout(data, sizeof(data)));
	CHECK(!loaded.Owns(0, 1) && !Ready(loaded, ChimeraRoster::kUnbound, loaded));
	CHECK(Claim(loaded, host, "5") && Claim(loaded, 0, "3,7"));
	CHECK(!Claim(loaded, host, "1,6") && !Claim(loaded, single, "1,5"));
	CHECK(Claim(loaded, single, "1,6") && !Name(loaded, single, 6, "X"));
	CHECK(!strcmp(loaded.GetName(6), "D") && !strcmp(loaded.GetName(3), "Second"));
	CHECK(Ready(loaded, 0, loaded) && Ready(loaded, host, loaded) && Ready(loaded, single, loaded));
	CHECK(loaded.AllReady(3) && loaded.PrimaryPlayer(0) == 2 && loaded.Owns(0, 5));
	loaded.Remove(0);
	CHECK(!loaded.AllReady(3) && loaded.GroupCount() == 3 && !loaded.Owns(0, 5));
	CHECK(Claim(loaded, client, "3,7"));
	loaded.Encode(data);
	CHECK(!room.LoadLayout(data, sizeof(data)));
}

static void TestInvalidPackets()
{
	ChimeraRoster room;
	room.SetEnabled(true);
	CHECK(Claim(room, host, "1"));
	CHECK(Claim(room, client, "2"));
	Snapshot valid, damaged, after;
	room.Encode(valid);
	CHECK(!room.Decode(valid, sizeof(valid) - 1));
	for (int error = 0; error < 8; ++error)
	{
		memcpy(damaged, valid, sizeof(valid));
		switch (error)
		{
			case 0: ++damaged[0]; break; // Unknown version.
			case 1: damaged[1] = 0; break; // Disabled room has claims.
			case 2: damaged[5] = damaged[2]; break; // Overlapping seats.
			case 3: damaged[6] = damaged[3]; damaged[7] = damaged[4]; break; // Duplicate peer.
			case 4: damaged[14] = 8; break; // Empty group marked ready.
			case 5: memset(damaged + 15, 'x', ChimeraRoster::kNameSize); break;
			case 6: damaged[15 + 2 * ChimeraRoster::kNameSize] = 'x'; break; // No owner.
			case 7: damaged[15] = '\n'; break;
		}
		CHECK(!room.Decode(damaged, sizeof(damaged)));
		room.Encode(after);
		CHECK(!memcmp(valid, after, sizeof(valid)));
	}

	uint8_t badName[] = { ChimeraRoster::REQUEST_NAME, ChimeraRoster::kVersion, 1, 'X', 'Y' };
	CHECK(!room.ApplyRequest(host, badName, sizeof(badName), 8, 3));
	badName[3] = 0;
	CHECK(!room.ApplyRequest(host, badName, sizeof(badName), 8, 3));
	CHECK(!room.ApplyRequest(host, NULL, 0, 8, 3));
	CHECK(!room.ApplyRequest(host, valid, 1, 8, 3));
	room.Encode(after);
	CHECK(!memcmp(valid, after, sizeof(valid)));
}

static void TestSingleConnection()
{
	ChimeraRoster room;
	room.SetEnabled(true);
	CHECK(!room.AllReady(0, 1));
	CHECK(Claim(room, host, "1"));
	CHECK(!room.AllReady(1, 1));
	CHECK(Ready(room, host, room));
	CHECK(room.AllReady(1, 1));
	CHECK(!room.AllReady(1, 2));
	CHECK(!room.AllReady(1));
	CHECK(!room.AllReady(2, 1));
	CHECK(Claim(room, host, "1,2"));
	CHECK(!room.AllReady(1, 1));
	CHECK(Ready(room, host, room));
	CHECK(room.AllReady(1, 1));
	CHECK(Claim(room, client, "3"));
	CHECK(!room.AllReady(1, 1));
	CHECK(!room.AllReady(2, 1));
	CHECK(Ready(room, host, room));
	CHECK(!room.AllReady(2, 1));
	CHECK(Ready(room, client, room));
	CHECK(room.AllReady(2, 1) && room.AllReady(2, 2));
}

static void TestAIControl()
{
	ChimeraRoster room, loaded;
	room.SetEnabled(true);
	CHECK(Claim(room, host, "1,4"));
	CHECK(Claim(room, client, "2,5"));
	CHECK(Claim(room, single, "3"));
	Snapshot legacy; room.SaveLayout(legacy); legacy[0] = 2;
	CHECK(loaded.LoadLayout(legacy, ChimeraRoster::kLegacyPacketSize));
	CHECK(!loaded.IsAI(4));
	CHECK(!room.SetAI(client, 4, true));
	CHECK(!room.SetAI(host, 1, true));
	CHECK(room.SetAI(host, 4, true));
	CHECK(room.IsAI(4) && !room.Owns(host, 4));
	CHECK(!room.Shared(host) && room.PrimaryPlayer(host) == 1);
	CHECK(room.SeatForPlayer(4) == 4 && room.SeatCount() == 5);
	Snapshot saved; room.SaveLayout(saved);
	CHECK(loaded.LoadLayout(saved, sizeof(saved)));
	CHECK(loaded.IsAI(4) && !loaded.IsAI(5));
	CHECK(loaded.SetSeats(host, 9, 8, 3));
	CHECK(loaded.SetSeatCount(host, 2, 8, 3));
	CHECK(!loaded.IsAI(4) && loaded.Shared(host) && loaded.Owns(host, 4));
	CHECK(loaded.SetAI(host, 4, true));
	CHECK(loaded.SetAI(host, 4, false));
	CHECK(loaded.Shared(host));
	saved[ChimeraRoster::kLegacyPacketSize] |= 1; // A primary cannot be AI.
	CHECK(!loaded.Decode(saved, sizeof(saved)));
}

static void TestHandoffPolicy()
{
	ChimeraHandoff policy;
	const uint32_t pair = (1U << 1) | (1U << 2);
	CHECK(policy.RequiresReady(pair, 1, 10));
	CHECK(policy.RequiresReady(pair, 2, 10));
	CHECK(!policy.RequiresReady(1U << 1, 1, 10));
	CHECK(!policy.RequiresReady(0, 1, 10));
	CHECK(!policy.RequiresReady(pair, 3, 10));
	CHECK(!policy.SetManual(1U << 3, pair));
	CHECK(policy.SetManual(1U << 2, pair));
	CHECK(policy.RequiresReady(pair, 1, 10));
	CHECK(!policy.RequiresReady(pair, 2, 10));
	policy.RefreshAgent(pair, 20, 3000);
	CHECK(!policy.RequiresReady(pair, 1, 21));
	CHECK(policy.RequiresReady(pair, 1, 3020));
	CHECK(!policy.RequiresReady(pair, 2, 3020)); // Manual choice survives agent expiry.
	policy.Prune(1U << 1); // Converting the extra seat to native AI clears artifacts.
	CHECK(policy.ManualMask() == 0 && policy.AgentMask(21) == 0);
	CHECK(!policy.RequiresReady(1U << 1, 1, 21));
	CHECK(policy.RequiresReady(pair, 2, 21)); // Reclaiming as human restores normal Ready.
	policy.RefreshAgent(pair, 0xfffffff0U, 100);
	CHECK(policy.AgentMask(15) == pair && policy.AgentMask(84) == 0);
	policy.Reset();
	CHECK(policy.SkipMask(pair, 1) == 0);
}

static void TestSavedPrimaryPlayers()
{
	ChimeraRoster room, saved;
	room.SetEnabled(true);
	CHECK(Claim(room, host, "2,5"));
	CHECK(Claim(room, client, "1,4"));
	CHECK(room.IsPrimaryPlayer(1) && room.IsPrimaryPlayer(2));
	CHECK(!room.IsPrimaryPlayer(3) && !room.IsPrimaryPlayer(4));
	CHECK(!room.IsPrimaryPlayer(0) && !room.IsPrimaryPlayer(5));
	Snapshot snapshot;
	room.SaveLayout(snapshot);
	CHECK(saved.LoadLayout(snapshot, sizeof(snapshot)));
	CHECK(saved.IsPrimaryPlayer(1) && saved.IsPrimaryPlayer(2));
	CHECK(!saved.IsPrimaryPlayer(3) && !saved.IsPrimaryPlayer(4));
	CHECK(saved.PrimaryPlayer(host) == -1);
	saved.SetEnabled(false);
	CHECK(!saved.IsPrimaryPlayer(1));
}

int main()
{
	TestSavedPrimaryPlayers();
	TestHandoffPolicy();
	TestAIControl();
	TestSingleConnection();
	TestMixedLobby();
	TestLimits();
	TestChooseCount();
	TestInvalidPackets();
	TestSavedGroups();
	puts("Chimera lobby: 2+2+1, snapshots, readiness, disconnects, limits and invalid packets passed.");
	return 0;
}
