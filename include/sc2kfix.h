// sc2kfix include/sc2kfix.h: globals that need to be used elsewhere
// (c) 2025-2026 sc2kfix project (https://sc2kfix.net) - released under the MIT license

#pragma once

#include <windows.h>
#include <windowsx.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <vector>
#include <algorithm>
#include <random>
#include <fstream>

#define SC2KFIX_CORE

#define HOOKEXT extern "C" __declspec(dllexport)
#define HOOKEXT_CPP __declspec(dllexport)

//#define FMT_UNICODE 0
//#define FMT_HEADER_ONLY
//#include "../thirdparty/fmt/core.h"

#include <json.hpp>
#include <commctrl.h>
#include <sc2k/sc2k_resource.h>
#include <setting_schema.h>
#include <keybindings.h>
#include <frameworks/mfc3xhelp.h>
#include <frameworks/commonhelp.h>
#include <sc2k/sc2k_classes.h>
#include <sc2k/sc2k_1995.h>
#include <sc2k/sc2k_1996.h>
#include <sc2k/sc2k_newengine.h>
#include <sc2k/sc2k_demo.h>
#include <frameworks/bc45xhelp.h>
#include <music.h>
#include <scurk/scurk_classes.h>
#include <scurk/scurk_1996.h>
#include <scurk/scurk_primary.h>
#include <sound_engine.h>
#include <vt100.h>

// Turning this on enables every debugging option. You have been warned.
// #define DEBUGALL

// Turning this on forces the console to be enabled, as if -console was passed to SIMCITY.EXE.
// #define CONSOLE_ENABLED

#define VERSION_PROG_UNKNOWN  0
#define VERSION_SC2K_1996     1
#define VERSION_SC2K_1995     2
#define VERSION_SC2K_DEMO     3
#define VERSION_SCURK_PRIMARY 4
#define VERSION_SCURK_1996    5

#define SC2KFIX_MODE_UNKNOWN  0
#define SC2KFIX_MODE_SC2K     1
#define SC2KFIX_MODE_SC2KDEMO 2
#define SC2KFIX_MODE_SCURK    3

#define SC2KFIX_VERSION			"0.11c-dev"
#define SC2KFIX_VERSION_MAJOR	0
#define SC2KFIX_VERSION_MINOR	11
#define SC2KFIX_VERSION_PATCH	3
#define SC2KFIX_RELEASE_TAG		"r11c"
#define SC2KFIX_IS_DEV_BRANCH	true		

#define SC2KFIX_INIFILE		"sc2kfix.ini"
#define SC2KFIX_COREJSON	"settings.json"
#define SC2KFIX_MODSFOLDER	"mods"

#define UPDATE_STRING "A new version of sc2kfix is available for download from the GitHub releases page."

#ifdef __cplusplus
#include <sstream>
template <typename T> std::string to_string_precision(const T value, const int prec) {
	std::ostringstream out;
	out.precision(prec);
	out << std::fixed << value;
	return std::move(out).str();
}
#endif

#define countof(x) (sizeof(x)/sizeof(*(x)))
#define lengthof(s) (countof(s)-1)

#define SIZE_OFFSETOF(sz, ty, el) ((sz)&(((ty *)0)->el))

#define DWORD_OFFSETOF(ty, el) SIZE_OFFSETOF(DWORD, ty, el)
#define WORD_OFFSETOF(ty, el)  SIZE_OFFSETOF(WORD, ty, el)
#define BYTE_OFFSETOF(ty, el)  SIZE_OFFSETOF(BYTE, ty, el)

// Recompilation helpers - useful in various places - moved here
#define LAST_IND(x, type)	(sizeof(x) / sizeof(type) - 1)
#define HIGH_IND(x, type)	LAST_IND(x,type)
#define LOW_IND(x, type)	0
#define UBYTEn(x, n)		(*((uint8_t*)&(x)+n))
#define UWORDn(x, n)		(*((uint16_t*)&(x)+n))
#define UDWORDn(x, n)		(*((uint32_t*)&(x)+n))
#define SBYTEn(x, n)		(*((__int8*)&(x)+n))
#define SWORDn(x, n)		(*((__int16*)&(x)+n))
#define SDWORDn(x, n)		(*((__int32*)&(x)+n))

#define ULOBYTE(x)			UBYTEn(x,LOW_IND(x,uint8_t))
#define ULOWORD(x)			UWORDn(x,LOW_IND(x,uint16_t))
#define ULODWORD(x)			UDWORDn(x,LOW_IND(x,uint32_t))
#define UHIBYTE(x)			UBYTEn(x,HIGH_IND(x,uint8_t))
#define UHIWORD(x)			UWORDn(x,HIGH_IND(x,uint16_t))
#define UHIDWORD(x)			UDWORDn(x,HIGH_IND(x,uint32_t))
#define SLOBYTE(x)			SBYTEn(x,LOW_IND(x,__int8))
#define SLOWORD(x)			SWORDn(x,LOW_IND(x,__int16))
#define SLODWORD(x)			SDWORDn(x,LOW_IND(x,__int32))
#define SHIBYTE(x)			SBYTEn(x,HIGH_IND(x,__int8))
#define SHIWORD(x)			SWORDn(x,HIGH_IND(x,__int16))
#define SHIDWORD(x)			SDWORDn(x,HIGH_IND(x,__int32))

