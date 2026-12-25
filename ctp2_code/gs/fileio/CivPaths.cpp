//----------------------------------------------------------------------------
//
// Project      : Call To Power 2
// File type    : C++ source
// Description  : File paths
// Id           : $Id$
//
//----------------------------------------------------------------------------
//
// Disclaimer
//
// THIS FILE IS NOT GENERATED OR SUPPORTED BY ACTIVISION.
//
// This material has been developed at apolyton.net by the Apolyton CtP2
// Source Code Project. Contact the authors at ctp2source@apolyton.net.
//
//----------------------------------------------------------------------------
//
// Compiler flags
//
// USE_SDL
// - Use SDL for sound and cdrom (originally, now disabled)
//
//----------------------------------------------------------------------------
//
// Modifications from the original Activision code:
//
// - Added linux specific code.
// - Added option to use multiple data directories.
// - Memory leak/crash fix
// - FindFile can ignore files in scenario paths. (9-Apr-2007 Martin Gühmann)
//
//----------------------------------------------------------------------------

#include "c3.h"
#include "c3files.h"
#include "CivPaths.h"
#include "profileDB.h"        // g_theProfileDB
#include "LanguageRecord.h"
#include <clocale>
#include <initializer_list>
#include <algorithm>
#if defined(__AUI_USE_SDL__)
#include "SDL_locale.h"
#endif

#ifdef WIN32
#include <shlobj.h>
#else
#define mkdir(a, b) mkdir(CI_FixName(a), b)
#endif

#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif

CivPaths *g_civPaths = NULL;

#include "prjfile.h"
extern ProjectFile *g_ImageMapPF;

#define FILE_CIVPATHS_TXT "civpaths.txt"

#if defined(__AUI_USE_DIRECTX__)
#include "muiload.h"
#endif

namespace
{
	// Both ports start in the directory containing the executable.
	// Keep relative resource names relative. Expanding each one into a legacy
	// byte buffer used to spend most of it on the installation directory.
	bool BuildPath(MBCHAR *out, std::initializer_list<const char *> parts)
	{
		MBCHAR result[_MAX_PATH];
		size_t used = 0;
		for (const char *part : parts)
		{
			if (!part) continue;  // Optional file name in a directory lookup.
			const size_t length = strlen(part);
			if (used + (used ? 1 : 0) + length >= sizeof(result))
			{
				out[0] = 0;
				return false;
			}
			if (used) result[used++] = FILE_SEPC;
			memcpy(result + used, part, length);
			used += length;
		}
		result[used] = 0;
		const MBCHAR *path = result;
#if defined(LINUX)
		// The original assets mix upper and lower case. Retain the old
		// lookup for those assets, without canonicalizing the whole path.
		path = CI_FixName(result);
		used = strlen(path);
		if (used >= sizeof(result))
		{
			out[0] = 0;
			return false;
		}
#endif
		memcpy(out, path, used + 1);
		return used != 0;
	}
}

void CivPaths_InitCivPaths()
{
	AUI_ERRCODE err = AUI_ERRCODE_OK;

	// Now let's get the paths, so that we know were the language database is.
	delete g_civPaths;
	g_civPaths = new CivPaths(err);

	if(AUI_ERRCODE_OK != err)
	{
		CivPaths_CleanupCivPaths();

		if(AUI_ERRCODE_LOADFAILED == err)
		{
			c3errors_FatalDialog("CivPaths", "Unable to open '%s'.",
			                     FILE_CIVPATHS_TXT);
		}
		else
		{
			c3errors_FatalDialog("CivPaths", "Unable to setup CTP2 paths.");
		}
	}

	// Load the profile DB after the civpaths, so that we can load it from
	// the base directory
	g_theProfileDB = new ProfileDB;
	if (!g_theProfileDB->Init(FALSE))
	{
		c3errors_FatalDialog("CivApp", "Unable to init the ProfileDB.");
	}

	// Get the Language DB up
	g_theLanguageDB = new CTPDatabase<LanguageRecord>;
	if (!g_theLanguageDB->Parse(C3DIR_GAMEDATA, "Language.txt"))
	{
		c3errors_FatalDialog("CivApp", "Unable to init the LanguageDB.");
	}

	// Get the language directory from the user profile, or if it is not
	// saved there, get it from the operating system. Or use the default entry
	// in the langauage database. If this does not exsist, just stay with the 
	// value from civpath.txt.
	g_civPaths->FindAndSetLocalizedPath();

	g_civPaths->SetLocaleFromLanguage();
}

