//----------------------------------------------------------------------------
//
// Project      : Call To Power 2
// File type    : C++ source
// Description  : Handling of user preferences.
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
// - _DEBUG
//
//----------------------------------------------------------------------------
//
// Modifications from the original Activision code:
//
// - You need two changes here for a profile option
//
// - Option added to enable viewing info on actions that are too expensive.
// - Option added to close a messagebox automatically on eyepoint clicking.
// - Option added to choose a color set.
// - Option added to select which order buttons are displayed for an army.
// - Option added to select message adding style (top or bottom).
// - Option added to include multiple data directories.
// - Replaced old civilisation database by new one. (Aug 20th 2005 Martin Gühmann)
// - Initialized local variables. (Sep 9th 2005 Martin Gühmann)
// - Option added to select whether an army is selected or a city is selected,
//   if both options are available. (Oct 8th 2005 Martin Gühmann)
// - DebugSlic and GoodAnim are now part of the advance options. (Oct 16th 2005 Martin Gühmann)
// - Added option to avoid an end turn if there are cities with empty build
//   queues. (Oct. 22nd 2005 Martin Gühmann)
// - Added option to allow end turn if the game runs in the background,
//   useful for automatic AI testing. (Oct. 22nd 2005 Martin Gühmann)
// - Options CityClick, EndTurnWithEmptyBuildQueues and RunInBackground
//   removed from advance options since they do not work. (May 21st 2006 Martin Gühmann)
// - Made automatic treaty ending an option.
// - Option added to select between square and smooth borders. (Feb 4th 2007 Martin Gühmann)
// - Added additional options, most to be implemented later
// - Implemented NRG - option to ccalculate energy ratio affecting production and demand
// - Added DebugAI option
// - Made the upgrade option show up in the debug version. (19-May-2007 Martin Gühmann)
// - Added debug pathing option for the city astar. (17-Jan-2008 Martin Gühmann)
// - Added a new combat option (28-Feb-2009 Maq)
// - Added a no goody huts option (20-Mar-2009 Maq)
// - Added random map settings option. (5-Apr-2009 Maq)
// - Cleaned up advanced options window by removing options already present
//	 in other windows. (10-Apr-2009 Maq)
// - Added start and end age options. (11-Apr-2009 Maq)
// - Added show city production under name option. (15-Apr-2009 Maq)
// - Added show political map button options. (6-Jul-2009 EPW)
// - Removed the AI specific rules from profile, since they already exist in
//   difficultyDB. (25-Jul-2009 Maq)
// -Added display capital stull (5-Jan-10 EPW)
// -Added display relations options (7-Jan-10 EPW)
//----------------------------------------------------------------------------

#include "c3.h"
#include "profileDB.h"

#include <cerrno>
#include <climits>

#include "AgeRecord.h"
#include "AgreementData.h"      // k_EXPIRATION_NEVER
#include "Civilisation.h"
#include "colorset.h"
#include "CivPaths.h"           // g_civPaths
#include "Diffcly.h"
#include "DifficultyRecord.h"   // g_theDifficultyDB
#include "Diplomacy_Log.h"
#include "GameSettings.h"       // g_theGameSettings
#include "Globals.h"
#include "player.h"             // g_player
#include "RiskRecord.h"
#include "soundmanager.h"       // g_soundManager
#include "StrDB.h"              // g_theStringDB
#include "Token.h"

extern Diplomacy_Log *      g_theDiplomacyLog;

namespace
{
// Keep the fallback settings in sync with default/gamedata/profile.txt.
sint32 const                AUDIO_VOLUME_DEFAULT        = 5;
sint32 const                PLAYER_COUNT_DEFAULT        = 6;
sint32 const                CIV_INDEX_DEFAULT           = 16;
sint32 const                SLIDER_MIDDLE               = 5;

const char *const DEFAULT_MAP_PLUGINS[k_NUM_MAP_PASSES] =
{
    R"(dll\\map\\geometric.dll)",
    R"(dll\\map\\crater.dll)",
    R"(dll\\map\\plasma2.dll)",
    R"(dll\\map\\plasma2.dll)"
};

sint32 const                USE_UNKNOWN                 = 0;
}

ProfileDB::ProfileDB()
:
    m_nPlayers                          (PLAYER_COUNT_DEFAULT),
    m_ai_on                             (TRUE),
    m_use_nice_start                    (TRUE),
    m_use_map_plugin                    (TRUE),
    m_use_ipx                           (FALSE),
    m_setupRadius                       (0),
    m_powerPoints                       (0),
    m_difficulty                        (2),
    m_risklevel                         (1),
    m_genocide                          (FALSE),
    m_trade                             (FALSE),
    m_simplecombat                      (FALSE),
    m_pollution                         (TRUE),
    m_lineofsight                       (FALSE),
    m_unitAnim                          (TRUE),
    m_goodAnim                          (FALSE),
    m_tradeAnim                         (TRUE),
    m_waterAnim                         (TRUE),
    m_libraryAnim                       (FALSE),
    m_wonderMovies                      (TRUE),
    m_bounceMessage                     (FALSE),
    m_messageAdvice                     (TRUE),
    m_tutorialAdvice                    (FALSE),
    m_enemyMoves                        (TRUE),
    m_revoltWarning                     (TRUE),
    m_enemyIntrude                      (TRUE),
    m_unitLostWarning                   (TRUE),
    m_tradeLostWarning                  (TRUE),
    m_cityLostWarning                   (TRUE),
    m_autocenter                        (TRUE),
    m_fullScreenMovies                  (TRUE),
    m_showCityInfluence                 (TRUE),
    m_showMapEdge                       (FALSE),
    m_invulnerableTrade                 (FALSE),
    m_fogOfWar                          (FALSE),
    m_startType                         (FALSE),
    m_autoSave                          (TRUE),
    m_playerNumber                      (1),
    m_civIndex                          (CIV_INDEX_DEFAULT),
    m_gender                            (GENDER_MALE),
    m_isSaved                           (FALSE),
    m_isScenario                        (FALSE),
    m_noHumansOnHost                    (FALSE),
    m_logPlayerStats                    (FALSE),
    m_sfxVolume                         (AUDIO_VOLUME_DEFAULT),
    m_voiceVolume                       (AUDIO_VOLUME_DEFAULT),
    m_musicVolume                       (7),
    m_xWrap                             (TRUE),
    m_yWrap                             (FALSE),
    m_autoGroup                         (FALSE),
    m_autoDeselect                      (TRUE),
    m_autoSelectNext                    (TRUE),
    m_autoSelectFirstUnit               (TRUE),
    m_autoTurnCycle                     (TRUE),
    m_combatLog                         (FALSE),
    m_useLeftClick                      (TRUE),
    m_showZoomedCombat                  (TRUE),
    m_useFingerprinting                 (FALSE),
    m_useRedbookAudio                   (TRUE),
    m_requireCD                         (FALSE),
    m_protected                         (FALSE),
	m_tryWindowsResolution              (FALSE),