#define IFF_HEAD(a, b, c, d) ((DWORD)d << 24 | (DWORD)c << 16 | (DWORD)b << 8 | (DWORD)a)
#define DWORD_NTOHL_CHECK(x) (bBigEndian ? ntohl(x) : x)
#define DWORD_HTONL_CHECK(x) (bBigEndian ? htonl(x) : x)

#define RELATIVE_OFFSET(from, to) *(DWORD*)((DWORD)(from)) = (DWORD)(to) - (DWORD)(from) - 4;
#define NEWCALL(from, to) *(BYTE*)(from) = 0xE8; RELATIVE_OFFSET((DWORD)(from)+1, to)
#define NEWJMP(from, to) *(BYTE*)(from) = 0xE9; RELATIVE_OFFSET((DWORD)(from)+1, to)
#define NEWJB(from, to) *(BYTE*)(from) = 0x0F; *(BYTE*)((DWORD)(from)+1) = 0x82; RELATIVE_OFFSET((DWORD)(from)+2, to)
#define NEWJNB(from, to) *(BYTE*)(from) = 0x0F; *(BYTE*)((DWORD)(from)+1) = 0x83; RELATIVE_OFFSET((DWORD)(from)+2, to)
#define NEWJZ(from, to) *(BYTE*)(from) = 0x0F; *(BYTE*)((DWORD)(from)+1) = 0x84; RELATIVE_OFFSET((DWORD)(from)+2, to)
#define NEWJNZ(from, to) *(BYTE*)(from) = 0x0F; *(BYTE*)((DWORD)(from)+1) = 0x85; RELATIVE_OFFSET((DWORD)(from)+2, to)

#define DEBUG_FLAGS_NONE		0
#define DEBUG_FLAGS_EVERYTHING	0xFFFFFFFF

#define EXPERIMENT_NONE				0			// status: nice and safe
#define EXPERIMENT_TRIPGENERATOR	1			// status: seems stable
#define EXPERIMENT_EVERYTHING		0xFFFFFFFF	// status: good luck and godspeed

#define PERFMON_NONE			0
#define PERFMON_ONUPDATE		1
#define PERFMON_SPRITECACHE		2
#define PERFMON_WHOLEMONTH		4
#define PERFMON_EVERYTHING		0xFFFFFFFF

#define ListView_InsertItemType(hwndLV, i, tmask) {\
	LV_ITEM _macro_lvi;\
	_macro_lvi.mask = (tmask);\
	_macro_lvi.iItem = (i);\
	_macro_lvi.iSubItem = 0;\
	_macro_lvi.pszText = (char *)"";\
	SNDMSG((hwndLV), LVM_INSERTITEM, (WPARAM)(i), (LPARAM)(LV_ITEM *)&_macro_lvi);\
}

#define ListView_InsertItemText(hwndLV, i) ListView_InsertItemType(hwndLV, i, LVIF_TEXT)

#define ListView_InsertColumnEntry(hwndLV, i, text, width, tmask, cfmt) { \
	LV_COLUMN _macro_lvc;\
	_macro_lvc.mask = (tmask);\
	_macro_lvc.fmt = (cfmt);\
	_macro_lvc.iSubItem = (i);\
	_macro_lvc.pszText = (char *)(text);\
	_macro_lvc.cx = (width);\
	(int)SNDMSG((hwndLV), LVM_INSERTCOLUMN, (WPARAM)(i), (LPARAM)(LV_COLUMN *)&_macro_lvc);\
}

//#define ConsoleLogFmt(iLogLevel, strFmt, ...) ConsoleLog(iLogLevel, fmt::format(strFmt, __VA_ARGS__).c_str())

#define THREAD_WAIT_TIME    140
#define SUBTHREAD_WAIT_TIME 140

#define MUSIC_TRACKS 19
#define SOUND_ENTRIES 31

// It should be noted that with these values
// they're referencing the min/max for the
// user and sim label entries but NOT the total
// maximum for all which is 256 (0 - 255).
// Index 0 is used for the city-base mayor name.
#define MIN_USER_TEXT_ENTRIES 1
#define MAX_USER_TEXT_ENTRIES 50
#define MIN_SIM_TEXT_ENTRIES (MAX_USER_TEXT_ENTRIES + 1)
#define MAX_SIM_TEXT_ENTRIES 200

