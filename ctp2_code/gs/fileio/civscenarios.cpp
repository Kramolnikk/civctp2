//----------------------------------------------------------------------------
//
// Project      : Call To Power 2
// File type    : C++ source
// Description  : Loads Scenarios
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
//----------------------------------------------------------------------------
//
// Modifications from the original Activision code:
//
// - Fixed memory leak in LoadScenarioPackData, by Martin Gühmann.
//
//----------------------------------------------------------------------------

#include "c3.h"

#include "pointerlist.h"

#include "CivPaths.h"
#include "civscenarios.h"
#include "gamefile.h"
#include "civapp.h"
#include "profileDB.h"
#include "c3errors.h"
#include "Utf8.h"
#include "SavePath.h"
#include <algorithm>

#ifndef WIN32
#include <sys/types.h>
#include <dirent.h>
#endif

extern CivApp *g_civApp;
extern CivPaths		*g_civPaths;

CivScenarios		*g_civScenarios = NULL;


void CivScenarios::Initialize(void)
{
	g_civScenarios = new CivScenarios();
}


void CivScenarios::Cleanup(void)
{
	if (g_civScenarios) {
		delete g_civScenarios;
		g_civScenarios = NULL;
	}
}


CivScenarios::CivScenarios()
{
	m_numScenarioPacks = 0;
	m_scenarioPacks = NULL;

	LoadData();
}


CivScenarios::~CivScenarios()
{
	if (m_scenarioPacks)
		ClearData();
}


static bool ReadScenarioLine(FILE *file, MBCHAR *line, size_t capacity)
{
	size_t length = 0;
	int ch;
	while ((ch = fgetc(file)) != EOF && ch != '\n') {
		if (ch == '\r')
			continue;
		if (ch == 0 || length + 1 >= capacity)
			return false;
		line[length++] = static_cast<MBCHAR>(ch);
	}
	line[length] = '\0';
	return length != 0 && !ferror(file) && Utf8::Valid(line, length)
	    && (length < 3 || memcmp(line, "\xef\xbb\xbf", 3) != 0);
}

bool ScenarioText::LoadLocalized(const MBCHAR *directory, const MBCHAR *fileName)
{
	const MBCHAR *language = g_civPaths->GetLocalizedPath();
	if (!language || !*language)
		return false;

	MBCHAR path[_MAX_PATH];
	const int length = snprintf(path, sizeof(path), "%s%s%s%s%s",
	                            directory, FILE_SEP, language, FILE_SEP, fileName);
	if (length < 0 || static_cast<size_t>(length) >= sizeof(path))
		return false;

	FILE *file = fopen(path, "r");
	if (!file)
		return false;

	const bool valid = ReadScenarioLine(file, name, sizeof(name))
	                && ReadScenarioLine(file, description, sizeof(description));
	fclose(file);
	return valid;
}

void CivScenarios::LoadScenarioData(Scenario *scenario, MBCHAR *scenPath)
{
	scenario->m_name[0] = scenario->m_description[0] = 0;
	const SavePath path = SavePath(scenPath).Child(k_SCENARIO_INFO_FILENAME);
	FILE *file = path.Open();
	if (!file) return;
	const bool ok = ReadScenarioLine(file, scenario->m_name, sizeof(scenario->m_name))
	             && ReadScenarioLine(file, scenario->m_description, sizeof(scenario->m_description));
	fclose(file);
	if (!ok) scenario->m_name[0] = scenario->m_description[0] = 0;

}