void CivPaths_CleanupCivPaths()
{
	allocated::clear(g_civPaths);
	allocated::clear(g_theLanguageDB);
}

CivPaths::CivPaths(AUI_ERRCODE &errcode)
	:
	m_hdPath(new MBCHAR[_MAX_PATH]),
#if !defined(USE_SDL)
	m_cdPath(new MBCHAR[_MAX_PATH]),
#endif
	m_defaultPath(new MBCHAR[_MAX_PATH]),
	m_localizedPath(new MBCHAR[_MAX_PATH]),
	m_dataPath(new MBCHAR[_MAX_PATH]),
	m_extraDataPaths(),
	m_scenariosPath(new MBCHAR[_MAX_PATH]),
	m_savePath(new MBCHAR[_MAX_PATH]),
	m_saveGamePath(new MBCHAR[_MAX_PATH]),
	m_saveQueuePath(new MBCHAR[_MAX_PATH]),
	m_saveMPPath(new MBCHAR[_MAX_PATH]),
	m_saveSCENPath(new MBCHAR[_MAX_PATH]),
	m_saveMapPath(new MBCHAR[_MAX_PATH]),
	m_saveClipsPath(new MBCHAR[_MAX_PATH]),
	m_curScenarioPath(NULL),
	m_curScenarioPackPath(NULL)
{
	std::fill(m_desktopPath, m_desktopPath + _MAX_PATH, 0);

	FILE *  fin = fopen(FILE_CIVPATHS_TXT, "r");
	if (!fin)
	{
		const char *ctphome = c3files_GetCTPHomeDir();
		if (ctphome)
		{
			char tempname[MAX_PATH] = { 0 };
			snprintf(tempname, MAX_PATH, "%s" FILE_SEP "%s",
				ctphome, FILE_CIVPATHS_TXT);
			fin = fopen(tempname, "r");
		}
	}
#ifdef LINUX
	if (!fin)
	{
		fin = fopen(PACKAGE_DATADIR FILE_SEP FILE_CIVPATHS_TXT, "r");
	}
	if (!fin)
	{
		fin = fopen(PACKAGE_SYSCONFDIR FILE_SEP FILE_CIVPATHS_TXT, "r");
	}
#endif
	Assert(fin);
	if (!fin)
	{
		errcode = AUI_ERRCODE_LOADFAILED;
		return;
	}

	fscanf(fin, "%s", m_hdPath);
#if defined(USE_SDL)
	MBCHAR dummy[_MAX_PATH];
	fscanf(fin, "%s", dummy);
#else // USE_SDL
	fscanf(fin, "%s", m_cdPath);
#endif // USE_SDL
	fscanf(fin, "%s", m_defaultPath);
	fscanf(fin, "%s", m_localizedPath);
	fscanf(fin, "%s", m_dataPath);
	fscanf(fin, "%s", m_scenariosPath);
	fscanf(fin, "%s", m_savePath);
	fscanf(fin, "%s", m_saveGamePath);
	fscanf(fin, "%s", m_saveQueuePath);
	fscanf(fin, "%s", m_saveMPPath);
	fscanf(fin, "%s", m_saveSCENPath);
	fscanf(fin, "%s", m_saveMapPath);
	fscanf(fin, "%s", m_saveClipsPath);

	ReplaceFileSeperator(m_hdPath);
#if !defined(USE_SDL)
	ReplaceFileSeperator(m_cdPath);
#endif // USE_SDL
	ReplaceFileSeperator(m_defaultPath);
	ReplaceFileSeperator(m_localizedPath);
	ReplaceFileSeperator(m_dataPath);
	ReplaceFileSeperator(m_scenariosPath);
	ReplaceFileSeperator(m_savePath);
	ReplaceFileSeperator(m_saveGamePath);
	ReplaceFileSeperator(m_saveQueuePath);
	ReplaceFileSeperator(m_saveMPPath);
	ReplaceFileSeperator(m_saveSCENPath);
	ReplaceFileSeperator(m_saveMapPath);
	ReplaceFileSeperator(m_saveClipsPath);

	m_assetPaths[C3DIR_BASE] = new MBCHAR[2];
	m_assetPaths[C3DIR_BASE][0] = '.';
	m_assetPaths[C3DIR_BASE][1] = '\0';

	for (size_t dir = 1; dir < C3DIR_MAX; ++dir)
	{
		m_assetPaths[dir] = new MBCHAR[_MAX_PATH];
		if(fscanf(fin, "%s", m_assetPaths[dir]) > 0)
		{
			ReplaceFileSeperator(m_assetPaths[dir]);
		}
		else
		{
			strcpy(m_assetPaths[dir], "music");
		}
	}

	fclose(fin);

	MBCHAR saveRoot[_MAX_PATH];
	if (BuildPath(saveRoot, {m_hdPath, m_savePath}))
		CreateSaveFolders(saveRoot);

	errcode = AUI_ERRCODE_OK;
}