#define MIN_MICROSIM_LABEL_ENTRIES (MIN_SIM_TEXT_ENTRIES + 10)
#define MAX_LABEL_TEXT_ENTRY_RANGE 128
#define MAX_LABEL_ENTRIES 255
#define MAX_LABEL_COUNT (MAX_LABEL_ENTRIES + 1)

#define MICROSIMID_MIN 0
#define MICROSIMID_MAX (MAX_SIM_TEXT_ENTRIES - MIN_SIM_TEXT_ENTRIES)
#define MICROSIMID_ENTRY(x) (x - MIN_SIM_TEXT_ENTRIES)
#define MAX_MICROSIM_COUNT (MICROSIMID_MAX + 1)

// These "appear" to be related to XTHG cases
// based on the named sailboat case.
#define MIN_XTHG_TEXT_ENTRIES (MAX_SIM_TEXT_ENTRIES + 1)
#define MAX_XTHG_TEXT_ENTRIES 240
#define XTHGID_ENTRY(x) (x - MIN_XTHG_TEXT_ENTRIES)

#define MIN_PLEASECHECK_TEXT_ENTRIES (MAX_XTHG_TEXT_ENTRIES + 1)
#define MAX_PLEASECHECK_TEXT_ENTRIES 249
#define PLEASECHECKID_ENTRY(x) (x - MIN_PLEASECHECK_TEXT_ENTRIES)

#define NGHBR_CONNECTION_TEXT_ENTRY (MAX_PLEASECHECK_TEXT_ENTRIES + 1)
#define NGHBRCONNECTID_ENTRY(x) (x - NGHBR_CONNECTION_TEXT_ENTRY)

#define MIN_DISASTER_TEXT_ENTRIES (NGHBR_CONNECTION_TEXT_ENTRY + 1)
#define MAX_DISASTER_TEXT_ENTRIES 255
#define DISASTERID_ENTRY(x) (x - MIN_DISASTER_TEXT_ENTRIES)

#define PIER_MAXTILES 4
#define RUNWAYSTRIP_MAXTILES 5

#define MARINA_TILES_ALLDRY 0
#define MARINA_TILES_ALLWET 9

#define FORCED_SEASON_NONE		0
#define FORCED_SEASON_SPRING	1
#define FORCED_SEASON_SUMMER	2
#define FORCED_SEASON_AUTUMN	3
#define FORCED_SEASON_WINTER	4
#define FORCED_SEASON_SNOW		5
#define FORCED_SEASON_BLIZZARD	6
#define FORCED_SEASON_HEATWAVE	7	// NYI
#define FORCED_SEASON_DROUGHT	8	// NYI

#define SEC_TO_MS(x) ((x) * 1000)

// Although there is a Thing Index '0'
// that one is for the bulldozer; let's
// not step on that one.
#define MIN_THING_IDX 1
#define MAX_THING_IDX 39

#define MAX_THING_COUNT (MAX_THING_IDX + 1)

#define MAX_GRAPHS 16
#define MAX_GRAPH_ENTRIES 52

#define HALVECOORD(x) (x >> 1)

enum {
	THING_CLEAN_PLANES,
	THING_CLEAN_COPTERS,
	THING_CLEAN_SHIPS,
	THING_CLEAN_SAILBOATS,
	THING_CLEAN_TRAINS,
	THING_CLEAN_HERO,
	THING_CLEAN_MONSTER,
	THING_CLEAN_TORNADO,
	THING_CLEAN_PLDEPLOY,
	THING_CLEAN_FRDEPLOY,
	THING_CLEAN_MLDEPLOY,

	THING_CLEAN_COUNT
};

// Struct defining an injected hook from a loaded mod and its nested call priority.
typedef struct {
	const char* szHookName;
	int iHookPriority;
} sc2kfix_mod_hook_t;

// Struct defining a mod in its entirety, including its version info, sc2kfix/OC2K version
// requirements, basic descriptions, and what hooks it injects code into.
typedef struct {
	int iModInfoVersion;				// Mandatory

	int iModVersionMajor;				// Mandatory
	int iModVersionMinor;				// Mandatory
	int iModVersionPatch;				// Mandatory
	int iMinimumVersionMajor;			// Mandatory
	int iMinimumVersionMinor;			// Mandatory
	int iMinimumVersionPatch;			// Mandatory

	const char* szModName;				// Mandatory
	const char* szModShortName;			// Mandatory
	const char* szModAuthor;			// Optional, but recommended
	const char* szModDescription;		// Optional, but recommended

	int iHookCount;						// Mandatory
	sc2kfix_mod_hook_t* stHooks;		// Mandatory
} sc2kfix_mod_info_t;

// Enum for mod hook types
enum {
	HOOKFN_TYPE_NONE,
	HOOKFN_TYPE_NATIVE,
	HOOKFN_TYPE_LUA
};

// Function pointers (native and otherwise) for hooks
typedef struct {
	int iPriority;
	int iType;
	void* pFunction;
	bool bEnabled;
} hook_function_t;

#include <hooklists.h>