#ifdef __AUI_USE_SDL__
	m_useDirectXBlitter                 (FALSE),
#else
	m_useDirectXBlitter                 (TRUE),
#endif
    m_screenResWidth                    (1024),
    m_screenResHeight                   (768),
    m_zoomedCombatAlways                (FALSE),
    m_attackEveryone                    (FALSE),
    m_nonRandomCivs                     (FALSE),
    m_autoEndMultiple                   (TRUE),
    m_wetdry                            (SLIDER_MIDDLE),
    m_warmcold                          (SLIDER_MIDDLE),
    m_oceanland                         (3),
    m_islandcontinent                   (SLIDER_MIDDLE),
    m_homodiverse                       (8),
    m_goodcount                         (SLIDER_MIDDLE),
    m_throneRoom                        (TRUE),
    m_max_players                       (0),
    m_mapSize                           (MAPSIZE_MEDIUM),
    m_alienEndGame                      (TRUE),
    m_allow_ai_settle_move_cheat        (FALSE),
    m_unitCompleteMessages              (TRUE),
    m_nonContinuousUnitCompleteMessages (TRUE),
    m_debugSlic                         (TRUE),
    m_debugSlicEvents                   (FALSE),
    m_dontKillMessages                  (FALSE),
    m_aiPopCheat                        (TRUE),
    m_showCityNameAlpha                 (pixelutils_OPAQUE),
    m_showArmyNames                     (FALSE),
    m_showTradeRoutes                   (TRUE),
    m_unitSpeed                         (1),
    m_mouseSpeed                        (SLIDER_MIDDLE),
    m_leftHandedMouse                   (FALSE),
    m_cityBuiltMessage                  (TRUE),
    m_useAttackMessages                 (FALSE),
    m_useOldRegisterClick               (FALSE),
    m_useCTP2Mode                       (TRUE),
    m_is_diplomacy_log_on               (FALSE),
    m_cheat_age                         (0),
    m_autoSwitchTabs                    (TRUE),
    m_showPoliticalBorders              (TRUE),
    m_moveHoldTime                      (500),
    m_battleSpeed                       (SLIDER_MIDDLE),
    m_showEnemyHealth                   (TRUE),
    m_scrollDelay                       (0),
    m_edgeScroll                        (TRUE),
    m_wasdScroll                        (FALSE),
    m_dragScroll                        (TRUE),
    m_wheelZoom                         (FALSE),
    m_rightClickMove                    (FALSE),
    m_continentsMap                     (FALSE),
    m_showTileYields                    (FALSE),
    m_spreadStarts                      (FALSE),
    m_fairStarts                        (FALSE),
    m_mapFullResolution                 (FALSE),
    m_mouseScrollIntervalMs             (k_DEFAULT_MOUSE_SCROLL_INTERVAL_MS),
    m_keyboardScrollSteps              (k_DEFAULT_KEYBOARD_SCROLL_STEPS),
    m_recordReplay                      (FALSE),
    m_autoRenameCities                  (FALSE),
    m_autoOpenCityWindow                (TRUE),
    m_endTurnSound                      (TRUE),
    m_rightClickClose                   (TRUE),
    m_enableLogs                        (TRUE),
    m_displayUnits                      (TRUE),
    m_displayCities                     (TRUE),
    m_displayBorders                    (TRUE),
    m_displayFilter                     (TRUE),
    m_displayTrade                      (TRUE),
    m_displayTerrain                    (TRUE),
	m_displayPolitical                  (FALSE),
	m_displayCapitols                   (FALSE),
	m_displayRelations                  (FALSE),
    m_forest                            (USE_UNKNOWN),
    m_grass                             (USE_UNKNOWN),
    m_plains                            (USE_UNKNOWN),
    m_desert                            (USE_UNKNOWN),
    m_whitePercent                      (USE_UNKNOWN),
    m_brownPercent                      (USE_UNKNOWN),
    m_temperatureRangeAdjust            (USE_UNKNOWN),
    m_land                              (USE_UNKNOWN),
    m_continent                         (USE_UNKNOWN),
    m_homogenous                        (USE_UNKNOWN),
    m_richness                          (USE_UNKNOWN),
    m_closeEyepoint                     (FALSE),
    m_colorSet                          (0),
    m_showExpensive                     (FALSE),
    m_showOrderUnion                    (FALSE),
    m_recentAtTop                       (FALSE),
    m_cityClick                         (FALSE),
    m_endTurnWithEmptyBuildQueues       (FALSE),
    m_runInBackground                   (FALSE),
    m_autoExpireTreatyTurn              (k_EXPIRATION_NEVER),
    m_cityCaptureOptions                (FALSE),
    m_upgrade                           (FALSE),
    m_smoothBorders                     (FALSE),
    m_CivFlags                          (TRUE),
    m_AICityDefenderBonus               (FALSE),
    m_BarbarianCities                   (FALSE),
    m_SectarianHappiness                (FALSE),
    m_RevoltCasualties                  (FALSE),
    m_RevoltInsurgents                  (FALSE),
    m_BarbarianCamps                    (FALSE),
    m_BarbarianSpawnsBarbarian          (FALSE),
    m_AINoSinking                       (FALSE),
    m_GoldPerUnitSupport                (FALSE),
    m_GoldPerCity                       (FALSE),
    m_AIMilitiaUnit                     (FALSE),
    m_OneCityChallenge                  (FALSE),
    m_NRG                               (FALSE),
    m_debugai                           (FALSE),
    m_ruin                              (FALSE),
    m_NoCityLimit                       (FALSE),
    m_DebugCityAstar                    (FALSE),
    m_newcombat                         (TRUE),
    m_noGoodyHuts                       (FALSE),
    m_randomCustomMap                   (FALSE),
    m_spStartingAge                     (0),
    m_spEndingAge                       (-1),
    m_showCityProduction                (TRUE),
    m_windowedMode                      (FALSE),
    m_sleepingUnitsBoard                (FALSE),
    m_playIntroMovie                    (TRUE),
    // Add above this line new profile options
    m_vars                              (new PointerList<ProfileVar>),
    m_loadedFromTutorial                (FALSE),
    m_dontSave                          (FALSE),
    m_loadingProfile                    (false)
{
	for (size_t player = 0; player < k_MAX_PLAYERS; ++player)
	{
		m_ai_personality[player][0] = 0;
	}

	m_gameName[0]           = 0;
	m_leaderName[0]         = 0;
	m_civName[0]            = 0;
	m_saveNote[0]           = 0;
	m_ruleSets[0]           = 0;
	m_gameWatchDirectory[0] = 0;
	m_LanguageDirectory[0]  = 0;

	for (size_t map_pass = 0; map_pass < k_NUM_MAP_PASSES; ++map_pass)
	{
		strcpy(m_map_plugin_name[map_pass], DEFAULT_MAP_PLUGINS[map_pass]);
		m_map_settings[map_pass] = NULL;
	}

#if defined(_DEBUG)
	const bool isDebug = true;
#else
	const bool isDebug = false;
#endif

	Var("NumPlayers"                 , PV_NUM   , &m_nPlayers                   , NULL, false);
	Var("AiOn"                       , PV_BOOL  , &m_ai_on                      , NULL, false);
	Var("UseNiceStart"               , PV_BOOL  , &m_use_nice_start             , NULL, false);
	Var("UseMapPlugin"               , PV_BOOL  , &m_use_map_plugin             , NULL, false);

	Var("Difficulty"                 , PV_NUM   , &m_difficulty                 , NULL, false);
	Var("RiskLevel"                  , PV_NUM   , &m_risklevel                  , NULL, false);

	Var("Pollution"                  , PV_BOOL  , &m_pollution                  , NULL, false);
	Var("UnitAnim"                   , PV_BOOL  , &m_unitAnim                   , NULL, false);

	Var("GoodAnim"                   , PV_BOOL  , &m_goodAnim                   , NULL, false);
	Var("TradeAnim"                  , PV_BOOL  , &m_tradeAnim                  , NULL, false);
	Var("WaterAnim"                  , PV_BOOL  , &m_waterAnim                  , NULL, false);
	Var("LibraryAnim"                , PV_BOOL  , &m_libraryAnim                , NULL, false);
	Var("WonderMovies"               , PV_BOOL  , &m_wonderMovies               , NULL, false);
	Var("BounceMessage"              , PV_BOOL  , &m_bounceMessage              , NULL, false);
	Var("MessageAdvice"              , PV_BOOL  , &m_messageAdvice              , NULL, false);
	Var("TutorialAdvice"             , PV_BOOL  , &m_tutorialAdvice             , NULL, false);
	Var("EnemyMoves"                 , PV_BOOL  , &m_enemyMoves                 , NULL, false);
	Var("RevoltWarning"              , PV_BOOL  , &m_revoltWarning              , NULL, false);
	Var("EnemyIntrude"               , PV_BOOL  , &m_enemyIntrude               , NULL, false);
	Var("UnitLostWarning"            , PV_BOOL  , &m_unitLostWarning            , NULL, false);
	Var("TradeLostWarning"           , PV_BOOL  , &m_tradeLostWarning           , NULL, false);
	Var("CityLostWarning"            , PV_BOOL  , &m_cityLostWarning            , NULL, false);
	Var("AutoCenter"                 , PV_BOOL  , &m_autocenter                 , NULL, false);
	Var("FullScreenMovies"           , PV_BOOL  , &m_fullScreenMovies           , NULL, false);
	Var("AutoSave"                   , PV_BOOL  , &m_autoSave                   , NULL, false);
	Var("PlayerNumber"               , PV_NUM   , (sint32 *)&m_playerNumber     , NULL, false);

	Var("CivIndex"                   , PV_NUM   , (sint32 *)&m_civIndex         , NULL, false);

	StringVar("GameName", m_gameName);
	StringVar("LeaderName", m_leaderName);
	StringVar("LanguageDirectory", m_LanguageDirectory);
	StringVar("CivName", m_civName);
	StringVar("SaveNote", m_saveNote);
	Var("Gender"                     , PV_NUM   , (sint32 *)&m_gender           , NULL, false);

	Var("NoHumansOnHost"             , PV_BOOL  , &m_noHumansOnHost             , NULL, false);
	Var("LogPlayerStats"             , PV_BOOL  , &m_logPlayerStats             , NULL, false);

	Var("SfxVolume"                  , PV_NUM   , &m_sfxVolume                  , NULL, false);
	Var("VoiceVolume"                , PV_NUM   , &m_voiceVolume                , NULL, false);
	Var("MusicVolume"                , PV_NUM   , &m_musicVolume                , NULL, false);

	Var("XWrap"                      , PV_BOOL  , &m_xWrap                      , NULL, false);
	Var("YWrap"                      , PV_BOOL  , &m_yWrap                      , NULL, false);
	Var("AutoGroup"                  , PV_BOOL  , &m_autoGroup                  , NULL, false);
	Var("AutoDeselect"               , PV_BOOL  , &m_autoDeselect               , NULL);
	Var("AutoSelectNext"             , PV_BOOL  , &m_autoSelectNext             , NULL);
	Var("AutoSelectFirstUnit"        , PV_BOOL  , &m_autoSelectFirstUnit        , NULL);
	Var("AutoTurnCycle"              , PV_BOOL  , &m_autoTurnCycle              , NULL);
	Var("CombatLog"                  , PV_BOOL  , &m_combatLog                  , NULL, false);

	Var("UseLeftClick"               , PV_BOOL  , &m_useLeftClick               , NULL, false);
	Var("ShowZoomedCombat"           , PV_BOOL  , &m_showZoomedCombat           , NULL, false);
	Var("UseFingerPrinting"          , PV_BOOL  , &m_useFingerprinting          , NULL, false);
	Var("UseRedbookAudio"            , PV_BOOL  , &m_useRedbookAudio            , NULL, false);
	Var("RequireCD"                  , PV_BOOL  , &m_requireCD                  , NULL, false);
	Var("Prophylaxis"                , PV_BOOL  , &m_protected                  , NULL, false);
	Var("TryWindowsResolution"       , PV_BOOL  , &m_tryWindowsResolution       , NULL, false);
	Var("UseDirectXBlitter"          , PV_BOOL  , &m_useDirectXBlitter          , NULL, false);
	Var("ScreenResWidth"             , PV_NUM   , &m_screenResWidth             , NULL, false);
	Var("ScreenResHeight"            , PV_NUM   , &m_screenResHeight            , NULL, false);

	Var("ZoomedCombatAlways"         , PV_BOOL  , &m_zoomedCombatAlways         , NULL, false);
	Var("AttackEveryone"             , PV_BOOL  , &m_attackEveryone             , NULL, false);
	Var("NonRandomCivs"              , PV_BOOL  , &m_nonRandomCivs              , NULL, false);
	StringVar("GameWatchDirectory", m_gameWatchDirectory);
	Var("AutoEndMultiple"            , PV_BOOL  , &m_autoEndMultiple            , NULL);

	Var("WetDry"                     , PV_NUM   , &m_wetdry                     , NULL, false);
	Var("WarmCold"                   , PV_NUM   , &m_warmcold                   , NULL, false);
	Var("OceanLand"                  , PV_NUM   , &m_oceanland                  , NULL, false);
	Var("IslandContinent"            , PV_NUM   , &m_islandcontinent            , NULL, false);
	Var("HomoDiverse"                , PV_NUM   , &m_homodiverse                , NULL, false);
	Var("GoodCount"                  , PV_NUM   , &m_goodcount                  , NULL, false);

	Var("ThroneRoom"                 , PV_BOOL  , &m_throneRoom                 , NULL, false);
	Var("MaxPlayers"                 , PV_NUM   , &m_max_players                , NULL, false);
	Var("MapSize"                    , PV_NUM   , (sint32 *)&m_mapSize          , NULL, false);

	Var("AlienEndGame"               , PV_BOOL  , &m_alienEndGame               , NULL, false);
	Var("Genocide"                   , PV_BOOL  , &m_genocide                   , NULL, false);
	Var("UnitCompleteMessages"       , PV_BOOL  , &m_unitCompleteMessages       , NULL);
	Var("NonContinuousUnitCompleteMessages", PV_BOOL  , &m_nonContinuousUnitCompleteMessages, NULL);
	Var("DebugSlic"                  , PV_BOOL  , &m_debugSlic                  , NULL);
	Var("DebugSlicEvents"            , PV_BOOL  , &m_debugSlicEvents            , NULL);
	Var("DiplomacyLog"               , PV_BOOL  , &m_is_diplomacy_log_on        , NULL, false);
	Var("CheatAge"                   , PV_NUM   , &m_cheat_age                  , NULL, false);
	Var("DontKillMessages"           , PV_BOOL  , &m_dontKillMessages           , NULL, false);
	Var("AIPopCheat"                 , PV_BOOL  , &m_aiPopCheat                 , NULL, false);
	// Note: ShowCityNames is kept for backward compatibility (and may be deprecated in the future)
	// Note: order is important ShowCityNameAlpha should be defined AFTER ShowCityName
	Var("ShowCityNames"              , PV_BOOL  , &m_showCityNameAlpha          , NULL, false);
	Var("ShowCityNameAlpha"          , PV_NUM   , &m_showCityNameAlpha          , NULL, false);
	Var("ShowArmyNames"              , PV_BOOL  , &m_showArmyNames              , NULL, false);
	Var("ShowTradeRoutes"            , PV_BOOL  , &m_showTradeRoutes            , NULL, false);

	Var("UnitSpeed"                  , PV_NUM   , &m_unitSpeed                  , NULL, false);
	Var("MouseSpeed"                 , PV_NUM   , &m_mouseSpeed                 , NULL, false);
	Var("LeftHandedMouse"            , PV_BOOL  , &m_leftHandedMouse            , NULL);

	Var("CityBuiltMessage"           , PV_BOOL  , &m_cityBuiltMessage           , NULL, false);
	Var("UseAttackMessages"          , PV_BOOL  , &m_useAttackMessages          , NULL, false);

	StringVar("MapPlugin0", m_map_plugin_name[0]);
	StringVar("MapPlugin1", m_map_plugin_name[1]);
	StringVar("MapPlugin2", m_map_plugin_name[2]);
	StringVar("MapPlugin3", m_map_plugin_name[3]);

	Var("OldRegisterClick"           , PV_BOOL  , &m_useOldRegisterClick        , NULL, false);
	Var("CTP2Mode"                   , PV_BOOL  , &m_useCTP2Mode                , NULL, false);
	Var("MoveHoldTime"               , PV_NUM   , &m_moveHoldTime               , NULL, false);

	Var("BattleSpeed"                , PV_NUM   , &m_battleSpeed                , NULL);

	Var("ScrollDelay"                , PV_NUM   , &m_scrollDelay                , NULL);
	Var("EdgeScroll"                 , PV_BOOL  , &m_edgeScroll                 , NULL);
	Var("WASDScroll"                 , PV_BOOL  , &m_wasdScroll                 , NULL);
	Var("DragScroll"                 , PV_BOOL  , &m_dragScroll                 , NULL);
	Var("WheelZoom"                  , PV_BOOL  , &m_wheelZoom                  , NULL);
	Var("RightClickMove"             , PV_BOOL  , &m_rightClickMove             , NULL);
	Var("ContinentsMap"              , PV_BOOL  , &m_continentsMap              , NULL);
	Var("ShowTileYields"             , PV_BOOL  , &m_showTileYields             , NULL);
	Var("SpreadStarts"               , PV_BOOL  , &m_spreadStarts               , NULL);
	Var("FairStarts"                 , PV_BOOL  , &m_fairStarts                 , NULL);
	Var("MapFullResolution"          , PV_BOOL  , &m_mapFullResolution          , NULL);
	Var("MouseScrollIntervalMs"      , PV_NUM   , &m_mouseScrollIntervalMs      , NULL, false);
	Var("KeyboardScrollSteps"        , PV_NUM   , &m_keyboardScrollSteps        , NULL, false);
	Var("RecordReplay"               , PV_BOOL  , &m_recordReplay               , NULL);

	Var("AutoSwitchTabs"             , PV_BOOL  , &m_autoSwitchTabs             , NULL);
	Var("AutoRenameCities"           , PV_BOOL  , &m_autoRenameCities           , NULL, false);
	Var("AutoOpenCityWindow"         , PV_BOOL  , &m_autoOpenCityWindow         , NULL);

	Var("ShowEnemyHealth"            , PV_BOOL  , &m_showEnemyHealth            , NULL, false);

	Var("ShowCityInfluence"          , PV_BOOL  , &m_showCityInfluence          , NULL, false);
	Var("ShowPoliticalBorders"       , PV_BOOL  , &m_showPoliticalBorders       , NULL, false);
	Var("ShowMapEdge"                , PV_BOOL  , &m_showMapEdge                , NULL, false);

	Var("GoodRichness"               , PV_NUM   , &m_richness                   , NULL, false);
	Var("EndTurnSound"               , PV_BOOL  , &m_endTurnSound               , NULL);
	Var("RightClickClose"            , PV_BOOL  , &m_rightClickClose            , NULL);
	Var("EnableLogs"                 , PV_BOOL  , &m_enableLogs                 , NULL, false);
	Var("DisplayUnits"               , PV_BOOL  , &m_displayUnits               , NULL, false);
	Var("DisplayCities"              , PV_BOOL  , &m_displayCities              , NULL, false);
	Var("DisplayBorders"             , PV_BOOL  , &m_displayBorders             , NULL, false);
	Var("DisplayFilter"              , PV_BOOL  , &m_displayFilter              , NULL, false);
	Var("DisplayTrade"               , PV_BOOL  , &m_displayTrade               , NULL, false);
	Var("DisplayTerrain"             , PV_BOOL  , &m_displayTerrain             , NULL, false);
	Var("DisplayPolitical"           , PV_BOOL  , &m_displayPolitical           , NULL, false);
	Var("DisplayCapitols"            , PV_BOOL  , &m_displayCapitols            , NULL, false);
	Var("DisplayRelations"           , PV_BOOL  , &m_displayRelations           , NULL, false);
	Var("CloseOnEyepoint"            , PV_BOOL  , &m_closeEyepoint              , NULL);
	Var("ShowExpensive"              , PV_BOOL  , &m_showExpensive              , NULL);
	Var("ColorSet"                   , PV_NUM   , &m_colorSet                   , NULL, false);
	Var("ShowOrderUnion"             , PV_BOOL  , &m_showOrderUnion             , NULL);
	Var("RecentAtTop"                , PV_BOOL  , &m_recentAtTop                , NULL);
	StringVar("RuleSets", m_ruleSets);
	Var("CityClick"                  , PV_BOOL  , &m_cityClick                  , NULL, false);
	Var("EndTurnWithEmptyBuildQueues", PV_BOOL  , &m_endTurnWithEmptyBuildQueues, NULL, false);
	Var("RunInBackground"            , PV_BOOL  , &m_runInBackground            , NULL);
	Var("AutoExpireTreatyBase"       , PV_NUM   , &m_autoExpireTreatyTurn       , NULL, false);   //
	Var("CityCaptureOptions"         , PV_BOOL  , &m_cityCaptureOptions         , NULL, false);   //
	/// @todo Move this to the scenario editor
	Var("Upgrade"                    , PV_BOOL  , &m_upgrade                    , NULL, isDebug); //
	Var("SmoothBorders"              , PV_BOOL  , &m_smoothBorders              , NULL, false);
	// emod new profile flags // Please make sure that only those show up which are used.
	Var("CivFlags"                   , PV_BOOL  , &m_CivFlags                   , NULL, false);
	Var("AICityDefenderBonus"        , PV_BOOL  , &m_AICityDefenderBonus        , NULL, false);   //
	Var("BarbarianCities"            , PV_BOOL  , &m_BarbarianCities            , NULL, false);   //
	Var("SectarianHappiness"         , PV_BOOL  , &m_SectarianHappiness         , NULL, false);   //
	Var("RevoltCasualties"           , PV_BOOL  , &m_RevoltCasualties           , NULL, false);   //
	Var("RevoltInsurgents"           , PV_BOOL  , &m_RevoltInsurgents           , NULL, false);   //
	Var("BarbarianCamps"             , PV_BOOL  , &m_BarbarianCamps	            , NULL, false);   //
	Var("BarbarianSpawnsBarbarian"   , PV_BOOL  , &m_BarbarianSpawnsBarbarian   , NULL, false);   //
	Var("AINoSinking"                , PV_BOOL  , &m_AINoSinking                , NULL, false);   //
	Var("GoldPerUnitSupport"         , PV_BOOL  , &m_GoldPerUnitSupport         , NULL, false);   //
	Var("GoldPerCity"                , PV_BOOL  , &m_GoldPerCity                , NULL, false);   //
	Var("AIMilitiaUnit"              , PV_BOOL  , &m_AIMilitiaUnit              , NULL, false);   //
	Var("OneCityChallenge"           , PV_BOOL  , &m_OneCityChallenge           , NULL, false);   //
	Var("EnergySupply&DemandRatio"   , PV_BOOL  , &m_NRG                        , NULL, false);   //
	Var("ShowDebugAI"                , PV_BOOL  , &m_debugai                    , NULL, isDebug);
	Var("CitiesLeaveRuins"           , PV_BOOL  , &m_ruin                       , NULL, false);   //
	Var("NoCityLimit"                , PV_BOOL  , &m_NoCityLimit                , NULL, false);   //
	Var("DebugCityAstar"             , PV_BOOL  , &m_DebugCityAstar             , NULL);
	Var("NewCombat"                  , PV_BOOL  , &m_newcombat                  , NULL, false);
	Var("NoGoodyHuts"                , PV_BOOL  , &m_noGoodyHuts                , NULL, false);
	Var("RandomCustomMap"            , PV_BOOL  , &m_randomCustomMap            , NULL, false);
	Var("SPStartingAge"              , PV_NUM   , &m_spStartingAge              , NULL, false);
	Var("SPEndingAge"                , PV_NUM   , &m_spEndingAge                , NULL, false);
	Var("ShowCityProduction"         , PV_BOOL  , &m_showCityProduction         , NULL, false);

#ifdef __AUI_USE_SDL__
	// Only show with SDL, otherwise unknown how to do window mode
	Var("WindowedMode"               , PV_BOOL  , &m_windowedMode               , NULL);
#else
	Var("WindowedMode"               , PV_BOOL  , &m_windowedMode               , NULL, false);
#endif

	Var("SleepingUnitsBoard"          , PV_BOOL  , &m_sleepingUnitsBoard         , NULL);
	// Play the intro movie at startup (the nointromovie command line option
	// skips it too)
	Var("PlayIntroMovie"             , PV_BOOL  , &m_playIntroMovie             , NULL);
}