CivPaths::~CivPaths()
{
	ResetExtraDataPaths();
	std::vector<MBCHAR const *>().swap(m_extraDataPaths);

	delete [] m_curScenarioPath;
	delete [] m_curScenarioPackPath;
	delete [] m_hdPath;
#if !defined(USE_SDL)
	delete [] m_cdPath;
#endif // USE_SDL
	delete [] m_defaultPath;
	delete [] m_localizedPath;
	delete [] m_dataPath;
	delete [] m_scenariosPath;
	delete [] m_savePath;
	delete [] m_saveGamePath;
	delete [] m_saveQueuePath;
	delete [] m_saveMPPath;
	delete [] m_saveSCENPath;
	delete [] m_saveMapPath;
	delete [] m_saveClipsPath;

	for (size_t dir = 0; dir < C3DIR_MAX; ++dir)
	{
		delete [] m_assetPaths[dir];
	}
}

void CivPaths::CreateSaveFolders(const MBCHAR *path)
{
	c3files_CreateDirectory(path);
	for (const char *subdirectory : {m_saveGamePath, m_saveQueuePath, m_saveMPPath,
	                                m_saveSCENPath, m_saveMapPath, m_saveClipsPath})
	{
		MBCHAR subfolder[_MAX_PATH];
		if (BuildPath(subfolder, {path, subdirectory}))
			c3files_CreateDirectory(subfolder);
	}
}

#if !defined(USE_SDL)
void CivPaths::InitCDPath(void)
{
	MBCHAR tempPath[_MAX_PATH] = {0};
	
	DriveIdType ctpcd = c3files_GetCtpCdId();
	if(ctpcd < 0)
		return;

	sprintf(tempPath, "%c:%s%s", ctpcd, FILE_SEP, m_cdPath);
	strcpy(m_cdPath, tempPath);
}
#endif // USE_SDL

void CivPaths::ReplaceFileSeperator(MBCHAR* path)
{
#ifdef LINUX
	std::replace(path, path + strlen(path), '\\', FILE_SEPC);
#endif
}

MBCHAR *CivPaths::GetSavePath(C3SAVEDIR dir, MBCHAR *path)
{
	const MBCHAR *subdirectory;
	switch (dir)
	{
	case C3SAVEDIR_GAME:   subdirectory = m_saveGamePath; break;
	case C3SAVEDIR_QUEUES: subdirectory = m_saveQueuePath; break;
	case C3SAVEDIR_MP:     subdirectory = m_saveMPPath; break;
	case C3SAVEDIR_SCEN:   subdirectory = m_saveSCENPath; break;
	case C3SAVEDIR_MAP:    subdirectory = m_saveMapPath; break;
	case C3SAVEDIR_CLIPS:  subdirectory = m_saveClipsPath; break;
	default:               return NULL;
	}

	MBCHAR root[_MAX_PATH];
	if (!BuildPath(root, {m_hdPath, m_savePath, subdirectory}) || !c3files_PathIsValid(root))
		return NULL;

	const size_t length = strlen(root);
	if (length + 1 >= _MAX_PATH) return NULL;
	memcpy(path, root, length);
	path[length] = FILE_SEPC;
	path[length + 1] = 0;
	return path;
}