// Struct defining debugging information for sound buffers.
typedef struct {
	int iSoundID;
	int iReloadCount;
} soundbufferinfo_t;

// Struct defining a sound to be replaced in hook_sndPlaySound.cpp. I genuinely don't have any
// better way to describe this one.
typedef struct {
	BYTE* bBuffer;
	DWORD nBufSize;
} sound_replacement_t;

// This structure is passed to the settings dialog to allow it to return multiple pieces of
// information about what settings were changed, if any.
typedef struct {
	bool bActiveTrackChanged;
	bool bActiveMusicDriverTouched;
	bool bKeyBindingsChanged;

	std::string strMusicDriver;
	std::string strSoundfont;
} settings_t;

// This structure is passed to the game file dialog (at the moment the Save As dialogue).
#define FEXT_TYPE_NONE         0
#define FEXT_TYPE_SAVECITYNAME 1
#define FEXT_TYPE_OPENCITYATTR 2

// For the CNAM chunk this must not be changed, it must
// remain set to a value of 32.
#define CNAM_DAT_LEN 32

// For now set to 30 rather than 31 due to some unsafe reading/writing further downstream
// in the native game. What may have (perhaps) been safe in the DOS/Macintosh game is not
// in the Windows version when the standard maximum city name length is used.
// NOTE: As of 2026-08-09 this has now been changed to (CNAM_DAT_LEN - 1) (rather than
//       subtracting 2).
#define CITY_NAME_LEN (CNAM_DAT_LEN - 1)

// The extension to append/check against for (re)directed "Save As" cases.
#define CITY_DEFAULT_EXTENSION        "sc2"
#define CITY_DEFAULT_APPEND_EXTENSION "." CITY_DEFAULT_EXTENSION
// The wildcard extension check in "Save" (not "Save As") cases to check against,
// just in case the file in question was NOT a standard sc2 city (ie, whether it was
// a scenario, a converted .cty classic city, or eventually when we use our own type).
#define CITY_DEFAULT_SAVE_MATCH     "*" CITY_DEFAULT_APPEND_EXTENSION

#define CITY_DEFAULT_TYPE_STRING    "SimCity 2000 City (" CITY_DEFAULT_SAVE_MATCH ")|" CITY_DEFAULT_SAVE_MATCH "||"

typedef struct {
	int nExtType;
	__int16 wCityMode;
	bool bCityNameChanged;
	char szCityName[CITY_NAME_LEN + 1];
	char szAdjustedFile[MAX_PATH + 1];
	// Always make sure a save extension is specified
	// under this circumstance - it replaces the standard
	// 'DefExt' argument to account for adjusted functionality.
	const char *pSaveExt;
} extFileDlg_t;

// Enum for console command visibility in inline help. Documented commands always appear in inline
// help, undocumented commands only appear if `set undocumented` has been activated. Commands
// tagged as aliases never appear. Commands tagged as script-only return an error in interactive
// mode but function in script mode.
enum {
	CONSOLE_COMMAND_DOCUMENTED = 0,
	CONSOLE_COMMAND_UNDOCUMENTED,
	CONSOLE_COMMAND_ALIAS,
	CONSOLE_COMMAND_SCRIPTONLY
};

// Enum for logging functionality. Roughly equates to syslog levels (see RFC 5424).
enum {
	LOG_NONE = -1,
	LOG_EMERGENCY,
	LOG_ALERT,
	LOG_CRITICAL,
	LOG_ERROR,
	LOG_WARNING,
	LOG_NOTICE,
	LOG_INFO,
	LOG_DEBUG
};

// New console stuff
#define CTRL(c) (c - 64)

#define COMMAND_TYPE_UNKNOWN		0	// undefined
#define COMMAND_TYPE_BRANCH			1	// fake "command" used to add documentation to trees
#define COMMAND_TYPE_DOCUMENTED		2	// command will show up in ? without set undoc
#define COMMAND_TYPE_UNDOCUMENTED	3	// command requires set undoc to show up in ?
#define COMMAND_TYPE_HIDDEN			4	// command does not show up in ? or autocomplete

#define COMMAND_OPTPARAM_NONE		0	// don't pass anything special in iOptParam (default)
#define COMMAND_OPTPARAM_ROOTNAME	1	// pass a pointer to the entered root command name
#define COMMAND_OPTPARAM_TREE		2	// pass a pointer to std::string vecSplit

#define BREAKOUT_NONE		0
#define BREAKOUT_RETURN		1
#define BREAKOUT_TAB		2
#define BREAKOUT_QUESTION	3
#define BREAKOUT_INTERRUPT	4
#define BREAKOUT_SPACE		5