void ProfileDB::DefaultSettings(void)
{
	StringId    leaderNameId = g_theCivilisationDB->Get(m_civIndex)->GetLeaderNameMale();
	StringId    civNameId = g_theCivilisationDB->Get(m_civIndex)->GetPluralCivName();

	strcpy(m_leaderName, g_theStringDB->GetNameStr(leaderNameId));
	strcpy(m_civName, g_theStringDB->GetNameStr(civNameId));
}

ProfileDB::~ProfileDB()
{
	Save();

	if (m_vars)
	{
		m_vars->DeleteAll();
		delete m_vars;
	}
}

BOOL ProfileDB::LoadProfile(const MBCHAR *path, bool allowMissing)
{
	if (!path)
		return FALSE;

	FILE *file = c3files_fopen(C3DIR_DIRECT, path, "r");
	if (!file)
		return allowMissing && errno == ENOENT;

	BOOL ok = Parse(file);
	fclose(file);
	return ok;
}

BOOL ProfileDB::Init(BOOL forTutorial)
{
	MBCHAR path[_MAX_PATH];
	if (forTutorial)
	{
		m_loadedFromTutorial = TRUE;
		sint32 const width = m_screenResWidth;
		sint32 const height = m_screenResHeight;
		BOOL ok = LoadProfile(g_civPaths->FindFile(C3DIR_GAMEDATA, "tut_profile.txt", path));
		m_screenResWidth = width;
		m_screenResHeight = height;
		return ok;
	}

	m_loadingProfile = true;
	// Start with constructor defaults, then apply game and player overrides.
	LoadProfile(g_civPaths->FindFile(C3DIR_GAMEDATA, "profile.txt", path, true));
	if (!LoadProfile(g_civPaths->FindFile(C3DIR_APPBASE, "userprofile.txt", path), true))
	{
		// A read error must not cause Save() or the destructor to overwrite the file.
		m_dontSave = TRUE;
	}
	return TRUE;
}

