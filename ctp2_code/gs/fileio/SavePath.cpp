#include "c3.h"
#include "SavePath.h"

#include "Utf8.h"
#include "c3files.h"

#ifndef WIN32
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

#ifdef WIN32
namespace
{
	std::wstring FromSystem(const char *path)
	{
		const int size = MultiByteToWideChar(CP_ACP, 0, path, -1, NULL, 0);
		if (!size) return std::wstring();
		std::wstring result(size, L'\0');
		MultiByteToWideChar(CP_ACP, 0, path, -1, &result[0], size);
		result.pop_back();
		return result;
	}

	std::string ToSystem(const std::wstring &path)
	{
		const int size = WideCharToMultiByte(CP_ACP, 0, path.c_str(), -1, NULL, 0, NULL, NULL);
		if (!size) return std::string();
		std::string result(size, '\0');
		WideCharToMultiByte(CP_ACP, 0, path.c_str(), -1, &result[0], size, NULL, NULL);
		result.pop_back();
		return result;
	}
}
#endif

SavePath::SavePath(const char *systemPath)
#ifdef WIN32
:	m_path(FromSystem(systemPath))
#else
:	m_path(systemPath)
#endif
{
}

SavePath SavePath::FromUtf8(const std::string &text)
{
	SavePath result;
#ifdef WIN32
	Utf8::ToWide(text.data(), text.size(), result.m_path);
#else
	if (Utf8::Valid(text)) result.m_path = text;
#endif
	return result;
}

SavePath SavePath::Join(const Native &name) const
{
	if (m_path.empty() || name.empty()) return SavePath();
	SavePath result = *this;
	if (!result.m_path.empty() && result.m_path.back() != '/' && result.m_path.back() != '\\')
		result.m_path += FILE_SEP[0];
	result.m_path += name;
	return result;
}

namespace
{
	bool UnsafeByte(unsigned char c)
	{
		return c < 32 || strchr("\\*\"/:|?<>", c) != NULL;
	}

	bool ReservedDevice(const std::string &name)
	{
		std::string base = name.substr(0, name.find('.'));
		while (!base.empty() && base.back() == ' ') base.pop_back();
		for (char &c : base)
			if ('a' <= c && c <= 'z') c -= 'a' - 'A';
		return base == "CON" || base == "AUX" || base == "PRN" || base == "NUL" ||
		       (base.size() == 4 && (base.compare(0, 3, "COM") == 0 ||
		                            base.compare(0, 3, "LPT") == 0) &&
		        base[3] >= '1' && base[3] <= '9');
	}
}

bool SavePath::ValidName(const std::string &name)
{
	if (name.empty() || name.size() > 255 || !Utf8::Valid(name) ||
	    name.back() == '.' || name.back() == ' ' || ReservedDevice(name))
		return false;
	for (unsigned char c : name)
		if (UnsafeByte(c)) return false;
	return true;
}

std::string SavePath::SuggestedName(const char *text)
{
	if (!text || !Utf8::Valid(text, strlen(text))) return std::string();
	if (!*text) return "%00";
	const char digits[] = "0123456789ABCDEF";
	bool device = ReservedDevice(text);
	std::string name;
	for (; *text; ++text)
	{
		const unsigned char c = *text;
		if (device || UnsafeByte(c) || c == '%' || (!text[1] && (c == '.' || c == ' ')))
		{
			name += '%';
			name += digits[c >> 4];
			name += digits[c & 15];
		}
		else
			name += *text;
		device = false;
	}
	return name;
}

SavePath SavePath::Child(const char *gameName) const
{
	if (!gameName || !ValidName(gameName)) return SavePath();
#ifdef WIN32
	Native name;
	if (!Utf8::ToWide(gameName, strlen(gameName), name)) return SavePath();
	return Join(name);
#else
	return Join(gameName);
#endif
}

SavePath::Native SavePath::FileName() const
{
#ifdef WIN32
	return m_path.substr(m_path.find_last_of(L"/\\") + 1);
#else
	return m_path.substr(m_path.find_last_of('/') + 1);
#endif
}

SavePath SavePath::ChildWithNameOf(const SavePath &file) const
{
	return Join(file.FileName());
}

std::string SavePath::DisplayName() const
{
	// Listed files retain their native path even when a label cannot be decoded.
	const Native name = FileName();
#ifdef WIN32
	std::string label;
	if (Utf8::FromWide(name.data(), name.size(), label)) return label;
#else
	if (Utf8::Valid(name)) return name;
#endif
	return std::string();
}

std::string SavePath::Utf8Path() const
{
#ifdef WIN32
	std::string result;
	if (!Utf8::FromWide(m_path.data(), m_path.size(), result)) return std::string();
	return result;
#else
	return Utf8::Valid(m_path) ? m_path : std::string();
#endif
}

std::string SavePath::SlotName(Slot slot, int guest)
{
	if (slot == Slot::Quick) return "CTP2-Quick.sav";
	if (slot == Slot::Replay) return "CTP2-Replay.dat";
	std::string result = slot == Slot::Auto ? "CTP2-Auto" : "CTP2-Previous";
	if (guest >= 0) result += "-p" + std::to_string(guest);
	return result + ".sav";
}

