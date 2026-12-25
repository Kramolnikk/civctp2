#ifndef CTP2_NET_TEXT_H
#define CTP2_NET_TEXT_H

#include "../../gs/fileio/Utf8.h"
#include <cstddef>
#include <cstring>

namespace NetText
{
	// Both chat and city-name packets end in a counted UTF-8 string.
	// The NUL belongs to the receiver's storage, never to the wire.
	inline bool ValidTail(const unsigned char *packet, size_t size, size_t offset,
	                      size_t bytes, size_t capacity)
	{
		return packet && offset <= size && bytes == size - offset && bytes < capacity &&
		       Utf8::Valid(reinterpret_cast<const char *>(packet + offset), bytes);
	}

	// /msg takes the first word of the player's name. Only ASCII syntax
	// folds case. Compare every non-ASCII byte exactly, regardless of locale.
	inline bool IsSpace(char c)
	{
		return c == ' ' || (c >= '\t' && c <= '\r');
	}

	inline char LowerAscii(char ch)
	{
		return ch >= 'A' && ch <= 'Z' ? static_cast<char>(ch - 'A' + 'a') : ch;
	}

	inline bool MatchesName(const char *token, size_t length, const char *name)
	{
		if (!token || !name || !length) return false;
		for (size_t i = 0; i < length; ++i)
		{
			if (!name[i] || IsSpace(name[i]) || LowerAscii(token[i]) != LowerAscii(name[i]))
				return false;
		}
		return !name[length] || IsSpace(name[length]);
	}
}

#endif