void ProfileDB::ApplyNumber(sint32 *target, sint32 value)
{
	// These indices depend on the ruleset. Keep both files' entries in order
	// until the databases are available, including repeated keys.
	if (target == &m_civIndex || target == &m_difficulty || target == &m_risklevel ||
	    target == &m_spStartingAge || target == &m_spEndingAge)
	{
		if (value < 0 && !(target == &m_spEndingAge && value == -1))
			return;
		if (m_loadingProfile)
		{
			m_pendingIndices.push_back({target, value});
			return;
		}

		sint32 const count = target == &m_civIndex   ? g_theCivilisationDB->NumRecords() :
		                     target == &m_difficulty ? g_theDifficultyDB->NumRecords() :
		                     target == &m_risklevel  ? g_theRiskDB->NumRecords() :
		                                               g_theAgeDB->NumRecords();
		if (value < count)
			*target = value;
		return;
	}

	// Check the bounds before assignment so a bad override retains the last
	// usable value. The display backend checks the available resolutions.
	sint32 lower = 0;
	sint32 upper = INT_MAX;
	const void *field = target; // Map size and gender are registered enum fields.
	if (field == &m_nPlayers)
	{
		lower = 2;
		upper = k_MAX_PLAYERS;
	}
	else if (field == &m_max_players)
		upper = k_MAX_PLAYERS; // 0 uses the initial player count
	else if (field == &m_playerNumber)
	{
		lower = 1;
		upper = k_MAX_PLAYERS - 1;
	}
	else if (field == &m_mapSize)
		upper = MAPSIZE_GIGANTIC;
	else if (field == &m_gender)
		upper = GENDER_MAX - 1;
	else if (field == &m_sfxVolume || field == &m_voiceVolume || field == &m_musicVolume ||
	         field == &m_wetdry || field == &m_warmcold || field == &m_oceanland ||
	         field == &m_islandcontinent || field == &m_homodiverse || field == &m_goodcount)
		upper = 10;
	else if (field == &m_screenResWidth || field == &m_screenResHeight || field == &m_mouseScrollIntervalMs)
		lower = 1;
	else if (field == &m_keyboardScrollSteps)
	{
		lower = 1;
		upper = k_MAX_KEYBOARD_SCROLL_STEPS;
	}
	else if (field == &m_cheat_age)
		upper = 5; // TurnCount debug presets
	else if (field == &m_showCityNameAlpha)
		upper = pixelutils_OPAQUE;
	else if (field == &m_unitSpeed)
		upper = 9;
	else if (field == &m_mouseSpeed)
		upper = 15;
	else if (field == &m_richness)
		upper = 100;
	else if (field == &m_colorSet)
		upper = k_MAX_COLOR_SET - 1;
	else if (field == &m_scrollDelay)
		upper = INT_MAX / 100; // Converted from tenths of a second to milliseconds
	else if (field == &m_autoExpireTreatyTurn)
		lower = k_EXPIRATION_NEVER;

	if (value >= lower && value <= upper)
		*target = value;
}