#define printf_red(s, ...) printf(VT100_COLOUR_RED s VT100_DEFAULT, __VA_ARGS__)
#define printf_lightred(s, ...) printf(VT100_COLOUR_BRIGHT_RED s VT100_DEFAULT, __VA_ARGS__)
#define printf_yellow(s, ...) printf(VT100_COLOUR_YELLOW s VT100_DEFAULT, __VA_ARGS__)
#define printf_lightblue(s, ...) printf(VT100_COLOUR_BRIGHT_BLUE s VT100_DEFAULT, __VA_ARGS__)

// command_proc_t: console command procedure typedef
// Returns false if the parser should throw "invalid argument", true otherwise
// All arguments after the command are in `args`. The CLI parser breakout state that caused the
// command to be invoked is in `iBreakoutState` (should usually only be BREAKOUT_QUESTION or
// BREAKOUT_RETURN; others should generally be treated as a syntax error). iOptParam allows a
// command that cascades into another command to pass data down the chain, and also allows for
// the command parser to send extra data to the command if registered to do so.
// 
// Generally starts with:
//   if (iBreakoutState == BREAKOUT_QUESTION)
//       bConsoleKeepCommandBuffer = true;
//   if (iBreakoutState != BREAKOUT_RETURN)
//       return false;
typedef bool (*command_proc_t)(std::vector<std::string> args, int iBreakoutState, intptr_t iOptParam);

class ConsoleCommand {
public:
	ConsoleCommand() { iType = 0; pCommand = NULL; szDescription = "(description not set)"; iOptParam = COMMAND_OPTPARAM_NONE; }
	ConsoleCommand(int i, command_proc_t p, const char* s = "(description not set)", intptr_t o = COMMAND_OPTPARAM_NONE) { iType = i; pCommand = p; szDescription = s; iOptParam = o; }
	int iType;
	command_proc_t pCommand;
	const char* szDescription;
	intptr_t iOptParam;
};

// Globals for widely used JSON settings.

extern bool bBackgroundMusic;
extern bool bFrequentUpdates;
extern bool bWeatherEffects;
extern bool bDarkUnderground;
extern bool bLegacyTerrainMode;

extern int iTerrainCosmeticMode;

extern bool bUseMapTerrainCosmeticMode;
extern HOOKEXT_CPP json::JSON jsonXFIX;

extern DWORD dwFixedTileMask;
extern int nHangar1Mode;

extern bool bSavedCityBackup;

// Game path global

extern char szGamePath[MAX_PATH];

// Settings globals

extern HOOKEXT_CPP json::JSON jsonSettingsCore;
extern HOOKEXT_CPP json::JSON jsonSettingsCoreWorkingCopy;
extern HOOKEXT_CPP json::JSON jsonSettingsMods;

// No longer actually used for settings, but as temporary buffers
extern char szSettingsMayorName[MAX_LABEL_LEN + 1];
extern char szSettingsCompanyName[64];
extern char szSettingsMIDITrackPath[MUSIC_TRACKS][MAX_PATH + 1];
extern char szSettingsMP3TrackPath[MUSIC_TRACKS][MAX_PATH + 1];

// Scenario state on-load information

extern const char* scScenarioDescription;
extern DWORD dwScenarioStartDays;
extern DWORD dwScenarioStartPopulation;
extern WORD wScenarioStartXVALTiles;
extern DWORD dwScenarioStartTrafficDivisor;

// Command line globals

extern int iForcedBits;

// ThreadStop check
bool IsAudioThreadStopRequest();

// Path adjustment (from registry_pathing area)

bool L_IsPathValid(const char *pStr);
bool L_IsDirectoryPathValid(const char *pStr);

// Utility functions

typedef struct {
	HWND hParent;
	HWND hControl;
	HWND hToolTip;
} tooltip_store_t;

extern std::vector<tooltip_store_t> storedToolTips;

#define SafeVirtualProtect(lpAddress, dwSize, flNewProtect) SafeVirtualProtectEx(lpAddress, dwSize, flNewProtect, __FILE__, __LINE__, __FUNCTION__) 

