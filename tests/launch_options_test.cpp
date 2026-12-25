// Pass already-separated arguments, as received by main or CommandLineToArgvW.
#include "../ctp2_code/ctp/LaunchOptions.h"
#include <cassert>

int main()
{
	const std::string name = "C:/games/George Washington/" "\xc5\x81" " -l-s-age5";
	LaunchOptions joined;
	assert(joined.Parse({"-nointromovie", "-l" + name, "runinbackground"}));
	assert(joined.save == name && joined.scenario.empty());
	assert(joined.Has("nointromovie") && joined.Has("runinbackground") && !joined.Has("age5"));
	LaunchOptions separate;
	assert(separate.Parse({"--log-level", "-l", name}));
	assert(separate.save == name && separate.scenario.empty());
	LaunchOptions scenario;
	assert(scenario.Parse({"-s", "A long name -l"}));
	assert(scenario.scenario == "A long name -l" && scenario.save.empty());
	assert(!LaunchOptions().Parse({"-l"}));
	assert(!LaunchOptions().Parse({"-s", ""}));
	assert(!LaunchOptions().Parse({"-la", "-lb"}));
}