void ProfileDB::FinishLoading()
{
	if (!m_loadingProfile)
		return;

	// A mod can provide fewer entries than the built-in defaults expect.
	if (m_difficulty >= g_theDifficultyDB->NumRecords())
		m_difficulty = 0;
	if (m_risklevel >= g_theRiskDB->NumRecords())
		m_risklevel = 0;

	m_loadingProfile = false;
	for (const PendingIndex &index : m_pendingIndices)
		ApplyNumber(index.target, index.value);
	m_pendingIndices.clear();
	Save();
}

static char *TrimProfileField(char *s)
{
	while (isspace(static_cast<unsigned char>(*s)))
		++s;

	char *end = s + strlen(s);
	while (end > s && isspace(static_cast<unsigned char>(end[-1])))
		*--end = '\0';
	return s;
}

BOOL ProfileDB::Parse(FILE *file)
{
	char line[k_MAX_NAME_LEN + 64]; // Room for the key and '=' as well as the value.
	while (!feof(file) && !ferror(file))
	{
		// Consume a whole line even when it is too long or contains a stray NUL.
		size_t len = 0;
		int c;
		while ((c = fgetc(file)) != EOF && c != '\n')
		{
			if (len < sizeof(line))
				line[len++] = static_cast<char>(c);
		}
		if (len == sizeof(line) || memchr(line, '\0', len) || ferror(file))
			continue;
		line[len] = '\0';

		char *equals = strchr(line, '=');
		if (!equals)
			continue;

		*equals = '\0';
		const char *name = TrimProfileField(line);
		const char *value = TrimProfileField(equals + 1);

		// A bad setting leaves the previous value in place. Keep reading later lines.
		for (PointerList<ProfileVar>::Walker walk(m_vars); walk.IsValid(); walk.Next())
		{
			ProfileVar *var = walk.GetObj();
			if (stricmp(var->m_name, name) != 0)
				continue;

			switch (var->m_type)
			{
				case PV_BOOL:
					if (!stricmp(value, "yes") || !stricmp(value, "true") || !strcmp(value, "1"))
						*var->m_numValue = TRUE;
					else if (!stricmp(value, "no") || !stricmp(value, "false") || !strcmp(value, "0"))
						*var->m_numValue = FALSE;
					break;
				case PV_NUM:
				{
					char *end;
					errno = 0;
					long number = strtol(value, &end, 10);
					if (end != value && !*end && errno != ERANGE && number >= INT_MIN && number <= INT_MAX)
						ApplyNumber(var->m_numValue, static_cast<sint32>(number));
					break;
				}
				case PV_STRING:
					if (strlen(value) >= var->m_stringCapacity)
						break;
					// Only the optional map filter can be explicitly disabled.
					if (!strncmp(var->m_name, "MapPlugin", 9) &&
					    (!*value || (var->m_stringValue != m_map_plugin_name[1] && !stricmp(value, "none"))))
						break;
					strcpy(var->m_stringValue, value);
					break;
			}
			break;
		}
	}
	return !ferror(file);
}

