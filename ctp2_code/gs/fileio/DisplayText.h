#ifndef CTP2_DISPLAY_TEXT_H
#define CTP2_DISPLAY_TEXT_H

#include <algorithm>
#include <string>
#include <vector>

// Search and ordering of translated labels only. Never use a display key
// for identity, file names, saved text, or simulation decisions.
namespace DisplayText
{
	// Unicode case folding with canonical composition, preserving accents.
	bool Fold(const char *text, std::string &key);

	// Compare normalized UTF-8 bytes, independently of the OS code page.
	// This gives a common order, without language-specific tailoring.
	std::string SortKey(const char *text);
	int Compare(const char *left, const char *right);

	// Build both directions of the view without moving the records.
	// Equal display names retain database order, including after reload.
	template<class Index, class Name>
	void BuildIndex(Index count, Index *order, Index *rank, Name name)
	{
		if (count <= 0) return;
		std::vector<std::string> keys;
		keys.reserve(count);
		for (Index i = 0; i < count; ++i)
		{
			order[i] = i;
			keys.push_back(SortKey(name(i)));
		}
		std::stable_sort(order, order + count, [&keys](Index a, Index b)
		{
			return keys[a] < keys[b];
		});
		for (Index i = 0; i < count; ++i)
			rank[order[i]] = i;
	}
}

#endif
