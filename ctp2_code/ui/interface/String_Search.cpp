#include "String_Search.h"

#define UTF8PROC_STATIC
#include "../../libs/utf8proc/utf8proc.h"
#include <cstdlib>
#include <memory>

namespace
{
	// Use default Unicode case folding and canonical composition. Preserve
	// accents, and leave the original text (including its spelling) alone.
	bool Fold(const char *text, std::string &result)
	{
		const auto options = static_cast<utf8proc_option_t>(
			UTF8PROC_NULLTERM | UTF8PROC_STABLE | UTF8PROC_CASEFOLD | UTF8PROC_COMPOSE);
		utf8proc_uint8_t *bytes = nullptr;
		const auto count = utf8proc_map(reinterpret_cast<const utf8proc_uint8_t *>(text),
		                                 0, &bytes, options);
		if (count < 0) return false;
		std::unique_ptr<void, decltype(&std::free)> owner(bytes, &std::free);
		result.assign(reinterpret_cast<const char *>(bytes), static_cast<size_t>(count));
		return true;
	}
}

String_Search::String_Search(const std::string &key)
	: m_valid(key.find('\0') == std::string::npos && Fold(key.c_str(), m_key))
{
}

bool String_Search::Search(const char *text) const
{
	std::string value;
	return m_valid && text && Fold(text, value) && value.find(m_key) != std::string::npos;
}