void CivScenarios::LoadScenarioPackData(ScenarioPack *pack, MBCHAR *packPath)
{
	FILE				*listFile;
	MBCHAR				listFileName[_MAX_PATH];
	sint32				i;
#ifdef WIN32
	struct _stat		tmpstat;
#else
	struct stat		tmpstat;
#endif

	pack->m_numScenarios = 0;
	pack->m_scenarios = NULL;
	pack->m_name[0] = '\0';
	pack->m_description[0] = '\0';

	sprintf(listFileName, "%s%s%s", packPath, FILE_SEP, k_SCENARIO_PACK_LIST_FILENAME);

	listFile = fopen(listFileName, "r");
	if (!listFile) return;

	const bool valid = ReadScenarioLine(listFile, pack->m_name, sizeof(pack->m_name))
	                && ReadScenarioLine(listFile, pack->m_description, sizeof(pack->m_description));
	sint32 numScenarios = 0;
	if (!valid || fscanf(listFile, "%d", &numScenarios) != 1)
	{
		pack->m_name[0] = pack->m_description[0] = 0;
		numScenarios = 0;
	}
	fclose(listFile);

	if (numScenarios <= 0 || numScenarios > 10000) return;

	PointerList<MBCHAR>	*scenList = new PointerList<MBCHAR>;
	for (i=0; i<numScenarios; i++) {
		MBCHAR		scenPath[_MAX_PATH];
		MBCHAR		scenListName[_MAX_PATH];
		int		r;

		sprintf(scenPath, "%s%s%s%.4d", packPath, FILE_SEP, k_SCENARIO_FOLDER_PREFIX, i);
		sprintf(scenListName, "%s%s%s", scenPath, FILE_SEP, k_SCENARIO_INFO_FILENAME);

#ifdef WIN32
		r = _stat(scenListName, &tmpstat);
#else
		r = stat(scenListName, &tmpstat);
#endif
		if (r == 0) {
			MBCHAR *scenarioPath = new MBCHAR[strlen(scenPath)+1];
			strcpy(scenarioPath, scenPath);
			scenList->AddTail(scenarioPath);
		}
	}

	if (scenList->GetCount() > 0)
	{
		numScenarios = scenList->GetCount();

		pack->m_numScenarios = numScenarios;
		pack->m_scenarios = new Scenario[pack->m_numScenarios];

		PointerList<MBCHAR>::Walker walker(scenList);

		i=0;
		while (walker.IsValid()) {
			strcpy(pack->m_scenarios[i].m_path, walker.GetObj());
			LoadScenarioData(&pack->m_scenarios[i], walker.GetObj());

			walker.Next();
			i++;
		}
	}

	//This must be deleted always
	while (scenList->GetCount() > 0)
		delete [] scenList->RemoveHead();
	delete scenList;
}


void CivScenarios::LoadData(void)
{
	MBCHAR			    path[_MAX_PATH];
    MBCHAR              rootPath[_MAX_PATH];
#ifdef WIN32
	WIN32_FIND_DATA		fileData;
	HANDLE			    lpFileList;
	struct _stat		tmpstat;
#else
	struct stat		    tmpstat;
#endif
	 sint32			i;


	g_civPaths->GetScenarioRootPath(rootPath);

#ifdef WIN32
	sprintf(path, "%s%s*.*", rootPath, FILE_SEP);
	lpFileList = FindFirstFile(path,&fileData);

	if (lpFileList == INVALID_HANDLE_VALUE) return;
#else
	DIR *dir = opendir(rootPath);
	if (!dir) return;
	struct dirent *dent = 0;
#endif

	MBCHAR				*fileListFileName;

	PointerList<MBCHAR>	*packList = new PointerList<MBCHAR>;
	do {
#ifndef WIN32
		dent = readdir(dir);
		if (!dent)
			continue;
		snprintf(path, sizeof(path), "%s%s%s", rootPath, FILE_SEP, dent->d_name);
		if (stat(path, &tmpstat) == -1)
			continue;

		if (S_ISDIR(tmpstat.st_mode)) {
			MBCHAR *name = dent->d_name;
#else
		if (fileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
			MBCHAR *name = fileData.cFileName;
#endif
			MBCHAR		packListName[_MAX_PATH];
			int		r;

			// Leave room for both the catalog and its longest fixed child path.
			if (strlen(rootPath) + strlen(name) + 3 + strlen("scen0000") +
			    strlen(k_SCENARIO_DEFAULT_SAVED_GAME_NAME) >= _MAX_PATH) continue;
			sprintf(packListName, "%s%s%s%s%s", rootPath, FILE_SEP, name, FILE_SEP, k_SCENARIO_PACK_LIST_FILENAME);
#ifdef WIN32
			r = _stat(packListName, &tmpstat);
#else
			r = stat(packListName, &tmpstat);
#endif
			if (r == 0) {
				fileListFileName = new MBCHAR[strlen(name)+1];

				strcpy(fileListFileName, name);

				packList->AddTail(fileListFileName);
			}
		}
#ifndef WIN32
	} while(dent);
	closedir(dir);
#else
	} while(FindNextFile(lpFileList,&fileData));
	FindClose(lpFileList);
#endif

	if (packList->GetCount() <= 0) {
		delete packList;

		return;
	}

	m_numScenarioPacks = packList->GetCount();
	m_scenarioPacks = new ScenarioPack[m_numScenarioPacks];

	PointerList<MBCHAR>::Walker *walker = new PointerList<MBCHAR>::Walker(packList);

	for (i=0; i<m_numScenarioPacks; i++) {
		MBCHAR		packPath[_MAX_PATH];

		fileListFileName = walker->GetObj();

		sprintf(packPath, "%s%s%s", rootPath, FILE_SEP, walker->GetObj());

		strcpy(m_scenarioPacks[i].m_path, packPath);
		m_scenarioPacks[i].m_index = i;
		LoadScenarioPackData(&m_scenarioPacks[i], packPath);

		delete [] fileListFileName;

		walker->Next();
	}

	delete walker;
	delete packList;

	return;

}