bool SavePath::MatchesSlot(const std::string &name, Slot slot)
{
	const std::string base = SlotName(slot);
	if (name == base) return true;
	if (slot != Slot::Auto && slot != Slot::Previous) return false;
	const size_t stem = base.size() - 4;
	if (name.size() <= base.size() + 2 || name.compare(0, stem, base, 0, stem) ||
	    name.compare(stem, 2, "-p") || name.compare(name.size() - 4, 4, ".sav"))
		return false;
	return name.find_first_not_of("0123456789", stem + 2) == name.size() - 4;
}

std::string SavePath::SystemPath() const
{
#ifdef WIN32
	std::string path = ToSystem(m_path);
	if (FromSystem(path.c_str()) == m_path) return path;

	// Legacy scenario asset lookup still accepts a system path.
	wchar_t shortPath[MAX_PATH];
	const DWORD length = GetShortPathNameW(m_path.c_str(), shortPath, MAX_PATH);
	if (!length || length >= MAX_PATH) return std::string();
	path = ToSystem(shortPath);
	return FromSystem(path.c_str()) == shortPath ? path : std::string();
#else
	return m_path;
#endif
}

FILE *SavePath::Open() const
{
#ifdef WIN32
	return _wfopen(m_path.c_str(), L"rb");
#else
	return (std::fopen)(m_path.c_str(), "rb");
#endif
}

FILE *SavePath::OpenForWriting() const
{
#ifdef WIN32
	return _wfopen(m_path.c_str(), L"wb");
#else
	// Save files use the exact name checked by Exists. Avoid the game's
	// case-insensitive fopen fallback when a write fails.
	return (std::fopen)(m_path.c_str(), "wb");
#endif
}

FILE *SavePath::OpenForAppending() const
{
	if (Exists() && !IsRegularFile()) return NULL;
#ifdef WIN32
	return _wfopen(m_path.c_str(), L"ab");
#else
	return (std::fopen)(m_path.c_str(), "ab");
#endif
}

FILE *SavePath::OpenTemporary(SavePath &temporary) const
{
	if (Empty()) return NULL;
	temporary = *this;
#ifdef WIN32
	temporary.m_path += L".writing";
	return _wfopen(temporary.m_path.c_str(), L"wbx");
#else
	temporary.m_path += ".writing";
	return (std::fopen)(temporary.m_path.c_str(), "wbx");
#endif
}

bool SavePath::IsRegularFile() const
{
#ifdef WIN32
	const DWORD attributes = GetFileAttributesW(m_path.c_str());
	return attributes != INVALID_FILE_ATTRIBUTES &&
	       !(attributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT));
#else
	struct stat entry;
	return lstat(m_path.c_str(), &entry) == 0 && S_ISREG(entry.st_mode);
#endif
}

bool SavePath::Exists() const
{
#ifdef WIN32
	return GetFileAttributesW(m_path.c_str()) != INVALID_FILE_ATTRIBUTES;
#else
	struct stat entry;
	return lstat(m_path.c_str(), &entry) == 0;
#endif
}

bool SavePath::EnsureDirectory() const
{
#ifdef WIN32
	const DWORD attributes = GetFileAttributesW(m_path.c_str());
	if (attributes != INVALID_FILE_ATTRIBUTES)
		return (attributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT))
		       == FILE_ATTRIBUTE_DIRECTORY;
	return CreateDirectoryW(m_path.c_str(), NULL) != FALSE;
#else
	struct stat entry;
	if (lstat(m_path.c_str(), &entry) == 0)
		return S_ISDIR(entry.st_mode);
	return mkdir(m_path.c_str(), 0777) == 0;
#endif
}

std::vector<SavePath> SavePath::List(Kind kind) const
{
	const bool directories = kind == Kind::FOLDERS;
	std::vector<SavePath> entries;
#ifdef WIN32
	WIN32_FIND_DATAW data;
	HANDLE find = FindFirstFileW(Join(L"*").m_path.c_str(), &data);
	if (find == INVALID_HANDLE_VALUE) return entries;
	do
	{
		const Native name = data.cFileName;
		if (name == L"." || name == L"..") continue;
		if (data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) continue;
		if (((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) == directories)
			entries.push_back(Join(name));
	} while (FindNextFileW(find, &data));
	FindClose(find);
#else
	DIR *dir = opendir(m_path.c_str());
	if (!dir) return entries;
	while (dirent *entry = readdir(dir))
	{
		const Native name = entry->d_name;
		if (name == "." || name == "..") continue;
		SavePath path = Join(name);
		struct stat info;
		if (lstat(path.m_path.c_str(), &info) == 0 &&
		    (directories ? S_ISDIR(info.st_mode) : S_ISREG(info.st_mode)))
			entries.push_back(path);
	}
	closedir(dir);
#endif
	return entries;
}

bool SavePath::Remove() const
{
#ifdef WIN32
	return DeleteFileW(m_path.c_str()) != FALSE;
#else
	return unlink(m_path.c_str()) == 0;
#endif
}

bool SavePath::RemoveDirectoryContents() const
{
	for (const SavePath &file : List(SavePath::Kind::FILES))
		if (!file.Remove()) return false;
#ifdef WIN32
	return RemoveDirectoryW(m_path.c_str()) != FALSE;
#else
	return rmdir(m_path.c_str()) == 0;
#endif
}

bool SavePath::Replace(const SavePath &destination) const
{
#ifdef WIN32
	return MoveFileExW(m_path.c_str(), destination.m_path.c_str(), MOVEFILE_REPLACE_EXISTING) != FALSE;
#else
	return (std::rename)(m_path.c_str(), destination.m_path.c_str()) == 0;
#endif
}
