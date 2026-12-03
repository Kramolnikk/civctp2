#ifndef CHIMERA_DIPLOMACY_H
#define CHIMERA_DIPLOMACY_H

#include <stdint.h>
#include <map>
#include <utility>

// Host-side lifetime of pending proposals, independent of the active seat.
class ChimeraDiplomacy
{
public:
	void Reset()
	{
		m_turnSerial = m_packetSerial = 0;
		m_proposals.clear();
	}
	void SetTurnSerial(uint32_t serial) { m_turnSerial = serial; }
	uint32_t PacketSerial() const { return m_packetSerial; }
	void SetPacketSerial(uint32_t serial) { m_packetSerial = serial; }
	void Remember(int32_t sender, int32_t receiver, int32_t proposalId)
	{
		if (!m_turnSerial || sender <= 0 || receiver <= 0 || sender == receiver || proposalId < 0) return;
		Proposal proposal = { proposalId, m_turnSerial };
		m_proposals[Players(sender, receiver)] = proposal;
	}
	bool Accept(int32_t sender, int32_t receiver, int32_t proposalId) const
	{
		if (!m_turnSerial || !m_packetSerial || sender <= 0 || receiver <= 0 ||
		    sender == receiver || proposalId < 0 ||
		    static_cast<int32_t>(m_turnSerial - m_packetSerial) < 0) return false;
		std::map<Players, Proposal>::const_iterator found = m_proposals.find(Players(sender, receiver));
		if (found == m_proposals.end() || found->second.m_id != proposalId)
			return m_packetSerial == m_turnSerial; // A pending proposal restored from a save.
		return static_cast<int32_t>(m_packetSerial - found->second.m_serial) >= 0;
	}

private:
	typedef std::pair<int32_t, int32_t> Players;
	struct Proposal
	{
		int32_t m_id;
		uint32_t m_serial;
	};
	uint32_t m_turnSerial = 0;
	uint32_t m_packetSerial = 0;
	std::map<Players, Proposal> m_proposals;
};

ChimeraDiplomacy &GetChimeraDiplomacy();

#endif