void InitializeFonts(void);
HOOKEXT DWORD __stdcall GetTickCount32(void);
void __declspec(noreturn) MessageBoxCrash(std::string strComponent, DWORD dwErrorCode);
bool SafeVirtualProtectEx(void* lpAddress, size_t dwSize, DWORD flNewProtect, const char* szFile, int iLine, const char* szFunction);
HOOKEXT void CenterDialogBox(HWND hwndDlg);
HOOKEXT void StoreTooltip(std::vector<tooltip_store_t> &tt_s, HWND hParent, HWND hControl, const char *szText);
HOOKEXT void DestroyStoredTooltips(std::vector<tooltip_store_t> &tt_s, HWND hParent);
HOOKEXT const char* HexPls(UINT uNumber, int width);
HOOKEXT const char* FormatVersion(int iMajor, int iMinor, int iPatch);
HOOKEXT_CPP std::string WordWrap(std::string strInput, size_t iMaxWidth, size_t iIndentWidth);
HOOKEXT void ConsoleLog(int iLogLevel, const char* fmt, ...);
HOOKEXT const char* GetLowHighScale(BYTE bScale);
HOOKEXT bool FileExists(const char* name);
HOOKEXT const char* GetFileBaseName(const char* szPath);
HOOKEXT const char* GetModsFolderPath(void);
HOOKEXT const char* GetHighwayEnumName(int iHighwayRet);
HOOKEXT const char* GetOnIdleStateEnumName(int iState);
HOOKEXT const char* GetOnIdleInitialDialogEnumName(int iInitialDialogState);
//HBITMAP CreateSpriteBitmap(int iSpriteID);
HOOKEXT bool IsFileNameValid(const char *pName);
HOOKEXT BOOL WritePrivateProfileIntA(const char *section, const char *name, int value, const char *ini_name);
int MaxisDecompress(BYTE* pBuffer, size_t iBufSize, BYTE* pCompressedData, int iCompressedSize, int *nCompSize);
HOOKEXT_CPP std::string Base64Encode(const unsigned char* pSrcData, size_t iSrcCount);
HOOKEXT_CPP size_t Base64Decode(uint8_t* pBuffer, size_t iBufSize, const unsigned char* pSrcData, size_t iSrcCount);
HOOKEXT_CPP json::JSON EncodeByteArray(uint8_t* dwArray, size_t iCount);
HOOKEXT_CPP json::JSON EncodeInt16Array(int16_t* dwArray, size_t iCount);
HOOKEXT_CPP json::JSON EncodeUint16Array(uint16_t* dwArray, size_t iCount);
HOOKEXT_CPP json::JSON EncodeInt32Array(int32_t* dwArray, size_t iCount);
HOOKEXT_CPP json::JSON EncodeUint32Array(uint32_t* dwArray, size_t iCount);
HOOKEXT_CPP json::JSON EncodeBudgetArray(budget_t* pBudget);
HOOKEXT_CPP void DecodeByteArray(uint8_t* dwArray, json::JSON jsonArray, size_t iCount);
HOOKEXT_CPP void DecodeInt16Array(int16_t* dwArray, json::JSON jsonArray, size_t iCount);
HOOKEXT_CPP void DecodeUint16Array(uint16_t* dwArray, json::JSON jsonArray, size_t iCount);
HOOKEXT_CPP void DecodeInt32Array(int32_t* dwArray, json::JSON jsonArray, size_t iCount);
HOOKEXT_CPP void DecodeUint32Array(uint32_t* dwArray, json::JSON jsonArray, size_t iCount);
HOOKEXT_CPP void DecodeBudgetArray(budget_t* pBudget, json::JSON jsonBudget);
void PorntipsGuzzardo(void);
HOOKEXT_CPP std::string string_tolower(std::string& str);
HOOKEXT_CPP std::string string_toupper(std::string& str);
HOOKEXT_CPP bool string_starts_with(std::string& str, const char* prefix);
HOOKEXT_CPP bool string_ends_with(std::string& str, const char* suffix);
HOOKEXT_CPP bool string_contains(std::string& str, const char* substr);
HOOKEXT_CPP std::string string_format(const char* fmt, ...);
HOOKEXT_CPP bool string_split(std::string str, std::vector<std::string>& qargs);
HOOKEXT_CPP void PrintAlignedStringMap(std::map<std::string, std::string> mapStr, int iPrefixSpaces = 3);

// Globals etc.

