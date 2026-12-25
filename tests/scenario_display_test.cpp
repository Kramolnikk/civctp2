#include "../ctp2_code/gs/fileio/ScenarioDisplay.h"
#include "../ctp2_code/gs/fileio/ScenarioCalendar.h"
#include <cassert>
#include <string>

static void Write(const SavePath &path, const std::string &text)
{
	FILE *file = path.OpenForWriting();
	assert(file && fwrite(text.data(), 1, text.size(), file) == text.size());
	assert(fclose(file) == 0);
}

int main()
{
	using namespace ScenarioDisplay;
	const SavePath folder = SavePath::FromUtf8(u8"Пакет 風");
	const SavePath local = folder.Child(u8"українська");
	assert(folder.EnsureDirectory() && local.EnsureDirectory());
	const char *fileName = "packlist.txt";
	char name[40] = {}, description[64] = {};
	auto caption = [&](FILE *f) { return ReadCaption(f, name, description); };
	Write(folder.Child(fileName), "World\r\nDescription\r\n1\r\n");
	Write(local.Child(fileName), u8"Світ\r\nОпис\r\n9999\r\n");
	assert(Load(folder, u8"українська", fileName, caption) == Source::Localized);
	assert(std::string(name) == u8"Світ" && std::string(description) == u8"Опис");
	assert(Load(folder, "../bad", fileName, caption) == Source::Original);
	assert(Load(folder, nullptr, fileName, caption) == Source::Original);

	for (const char *bad : {"Partial\n", "Partial\n\xff", "A\rB\nC", "\xef\xbb\xbfX\nY",
	                        "A\n1234567890123456789012345678901234567890123456789012345678901234"})
	{
		Write(local.Child(fileName), bad);
		assert(Load(folder, u8"українська", fileName, caption) == Source::Original);
		assert(std::string(name) == "World" && std::string(description) == "Description");
	}
	const char *dates = "turnlength.txt";
	ScenarioCalendar calendar;
	auto read = [&](FILE *f) { return calendar.Load(f); };
	assert(Load(folder, "unknown", dates, read) == Source::Absent);
	Write(local.Child(dates), "1,January\n2,\xf0\x90");
	assert(Load(folder, u8"українська", dates, read) == Source::Invalid && calendar.Empty());
	Write(folder.Child(dates), "1,January\n2,February");
	assert(Load(folder, u8"українська", dates, read) == Source::Original);
	assert(std::string(calendar.Label(1)) == "February");
	Write(local.Child(dates), u8"1,Січень\n2,Лютий");
	assert(Load(folder, u8"українська", dates, read) == Source::Localized);
	assert(std::string(calendar.Label(1)) == u8"Лютий");
}
