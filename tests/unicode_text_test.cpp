// From the repository root, build utf8proc.c with a C compiler, then link
// its object with this file and ui/interface/String_Search.cpp in C++11.
// Use -DUTF8PROC_STATIC for C, and /utf-8 for MSVC.
#include "../ctp2_code/ui/interface/String_Search.h"
#include <cassert>
#include <cstdio>

int main()
{
	const String_Search energy(u8"эЛЕКТРичествО");
	assert(energy.Search(u8"Электричество открывает"));
	assert(!energy.Search(u8"ЭЛЕКТРО"));
	assert(!energy.Search(nullptr));
	assert(!energy.Search(""));
	assert(String_Search("STRASSE").Search(u8"Die Straße"));
	assert(String_Search(u8"ΚΌΣΜΟΣ").Search(u8"κόσμος"));
	assert(String_Search(u8"E\u0301COLE").Search(u8"École"));
	assert(!String_Search("ecole").Search(u8"école"));
	assert(String_Search(u8"雨😺").Search(u8"Łódź 雨😺"));
	assert(String_Search("").Search("all"));
	assert(!String_Search("\xc0\x80").Search("bad"));
	assert(!String_Search(std::string("abc\0d", 5)).Search("abc"));
	assert(!String_Search("a").Search("a\xd9"));
	assert(!String_Search(std::string(200, 'a')).Search(std::string(199, 'a').c_str()));
	std::puts("Unicode search passed");
}
