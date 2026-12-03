#include "ChimeraRoster.h"
#include <string.h>

namespace
{
int CountSeats(uint8_t seats)
{
	int count = 0;
	while (seats)
	{
		seats &= seats - 1;
		++count;
	}
	return count;
}
}

void ChimeraRoster::SetEnabled(bool enabled)
{
	*this = ChimeraRoster();
	m_enabled = enabled;
}

int ChimeraRoster::SeatCount() const
{
	int count = 0;
	for (const Group &group : m_groups)
		count += CountSeats(group.seats);
	return count;
}

int ChimeraRoster::GroupCount() const
{
	int count = 0;
	for (const Group &group : m_groups)
		if (group.seats) ++count;
	return count;
}

bool ChimeraRoster::SetSeats(uint16_t peer, uint8_t seats, int capacity, int computers)
{
	if (!m_enabled || peer == kUnbound || !seats || capacity < 1 || capacity > kSeats || computers < 1 || computers > kGroups)
		return false;

	if (m_restored)
	{
		for (const Group &group : m_groups)
			if (group.seats && group.peer == peer && group.seats != seats) return false;
		for (Group &group : m_groups)
			if (group.seats == seats && (group.peer == kUnbound || group.peer == peer))
			{
				if (group.peer == kUnbound) ClearReady();
				group.peer = peer;
				return true;
			}
		return false;
	}
	Group *destination = NULL;
	uint8_t occupied = 0;
	for (Group &group : m_groups)
	{
		if (!group.seats)
		{
			if (!destination) destination = &group;
		}
		else if (group.peer == peer)
			destination = &group;
		else
			occupied |= group.seats;
	}
	if (!destination || (occupied & seats)) return false;
	const int assigned = GroupCount() + (destination->seats ? 0 : 1);
	// Reserve one slot for each connected computer that hasn't chosen its seats yet.
	if (assigned > computers || CountSeats(occupied | seats) + computers - assigned > capacity)
		return false;

	if (destination->seats == seats && destination->peer == peer) return true;
	for (int slot = 0; slot < kSeats; ++slot)
		if ((destination->seats & ~seats) & (1 << slot))
			memset(m_names[slot], 0, kNameSize);
	ClearReady();
	destination->peer = peer;
	destination->seats = seats;
	m_aiSeats &= occupied | seats;
	return true;
}

void ChimeraRoster::Remove(uint16_t peer)
{
	for (Group &group : m_groups)
		if (group.seats && group.peer == peer)
		{
			if (m_restored) { group.peer = kUnbound; ClearReady(); return; }
			for (int slot = 0; slot < kSeats; ++slot)
				if (group.seats & (1 << slot)) memset(m_names[slot], 0, kNameSize);
			m_aiSeats &= ~group.seats;
			group = Group();
			ClearReady();
		}
}

bool ChimeraRoster::SetReady(uint16_t peer, const uint8_t *expected, size_t size)
{
	if (peer == kUnbound || !expected || size != kPacketSize) return false;
	uint8_t current[kPacketSize];
	EncodeForReady(current);
	if (memcmp(expected, current, sizeof(current))) return false;
	for (int i = 0; i < kGroups; ++i)
		if (m_groups[i].seats && m_groups[i].peer == peer)
		{
			m_ready |= static_cast<uint8_t>(1 << i);
			return true;
		}
	return false;
}

bool ChimeraRoster::AllReady(int peers, int minimumPeers) const
{
	return peers >= 1 && peers >= minimumPeers && peers == GroupCount() && CountSeats(m_ready) == peers;
}

bool ChimeraRoster::SetName(uint16_t peer, int slot, const char *name)
{
	if (m_restored || slot < 1 || slot > kSeats || !name) return false;
	const size_t size = strlen(name);
	if (!size || size >= kNameSize) return false;
	for (size_t i = 0; i < size; ++i)
		if (static_cast<unsigned char>(name[i]) < ' ') return false;
	for (const Group &group : m_groups)
		if (group.peer == peer && (group.seats & (1 << (slot - 1))))
		{
			if (!strcmp(m_names[slot - 1], name)) return true;
			memset(m_names[slot - 1], 0, kNameSize);
			memcpy(m_names[slot - 1], name, size);
			ClearReady();
			return true;
		}
	return false;
}