void ProfileDB::SetTutorialAdvice( BOOL val )
{
	m_tutorialAdvice = val;
}

void ProfileDB::SetDiplmacyLog(BOOL b)
{
	if (b == static_cast<BOOL>(m_is_diplomacy_log_on))
	{
		// No action: keep current log status
	}
	else
	{
		delete g_theDiplomacyLog;
		g_theDiplomacyLog       = b ? new Diplomacy_Log : NULL;
		m_is_diplomacy_log_on   = b;
	}
}

void ProfileDB::SetGenocideRule(BOOL rule)
{
	m_genocide = rule;

	if(g_theGameSettings)
	{
		g_theGameSettings->SetGenocide(m_genocide);
	}
}

void ProfileDB::SetAlienEndGame(BOOL on)
{
	m_alienEndGame = on;

	if(g_theGameSettings)
	{
		g_theGameSettings->SetAlienEndGameOn(m_alienEndGame);
	}
}

void ProfileDB::SetPollutionRule( BOOL rule )
{
	m_pollution = rule;

	if (g_theGameSettings)
	{
		g_theGameSettings->SetPollution( m_pollution );
	}
}

void ProfileDB::SetCityCaptureOptions(BOOL on)
{
	m_cityCaptureOptions = on;

	if(g_theGameSettings)
	{
		g_theGameSettings->SetCityCaptureOptions(m_cityCaptureOptions);
	}
}