void CivScenarios::ClearData(void)
{
	sint32		i;

	for (i=0; i<m_numScenarioPacks; i++) {
		delete[] m_scenarioPacks[i].m_scenarios;
	}

	delete[] m_scenarioPacks;

	m_numScenarioPacks = 0;
	m_scenarioPacks = NULL;
}


void CivScenarios::ReloadData(void)
{
	if (m_scenarioPacks) {
		ClearData();
	}

	LoadData();
}

ScenarioPack *CivScenarios::GetScenarioPack(sint32 which)
{
	Assert(which >= 0 && which < m_numScenarioPacks);
	if (which < 0 || which >= m_numScenarioPacks) return NULL;

	return &m_scenarioPacks[which];
}

ScenarioPack *CivScenarios::GetScenarioPackByPath(const MBCHAR *path)
{
	sint32 p;
	for(p = 0; p < m_numScenarioPacks; p++) {
		if(!stricmp(path, m_scenarioPacks[p].m_path)) {
			return &m_scenarioPacks[p];
		}
	}
	return NULL;
}


std::string Scenario::SaveKey() const
{
	std::string path = SavePath(m_path).Utf8Path();
#ifdef _WIN32
	std::replace(path.begin(), path.end(), '\\', '/');
#endif
	const size_t split = path.rfind('/');
	if (split == std::string::npos || !split) return {};
	const size_t parent = path.rfind('/', split - 1);
	const std::string key = parent == std::string::npos ? path : path.substr(parent + 1);
	const size_t slash = key.find('/');
	if (key.size() >= k_SCENARIO_NAME_MAX || !SavePath::ValidName(key.substr(0, slash))
	    || !SavePath::ValidName(key.substr(slash + 1))) return {};
	return key;
}

BOOL CivScenarios::FindScenario(const MBCHAR *key, ScenarioPack **pack, Scenario **scen, bool allowTitle)
{
	*pack = NULL;
	*scen = NULL;
	if (!key || !*key) return FALSE;
	// Only the command line accepts a title. Saved and network identities
	// are matched exactly, never by locale-dependent collation.
	const bool title = allowTitle && !strchr(key, '/');
	for (sint32 i = 0; i < m_numScenarioPacks; ++i)
	{
		ScenarioPack &candidate = m_scenarioPacks[i];
		for (sint32 j = 0; j < candidate.m_numScenarios; ++j)
		{
			Scenario &entry = candidate.m_scenarios[j];
			if (title ? strcmp(key, entry.m_name) != 0 : entry.SaveKey() != key) continue;
			// A stale catalog must not silently select the base databases.
			if (*scen || entry.SaveKey().empty() || !*entry.m_name ||
			    !SavePath(entry.m_path).Child(k_SCENARIO_INFO_FILENAME).IsRegularFile() ||
			    !SavePath(candidate.m_path).Child(k_SCENARIO_PACK_LIST_FILENAME).IsRegularFile())
			{
				*pack = NULL;
				*scen = NULL;
				return FALSE;
			}
			*pack = &candidate;
			*scen = &entry;
		}
	}
	return *scen != NULL;
}

