#ifndef CTP2_MAP_TEXT_H
#define CTP2_MAP_TEXT_H

#include "../fileio/Utf8.h"
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

// The editor's U8M2 container keeps the existing little-endian numeric
// records. Parse the text-bearing chunks before applying any terrain.
namespace MapText
{
	class Reader
	{
	public:
		Reader(const void *p, size_t size) : m_next(static_cast<const char *>(p)), m_left(size) {}

		template<typename T> bool Get(T &v)
		{
			if (sizeof(T) > m_left) return false;
			std::memcpy(&v, m_next, sizeof(T));
			m_next += sizeof(T);
			m_left -= sizeof(T);
			return true;
		}

		bool Name(size_t length, size_t capacity, std::string &name)
		{
			if (length >= capacity || length > m_left || !Utf8::Valid(m_next, length)) return false;
			name.assign(m_next, length);
			m_next += length;
			m_left -= length;
			return true;
		}

		bool Done() const { return m_left == 0; }

	private:
		const char *m_next;
		size_t m_left;
	};

	struct Civilisation
	{
		uint32_t record;
		std::string leader;
	};

	inline bool Civilisations(Reader input, size_t players, size_t records, size_t capacity,
	                          std::vector<Civilisation> &result)
	{
		result.clear();
		for (size_t i = 0; i < players; ++i)
		{
			Civilisation civ;
			uint16_t bytes;
			if (!input.Get(civ.record) || civ.record >= records || !input.Get(bytes) ||
			    !input.Name(bytes, capacity, civ.leader)) return false;
			result.push_back(civ);
		}
		return input.Done();
	}

	struct City
	{
		int16_t x, y;
		int32_t population;
		uint64_t improvements, wonders;
		uint8_t owner;
		std::string name, source;
		int32_t localSource = -1;
	};

	inline bool Cities(Reader input, size_t players, size_t capacity, std::vector<City> &result)
	{
		result.clear();
		int32_t count;
		if (!input.Get(count) || count < 0) return false;
		for (int32_t i = 0; i < count; ++i)
		{
			City city;
			uint16_t keyBytes;
			uint32_t bytes;
			char zero;
			if (!input.Get(city.x) || !input.Get(city.y) || !input.Get(city.population) ||
			    !input.Get(city.improvements) || !input.Get(city.wonders) ||
			    !input.Get(city.owner) || city.owner >= players ||
			    !input.Get(keyBytes) || !input.Name(keyBytes, capacity, city.source) ||
			    !input.Get(bytes) || !bytes || !input.Name(bytes - 1, capacity, city.name) ||
			    !input.Get(zero) || zero) return false;
			result.push_back(city);
		}
		return input.Done();
	}

	inline bool Identifiers(Reader input, size_t capacity)
	{
		int32_t count;
		if (!input.Get(count) || count < 0) return false;
		for (int32_t i = 0; i < count; ++i)
		{
			std::string key;
			uint16_t length;
			if (!input.Get(length) || !length || !input.Name(length, capacity, key)) return false;
		}
		return input.Done();
	}
}

#endif
