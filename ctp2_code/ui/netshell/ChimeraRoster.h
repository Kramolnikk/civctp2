#ifndef CTP2_CHIMERAROSTER_H
#define CTP2_CHIMERAROSTER_H

#include <stddef.h>
#include <stdint.h>

// A bit in a group's mask denotes a position in the global turn order (1..8).
// Group indexes stay stable while participants resize their seat selections.
class ChimeraRoster
{
public:
	enum { kUnbound = 0xffff, kGroups = 4, kSeats = 8, kVersion = 3, kNameSize = 24,
	       kLegacyPacketSize = 3 + kGroups * 3 + kSeats * kNameSize, kPacketSize = kLegacyPacketSize + 1 };
	enum Request { REQUEST_SEATS = 1, REQUEST_NAME, REQUEST_READY, REQUEST_COUNT, REQUEST_TYPE };
	bool ApplyRequest(uint16_t peer, const uint8_t *data, size_t size, int capacity, int computers);
	struct Group
	{
		uint16_t peer;
		uint8_t seats;
	};

	bool IsRestored() const { return m_restored; }
	int SeatForPlayer(int player) const;
	int GroupForSeat(int seat) const;
	int PrimaryPlayer(uint16_t peer) const;
	bool IsPrimaryPlayer(int player) const
	{
		const int seat = SeatForPlayer(player);
		const int group = GroupForSeat(seat);
		return group >= 0 && (1 << (seat - 1)) == (m_groups[group].seats & -m_groups[group].seats);
	}
	bool Owns(uint16_t peer, int player) const;
	uint32_t PlayerMask(uint16_t peer) const;
	bool Shared(uint16_t peer) const;
	bool IsAI(int seat) const { return seat >= 1 && seat <= kSeats && (m_aiSeats & (1 << (seat - 1))); }
	bool SetAI(uint16_t peer, int seat, bool robot);
	bool SetSeatCount(uint16_t peer, int count, int capacity, int computers);
	void SaveLayout(uint8_t (&data)[kPacketSize], const char *const *leaders = NULL) const;
	bool LoadLayout(const uint8_t *data, size_t size);
	bool IsEnabled() const { return m_enabled; }
	void SetEnabled(bool enabled);
	const Group &GetGroup(int index) const { return m_groups[index]; }
	int SeatCount() const;
	int GroupCount() const;
	bool IsReady(int group) const { return (m_ready & (1 << group)) != 0; }
	bool AllReady(int peers, int minimumPeers = 2) const;
	void ClearReady() { m_ready = 0; }
	bool SetReady(uint16_t peer, const uint8_t *expected, size_t size);
	const char *GetName(int slot) const { return m_names[slot - 1]; }
	bool SetName(uint16_t peer, int slot, const char *name);
	bool SetSeats(uint16_t peer, uint8_t seats, int capacity, int computers);
	void Remove(uint16_t peer);

	void Encode(uint8_t (&data)[kPacketSize]) const;
	void EncodeForReady(uint8_t (&data)[kPacketSize]) const;
	bool Decode(const uint8_t *data, size_t size);
	static bool ParseSeats(const char *text, uint8_t &seats);

private:
	uint8_t m_aiSeats = 0;
	bool m_enabled = false;
	bool m_restored = false;
	Group m_groups[kGroups] = {};
	uint8_t m_ready = 0;
	char m_names[kSeats][kNameSize] = {};
};

#endif
