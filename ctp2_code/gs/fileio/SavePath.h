#ifndef CTP2_SAVE_PATH_H
#define CTP2_SAVE_PATH_H

#include <cstdio>
#include <string>
#include <vector>

// The installation directory and command line use the host encoding. New
// folder and file names come from the game. Existing names stay native from
// directory enumeration to opening or deleting the selected item.
class SavePath
{
public:
	SavePath() = default;
	SavePath(const char *systemPath);
	static SavePath FromUtf8(const std::string &text);
	// Only generated suggestions escape unsafe bytes. Never rewrite a user's
	// chosen component or try to reconstruct a native path from a label.
	static std::string SuggestedName(const char *text);
	static bool ValidName(const std::string &name);
	bool Empty() const { return m_path.empty(); }
	SavePath Child(const char *gameName) const;
	SavePath ChildWithNameOf(const SavePath &file) const;
	std::string DisplayName() const;
	std::string SystemPath() const;
	// Unambiguous text for logs and tools, never a lossy system-code-page fallback.
	std::string Utf8Path() const;

	enum class Slot { Quick, Auto, Previous, Replay };
	static std::string SlotName(Slot slot, int guest = -1);
	static bool MatchesSlot(const std::string &name, Slot slot);

	FILE *Open() const;
	FILE *OpenForWriting() const;
	FILE *OpenForAppending() const;
	FILE *OpenTemporary(SavePath &temporary) const;
	bool Exists() const;
	bool IsRegularFile() const;
	bool EnsureDirectory() const;
	enum class Kind { FOLDERS, FILES };
	std::vector<SavePath> List(Kind kind) const;
	bool Remove() const;
	bool RemoveDirectoryContents() const;
	bool Replace(const SavePath &destination) const;

private:
#ifdef WIN32
	typedef std::wstring Native;
#else
	typedef std::string Native;
#endif
	SavePath Join(const Native &name) const;
	Native FileName() const;
	Native m_path;
};

#endif