BOOL CivScenarios::FindScenarioFromSaveFile(const SavePath &file, ScenarioPack **pack, Scenario **scen)
{
	*pack = NULL;
	*scen = NULL;
	if (file.DisplayName() != k_SCENARIO_DEFAULT_SAVED_GAME_NAME) return FALSE;
	SavePath::Stamp stamp;
	if (!file.Observe(stamp) || !stamp.present) return FALSE;
	for (sint32 i = 0; i < m_numScenarioPacks; ++i)
	{
		ScenarioPack &candidate = m_scenarioPacks[i];
		for (sint32 j = 0; j < candidate.m_numScenarios; ++j)
		{
			Scenario &entry = candidate.m_scenarios[j];
			if (!SavePath(entry.m_path).Child(k_SCENARIO_DEFAULT_SAVED_GAME_NAME).Matches(stamp)) continue;
			return FindScenario(entry.SaveKey().c_str(), pack, scen);
		}
	}
	return FALSE;
}

bool CivScenarios::SelectScenario(ScenarioPack *pack, Scenario *scen)
{
	if (!pack || !scen) return false;
	const std::string key = scen->SaveKey();
	ScenarioPack *installed;
	Scenario *entry;
	if (!FindScenario(key.c_str(), &installed, &entry) || installed != pack || entry != scen)
	{
		c3errors_ErrorDialog("Scenario", "Invalid scenario directory or UTF-8 description.");
		return false;
	}
	if (ScenarioHasSavedGame(scen))
	{
		// Check the template before replacing any live database with a mod.
		const sint32 previous = g_saveFileVersion;
		SaveInfo info;
		info.pathName = SavePath(scen->m_path).Child(k_SCENARIO_DEFAULT_SAVED_GAME_NAME);
		const bool ok = GameFile::ValidateGameFile(&info) && info.isScenario;
		g_saveFileVersion = previous;
		if (!ok)
		{
			c3errors_ErrorDialogFromDB("LOAD_ERROR", "LOAD_NOT_A_SAVEGAME_FILE");
			return false;
		}
	}
	g_civPaths->SetCurScenarioPath(scen->m_path);
	g_civPaths->SetCurScenarioPackPath(pack->m_path);
	g_theProfileDB->SetIsScenario(TRUE);
	strcpy(g_scenarioName, key.c_str());
	g_civApp->CleanupAppDB();
	return g_civApp->InitializeAppDB();
}

BOOL CivScenarios::ScenarioHasSavedGame(Scenario *scen)
{
	MBCHAR	tempPath[_MAX_PATH];

	if (!scen) return FALSE;

	sprintf(tempPath, "%s%s%s",
						scen->m_path, FILE_SEP,
						k_SCENARIO_DEFAULT_SAVED_GAME_NAME);

	if (c3files_PathIsValid(tempPath)) {
		return TRUE;
	}

	return FALSE;
}

SaveInfo *CivScenarios::LoadSaveInfo(Scenario *scen)
{
	MBCHAR	tempPath[_MAX_PATH];

	if (!scen) return NULL;

	sprintf(tempPath, "%s%s%s",
						scen->m_path, FILE_SEP,
						k_SCENARIO_DEFAULT_SAVED_GAME_NAME);

	if (c3files_PathIsValid(tempPath)) {
		SaveInfo *info = new SaveInfo;
		if(!GameFile::FetchExtendedSaveInfo(tempPath, info)) {
			delete info;
			return NULL;
		} else {
			return info;
		}
	}

	return NULL;
}