void ProfileDB::SetOneCity(BOOL on)
{
	m_OneCityChallenge = on;

	if(g_theGameSettings)
	{
		g_theGameSettings->SetOneCityChallenge(m_OneCityChallenge);
	}
}

void ProfileDB::SetRevoltInsurgents(BOOL on)
{
	m_RevoltInsurgents = on;

	if(g_theGameSettings)
	{
		g_theGameSettings->SetRevoltInsurgents(m_RevoltInsurgents);
	}
}

void ProfileDB::SetRevoltCasualties(BOOL on)
{
	m_RevoltCasualties = on;

	if(g_theGameSettings)
	{
		g_theGameSettings->SetRevoltCasualties(m_RevoltCasualties);
	}
}

void ProfileDB::SetBarbarianSpawnsBarbarian(BOOL on)
{
	m_BarbarianSpawnsBarbarian = on;

	if(g_theGameSettings)
	{
		g_theGameSettings->SetBarbarianSpawnsBarbarian(m_BarbarianSpawnsBarbarian);
	}
}

void ProfileDB::SetGoldPerUnitSupport(BOOL on)
{
	m_GoldPerUnitSupport = on;

	if(g_theGameSettings)
	{
		g_theGameSettings->SetGoldPerUnitSupport(m_GoldPerUnitSupport);
	}
}