void ChimeraRoster::Encode(uint8_t (&data)[kPacketSize]) const
{
	data[kLegacyPacketSize] = m_aiSeats;
	data[0] = kVersion;
	data[1] = m_restored ? 2 : (m_enabled ? 1 : 0);
	data[2 + kGroups * 3] = m_ready;
	memcpy(data + 3 + kGroups * 3, m_names, sizeof(m_names));
	for (int i = 0; i < kGroups; ++i)
	{
		const Group &group = m_groups[i];
		data[2 + 3 * i] = group.seats;
		data[3 + 3 * i] = static_cast<uint8_t>(group.peer);
		data[4 + 3 * i] = static_cast<uint8_t>(group.peer >> 8);
	}
}

void ChimeraRoster::EncodeForReady(uint8_t (&data)[kPacketSize]) const
{
	Encode(data);
	// Other computers can confirm this same layout concurrently.
	data[2 + kGroups * 3] = 0;
}

bool ChimeraRoster::Decode(const uint8_t *data, size_t size)
{
	if (!data || !((size == kPacketSize && data[0] == kVersion) ||
	               (size == kLegacyPacketSize && data[0] == 2)) || data[1] > 2)
		return false;

	ChimeraRoster next;
	next.m_enabled = data[1] != 0;
	next.m_restored = data[1] == 2;
	uint8_t occupied = 0;
	for (int i = 0; i < kGroups; ++i)
	{
		Group &group = next.m_groups[i];
		group.seats = data[2 + 3 * i];
		group.peer = static_cast<uint16_t>(data[3 + 3 * i] | (data[4 + 3 * i] << 8));
		if (!group.seats)
		{
			if (group.peer) return false;
			continue;
		}
		if (!next.m_enabled || (!next.m_restored && group.peer == kUnbound) || (occupied & group.seats)) return false;
		for (int j = 0; j < i; ++j)
			if ((group.peer != kUnbound) && next.m_groups[j].seats && next.m_groups[j].peer == group.peer)
				return false;
		occupied |= group.seats;
	}
	const uint8_t ready = data[2 + kGroups * 3];
	if (ready >> kGroups) return false;
	for (int i = 0; i < kGroups; ++i)
		if ((ready & (1 << i)) && (!next.m_groups[i].seats || next.m_groups[i].peer == kUnbound)) return false;

	const uint8_t *names = data + 3 + kGroups * 3;
	for (int slot = 0; slot < kSeats; ++slot)
	{
		const uint8_t *name = names + slot * kNameSize;
		const uint8_t *end = static_cast<const uint8_t *>(memchr(name, 0, kNameSize));
		if (!end || (end != name && !(occupied & (1 << slot)))) return false;
		for (const uint8_t *ch = name; ch < end; ++ch)
			if (*ch < ' ') return false;
		memcpy(next.m_names[slot], name, end - name);
	}
	next.m_aiSeats = size == kPacketSize ? data[kLegacyPacketSize] : 0;
	if (next.m_aiSeats & ~occupied) return false;
	for (const Group &group : next.m_groups)
		if (group.seats && (next.m_aiSeats & (group.seats & -group.seats))) return false;
	next.m_ready = ready;
	*this = next;
	return true;
}

int ChimeraRoster::GroupForSeat(int seat) const
{
	if (seat >= 1 && seat <= kSeats)
		for (int i = 0; i < kGroups; ++i)
			if (m_groups[i].seats & (1 << (seat - 1))) return i;
	return -1;
}

int ChimeraRoster::SeatForPlayer(int player) const
{
	if (player > 0)
		for (int seat = 1; seat <= kSeats; ++seat)
			if (GroupForSeat(seat) >= 0 && --player == 0) return seat;
	return 0;
}

bool ChimeraRoster::Owns(uint16_t peer, int player) const
{
	int group = GroupForSeat(SeatForPlayer(player));
	return peer != kUnbound && group >= 0 && !IsAI(SeatForPlayer(player)) && m_groups[group].peer == peer;
}

int ChimeraRoster::PrimaryPlayer(uint16_t peer) const
{
	for (int player = 1; player <= kSeats; ++player)
		if (Owns(peer, player)) return player;
	return -1;
}

uint32_t ChimeraRoster::PlayerMask(uint16_t peer) const
{
	uint32_t mask = 0;
	for (int player = 1; player <= kSeats; ++player)
		if (Owns(peer, player)) mask |= uint32_t(1) << player;
	return mask;
}

bool ChimeraRoster::Shared(uint16_t peer) const
{
	for (const Group &group : m_groups)
		if (group.peer == peer && CountSeats(static_cast<uint8_t>(group.seats & ~m_aiSeats)) > 1) return true;
	return false;
}

