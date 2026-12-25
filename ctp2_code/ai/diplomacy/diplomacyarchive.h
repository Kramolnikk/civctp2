#ifndef CTP2_DIPLOMACY_ARCHIVE_H
#define CTP2_DIPLOMACY_ARCHIVE_H

#include "civarchive.h"
#include "diplomattypes.h"
#include "StrDB.h"

// Keep the existing record layout for game data. Local StringDB indices
// never leave this process. Each record is followed by its string keys.
// NewProposal and Response can be embedded in a pending LAN negotiation.
namespace DiplomacyArchive
{
	template<class F>
	void Keys(ai::Agreement &a, F visit)
	{
		visit(a.explainStrId);
		visit(a.newsStrId);
	}

	template<class F>
	void Keys(Threat &t, F visit)
	{
		visit(t.explainStrId);
		visit(t.newsStrId);
	}

	template<class F>
	void Keys(AiState &s, F visit)
	{
		visit(s.spyStrId);
		visit(s.adviceStrId);
		visit(s.newsStrId);
	}

	template<class F>
	void Keys(NewProposal &p, F visit)
	{
		visit(p.explainStrId);
		visit(p.adviceStrId);
		visit(p.newsStrId);
	}

	template<class F>
	void Keys(Response &r, F visit)
	{
		visit(r.explainStrId);
		visit(r.adviceStrId);
		visit(r.newsStrId);
	}

	template<class F>
	void Keys(NegotiationEvent &n, F visit)
	{
		Keys(n.proposal, visit);
		Keys(n.response, visit);
		Keys(n.agreement, visit);
		Keys(n.threat, visit);
	}

	template<class T>
	void Store(CivArchive &archive, T value)
	{
		T record(value);
		Keys(record, [](StringId &id) { id = -1; });
		archive.Store(reinterpret_cast<uint8 *>(&record), sizeof(record));
		Keys(value, [&](StringId &id) { g_theStringDB->SerializeReference(archive, id); });
	}

	template<class T>
	void Load(CivArchive &archive, T &record)
	{
		archive.Load(reinterpret_cast<uint8 *>(&record), sizeof(record));
		Keys(record, [&](StringId &id) { g_theStringDB->SerializeReference(archive, id); });
	}
}

#endif
