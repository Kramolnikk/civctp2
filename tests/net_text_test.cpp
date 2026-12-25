#include "../ctp2_code/net/general/NetText.h"
#include "../ctp2_code/net/general/net_const.h"
#include <cassert>
#include <cstdio>
#include <string>

int main()
{
	const std::string mixed = u8"ЖŁ 漢 цвет <c:255,0,0> Δ";
	for (size_t header : {8u, 9u})
	{
		auto valid = [header](const std::string &text, size_t len, size_t cap) {
			std::string packet(header, '\0');
			packet += text;
			return NetText::ValidTail(reinterpret_cast<const unsigned char *>(packet.data()),
			                          packet.size(), header, len, cap);
		};
		assert(valid(mixed, mixed.size(), mixed.size() + 1));
		assert(!valid(mixed, mixed.size(), mixed.size()));
		assert(!valid(mixed, mixed.size() - 1, 512));
		assert(!valid(mixed, mixed.size() + 1, 512));
		assert(!valid(mixed.substr(0, mixed.size() - 1), mixed.size() - 1, 512));
		assert(!valid(std::string("a\0b", 3), 3, 512));
		assert(valid("", 0, 512));
		assert(!NetText::ValidTail(reinterpret_cast<const unsigned char *>(""), 0, header, 0, 512));
		assert(!valid("", 65535, 512));
		std::string limit(k_MAX_CHAT_LEN - 3, 'a');
		limit += u8"Ł";
		assert(valid(limit, 199, k_MAX_CHAT_LEN));
		assert(!valid(limit + "b", 200, k_MAX_CHAT_LEN));
	}
	const std::string key = u8"Łódź";
	assert(NetText::MatchesName(key.c_str(), key.size(), u8"Łódź Ж"));
	assert(NetText::MatchesName("Abc", 3, "aBC\tsecond"));
	assert(!NetText::MatchesName(key.c_str(), key.size(), u8"Łódź2"));
	assert(!NetText::MatchesName(key.c_str(), key.size(), u8"Łó"));
	assert(!NetText::MatchesName(key.c_str(), key.size(), u8"łódź"));
	std::puts("UTF-8 packet text passed");
}