void ChimeraRoster::SaveLayout(uint8_t (&data)[kPacketSize], const char *const *leaders) const
{
	ChimeraRoster layout = *this;
	for (int player = 1; leaders && player <= SeatCount(); ++player)
	{
		char *name = layout.m_names[SeatForPlayer(player) - 1];
		if (!*name && leaders[player - 1])
		{
			const char *leader = leaders[player - 1];
			size_t length = 0;
			while (length < kNameSize - 1 && static_cast<unsigned char>(leader[length]) >= ' ')
				++length;
			memcpy(name, leader, length);
			name[length] = 0;
		}
	}
	layout.m_restored = layout.m_enabled;
	layout.ClearReady();
	for (Group &group : layout.m_groups)
		if (group.seats) group.peer = kUnbound;
	layout.Encode(data);
}

bool ChimeraRoster::LoadLayout(const uint8_t *data, size_t size)
{
	ChimeraRoster layout;
	if (!layout.Decode(data, size) || !layout.IsRestored() || layout.GroupCount() < 1 || layout.m_ready) return false;
	for (const Group &group : layout.m_groups)
		if (group.seats && group.peer != kUnbound) return false;
	*this = layout;
	return true;
}

bool ChimeraRoster::SetAI(uint16_t peer, int seat, bool robot)
{
	int index = GroupForSeat(seat);
	if (!m_enabled || index < 0 || peer == kUnbound || m_groups[index].peer != peer) return false;
	const uint8_t bit = static_cast<uint8_t>(1 << (seat - 1));
	// Keep each connection's primary civilisation human and its network anchor stable.
	if (robot && bit == (m_groups[index].seats & -m_groups[index].seats)) return false;
	if (IsAI(seat) == robot) return true;
	if (robot) m_aiSeats |= bit;
	else m_aiSeats &= ~bit;
	ClearReady();
	return true;
}

bool ChimeraRoster::SetSeatCount(uint16_t peer, int count, int capacity, int computers)
{
	if (count < 1 || count > kSeats) return false;
	uint8_t current = 0, occupied = 0;
	for (const Group &group : m_groups)
	{
		if (group.seats && group.peer == peer) current = group.seats;
		else occupied |= group.seats;
	}
	uint8_t chosen = 0;
	// Prefer existing human seats, then reclaim this PC's AI seats, then allocate new ones.
	for (int pass = 0; pass < 3 && count; ++pass)
		for (int slot = 0; slot < kSeats && count; ++slot)
		{
			const uint8_t bit = static_cast<uint8_t>(1 << slot);
			const bool candidate = pass == 0 ? (current & ~m_aiSeats & bit) != 0 :
			                       pass == 1 ? (current & m_aiSeats & bit) != 0 :
			                       !m_restored && !((current | occupied) & bit);
			if (candidate) { chosen |= bit; --count; }
		}
	const uint8_t allocated = current | chosen;
	if (count || !SetSeats(peer, allocated, capacity, computers)) return false;
	const uint8_t next = static_cast<uint8_t>((m_aiSeats & ~allocated) | (allocated & ~chosen));
	if (next != m_aiSeats) { m_aiSeats = next; ClearReady(); }
	return true;
}

bool ChimeraRoster::ApplyRequest(uint16_t peer, const uint8_t *data, size_t size, int capacity, int computers)
{
	if (!m_enabled || !data || size < 2 || data[1] != kVersion) return false;
	switch (data[0])
	{
		case REQUEST_SEATS:
			return size == 3 && SetSeats(peer, data[2], capacity, computers);
		case REQUEST_COUNT:
			return size == 3 && SetSeatCount(peer, data[2], capacity, computers);
		case REQUEST_TYPE:
			return size == 4 && data[3] <= 1 && SetAI(peer, data[2], data[3] != 0);
		case REQUEST_NAME:
			if (size < 5 || size > 3 + kNameSize ||
			    memchr(data + 3, 0, size - 3) != data + size - 1) return false;
			return SetName(peer, data[2], reinterpret_cast<const char *>(data + 3));
		case REQUEST_READY:
			return SetReady(peer, data + 1, size - 1);
		default:
			return false;
	}
}

bool ChimeraRoster::ParseSeats(const char *text, uint8_t &seats)
{
	uint8_t result = 0;
	for (;;)
	{
		if (*text < '1' || *text > '8') return false;
		const uint8_t bit = static_cast<uint8_t>(1 << (*text++ - '1'));
		if (result & bit) return false;
		result |= bit;
		if (!*text) break;
		if (*text++ != ',') return false;
	}
	seats = result;
	return true;
}