// Each search root has two slots, localized first and default second.
// An empty result means that the caller can still try the next slot.
bool CivPaths::AssetLocation(C3DIR dir, size_t slot, const MBCHAR *file, MBCHAR *path) const
{
	path[0] = 0;
	if (dir < C3DIR_BASE || dir >= C3DIR_MAX) return false;

	const MBCHAR *language = slot % 2 ? m_defaultPath : m_localizedPath;
	const MBCHAR *assets = m_assetPaths[dir];
	if (slot < 4)
	{
		const MBCHAR *scenario = slot < 2 ? m_curScenarioPath : m_curScenarioPackPath;
		if (scenario) BuildPath(path, {scenario, language, assets, file});
		return true;
	}

	const size_t index = (slot - 4) / 2;
	const size_t count = m_extraDataPaths.size();
	if (index < count)
		BuildPath(path, {m_hdPath, m_extraDataPaths[index], language, assets, file});
	else if (index == count)
		BuildPath(path, {m_hdPath, m_dataPath, language, assets, file});
#if !defined(USE_SDL)
	else if (index == count + 1 && m_cdPath && m_cdPath[0])
		BuildPath(path, {m_cdPath, m_dataPath, language, assets, file});
#endif
	else
		return false;

	return true;
}

MBCHAR *CivPaths::FindFile(C3DIR dir, const MBCHAR *filename, MBCHAR *path,
                           bool silent, bool check_prjfile, bool checkScenario, bool checkLocalizedPath,
                           std::string *scenarioDefault)
{
	if (scenarioDefault) scenarioDefault->clear();
	MBCHAR			fullPath[_MAX_PATH];

	Assert(path != NULL);

	Assert(dir < C3DIR_MAX);

	Assert(filename != NULL);

	if (!path || !filename || strlen(filename) >= _MAX_PATH) return NULL;
	if (dir == C3DIR_DIRECT)
	{
		memmove(path, filename, strlen(filename) + 1);
		return path;
	}
	if (dir == C3DIR_APPBASE)
	{
		const int size = snprintf(fullPath, sizeof(fullPath), "%s%s%s", m_hdPath, FILE_SEP, filename);
		if (size < 0 || size_t(size) >= sizeof(fullPath)) return NULL;
		memcpy(path, fullPath, size + 1);
		return path;
	}

	const size_t first = (checkScenario ? 0 : 4) + (checkLocalizedPath ? 0 : 1);
	for (size_t slot = first; AssetLocation(dir, slot, filename, fullPath); slot += checkLocalizedPath ? 1 : 2)
	{
		if (!fullPath[0] || !c3files_PathIsValid(fullPath)) continue;

		// Only string imports request the matching default table. It must
		// be a sibling in this very scenario or pack.
		if (scenarioDefault && slot < 4 && slot % 2 == 0)
		{
			MBCHAR sibling[_MAX_PATH];
			AssetLocation(dir, slot + 1, filename, sibling);
			if (sibling[0] && strcmp(fullPath, sibling) && c3files_PathIsValid(sibling))
				*scenarioDefault = sibling;
		}
		strcpy(path, fullPath);
		return path;
	}

	if (check_prjfile &&
	    ((dir == C3DIR_PATTERNS) ||
	     (dir == C3DIR_PICTURES)))
	{
		size_t len = strlen(filename);

		if (len > 3)
		{
			strcpy(fullPath, filename);
			fullPath[len-3] = 'r';
			fullPath[len-2] = 'i';
			fullPath[len-1] = 'm';

			if (g_ImageMapPF && g_ImageMapPF->exists(fullPath))
			{
				strcpy(path, filename);
				return path;
			}
		}
	}

	if (!silent)
		c3errors_ErrorDialog("Paths", "'%s' not found in asset tree.", filename);

	return NULL;
}

//----------------------------------------------------------------------------
//
// Name       : CivPaths::FindPath
//
// Description: Get the next possible lookup path
//
// Parameters : dir		type of path to lookup (not really used)
//              num     "index" of path to lookup
//
// Returns    : bool    there may be more paths to lookup
//              path    filled with a found path (set to "" when not found)
//
// Remark(s)  : -
//
//----------------------------------------------------------------------------
bool CivPaths::FindPath(C3DIR dir, int num, MBCHAR * path)
{
	return path && num >= 0 && AssetLocation(dir, num, NULL, path);
}

