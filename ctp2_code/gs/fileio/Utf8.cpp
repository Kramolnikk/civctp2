// Wide strings are needed by native Windows controls and file APIs.
// Some test and utility builds have 32-bit wchar_t.
#include "Utf8.h"

bool Utf8::ToWide(const char *text, size_t length, std::wstring &result)
{
	if (!text) return false;
	std::wstring value;
	value.reserve(length);
	const char *end = text + length;
	while (text < end)
	{
		uint32_t code;
		if (!Read(text, end, code) || code == 0) return false;
		if (sizeof(wchar_t) == 2 && code > 0xffff)
		{
			code -= 0x10000;
			value.push_back(static_cast<wchar_t>(0xd800 + (code >> 10)));
			code = 0xdc00 + (code & 0x3ff);
		}
		value.push_back(static_cast<wchar_t>(code));
	}
	result.swap(value);
	return true;
}

bool Utf8::FromWide(const wchar_t *text, size_t length, std::string &result)
{
	if (!text) return false;
	std::string value;
	for (size_t i = 0; i < length; ++i)
	{
		uint32_t code = text[i];
		if (sizeof(wchar_t) == 2 && code >= 0xd800 && code <= 0xdbff)
		{
			if (++i == length || text[i] < 0xdc00 || text[i] > 0xdfff)
				return false;
			code = 0x10000 + ((code - 0xd800) << 10) + (text[i] - 0xdc00);
		}
		if (!code || code > 0x10ffff || (code >= 0xd800 && code <= 0xdfff))
			return false;

		if (code < 0x80)
		{
			value.push_back(static_cast<char>(code));
			continue;
		}

		if (code < 0x800)
			value.push_back(static_cast<char>(0xc0 | (code >> 6)));
		else
		{
			if (code < 0x10000)
				value.push_back(static_cast<char>(0xe0 | (code >> 12)));
			else
			{
				value.push_back(static_cast<char>(0xf0 | (code >> 18)));
				value.push_back(static_cast<char>(0x80 | ((code >> 12) & 0x3f)));
			}
			value.push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3f)));
		}
		value.push_back(static_cast<char>(0x80 | (code & 0x3f)));
	}
	result.swap(value);
	return true;
}