LONG WINAPI CrashHandler(LPEXCEPTION_POINTERS lpExceptions);
BOOL CALLBACK InstallDialogProc(HWND hwndDlg, UINT message, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK SettingsDialogProc(HWND hwndDlg, UINT message, WPARAM wParam, LPARAM lParam);
int DoCheckAndInstall(void);
void ResetFileAssociations(void);
void SetGamePath(void);
const char *GetIniPath(void);
void InitializeJSONSettings(void);
void LoadJSONSettings(void);
void SaveJSONSettings(void);
void SettingsSetDefaultsEnhanced(json::JSON& jsonSettings);
void SettingsSetDefaultsVanillaPlus(json::JSON& jsonSettings);
void SettingsSetDefaultsVanilla(json::JSON& jsonSettings);
void ShowSettingsDialog(void);
void ShowModSettingsDialog(void);
void ShowScenarioStatusDialog(void);
void ShowSpriteBrowseDialog(void);
BOOL CanUseFloatingStatusDialog();
void ToggleFloatingStatusDialog(BOOL bEnable);
void ToggleGotoButton(HWND hWndBut, BOOL bEnable);
void InstallSoundEngineHooks_SC2K1996(void);
BOOL UpdaterCheckForUpdates(void);
DWORD WINAPI UpdaterThread(LPVOID lpParameter);
const char *GetGameSoundPath();
int GetCurrentActiveSongID();
bool MusicLoadFluidSynth(void);
const char* MusicEngineIntToString(UINT iMusicEngine);
UINT MusicEngineStringToInt(const char* szMusicEngine);
bool DoConfigureMusicTracks(settings_t *st, HWND hDlg, bool bMP3);
bool DoConfigureKeyBindings(settings_t *st, HWND hwndDlg);
BOOL DoConfigureTileConv(HWND hWnd);
int GetXFIXTerrainMode(void);
void CreateDefaultXFIX(void);
void UpdateXFIXSettings(void);

BOOL CopyReplacementString(char *pDest, rsize_t SizeInBytes, const char *pSrc);
char *ConvertFileTypeFilterString(const char *pInStr);
void SetRGBEntry(RGBQUAD *pRGB, BYTE r, BYTE g, BYTE b);
int L_GetTranslatedDOSMacPaletteIdx(BYTE palIdx, int nType);
int L_GetAdjustedPaletteIdx(BYTE palIdx, int nType);
void L_InitDOSMacPaletteIdxTable();
int L_LoadStringA(HINSTANCE hInstance, UINT uID, LPSTR lpBuffer, int cchBufferMax);
const char *GetFixedTileType(int nTileSet);
int L_byteswap_longlabel(char *pBuf);
void L_byteswap_buffer(DWORD *pBuf, int nCount);
void L_byteswap_micro(WORD *pBuf, unsigned int nCount);
void L_byteswap_ushorts(WORD *pBuf, int nCount);
void L_CharStringToPascalString(const char *pInStr, char *pOutStr, int nMaxSize, bool bFixedSize);
bool L_PascalStringToCharString(const char *pInStr, char *pOutStr);
void L_BackupFile(LPCSTR lpPathName, UINT debug_mask, UINT debug_flag);

// Yes...
FILE *log_fopen(const char *fname, const char *mode);
FILE *old_fopen(const char *fname, const char *mode);

void *__cdecl L_ReallocateDataEntry(char *pDest, char *pSrc);

BOOL WINAPI ConsoleCtrlHandler(DWORD fdwCtrlType);
DWORD WINAPI ConsoleThread(LPVOID lpParameter);
BOOL ConsoleEvaluateCommand(const char* szCommandLine, BOOL bInteractive);
BOOL ConsoleCmdClear(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdEcho(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdFixUp(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdFixUpThing(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdRun(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdWait(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdHelp(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdShow(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdShowDebug(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdShowMemory(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdShowMicrosim(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdShowMods(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdShowSettings(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdShowSound(const char* szCommand, const char* szArguments);
//BOOL ConsoleCmdShowSprite(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdShowTest(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdShowTile(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdShowVersion(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdSet(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdSetDebug(const char* szCommand, const char* szArguments);
BOOL ConsoleCmdSetTile(const char* szCommand, const char* szArguments);

DWORD WINAPI NewConsoleThread(LPVOID lpParameter);

void LoadNativeCodeMods(void);

extern const char *gamePrimaryKey;

extern BOOL bGameDead;
extern HMODULE hRealWinMM;
extern HMODULE hSC2KAppModule;
extern HMODULE hSC2KFixModule;
extern HMODULE hmodFluidSynth;
extern HANDLE hConsoleThread;
extern HMENU hMainMenu;
extern HMENU hGameMenu;
extern HMENU hSCURKEWMenu;
extern FARPROC fpWinMMHookList[180];
extern DWORD dwDetectedVersion;
extern DWORD dwSC2KFixMode;
extern DWORD dwDetectedAppTimestamp;
extern DWORD dwSC2KFixVersion;
extern const char* szSC2KFixVersion;
extern const char* szSC2KFixReleaseTag;
extern const char* szSC2KFixBuildInfo;
extern std::string strVersionBanner;
extern DWORD dwExperimentsEnabled;
extern DWORD dwPerfMonEnabled;
extern BOOL bConsoleEnabled;
extern BOOL bSkipIntro;
extern BOOL bUseAdvancedQuery;
extern BOOL bOnTheFlyPalIdx;
extern BOOL bDisableAutoThingCleanup;
extern BOOL bNoXFIX;
extern BOOL bGameDebugMode;
extern uint64_t uLastSaveReminderTick;

extern BOOL bFontsInitialized;
extern HFONT hFontMSSansSerifRegular8;
extern HFONT hFontMSSansSerifBold8;
extern HFONT hFontMSSansSerifRegular10;
extern HFONT hFontMSSansSerifBold10;
extern HFONT hFontArialRegular10;
extern HFONT hFontArialBold10;
extern HFONT hFontArialBold16;
extern HFONT hSystemRegular12;

extern std::map<HMODULE, sc2kfix_mod_info_t> mapLoadedNativeMods;
extern std::map<HMODULE, std::vector<sc2kfix_mod_hook_t>> mapLoadedNativeModHooks;
extern std::map<DWORD, soundbufferinfo_t> mapSoundBuffers;
extern std::map<int, audio_entity_t> mapSoundCache;
extern std::vector<int> vectorRandomSongIDs;
extern std::random_device rdRandomDevice;
extern std::mt19937 mtMersenneTwister;

extern HANDLE hWeatherBitmaps[13];
extern HANDLE hCompassBitmaps[4];
extern BOOL bStatusDialogMoving;

extern char szLatestRelease[24];
extern BOOL bUpdateAvailable;

HOOKEXT BOOL bHookStopProcessing;

extern HWND hWndExt;

extern bool bBudgetOpen;
extern bool bAdvisorCustomString;
extern bool bOrdinanceOpen;

// Hooks to inject in dllmain.cpp

void InstallAnimationHooks_SC2K1996(void);
void InstallAnimationHooks_SC2K1995(void);
void InstallAnimationHooks_SC2KDemo(void);
void InstallSpriteAndTileSetHooks_SC2K1996(void);
void InstallTerrainHandlingHooks_SC2K1996(void);
void InstallTileGrowthOrPlacementHandlingHooks_SC2K1996(void);
void InstallGraphsScanningStatsHandlingHooks_SC2K1996(void);
void InstallToolBarHooks_SC2K1996(void);
void InstallHelpHooks_SC2K1996(void);
void InstallMiscHooks_SC2K1996(void);
void UpdateMiscHooks_SC2K1996(void);
void InstallMiscHooks_SC2K1995(void);
void InstallMiscHooks_SC2KDemo(void);
void InstallStatusHooks_SC2K1996(void);
void InstallGraphicHooks_SC2K1996(void);
void UpdateDrawingHooks_SC2K1996(void);
void InstallCurrencyStringHooks_SC2K1996(void);
void UpdateStatus_SC2K1996(int iShow);
void InstallScenarioHooks_SC2K1996(void);
void InstallDrawingHooks_SC2K1996(void);
void InstallThingHooks_SC2K1996(void);
void InstallQueryHooks_SC2K1996(void);
void InstallCityManagementHooks_SC2K1996(void);
void InstallArcologyDialogHooks_SC2K1996(void);
void InstallPowerPlantDialogHooks_SC2K1996(void);
void InstallBridgeDialogHooks_SC2K1996(void);
void InstallMilitaryHooks_SC2K1996(void);
void InstallSaveHooks_SC2K1996(void);
int L_MessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType);
void ReloadDefaultTileSet_SC2K1996(bool bForce);
int IsValidSiloPosCheck(__int16 m_x, __int16 m_y);
void ProposeMilitaryBaseDecline(void);
void ProposeMilitaryBaseMissileSilos(void);
void ProposeMilitaryBaseAirForceBase(void);
void ProposeMilitaryBaseArmyBase(void);
void ProposeMilitaryBaseNavalYard(void);

// Registry hooks
void InstallRegistryPathingHooks_SC2K1996(void);
void InstallRegistryPathingHooks_SC2K1995(void);
void InstallRegistryPathingHooks_SC2KDemo(void);
void InstallRegistryPathingHooks_SCURKPrimary(void);
void InstallRegistryPathingHooks_SCURK1996(void);

// Movie hook
void InstallMovieHooks(void);

// Debugging settings

// SAVE_DEBUG defines - moved here due to them being used
// in a distinct context elsewhere.

#define SAVE_DEBUG_LOAD         1
#define SAVE_DEBUG_SAVE         2
#define SAVE_DEBUG_VANILLA_LOAD 4
#define SAVE_DEBUG_VANILLA_SAVE 8
#define SAVE_DEBUG_JSON_LOAD    16
#define SAVE_DEBUG_JSON_SAVE    32
#define SAVE_DEBUG_LOAD_CHECK   64
#define SAVE_DEBUG_CREATEBAK    128
#define SAVE_DEBUG_XFIX			256

#define SC2X_MAGIC "d77bc72e0a78e3f47700f3a2efc04bb2f49e75908547c7bcd495e5518831a0e7"

// snd DEBUG defines - moved here due to them being used
// in other sound-related areas.

#define SND_DEBUG_PLAYS 1
#define SND_DEBUG_REPLACEMENTS 2
#define SND_DEBUG_INTERNALS 4
#define SND_DEBUG_THREADS 8

extern UINT guzzardo_debug;
extern UINT keybinds_debug;
extern UINT mci_debug;
extern UINT military_debug;
extern UINT mischook_debug;
extern UINT modloader_debug;
extern UINT mov_debug;
extern UINT mus_debug;
extern UINT registry_debug;
extern UINT save_debug;
extern UINT snd_debug;
extern UINT sprite_debug;
extern UINT things_debug;
extern UINT timer_debug;
extern UINT updatenotifier_debug;

// SCURK specific stuff

void InstallFixes_SCURKPrimary(void);
void InstallFixes_SCURK1996(void);

// Custom file dialog stuff
BOOL CALLBACK FileHookProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

// Help stuff
extern void DisplayItemHelp(HWND hWnd, int nType, int nIndex, bool bFromMain);