MBCHAR *CivPaths::GetSpecificPath(C3DIR dir, MBCHAR *path, BOOL local)
{
	const size_t slot = 4 + 2 * m_extraDataPaths.size() + (local ? 0 : 1);
	return path && AssetLocation(dir, slot, NULL, path) && path[0] ? path : NULL;
}

MBCHAR *CivPaths::GetScenarioRootPath(MBCHAR *path)
{
	return BuildPath(path, {m_scenariosPath}) ? path : NULL;
}

void CivPaths::SetCurScenarioPath(const MBCHAR *path)
{
	delete [] m_curScenarioPath;
	m_curScenarioPath = new MBCHAR[_MAX_PATH];
	memset(m_curScenarioPath, 0, _MAX_PATH);
	strcpy(m_curScenarioPath, path);
}

MBCHAR *CivPaths::GetCurScenarioPath(void)
{
	return m_curScenarioPath;
}

void CivPaths::ClearCurScenarioPath(void)
{
	delete[] m_curScenarioPath;
	m_curScenarioPath = NULL;
}

void CivPaths::SetCurScenarioPackPath(const MBCHAR *path)
{
	delete[] m_curScenarioPackPath;
	m_curScenarioPackPath = new MBCHAR[_MAX_PATH];
	memset(m_curScenarioPackPath, 0, _MAX_PATH);
	strcpy(m_curScenarioPackPath, path);
}

MBCHAR *CivPaths::GetCurScenarioPackPath(void)
{
	return m_curScenarioPackPath;
}

void CivPaths::ClearCurScenarioPackPath(void)
{
	delete[] m_curScenarioPackPath;
	m_curScenarioPackPath = NULL;
}

MBCHAR *CivPaths::GetDesktopPath(void)
{
#ifdef WIN32
	MBCHAR		    tempStr[_MAX_PATH] = { 0 };
	ITEMIDLIST *    idList;
	HRESULT		    hr = SHGetSpecialFolderLocation(NULL, CSIDL_DESKTOP, &idList);

	Assert(hr == S_OK);
	if (    (hr != S_OK)
	    ||  !SHGetPathFromIDList(idList, tempStr)
	   )
	{
		MBCHAR * s = _fullpath(tempStr, FILE_SEP, _MAX_PATH);
		Assert(s);
		if (!s) return NULL;
	}

	strcpy(m_desktopPath, tempStr);
	return m_desktopPath;
#else
	return NULL;
#endif
}

//----------------------------------------------------------------------------
//
// Name       : CivPaths::GetExtraDataPaths
//
// Description: Inspect the data include directory lookup paths
//
// Parameters : -
//
// Globals    : -
//
// Returns    : std::vector<MBCHAR const *> const & : the extra lookup paths
//
// Remark(s)  : -
//
//----------------------------------------------------------------------------
std::vector<MBCHAR const *> const & CivPaths::GetExtraDataPaths(void) const
{
	return m_extraDataPaths;
}

//----------------------------------------------------------------------------
//
// Name       : CivPaths::InsertExtraDataPath
//
// Description: Insert a data include directory to the lookup path
//
// Parameters : path	: ctp2_data-style directory tree
//
// Globals    : -
//
// Returns    : -
//
// Remark(s)  : For lookup, the most recent path has the highest priority,
//              and any inserted paths have priority above the original
//              "..\..\ctp2_data" path.
//
//----------------------------------------------------------------------------
void CivPaths::InsertExtraDataPath(MBCHAR const * path)
{
	MBCHAR *	newPath	= new MBCHAR[1 + strlen(path)];
	strcpy(newPath, path);
	m_extraDataPaths.insert(m_extraDataPaths.begin(), newPath);
}

//----------------------------------------------------------------------------
//
// Name       : CivPaths::ResetExtraDataPaths
//
// Description: Clear the entire lookup path
//
// Parameters : -
//
// Globals    : -
//
// Returns    : -
//
// Remark(s)  : The original "..\..\ctp2_data" path will remain - it is not
//              stored in m_extraDataPaths, but in m_dataPath.
//
//----------------------------------------------------------------------------
void CivPaths::ResetExtraDataPaths(void)
{
	for
	(
		std::vector<MBCHAR const *>::iterator	p = m_extraDataPaths.begin();
		p != m_extraDataPaths.end();
		++p
	)
	{
		delete [] const_cast<MBCHAR *>(*p);
	}
	m_extraDataPaths.clear();

}