CIV_SCEN_ERR CivScenarios::MakeNewPack(MBCHAR *dirName, MBCHAR *packName, MBCHAR *packDesc)
{
	MBCHAR				path[_MAX_PATH],
					rootPath[_MAX_PATH];
#ifdef WIN32
	struct _stat		tmpstat;
#else
	struct stat		tmpstat;
#endif

	g_civPaths->GetScenarioRootPath(rootPath);

	sprintf(path, "%s%s%s", rootPath, FILE_SEP, dirName);

	int rc;
#ifdef WIN32
	rc = _stat(path, &tmpstat);
#else
	rc = stat(path, &tmpstat);
#endif
	if (rc == 0) {
		return CIV_SCEN_DIR_EXISTS;
	}

	c3files_CreateDirectory(path);

	strcat(path, FILE_SEP "packlist.txt");
	FILE *packlist = fopen(path, "w");
	Assert(packlist);
	if(!packlist)
		return CIV_SCEN_CANT_CREATE_FILE;

	fprintf(packlist, "%s\n", packName);
	fprintf(packlist, "%s\n", packDesc);
	fprintf(packlist, "0\n");

	fclose(packlist);

	ReloadData();

	return CIV_SCEN_OK;
}

CIV_SCEN_ERR CivScenarios::UpdatePacklist(ScenarioPack *pack)
{
	MBCHAR path[_MAX_PATH];
	sprintf(path, "%s%spacklist.txt", pack->m_path, FILE_SEP);

	FILE *packList = fopen(path, "w");

	Assert(packList);
	if(!packList) {
		return CIV_SCEN_CANT_CREATE_FILE;
	}

	fprintf(packList, "%s\n", pack->m_name);
	fprintf(packList, "%s\n", pack->m_description);
	fprintf(packList, "%d\n", pack->m_numScenarios);

	fclose(packList);

	return CIV_SCEN_OK;
}

CIV_SCEN_ERR CivScenarios::MakeNewScenario(ScenarioPack *pack, MBCHAR *scenName, MBCHAR *scenDesc)
{
#ifdef WIN32
	struct _stat		tmpstat;
#else
	struct stat		tmpstat;
#endif

	MBCHAR scenPath[_MAX_PATH];
	sprintf(scenPath, "%s%sscen%04d", pack->m_path, FILE_SEP, pack->m_numScenarios);

	int rc;
#ifdef WIN32
	rc = _stat(scenPath, &tmpstat);
#else
	rc = stat(scenPath, &tmpstat);
#endif
	if (rc == 0) {
		return CIV_SCEN_DIR_EXISTS;
	}

	c3files_CreateDirectory(scenPath);

	MBCHAR descPath[_MAX_PATH];
	sprintf(descPath, "%s%sscenario.txt", scenPath, FILE_SEP);
	FILE *scenFile = fopen(descPath, "w");
	Assert(scenFile);
	if(!scenFile)
		return CIV_SCEN_CANT_CREATE_FILE;

	fprintf(scenFile, "%s\n", scenName);
	fprintf(scenFile, "%s\n", scenDesc);
	fclose(scenFile);

	MBCHAR dataPath[_MAX_PATH];
	sprintf(dataPath, "%s%sdefault", scenPath, FILE_SEP);
	c3files_CreateDirectory(dataPath);

	strcat(dataPath, FILE_SEP "gamedata");
	c3files_CreateDirectory(dataPath);

	MBCHAR filePath[_MAX_PATH];
	sprintf(filePath, "%s%sscenario.slc", dataPath, FILE_SEP);

	FILE *script = fopen(filePath, "w");
	Assert(script);
	if(!script)
		return CIV_SCEN_CANT_CREATE_FILE;

	fprintf(script, "// Scenario script for %s\n", scenName);
	fclose(script);

	pack->m_numScenarios++;
	UpdatePacklist(pack);

	ReloadData();

	return CIV_SCEN_OK;
}
