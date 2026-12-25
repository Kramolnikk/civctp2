#ifndef CTP2_ARCHIVE_TEXT_H
#define CTP2_ARCHIVE_TEXT_H

#include <memory>
#include "civarchive.h"
#include "c3errors.h"
#include "Utf8.h"

// A common save layout is a signed 32-bit byte count including the NUL,
// followed by the bytes. Some fields distinguish absence from empty text.
// This format is independent of counted string keys and army ordinals.
namespace ArchiveText
{
	enum Presence { Required, ZeroIfAbsent, NegativeIfAbsent };

	inline void Store(CivArchive &archive, const char *text, size_t capacity,
	                  const char *field, Presence presence = Required)
	{
		if (!text)
		{
			if (presence == Required)
				c3errors_FatalDialog("Save", "Missing %s.", field);
			archive << static_cast<sint32>(presence == NegativeIfAbsent ? -1 : 0);
			return;
		}

		const size_t bytes = strlen(text);
		if (bytes >= capacity || !Utf8::Valid(text, bytes))
		{
			c3errors_FatalDialog("Save", "Invalid UTF-8 or excessive length in %s.", field);
			return;
		}
		archive << static_cast<sint32>(bytes + 1);
		archive.Store(reinterpret_cast<uint8 *>(const_cast<char *>(text)), bytes + 1);
	}

	// Ownership follows the other heap strings in CityData and MessageData.
	inline char *Load(CivArchive &archive, size_t capacity, const char *field,
	                  Presence presence = Required)
	{
		sint32 count;
		archive >> count;
		if ((count == 0 && presence == ZeroIfAbsent) ||
		    (count == -1 && presence == NegativeIfAbsent))
			return NULL;

		if (count < 1 || static_cast<size_t>(count) > capacity)
		{
			archive.Reject("Invalid byte count %d for %s.", count, field);
			archive.CheckLoad();
			return NULL;
		}

		std::unique_ptr<char[]> text(new char[count]);
		archive.Load(reinterpret_cast<uint8 *>(text.get()), count);
		if (text[count - 1] || !Utf8::Valid(text.get(), count - 1))
		{
			archive.Reject("Invalid UTF-8 or terminator in %s.", field);
			text[0] = 0;
		}
		return text.release();
	}
}

#endif