void ProfileDB::SetGoldPerCity(BOOL on)
{
	m_GoldPerCity = on;

	if(g_theGameSettings)
	{
		g_theGameSettings->SetGoldPerCity(m_GoldPerCity);
	}
}

void ProfileDB::SetNoCityLimit(BOOL on)
{
	m_NoCityLimit = on;

	if(g_theGameSettings)
	{
		g_theGameSettings->SetNoCityLimit(m_NoCityLimit);
	}
}

void ProfileDB::SetUpgrade(BOOL on)
{
	m_upgrade = on;

	if(g_theGameSettings)
	{
		g_theGameSettings->SetUpgrade(m_upgrade);
	}
}

void ProfileDB::SetNewCombat(BOOL on)
{
	m_newcombat = on;

	if(g_theGameSettings)
	{
		g_theGameSettings->SetNewCombat(m_newcombat);
	}
}

void ProfileDB::SetSFXVolume(sint32 vol)
{
	m_sfxVolume = vol;
	if ( g_soundManager ) {
		g_soundManager->SetVolume( SOUNDTYPE_SFX, vol );
	}
}

void ProfileDB::SetVoiceVolume(sint32 vol)
{
	m_voiceVolume = vol;
	if ( g_soundManager ) {
		g_soundManager->SetVolume( SOUNDTYPE_VOICE, vol );
	}
}

void ProfileDB::SetMusicVolume(sint32 vol)
{
	m_musicVolume = vol;
	if ( g_soundManager ) {
		g_soundManager->SetVolume( SOUNDTYPE_MUSIC, vol );
	}
}

void ProfileDB::SetDifficulty(uint32 x)
{
	Assert((x>=0) && (x<7));
	if(x >= 0 && x < 7)
	{
		m_difficulty = x;
		if (g_player)
		{
			for (sint32 p = 0; p < k_MAX_PLAYERS; p++)
			{
				if (g_player[p])
				{
					delete g_player[p]->m_difficulty;
					g_player[p]->m_difficulty =
					    new Difficulty(x,
					                   p,
					                   !g_player[p]->IsRobot()
					                  );
				}
			}
		}
	}
}

void ProfileDB::Var(const char *name, PROF_VAR_TYPE type, sint32 *numValue,
                    char *stringValue, bool visible)
{
	m_vars->AddTail(new ProfileVar(name, type, numValue, stringValue, visible));
}

void ProfileDB::Save()
{
	if(m_loadedFromTutorial || m_dontSave || m_loadingProfile) {
		return;
	}

#ifdef __linux__
	// Resolve the existing spelling before "w" can create a second file.
	MBCHAR path[_MAX_PATH];
	if (!g_civPaths->FindFile(C3DIR_APPBASE, "userprofile.txt", path))
		return;
	FILE *file = c3files_fopen(C3DIR_DIRECT, CI_FixName(path), "w");
#else
	FILE *file = c3files_fopen(C3DIR_APPBASE, "userprofile.txt", "w");
#endif
	if(file) {
		PointerList<ProfileVar>::Walker walk(m_vars);
		while(walk.IsValid()) {
			ProfileVar *var = walk.GetObj();
			fprintf(file, "%s=", var->m_name);

			switch(var->m_type) {
				case PV_BOOL:
					if(*var->m_numValue) {
						fprintf(file, "Yes\n");
					} else {
						fprintf(file, "No\n");
					}
					break;
				case PV_NUM:
					fprintf(file, "%d\n", *var->m_numValue);
					break;
				case PV_STRING:
					fprintf(file, "%s\n", var->m_stringValue);
					break;
			}
			walk.Next();
		}
		fclose(file);
	}
}

sint32 ProfileDB::GetValueByName(const char * name) const
{
	for
	(
	    PointerList<ProfileVar>::Walker walk(m_vars);
	    walk.IsValid();
	    walk.Next()
	)
	{
		ProfileVar *    var = walk.GetObj();
		if (stricmp(var->m_name, name) == 0)
		{
			if (var->m_type == PV_BOOL || var->m_type == PV_NUM)
			{
				return *var->m_numValue;
			}
			else
			{
				// This function only works for boolean or integer values
				return 0;
			}
		}
	}

	return 0;
}

void ProfileDB::SetValueByName(const char *name, sint32 value)
{
	PointerList<ProfileVar>::Walker walk(m_vars);
	while(walk.IsValid()) {
		ProfileVar *var = walk.GetObj();
		if(stricmp(var->m_name, name) == 0) {
			if(var->m_type == PV_BOOL || var->m_type == PV_NUM) {
				*var->m_numValue = value;
				return;
			} else {
				return;
			}
		}
		walk.Next();
	}
}