void CivPaths::FindAndSetLocalizedPath()
{
	Assert(g_theProfileDB);

	// If we have a value in userprofile.txt
	const MBCHAR* LanguageDir = g_theProfileDB ? g_theProfileDB->GetLanguageDirectory() : "";
	if(LanguageDir[0] != '\0')
	{
		SetLocalizedPath(LanguageDir);
		return;
	}

	const LanguageRecord* lanRec = FindLanguage();

	if(lanRec != NULL)
		SetLocalizedPath(lanRec->GetDirectory());
}

void CivPaths::SetLocaleFromLanguage()
{
	for(sint32 i = 0; i < g_theLanguageDB->NumRecords(); i++)
	{
		const LanguageRecord* lanRec = g_theLanguageDB->Get(i);
		if (stricmp(m_localizedPath, lanRec->GetDirectory()) == 0)
		{
			std::setlocale(LC_COLLATE, lanRec->GetIsoCode());
			return;
		}
	}
}

const LanguageRecord* CivPaths::FindLanguage()
{
#if defined(__AUI_USE_SDL__)
	SDL_Locale* locales = SDL_GetPreferredLocales();

	if(locales != NULL)
	{
		// Get the language that matches the IsoCode
		for(size_t j = 0; locales[j].language != NULL; j++)
		{
			for(sint32 i = 0; i < g_theLanguageDB->NumRecords(); i++)
			{
				const LanguageRecord* lanRec = g_theLanguageDB->Get(i);

				if(lanRec->GetDisabled())
					continue;

				if(lanRec->GetHidden())
					continue;

				if(strcmp(lanRec->GetIsoCode(), locales[j].language) == 0)
				{
					SDL_free(locales);
					return lanRec;
				}
			}
		}
	}

	SDL_free(locales);

#elif defined(__AUI_USE_DIRECTX__)
	ULONG size = 0;

	GetUILanguageFallbackList(NULL, 0, &size);

	wchar_t* buffer = new wchar_t[size];
	GetUILanguageFallbackList(buffer, size, NULL);

	// Get the language that matches the IsoCode
	while(buffer[0] != L'\0')
	{
		for(sint32 i = 0; i < g_theLanguageDB->NumRecords(); i++)
		{
			const LanguageRecord* lanRec = g_theLanguageDB->Get(i);

			if(lanRec->GetDisabled())
				continue;

			if(lanRec->GetHidden())
				continue;

			if(CompareLocals(lanRec->GetIsoCode(), buffer))
			{
				return lanRec;
			}
		}

		while(true)
		{
			buffer++;
			if(buffer[0] == L'\0')
			{
				buffer++;
				break;
			}
		}
	}
#else
#error No locale detection defined for non DX / non SDL builds
#endif

	// Get default Language from database
	for(sint32 i = 0; i < g_theLanguageDB->NumRecords(); i++)
	{
		const LanguageRecord* lanRec = g_theLanguageDB->Get(i);

		if(lanRec->GetDisabled())
			continue;

		if(lanRec->GetHidden())
			continue;

		if(lanRec->GetDefault())
		{
			return lanRec;
		}
	}

	return NULL;
}

void CivPaths::SetLocalizedPath(const MBCHAR *path)
{
	sprintf(m_localizedPath, "%s", path);
	ReplaceFileSeperator(m_localizedPath);
	// path is often the profile's own language directory (FindAndSetLocalizedPath),
	// and strcpy onto itself is undefined
	if(g_theProfileDB && path != g_theProfileDB->GetLanguageDirectory())
		g_theProfileDB->SetLanguageDirectory(path);
}

bool CivPaths::CompareLocals(const MBCHAR *locale1, const wchar_t* locale2) const
{
	for(size_t i = 0; locale1[i] != '\0'; ++i)
	{
		if(locale1[i] != static_cast<MBCHAR>(locale2[i]))
		{
			return false;
		}
	}

	return true;
}
