#ifndef CHIMERA_HANDOFF_H
#define CHIMERA_HANDOFF_H

#include <stdint.h>

// Local UI policy only: it never changes seat ownership or the turn serial.
class ChimeraHandoff
{
public:
	void Reset() { m_manual = m_agent = m_expires = 0; }
	static bool Shared(uint32_t humans) { return humans && (humans & (humans - 1)); }
	bool SetManual(uint32_t skip, uint32_t humans)
	{
		if (skip & ~humans) return false;
		m_manual = skip;
		return true;
	}
	void RefreshAgent(uint32_t skip, uint32_t now, uint32_t lease)
	{
		m_agent = skip;
		m_expires = now + (lease > 3000 ? 3000 : lease);
	}
	uint32_t ManualMask() const { return m_manual; }
	uint32_t AgentMask(uint32_t now) const
	{
		return static_cast<int32_t>(m_expires - now) > 0 ? m_agent : 0;
	}
	uint32_t SkipMask(uint32_t humans, uint32_t now) const
	{
		return (m_manual | AgentMask(now)) & humans;
	}
	bool RequiresReady(uint32_t humans, int player, uint32_t now) const
	{
		return Shared(humans) && player > 0 && player <= 8 &&
		       (humans & (1U << player)) && !(SkipMask(humans, now) & (1U << player));
	}
	void Prune(uint32_t humans)
	{
		m_manual &= humans;
		m_agent &= humans;
		if (!Shared(humans)) Reset();
	}

private:
	uint32_t m_manual = 0;
	uint32_t m_agent = 0;
	uint32_t m_expires = 0;
};

#endif
