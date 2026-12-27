// Vexx (GJXP51) - CJinxedGame: the game object of Vexx, with its actor types, histories and loading screen
// Range: 0x8015402C - 0x80156E84 (11864 bytes, 77 functions)

#pragma implementation "jinxed_game.hpp"
#pragma implementation "game_navigation.hpp"
#pragma implementation "jinxed_game_settings.hpp"
#pragma interface

#include "game/game_allocator.hpp"
#include "game/jinxed_actor.hpp"
#include "game/jinxed_game.hpp"
#include "game/x_string.hpp"

extern char* m_EmptyData__Q25x_std6string;
extern const unsigned int npos__Q25x_std6string;
extern "C" void Delete__Q25x_std6stringFv(void*);

// The members that are declared only are out of line (tools/sym_fixups.json has their addresses).
namespace x_std {
struct string {
    char* data;
    string() : data(m_EmptyData__Q25x_std6string) {}
    string(const char* text);
    string(const string& other);
    ~string() {
        if (data != m_EmptyData__Q25x_std6string) Delete__Q25x_std6stringFv(this);
    }
    string& operator=(const char* text);
    string& operator+=(const char* text);
    int compare(const char* text) const;
    int compare(unsigned int position, unsigned int count, const char* text) const;
    unsigned int find(const char* text, unsigned int position) const;
    unsigned int rfind(const char* text, unsigned int position) const;
    void resize(unsigned int count, char fill);
    string substr(unsigned int position, unsigned int count) const;
    char operator[](int index) const { return data[index]; }
    int length() const { return reinterpret_cast<const int*>(data)[-2]; }
};
}

// CGame::CLevelCreationInfo: the level to load next and how to push it.
struct CLevelCreationInfo {
    x_std::string file;
    int reload, updated, allowOthers, dead, portalTarget;
    int swapWithPrevious, moveToBottom, showLoading, rendered;
    x_std::string start;
    int flags;
    CLevelCreationInfo();
};

enum LevelFlag { LEVEL_WORLD = 1, LEVEL_FREE_CAMERA = 16 };
#include "game/level.hpp"

int CJinxedGame::m_ShadowMaterials[2];
CGeometry* CJinxedGame::m_ShadowMeshes[2];
class CJinxedLevel : public CLevel {
public:
    char unknown864[76];
    CActor* unknown940;
    char unknown944[40];
    CJinxedLevel(const char* name);
};

class CPlayer : public CActor {
public:
    char unknown616[2268];
    safe_ptr<CActor> unknown2884;
    CPlayer();
};
struct ActorFields {
    char unknown0[636];
    int unknown636;
};

// A creature shadow or a menu object: a geometry and the object that draws it.
class CMeshObject {
public:
    char unknown0[88];
    virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4(); virtual void slot5();
    virtual void slot6(); virtual void slot7();
    virtual int slot8(int);
};
class CGeometry : public CGameClassAllocator {
public:
    CMeshObject* mesh;  // 4
    int unknown8[11];
    virtual ~CGeometry();
    CGeometry(const char* name, int, signed char, const void* names);
};
struct GeometryEntry {
    CGeometry* geometry;
    int id;
    void LoadId() { id = geometry->mesh->slot8(0); }
};

class CLoadingScreen : public CActor {
public:
    char unknown616[504];
    CLoadingScreen();
};
class CVexxDeity {
public:
    char unknown0[744];
    CVexxDeity(const char*, const char*);
};
class CMascotSavedGame {
public:
    int unknown0[4];
    int checkedSlot;  // 16
    int checking;     // 20
    int unknown24[6];
    CMascotSavedGame();
    ~CMascotSavedGame();
};

class CGameSettings {
public:
    int unknown0;
    int unknown4, unknown8, unknown12;
    char unknown16;
    int unknown20;
    int unknown24;
    int skipLoadingScreen;  // 28
    float unknown32, unknown36, unknown40;
    int unknown44[2];
    float unknown52, unknown56;
    int unknown60[3];
    float rumbleIntensity;  // 72
    int unknown76, unknown80, unknown84, unknown88, unknown92, unknown96, unknown100, unknown104;
    virtual ~CGameSettings();
    virtual int Value(int index) const;
    CGameSettings();
};
#include "game/jinxed_game_settings.hpp"

// The classes of the navigation system. The game has its own class for each of them.
class CTextFileParser;
class CPath : public CGameClassAllocator { public: int unknown0[16]; virtual ~CPath(); virtual int ParseProperty(CTextFileParser&); CPath(); };
class CPathNode : public CGameClassAllocator { public: int unknown0[41]; virtual ~CPathNode(); virtual int ParseProperty(CTextFileParser&); CPathNode(); };
class CNavNode : public CGameClassAllocator { public: int unknown0[26]; virtual ~CNavNode(); CNavNode(); };
class CNavLink : public CGameClassAllocator { public: int unknown0[7]; virtual ~CNavLink(); CNavLink(); };
class CNavData { public: int unknown0[22]; virtual ~CNavData(); virtual void Setup(CLevel*); virtual void Update(float, CLevel*); CNavData(); };
#include "game/game_navigation.hpp"
class CJinxedMaterial : public CGameClassAllocator { public: int unknown0[12]; CJinxedMaterial(const char*); };

class CControllers {
public:
    unsigned int connected;          // 0
    unsigned int connectedAtStart;   // 4
    bool WasConnected(int controller) const {
        bool was = true;
        if (!(connectedAtStart & (1 << controller))) was = false;
        return was;
    }
};

struct MemoryUnitFile {
    int exists;
    int unknown4[2];
    char name[32];
};
class CMemoryUnitData {
public:
    int type;  // 0: 0 for a saved game, 1 for the options
    int slot;  // 4
    int unknown8;
    void* buffer;         // 12
    x_std::string title;  // 16
    int titleLength;      // 20
    x_std::string file;   // 24
    int operation;        // 28, 1 is a save
    int unknown32;
    MemoryUnitFile files[4];  // 36
    int hasFiles;    // 212
    int fileCount;   // 216
    int freeBlocks;  // 220
};

struct MessageList { int unknown0; void** first; void** last; };
class CMaterialManager {
public:
    int unknown0;
    struct MaterialSettings { char unknown0[1060]; float unknown1060; }* settings;  // 4
};
struct CDebug;
struct CreationInfo {
    const char* type;
    CActor* (*create)(const char* name, const char* type, const char* values);
};

extern CMaterialManager* _g_pMaterialManager;
extern MessageList* m_Messages__19CTextMessageHandler;
extern "C" {
extern CDebug lbl_80309C00;
extern int (*_STDIO_FileExists)(const char*);

int x_sprintf__FPcPCce(char*, const char*, ...);
int x_atoi__FPCc(const char*);
double x_GetTime__Fv();
const int& min_i___5x_stdFRCiRCi(const int&, const int&);        // x_min
void fill_PP9CGeometry_P9CGeometry___5x_stdFPP9CGeometryPP9CGeometryRCP9CGeometry(CGeometry** first, CGeometry** last, CGeometry* const& value);  // x_std::fill
void fill_PP8CHistory_P8CHistory___5x_stdFPP8CHistoryPP8CHistoryRCP8CHistory(int* first, int* last, const int& value);                      // x_std::fill
void Print__7CDebugIFiPCce(CDebug*, int, const char*, ...);
void* GetMemoryBufferRequirement__21CParticleSystemMemoryFiiii(int, int, int, int);
void SetBufferSize__21CParticleSystemMemoryFi(CParticleSystemMemory*, void*, float);
int LogWarning__5CGameFPCce(CGame*, const char*, ...);
void SetGlobalRenderFlags__5CGameFUi(CGame*, int);                         // CGame::SetGlobalRenderFlags
void MountTree__16CTreeFileManagerFPCcbUi(CTreeFileManager*, const char*, int, int, int);  // CTreeFileManager::MountTree
const char* DataFileName__5CGameCFPCc(const CGame*, const char*);
void Begin__5CGameFP13CGameSettings(CGame*, CGameSettings*);              // CGame::Begin
void RestartLevel__5CGameFPCc(CGame*, const char*);                 // CGame::RestartLevel
void PopLevels__5CGameFv(CGame*);                              // CGame::PopLevels
int RemoveLevel__5CGameFP6CLevel(CGame*, CLevel*);                      // CGame::RemoveLevel
void Update__5CGameFf(CGame*, float);                       // CGame::Update
void HandleChangeInConnectedControllers__5CGameFUiUi(CGame*, unsigned int, unsigned int);  // CGame::HandleChangeInConnectedControllers
int IsLevelPushScheduled__5CGameFv(CGame*);
void DestroyLoadingScreen__5CGameFv(CGame*);
CLevel* TopmostLevel__5CGameCFUiii(const CGame*, int, int, int);      // CGame::TopmostLevel
void PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo(CGame*, const CLevelCreationInfo&);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(CGame*, unsigned int item, int value, int, int, int, CLevel*);  // CGame::SetHistoryItem
CLinkCause* CreateLinkCause__5CGameFPCc(CGame*, const char*);
CLinkEvent* CreateLinkEvent__5CGameFPCc(CGame*, const char*);
CLinkConditional* CreateLinkConditional__5CGameFPCc(CGame*, const char*);
CLinkCause* CreateCause__10CGameCausePCc(const char*);
CLinkEvent* CreateLinkEvent__10CGameEventPCc(const char*);
CLinkConditional* CreateLinkConditional__16CGameConditionalPCc(const char*);
CActor* CreateActor__5CGameFP6CLevelPCcPCcPCc(CGame*, CLevel*, const char*, const char*, const char*);
const CreationInfo* FindCreationInfo__13ActorCreationFPCcPCQ213ActorCreation13CCreationInfoi(const char*, const CreationInfo*, int);
void CGame__InitializeFileSystem(CGame*);
void CGame__InitializeLoadingScreen(CGame*);
void CGame__UpdateLoadingScreen(CGame*);
void CGame__RenderLoadingScreen(CGame*);
void CGame__ResetHistories(CGame*, int);
void CActorInstanceValues__ResetValues(void*);
CHistory* Find__10CHistoriesCFPCc(CHistories*, const char*);  // CHistories::FindHistory
unsigned int FindHistoryItem__10CHistoriesCFPCcUs(const CHistories*, const char*, unsigned short);
void SetRumbleIntensity__16CGameControllersFf(CControllers*, float);           // CGameControllers::SetRumbleIntensity
int LoadImageFile__16CMaterialManagerFPCcPiPi(CMaterialManager*, const char*, int, int);
void CMaterialManager__DeleteMaterial(CMaterialManager*, int);
void SetBrowserTitleText__18CMemoryUnitManagerFPc(void*, const char*);
void LoadButtons__19CTextMessageHandlerFv();
void DeleteButtons__19CTextMessageHandlerFv();
int OSGetSoundMode();
void OSSetSoundMode(int);
int AAA_SetSpeakerConfiguration(int, int);  // sets the speaker configuration
void CSoundManager__PauseAll(CSoundManager*);
void TriggerLinks__6CLevelFsP6CActorPCv(CLevel*, short, CActor*, const void*);  // CLevel::TriggerLinks
void StopSounds__6CLevelFv(CLevel*);
void Clear__16CLevelEntryTasksFv(CLevelEntryTasks*);              // CLevelEntryTasks::Clear
void FillSavedGameBuffer__16CMascotSavedGameFv(CMascotSavedGame*);              // CMascotSavedGame::FillSavedGameBuffer
void ProcessSavedGameBuffer__16CMascotSavedGameFv(CMascotSavedGame*);              // CMascotSavedGame::ProcessSavedGameBuffer
void FillOptionsSaveBuffer__16CMascotSavedGameFv(CMascotSavedGame*);              // CMascotSavedGame::FillOptionsSaveBuffer
void ProcessOptionsSaveBuffer__16CMascotSavedGameFv(CMascotSavedGame*);              // CMascotSavedGame::ProcessOptionsSaveBuffer
int GetHeartsCollectedFromSavedGameStream__16CMascotSavedGameFv(CMascotSavedGame*);               // CMascotSavedGame::GetHeartsCollectedFromSavedGameStream
void SetSaveGamesHeartsCollected__16CMascotSavedGameFii(CMascotSavedGame*, int slot, int hearts);  // CMascotSavedGame::SetSaveGamesHeartsCollected
void* CMascotSavedGame__SavedGameBuffer(CMascotSavedGame*);
void* CMascotSavedGame__OptionsSaveBuffer(CMascotSavedGame*);
int CMascotSavedGame__GetSaveGamesHeartsCollected(CMascotSavedGame*, int slot);
void CMascotSavedGame__SetUpNextCheckSaveGameHeartsCollected(CMascotSavedGame*);
GameAllocatorBackend* MakeGameAllocator();
void TestGameAllocator();

extern const char GameHistory__13ResourceNames[];  // "$\\Data\\History\\Game.hst"
extern const char OptionsHistory__13ResourceNames[];  // "$\\Data\\History\\Options.hst"
extern const char FrontEndHistory__13ResourceNames[];  // "$\\Data\\History\\FrontEnd.hst"
extern const char MemoryUnitHistory__13ResourceNames[];  // "$\\Data\\History\\MemoryUnit.hst"
extern const char CheatHistory__13ResourceNames[];  // "$\\Data\\History\\Cheat.hst"
extern const char InventoryHistory__13ResourceNames[];  // "$\\Data\\History\\Inventory.hst"
extern const char HeartHistory__13ResourceNames[];  // "$\\Data\\History\\Hearts.hst"
extern const char StartupLevelName__13ResourceNames[];  // "$\\Data\\Levels\\frontend\\MemoryCard\\Begin\\Begin.atr"
extern const char PauseLevelName__13ResourceNames[];  // "$\\Data\\Levels\\frontend\\pause_screen\\pause_screen.atr"
extern const char ControllerLevelName__13ResourceNames[];  // "$\\Data\\Levels\\Frontend\\ReconnectController\\ReconnectController.atr"
extern const char DefaultFont__13ResourceNames[];  // "$\\Data\\Fonts\\Jinx24font.fnt"
extern const char CircleShadow__13ResourceNames[];  // the textures and the mesh of the creature shadow
extern const char SquareShadow__13ResourceNames[];
extern const char CreatureShadow__13ResourceNames[];
extern const char* m_FlashMaterialNames__11CJinxedGame[3];
extern const char* m_FlashMaterialIndices__11CJinxedGame[3];

CActor* Make__22CAstaniTranslatingTextFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CAsteroidBeltFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__11CAttachmentFPCcPCcPCc(const char*, const char*, const char*);
CActor* CPlayerProxy____ct(const char*, const char*, const char*);
CActor* Make__Q26Bosses12CMonsterYabuFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q26Bosses6CMummyFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q26Bosses10CMummyBallFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q26Bosses12CNormalYabu1FPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q26Bosses12CNormalYabu2FPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q26Bosses6CSumo1FPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q26Bosses6CSumo2FPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q36Bosses12CNormalYabu216CYabuBigFireballFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q36Bosses12CNormalYabu118CYabuShadowWraith2FPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q36Bosses12CNormalYabu118CYabuSmallFireballFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__14CCentralIslandFPCcPCcPCc(const char*, const char*, const char*);
CActor* CTracker____ct(const char*, const char*, const char*);
CActor* Make__7CCloudsFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__15CSimpleCreatureFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__9CBlastBugFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__14CBoulderDasherFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CFlemblossom1FPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CFlemblossom2FPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__6CFlinkFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__8CFlopperFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__8CFlymbeeFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__9CGooBeastFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__11CHobbleTrodFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__5CHulkFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__6CKrunkFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CMiniGooBeastFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__7CModdaxFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__8CPodlingFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__7CPuggleFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__4CRexFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__12CShadowCreepFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CShadowMinionFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CShadowWraithFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__6CSharkFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__6CSliphFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__8CSnickerFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__8CSnuffleFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__7CTikTokFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__8CWhisperFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__10CYabuGuardFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__10CGeneratorFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__9CHudProxyFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__10CLightningFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__18CPlayerLineMonitorFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__7CMeteorFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q38MiniGame20CFallAwayGameReferee17CFallAwayPlatformFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q28MiniGame20CFallAwayGameRefereeFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q28MiniGame11CRingPickupFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q28MiniGame17CRingsGameRefereeFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q28MiniGame18CTriggeredPlatformFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__12COuterIslandFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__7CPlanetFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CPlayerObjectFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__12CPlayerProxyFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__23CPlayerProximityMonitorFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__12CScreenSlashFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__12CShardPickupFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__15CSkyColorSphereFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__10CStarFieldFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__4CSunFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CSynchronizedFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CTextIteratorFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__8CTrackerFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__12CAccentLightFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__9CWindShipFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__6CWingsFPCcPCcPCc(const char*, const char*, const char*);
// Strings of the inline functions in x_debug.hpp, x_file.hpp and x_memory.hpp, emitted by this file.
extern const char lbl_80272D78[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp\0OS HALTED in DebugHalt()\n";
extern const char lbl_80272DC0[] = "Filename not saved in release builds.";
extern const char lbl_80272DE8[] = "***** Heap report requested, but not supported with Main Heap Memory Manager. *****\n";

const char* SuperTreeFileName = "supertree%d.tre";
CJinxedGame* _g_JinxedGame = 0;
CLoadingScreen* s_pLoadingScreen = 0;
const char* m_ShadowBitmapFileNames__11CJinxedGame[2] = {CircleShadow__13ResourceNames, SquareShadow__13ResourceNames};  // shadow textures
const char* m_ShadowMeshFileNames__11CJinxedGame[2] = {CreatureShadow__13ResourceNames, 0};             // shadow meshes
int g_LastSavedGameIndex = 0;                                        // the save slot used last
extern const char* SAVE_GAME_NAME_STRING;
extern const char* lbl_802A78FC;
extern const char* HeartString_2425;
extern const char lbl_80272EA4[];
extern const char lbl_80272EE0[];
int lbl_8031CFB8;  // not used by this unit
int lbl_8031CFBC;
GeometryEntry s_FlashMaterials[3];
GeometryEntry s_FlashMaterialIndices[3];
double s_LoadingScreenTime;
double s_LastLoadingScreenUpdate;
int s_LoadingScreenFrame;

extern const CreationInfo lbl_802734BC[71];
extern const int HeartsInWorld[10];
extern const int lbl_8027371C[11];

int CheckForAndHandleControllersBeingUnplugged__11CJinxedGameFv(CJinxedGame*);
void HandleChangeInTopMostGameLevel__11CJinxedGameFv(CJinxedGame*);
void ResetAllGameLevelsExceptHub__11CJinxedGameFv(void);
void __sinit_JinxedGame_cpp(int, int);
void PostUpdate__11CJinxedGameFv(CJinxedGame*);
void DoAnyControllerInputSubstitutions__11CJinxedGameFv();
void ExecutePreUpdateTasks__11CJinxedGameFv(CJinxedGame*);
CHistory* GameHistory__11CJinxedGameCFv(CJinxedGame*);
CHistory* CheatHistory__11CJinxedGameCFv(CJinxedGame*);
CHistory* InventoryHistory__11CJinxedGameCFv(CJinxedGame*);
CHistory* HeartHistory__11CJinxedGameCFv(CJinxedGame*);
CHistory* OptionsHistory__11CJinxedGameCFv(CJinxedGame*);
CHistory* FrontEndHistory__11CJinxedGameCFv(CJinxedGame*);
int CJinxedGame__AbsoluteHeartNumber(int world, int heart);
}

static inline CGeometry* MakeGeometry(const char* name) {
    CGeometry* geometry;
    if (name)
        geometry = new CGeometry(name, 0, 0, 0);
    else
        geometry = 0;
    return geometry;
}
static inline CHistory* FindHistory(const char* name) {
    CHistory* history = Find__10CHistoriesCFPCc(_g_JinxedGame->histories, name);
    if (!history) LogWarning__5CGameFPCce(_g_JinxedGame, lbl_80272EE0, name);
    return history;
}
static inline CHistory* GameHistory(CJinxedGame* self) {
    if (!self->gameHistory) self->gameHistory = FindHistory(GameHistory__13ResourceNames);
    return self->gameHistory;
}
static inline CHistory* HeartHistory(CJinxedGame* self) {
    if (!self->heartHistory) self->heartHistory = FindHistory(HeartHistory__13ResourceNames);
    return self->heartHistory;
}
static inline CHistory* FrontEndHistory(CJinxedGame* self) {
    if (!self->frontEndHistory) self->frontEndHistory = FindHistory(FrontEndHistory__13ResourceNames);
    return self->frontEndHistory;
}
static inline CLevel* TopLevel(x_std::vector<CLevel*>& levels) {
    CLevel* level = 0;
    if (levels.end() > levels.begin()) level = levels.back();
    return level;
}
static inline CActor* FirstPlayer(CJinxedGame* self) {
    CActor* player = 0;
    for (int i = int(self->activeLevels.size()) - 1; !player && i >= 0; --i) {
        CLevel* level = self->activeLevels[i];
        if (PlayerCount__6CLevelCFv(level) > 0) player = Player__6CLevelCFi(level, 0);
    }
    return player;
}
static inline bool IsBetween(int value, int low, int high) { return value >= low && value <= high; }
static inline int CurrentMode() { return _g_Game->mode->mode; }
static inline bool HasMessage(CActor* actor) {
    return reinterpret_cast<ActorFields*>(actor)->unknown636 ||
           (m_Messages__19CTextMessageHandler && m_Messages__19CTextMessageHandler->last > m_Messages__19CTextMessageHandler->first);
}
static inline bool EndsWith(const char* text, int length, const char* end, int endLength) {
    bool ends = false;
    if (length >= endLength) ends = x_stricmp(text + length - endLength, end) == 0;
    return ends;
}

// 0x8015402C
CJinxedGame::CJinxedGame() : CGame("Jinxed") {
    unknown272 = 0;
    unknown280 = 0;
    unknown284 = 0;
    unknown316 = 0;
    unknown320 = 0;
    unknown288 = 0;
    unknown292 = 0;
    unknown296 = 0;
    unknown300 = 0;
    unknown304 = 0;
    unknown308 = 0;
    unknown312 = 0;
    unknown324 = 0;
    unknown332 = 0;
    unknown328 = 0;
    unknown352 = 0;
    unknown356 = 0;
    unknown360 = 0;
    unknown276 = 0;
    unknown368 = 0;
    unknown372 = 0;
    unknown264 = 0.0f;
    unknown268 = 0.0f;
    unknown336 = 1;
    unknown340 = 1;
    unknown344 = 1;
    unknown348 = 1;
    unknown364 = 1;
    SetGlobalRenderFlags__5CGameFUi(this, 0x3030000);
    topmostLevel = -1;
    worldActor = new CWorldActor;
    for (int i = 1; i >= 0; --i) CJinxedGame::m_ShadowMaterials[i] = -1;
    fill_PP9CGeometry_P9CGeometry___5x_stdFPP9CGeometryPP9CGeometryRCP9CGeometry(CJinxedGame::m_ShadowMeshes, CJinxedGame::m_ShadowMeshes + 2, 0);
    if (_g_pMaterialManager && _g_pMaterialManager->settings) _g_pMaterialManager->settings->unknown1060 = 75.0f;
    SetBufferSize__21CParticleSystemMemoryFi(&particleMemory, GetMemoryBufferRequirement__21CParticleSystemMemoryFiiii(0, 800, 0, 0), 1.0f);
}

// 0x801541E0
CJinxedGame::~CJinxedGame() {
    DeleteButtons__19CTextMessageHandlerFv();
    for (int i = 0; i < 2; ++i) {
        CMaterialManager__DeleteMaterial(_g_pMaterialManager, CJinxedGame::m_ShadowMaterials[i]);
        CJinxedGame::m_ShadowMaterials[i] = -1;
    }
    for (int i = 0; i < 2; ++i) {
        CGeometry* mesh = CJinxedGame::m_ShadowMeshes[i];
        CJinxedGame::m_ShadowMeshes[i] = 0;
        delete mesh;
    }
    if (s_pLoadingScreen) {
        delete s_pLoadingScreen;
        s_pLoadingScreen = 0;
    }
    delete savedGame;
}

extern "C" {

}

// 0x80154338: CJinxedGame::InitializeFileSystem
void CJinxedGame::InitializeFileSystem() {
    char name[128];
    CGame__InitializeFileSystem(this);
    int number = 0;
    do {
        x_sprintf__FPcPCce(name, SuperTreeFileName, number);
        if (!_STDIO_FileExists(DataFileName__5CGameCFPCc(this, name))) break;
        MountTree__16CTreeFileManagerFPCcbUi(treeFiles, DataFileName__5CGameCFPCc(this, name), 0, 0, 0);
        ++number;
    } while (number < 100);
    number = 0;
    do {
        x_sprintf__FPcPCce(name, "patch%d.tre", number);
        if (!_STDIO_FileExists(DataFileName__5CGameCFPCc(this, name))) break;
        MountTree__16CTreeFileManagerFPCcbUi(treeFiles, DataFileName__5CGameCFPCc(this, name), 0, 0, 0);
        ++number;
    } while (number < 100);
}

extern "C" {
// Block names of the object files, read by another unit.
extern const char lbl_80272E70[] = "ATTR";
extern const char lbl_80272E78[] = "OPEN";

}

// 0x80154448: CJinxedGame::Begin
void CJinxedGame::Begin(CGameSettings* unused) {
    delete unused;
    unused = 0;
    Begin__5CGameFP13CGameSettings(this, new CJinxedGameSettings);
    savedGame = new CMascotSavedGame;
    optionsHistory = 0;
    frontEndHistory = 0;
    unknown436 = 0;
    gameHistory = 0;
    cheatHistory = 0;
    inventoryHistory = 0;
    heartHistory = 0;
    playTime = 0.0f;
    optionsHistory = OptionsHistory__11CJinxedGameCFv(this);
    frontEndHistory = FrontEndHistory__11CJinxedGameCFv(this);
    optionsHistory->Item(6).Set(_g_Game->unknown216);
    if (frontEndHistory) frontEndHistory->Item(6).Set(1);
    frontEndHistory->Item(9).Set(0);
    fill_PP8CHistory_P8CHistory___5x_stdFPP8CHistoryPP8CHistoryRCP8CHistory(unknown400, unknown400 + 9, 0);
    SetRumbleIntensity__16CGameControllersFf(_g_Game->controllers, settings->rumbleIntensity);
    for (int i = 0; i < 2; ++i) {
        const char* name = m_ShadowBitmapFileNames__11CJinxedGame[i];
        if (name)
            CJinxedGame::m_ShadowMaterials[i] = LoadImageFile__16CMaterialManagerFPCcPiPi(_g_pMaterialManager, DataFileName__5CGameCFPCc(_g_Game, name), 0, 0);
        else
            CJinxedGame::m_ShadowMaterials[i] = -1;
    }
    for (int i = 0; i < 2; ++i) CJinxedGame::m_ShadowMeshes[i] = MakeGeometry(m_ShadowMeshFileNames__11CJinxedGame[i]);
    for (int i = 0; i < 3; ++i) {
        s_FlashMaterials[i].geometry = MakeGeometry(m_FlashMaterialNames__11CJinxedGame[i]);
        s_FlashMaterials[i].LoadId();
        s_FlashMaterialIndices[i].geometry = MakeGeometry(m_FlashMaterialIndices__11CJinxedGame[i]);
        s_FlashMaterialIndices[i].LoadId();
    }
    SetBrowserTitleText__18CMemoryUnitManagerFPc(unknown204, "Vexx");
    GameHistory__11CJinxedGameCFv(this);
    CheatHistory__11CJinxedGameCFv(this);
    InventoryHistory__11CJinxedGameCFv(this);
    HeartHistory__11CJinxedGameCFv(this);
    OptionsHistory__11CJinxedGameCFv(this);
    FrontEndHistory__11CJinxedGameCFv(this);
    LoadButtons__19CTextMessageHandlerFv();
    unsigned char speakers = OSGetSoundMode();
    switch (speakers) {
    case 0:
        AAA_SetSpeakerConfiguration(0, 0);
        optionsHistory->Item(15).Set(speakers);
        break;
    case 1:
        AAA_SetSpeakerConfiguration(1, 0);
        optionsHistory->Item(15).Set(speakers);
        break;
    default:
        AAA_SetSpeakerConfiguration(1, 0);
        optionsHistory->Item(15).Set(1);
        break;
    }
}

extern "C" {
extern const char lbl_80272EA4[] = "Could not find actor type '%s', so created default actor";
extern const char lbl_80272EE0[] = "Could not find history: %s";
const char* SAVE_GAME_NAME_STRING = "game";     // the name of a saved game file
const char* lbl_802A78FC = "options";  // the name of the options file

// 0x801548B0: CJinxedGame::CheckForAndHandleControllersBeingUnplugged
int CheckForAndHandleControllersBeingUnplugged__11CJinxedGameFv(CJinxedGame* self) {
    int handled = 0;
    if (!IsLevelPushScheduled__5CGameFv(self) && self->frontEndHistory && self->frame > 1 && self->frontEndHistory->Item(6).value == 0) {
        unsigned int now = self->controllers->connected;
        for (int i = 0; i < 8; ++i) {
            int connected = now & (1 << i);
            if (_g_Game->controllers->WasConnected(i) && !connected) {
                CLevelCreationInfo info;
                if (self->frontEndHistory->Item(6).value != 1) {
                    info.file = PauseLevelName__13ResourceNames;
                    CSoundManager__PauseAll(self->sounds);
                    info.dead = 1;
                    info.allowOthers = 0;
                    info.showLoading = 0;
                    info.rendered = 1;
                    PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo(self, info);
                    self->frontEndHistory->Item(6).Set(3);
                }
                self->frontEndHistory->Item(7).Set(1);
                SetHistoryItem__5CGameFUiiiiiP6CLevel(self, self->frontEndHistory->ItemId(15), i, 0, 0, 1, 0);
                handled = 1;
                break;
            }
        }
    }
    return handled;
}

// 0x80154A58: CJinxedGame::RestartLevel
void RestartLevel__11CJinxedGameFPCcPCc(CJinxedGame* self, const char* file, const char* start) {
    for (int i = int(self->activeLevels.size()) - 1; i >= 0; --i) {
        CLevel* level = self->activeLevels[i];
        if (level->Flags() & LEVEL_FREE_CAMERA) static_cast<CJinxedLevel*>(level)->unknown940->Reset();
    }
    if (!file || !*file) {
        RestartLevel__5CGameFPCc(self, start);
    } else {
        PopLevels__5CGameFv(self);
        CLevelCreationInfo info;
        info.file = file;
        info.dead = 0;
        info.allowOthers = 0;
        info.start = start;
        PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo(self, info);
    }
}

// 0x80154B88: whether the player reads a message
int AnyTextMessagesPending__11CJinxedGameFv(CJinxedGame* self) {
    bool reading = false;
    CPlayer* player = static_cast<CPlayer*>(FirstPlayer(self));
    if (player && player->unknown2884.get()) {
        reading = HasMessage(player->unknown2884.get());
    }
    return reading;
}

}

// 0x80154C78: CJinxedGame::AssignMemoryUnitData
void CJinxedGame::AssignMemoryUnitData(CMemoryUnitData& data) {
    data.title = "Vexx";
    data.titleLength = data.title.length();
    unsigned int position = data.file.find("new", 0);
    if (position != npos__Q25x_std6string) data.file.resize(position, 0);
    if (data.file.compare(0, x_strlen(SAVE_GAME_NAME_STRING), SAVE_GAME_NAME_STRING) == 0) {
        data.type = 0;
        int digit = data.file[data.file.length() - 1];
        if (IsBetween(digit, '0', '3')) {
            int slot = digit - '0';
            data.slot = slot;
            SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, FindHistoryItem__10CHistoriesCFPCcUs(_g_JinxedGame->histories, MemoryUnitHistory__13ResourceNames, 10), data.slot, 0, 0, 1, 0);
            g_LastSavedGameIndex = slot;
        } else {
            data.slot = g_LastSavedGameIndex;
        }
        FillSavedGameBuffer__16CMascotSavedGameFv(savedGame);
        data.buffer = CMascotSavedGame__SavedGameBuffer(savedGame);
        if (data.operation == 1) {
            int hearts = GetHeartsCollectedFromSavedGameStream__16CMascotSavedGameFv(savedGame);
            SetSaveGamesHeartsCollected__16CMascotSavedGameFii(savedGame, g_LastSavedGameIndex, hearts);
        }
        if (CurrentMode() == 4 || CurrentMode() == 3) {
            char text[32];
            data.title += "Save";
            int slot = data.slot;
            x_sprintf__FPcPCce(text, "%d Hearts:%d", slot + 1, CMascotSavedGame__GetSaveGamesHeartsCollected(savedGame, slot));
            data.title += text;
        }
    } else if (data.file.compare("options") == 0) {
        data.type = 1;
        data.slot = 0;
        if (data.operation == 1) FillOptionsSaveBuffer__16CMascotSavedGameFv(savedGame);
        if (CurrentMode() == 4)
            data.title += "Options";
        else if (CurrentMode() == 3)
            data.title = "Options";
        data.buffer = CMascotSavedGame__OptionsSaveBuffer(savedGame);
    }
}

extern "C" {
const char* HeartString_2425 = "Hearts:";  // comes before the number of hearts in a file title

}

// 0x80154EFC: CJinxedGame::HandleLoadDataComplete
void CJinxedGame::HandleLoadDataComplete(CMemoryUnitData& data) {
    if (data.file.compare(0, x_strlen(SAVE_GAME_NAME_STRING), SAVE_GAME_NAME_STRING) == 0) {
        ProcessSavedGameBuffer__16CMascotSavedGameFv(savedGame);
        SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, FindHistoryItem__10CHistoriesCFPCcUs(_g_JinxedGame->histories, MemoryUnitHistory__13ResourceNames, 10), g_LastSavedGameIndex, 0, 0, 1, 0);
        int hearts = GetHeartsCollectedFromSavedGameStream__16CMascotSavedGameFv(savedGame);
        SetSaveGamesHeartsCollected__16CMascotSavedGameFii(savedGame, g_LastSavedGameIndex, hearts);
    } else {
        ProcessOptionsSaveBuffer__16CMascotSavedGameFv(savedGame);
        unsigned char speakers = OSGetSoundMode();
        if (speakers == 0) {
            optionsHistory->Item(15).Set(speakers);
            AAA_SetSpeakerConfiguration(0, 0);
        } else {
            CHistoryValue& item = optionsHistory->Item(15);
            switch (item.value) {
            case 0:
                item.Set(1);
                AAA_SetSpeakerConfiguration(1, 0);
                OSSetSoundMode(1);
                break;
            case 1:
                AAA_SetSpeakerConfiguration(1, 0);
                OSSetSoundMode(1);
                break;
            case 2:
                AAA_SetSpeakerConfiguration(2, 0);
                OSSetSoundMode(1);
                break;
            default:
                AAA_SetSpeakerConfiguration(1, 0);
                OSSetSoundMode(1);
                break;
            }
        }
    }
    _g_Game->OnHistoryChanged();
}

// 0x8015509C: takes over the directory of the memory card
void CJinxedGame::HandleCheckAvailableSpaceComplete(CMemoryUnitData& data) {
    if (data.file.compare(0, x_strlen(SAVE_GAME_NAME_STRING), SAVE_GAME_NAME_STRING) == 0) {
        if (data.hasFiles > 0) {
            for (int i = 0; i < data.fileCount; ++i) {
                int exists = 0;
                if (data.files[i].exists) exists = 1;
                SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, FindHistoryItem__10CHistoriesCFPCcUs(_g_Game->histories, MemoryUnitHistory__13ResourceNames, i + 2), exists, 0, 0, 1, 0);
                if (!exists) {
                    SetSaveGamesHeartsCollected__16CMascotSavedGameFii(savedGame, i, -1);
                } else if (CurrentMode() != 2) {
                    x_std::string name(data.files[i].name);
                    unsigned int position = name.rfind(HeartString_2425, npos__Q25x_std6string);
                    if (position != npos__Q25x_std6string) {
                        int hearts = x_atoi__FPCc(name.substr(position + x_strlen(HeartString_2425), npos__Q25x_std6string).data);
                        SetSaveGamesHeartsCollected__16CMascotSavedGameFii(savedGame, i, hearts);
                    } else {
                        SetSaveGamesHeartsCollected__16CMascotSavedGameFii(savedGame, i, -1);
                    }
                }
            }
        }
        SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, FindHistoryItem__10CHistoriesCFPCcUs(_g_Game->histories, MemoryUnitHistory__13ResourceNames, 11), data.hasFiles, 0, 0, 1, 0);
    }
    if (CurrentMode() == 4) data.freeBlocks = 72;
    SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, FindHistoryItem__10CHistoriesCFPCcUs(_g_Game->histories, MemoryUnitHistory__13ResourceNames, 13), data.freeBlocks, 0, 0, 1, 0);
}

// 0x8015530C: CJinxedGame::UpdateLoadingScreen
void CJinxedGame::UpdateLoadingScreen() {
    if (showsLoadingScreen) {
        s_LoadingScreenTime += x_GetTime__Fv() - s_LastLoadingScreenUpdate;
        s_LastLoadingScreenUpdate = x_GetTime__Fv();
        if (s_LoadingScreenTime > 0.05f) {
            ++s_LoadingScreenFrame;
            s_LoadingScreenTime = 0.0;
            if (!_g_Game->settings->skipLoadingScreen) RenderLoadingScreen();
        }
        CGame__UpdateLoadingScreen(this);
    }
}

// 0x801553D0: CJinxedGame::HandleChangeInConnectedControllers
void CJinxedGame::HandleChangeInConnectedControllers(unsigned int before, unsigned int now) {
    if (frontEndHistory) {
        switch (frontEndHistory->Item(6).value) {
        case 0:
        case 1:
        case 2: break;
        case 3: {
            int handled = 0;
            for (int i = 0; i < 4 && !handled; ++i) {
                int connected = now & (1 << i);
                if ((before & (1 << i)) != connected) {
                    if (!connected)
                        Print__7CDebugIFiPCce(&lbl_80309C00, 0, "removed %d\n", i + 1);
                    else
                        Print__7CDebugIFiPCce(&lbl_80309C00, 0, "added %d\n", i + 1);
                    if (_g_Game->controllers->WasConnected(i) && !connected) {
                        frontEndHistory->Item(7).Set(1);
                        SetHistoryItem__5CGameFUiiiiiP6CLevel(this, frontEndHistory->ItemId(15), i, 0, 0, 1, 0);
                        CLevelCreationInfo info;
                        info.file = ControllerLevelName__13ResourceNames;
                        info.dead = 1;
                        info.allowOthers = 0;
                        info.showLoading = 0;
                        info.rendered = 1;
                        PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo(this, info);
                        handled = 1;
                    }
                }
            }
        }
        }
    }
    HandleChangeInConnectedControllers__5CGameFUiUi(this, before, now);
}

extern "C" {
// 0x801555B4: whether the pause screen is open
int PauseScreenActive__11CJinxedGameFv(CJinxedGame* self) {
    if (FrontEndHistory(self)) return FrontEndHistory(_g_JinxedGame)->Item(6).value == 3;
    return 0;
}

}

// 0x801556A0: CJinxedGame::ReplacementFont
const char* CJinxedGame::ReplacementFont(const char* name, char*) const {
    int length = x_strlen(name);
    static const char* proportional = "Proportional.fnt";
    static const int proportionalLength = x_strlen(proportional);
    static const char* onScreen = "onscreen.fnt";
    static const int onScreenLength = x_strlen(onScreen);
    static const char* turok = "turokfont_regular.fnt";
    static const int turokLength = x_strlen(turok);
    if (EndsWith(name, length, proportional, proportionalLength)) {
        name = DefaultFont__13ResourceNames;
    } else if (EndsWith(name, length, onScreen, onScreenLength)) {
        name = DefaultFont__13ResourceNames;
    } else if (EndsWith(name, length, turok, turokLength)) {
        name = DefaultFont__13ResourceNames;
    }
    return name;
}

extern "C" {
// A message of an inline function, not used in this build.
extern const char lbl_80272F9C[] = "Blocking on an async load for CRC=%x.\n";

// 0x8015580C: tells the other world levels that a new level is on top
void HandleChangeInTopMostGameLevel__11CJinxedGameFv(CJinxedGame* self) {
    CLevel* top = TopmostLevel__5CGameCFUiii(self, 1, 0, 0);
    int trigger = 2048;
    for (int i = 0; i < int(self->activeLevels.size()); ++i) {
        CLevel* level = self->activeLevels[i];
        if (level != top && (level->Flags() & LEVEL_WORLD) && !level->m_isStandby && level->m_frame) TriggerLinks__6CLevelFsP6CActorPCv(level, 28, 0, &trigger);
    }
    for (int i = 0; i < int(self->standbyLevels.size()); ++i) {
        CLevel* level = self->standbyLevels[i];
        if (level != top && (level->Flags() & LEVEL_WORLD) && !level->m_isStandby && level->m_frame) TriggerLinks__6CLevelFsP6CActorPCv(level, 28, 0, &trigger);
    }
}

// 0x80155974: removes the world levels
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void RemoveAllGameLevelsExceptHub__11CJinxedGameFv(CJinxedGame* self) {
    for (int i = 0; i < int(self->activeLevels.size()); ++i) {
        CLevel* level = self->activeLevels[i];
        if ((level->Flags() & LEVEL_WORLD) && !level->m_isStandby && (level->m_properties.m_state & 1) == 0) RemoveLevel__5CGameFP6CLevel(self, level);
    }
    for (int i = 0; i < int(self->standbyLevels.size()); ++i) {
        CLevel* level = self->standbyLevels[i];
        if ((level->Flags() & LEVEL_WORLD) && !level->m_isStandby && (level->m_properties.m_state & 1) == 0) RemoveLevel__5CGameFP6CLevel(self, level);
    }
}

// 0x80155AA0: reloads the world levels before the next update
void NextFrameResetAllGameLevelsExceptHub__11CJinxedGameFv(CJinxedGame* self) {
    CJinxedGame* game = _g_JinxedGame;
    int trigger = 2048;
    for (int i = 0; i < int(game->activeLevels.size()); ++i) {
        CLevel* level = game->activeLevels[i];
        TriggerLinks__6CLevelFsP6CActorPCv(level, 28, 0, &trigger);
        StopSounds__6CLevelFv(level);
    }
    for (int i = 0; i < int(game->standbyLevels.size()); ++i) {
        CLevel* level = game->standbyLevels[i];
        TriggerLinks__6CLevelFsP6CActorPCv(level, 28, 0, &trigger);
        StopSounds__6CLevelFv(level);
    }
    self->preUpdateTasks.push_back(ResetAllGameLevelsExceptHub__11CJinxedGameFv);
}

// 0x80155BC8: the task of NextFrameResetAllGameLevelsExceptHub__11CJinxedGameFv
void ResetAllGameLevelsExceptHub__11CJinxedGameFv(void) {
    CJinxedGame* game = _g_JinxedGame;
    for (int i = 0; i < int(game->activeLevels.size()); ++i) {
        CLevel* level = game->activeLevels[i];
        if ((level->Flags() & LEVEL_WORLD) && !level->m_isStandby && (level->m_properties.m_state & 1) == 0) level->Reload(1);
    }
    for (int i = 0; i < int(game->standbyLevels.size()); ++i) {
        CLevel* level = game->standbyLevels[i];
        if ((level->Flags() & LEVEL_WORLD) && !level->m_isStandby && (level->m_properties.m_state & 1) == 0) level->Reload(1);
    }
}

// 0x80155D18: the static initializers and destructors of this unit
void __sinit_JinxedGame_cpp(int initialize, int priority) {
    if (priority == 65535) {
        if (initialize) {
            lbl_8031CFBC = 0;
            for (int i = 0; i < 3; ++i) {
                s_FlashMaterials[i].geometry = 0;
                s_FlashMaterials[i].id = -1;
            }
            for (int i = 0; i < 3; ++i) {
                s_FlashMaterialIndices[i].geometry = 0;
                s_FlashMaterialIndices[i].id = -1;
            }
        } else {
            if (s_FlashMaterialIndices) {
                GeometryEntry* entry = s_FlashMaterialIndices + 3;
                while (entry != s_FlashMaterialIndices) {
                    --entry;
                    delete entry->geometry;
                }
            }
            if (s_FlashMaterials) {
                GeometryEntry* entry = s_FlashMaterials + 3;
                while (entry != s_FlashMaterials) {
                    --entry;
                    delete entry->geometry;
                }
            }
        }
    }
}

}

// 0x80155E54: CJinxedGame::StartupLevelFileName
const char* CJinxedGame::StartupLevelFileName() const { return StartupLevelName__13ResourceNames; }

extern "C" {
// 0x80155E60
void MakeGame() {
    _g_GameAllocator = MakeGameAllocator();
    TestGameAllocator();
    _g_JinxedGame = new CJinxedGame;
}

}

// 0x80155EA8: CJinxedGame::Name
const char* CJinxedGame::Name() const { return "Jinxed"; }

// 0x80155EB4
int CJinxedGame::DefaultSoundUpdateDistance() const { return 20; }

// 0x80155EBC: CJinxedGame::Update
void CJinxedGame::Update(float dt) {
    DoAnyControllerInputSubstitutions__11CJinxedGameFv();
    ExecutePreUpdateTasks__11CJinxedGameFv(this);
    CheckForAndHandleControllersBeingUnplugged__11CJinxedGameFv(this);
    Update__5CGameFf(this, dt);
    CLevel* top = TopmostLevel__5CGameCFUiii(this, 1, 0, 0);
    int id = -1;
    if (top) id = top->m_id;
    if (id != topmostLevel) {
        topmostLevel = id;
        HandleChangeInTopMostGameLevel__11CJinxedGameFv(this);
    }
    PostUpdate__11CJinxedGameFv(this);
}

extern "C" {
// 0x80155F54
// Name INFERRED (not recovered): describes what the code does.
void PostUpdate__11CJinxedGameFv(CJinxedGame*) {}

// 0x80155F58
void DoAnyControllerInputSubstitutions__11CJinxedGameFv() {
    for (int i = 0; i < 8; ++i) {
    }
}

}

// 0x80155F68
void CJinxedGame::GetLightingParameters(CLightingParameters& parameters) const {
    int* values = reinterpret_cast<int*>(&parameters);
    values[0] = 1;
    values[1] = 1;
    values[2] = 1;
}

// 0x80155F7C: CJinxedGame::CreateLevel
CLevel* CJinxedGame::CreateLevel(const char* name) { return new CJinxedLevel(name); }

// 0x80155FB4: CJinxedGame::CreateActor
CActor* CJinxedGame::CreateActor(CLevel* level, const char* name, const char* type, const char* values) {
    CActor* actor;
    const CreationInfo* info = FindCreationInfo__13ActorCreationFPCcPCQ213ActorCreation13CCreationInfoi(type, lbl_802734BC, 71);
    if (!info)
        actor = CreateActor__5CGameFP6CLevelPCcPCcPCc(this, level, name, type, values);
    else if (!info->create)
        actor = new CActor(name, type, values);
    else
        actor = info->create(name, type, values);
    if (!actor) {
        if (type && *type) LogWarning__5CGameFPCce(this, lbl_80272EA4, type);
        actor = new CActor(name, type, values);
    }
    return actor;
}

// 0x801560AC
CLinkCause* CJinxedGame::CreateLinkCause(const char* name) {
    CLinkCause* cause = CreateLinkCause__5CGameFPCc(this, name);
    if (!cause) cause = CreateCause__10CGameCausePCc(name);
    return cause;
}

// 0x801560E8
CLinkEvent* CJinxedGame::CreateLinkEvent(const char* name) {
    CLinkEvent* event = CreateLinkEvent__5CGameFPCc(this, name);
    if (!event) event = CreateLinkEvent__10CGameEventPCc(name);
    return event;
}

// 0x80156124
CLinkConditional* CJinxedGame::CreateLinkConditional(const char* name) {
    CLinkConditional* conditional = CreateLinkConditional__5CGameFPCc(this, name);
    if (!conditional) conditional = CreateLinkConditional__16CGameConditionalPCc(name);
    return conditional;
}

// 0x80156160: CJinxedGame::CreateMaterial
void* CJinxedGame::CreateMaterial(const char* name) { return new CJinxedMaterial(name); }

extern "C" {
// 0x80156198: CJinxedGame::Player
CActor* Player__11CJinxedGameCFv(CJinxedGame* self) { return FirstPlayer(self); }

}

// 0x80156228
void* CJinxedGame::CreatePath() const { return new CGamePath; }
// 0x8015626C
void* CJinxedGame::CreatePathNode() const { return new CGamePathNode; }
// 0x801562B0: CJinxedGame::CreateNavigationNode
void* CJinxedGame::CreateNavigationNode() const { return new CGameNavNode; }
// 0x801562F4: CJinxedGame::CreateNavigationLink
void* CJinxedGame::CreateNavigationLink() const { return new CGameNavLink; }
// 0x80156338: CJinxedGame::CreateNavigationData
void* CJinxedGame::CreateNavigationData() const { return new CGameNavData; }

extern "C" {
// 0x8015637C: CJinxedGame::GameHistory
CHistory* GameHistory__11CJinxedGameCFv(CJinxedGame* self) { return GameHistory(self); }

// 0x801563F4: CJinxedGame::CheatHistory
CHistory* CheatHistory__11CJinxedGameCFv(CJinxedGame* self) {
    if (!self->cheatHistory) self->cheatHistory = FindHistory(CheatHistory__13ResourceNames);
    return self->cheatHistory;
}

// 0x8015646C: CJinxedGame::InventoryHistory
CHistory* InventoryHistory__11CJinxedGameCFv(CJinxedGame* self) {
    if (!self->inventoryHistory) self->inventoryHistory = FindHistory(InventoryHistory__13ResourceNames);
    return self->inventoryHistory;
}

// 0x801564E4: CJinxedGame::HeartHistory
CHistory* HeartHistory__11CJinxedGameCFv(CJinxedGame* self) { return HeartHistory(self); }

// 0x8015655C: CJinxedGame::OptionsHistory
CHistory* OptionsHistory__11CJinxedGameCFv(CJinxedGame* self) {
    if (!self->optionsHistory) self->optionsHistory = FindHistory(OptionsHistory__13ResourceNames);
    return self->optionsHistory;
}

// 0x801565D4: CJinxedGame::FrontEndHistory
CHistory* FrontEndHistory__11CJinxedGameCFv(CJinxedGame* self) { return FrontEndHistory(self); }

// 0x8015664C: CJinxedGame::VexxPowerLevel
int VexxPowerLevel__11CJinxedGameCFv(CJinxedGame* self) {
    int level = 0;
    if (self->gameHistory) level = self->gameHistory->Item(96).value;
    return level;
}

// 0x80156668: CJinxedGame::VexxPowerLimit
int VexxPowerLimit__11CJinxedGameCFv(CJinxedGame* self) {
    int limit = 0;
    if (self->gameHistory) limit = self->gameHistory->Item(97).value;
    return limit;
}

// 0x80156684: CJinxedGame::VexxPowerIsOn
int VexxPowerIsOn__11CJinxedGameCFv(CJinxedGame* self) {
    int on = 0;
    if (self->gameHistory) on = self->gameHistory->Item(98).value != 0;
    return on;
}

// 0x801566B0: CJinxedGame::SetVexxPowerOn
void SetVexxPowerOn__11CJinxedGameFi(CJinxedGame* self, int on) {
    if (self->gameHistory) SetHistoryItem__5CGameFUiiiiiP6CLevel(self, self->gameHistory->ItemId(98), on ? 1 : 0, 0, 0, 1, 0);
}

// 0x80156708: CJinxedGame::SetVexxPowerLevel
void SetVexxPowerLevel__11CJinxedGameFi(CJinxedGame* self, int level) {
    if (self->gameHistory) {
        int limit = self->gameHistory->Item(97).value;
        self->gameHistory->Item(96).Set(min_i___5x_stdFRCiRCi(level, limit));
    }
}

// 0x8015676C
int CurrentShards__11CJinxedGameCFv(CJinxedGame* self) {
    return self->gameHistory ? self->gameHistory->Item(7).value : 0;
}

// 0x8015678C
int CurrentFragments__11CJinxedGameCFv(CJinxedGame* self) {
    return self->gameHistory ? self->gameHistory->Item(8).value : 0;
}

// 0x801567AC: the total number of hearts collected
int GetTotalHeartsCollected__11CJinxedGameFv(CJinxedGame* self) { return GameHistory(self)->Item(9).value; }

// 0x8015682C: CJinxedGame::SetTotalHeartsCollected
void SetTotalHeartsCollected__11CJinxedGameFi(CJinxedGame* self, int hearts) { GameHistory(self)->Item(9).Set(hearts); }

// 0x801568BC
int CJinxedGame__HeartWasPickedUp(CJinxedGame* self, int world, int heart) {
    int picked = 0;
    CHistory* history = HeartHistory(self);
    if (history) picked = history->Item(CJinxedGame__AbsoluteHeartNumber(world, heart)).value != 0;
    return picked;
}

}

// 0x80156978
void CJinxedGame::OnHistoryChanged() {}

// 0x8015697C
void CJinxedGame::ResetHistories(int all) {
    CActorInstanceValues__ResetValues(actorValues);
    if (levelEntryTasks.Exists()) Clear__16CLevelEntryTasksFv(levelEntryTasks);
    CGame__ResetHistories(this, all);
}

// 0x801569DC
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CJinxedGame::HandleLoadDataFailed(CMemoryUnitData& data) {
    if (data.file.compare(0, x_strlen(lbl_802A78FC), lbl_802A78FC) && CurrentMode() == 2 && savedGame->checking) {
        SetSaveGamesHeartsCollected__16CMascotSavedGameFii(savedGame, savedGame->checkedSlot, 0);
        CMascotSavedGame__SetUpNextCheckSaveGameHeartsCollected(savedGame);
    }
}

// 0x80156A6C: CJinxedGame::HandleSaveDataComplete
void CJinxedGame::HandleSaveDataComplete(CMemoryUnitData& data) {
    int hearts = GetHeartsCollectedFromSavedGameStream__16CMascotSavedGameFv(savedGame);
    if (data.type == 0) SetSaveGamesHeartsCollected__16CMascotSavedGameFii(savedGame, data.slot, hearts);
}

// 0x80156ABC
void CJinxedGame::HandleDeleteDataComplete(CMemoryUnitData& data) { SetSaveGamesHeartsCollected__16CMascotSavedGameFii(savedGame, data.slot, -1); }

// 0x80156AE8
void CJinxedGame::HandleCheckFileExistComplete(CMemoryUnitData&) {}

extern "C" {
// 0x80156AEC: CJinxedGame::SetSaveGamesHeartsChecked
void SetSaveGamesHeartsChecked__11CJinxedGameFv(CJinxedGame*) {
    SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, FindHistoryItem__10CHistoriesCFPCcUs(_g_JinxedGame->histories, MemoryUnitHistory__13ResourceNames, 19), 1, 0, 0, 1, 0);
}

}

// 0x80156B54: CJinxedGame::ShadowMaterial
int CJinxedGame::ShadowMaterial(int shape) const {
    int material = -1;
    if (static_cast<unsigned int>(shape) <= 1) material = CJinxedGame::m_ShadowMaterials[shape];
    return material;
}

// 0x80156B74: CJinxedGame::ShadowMesh
CGeometry* CJinxedGame::ShadowMesh(int shape) const { return CJinxedGame::m_ShadowMeshes[shape]; }

// 0x80156B88
void CJinxedGame::InitializeLoadingScreen() {
    if (!showsLoadingScreen) {
        s_LoadingScreenFrame = 0;
        if (!s_pLoadingScreen) s_pLoadingScreen = new CLoadingScreen;
        showsLoadingScreen = 1;
        s_LoadingScreenTime = 1.0;
        CGame__InitializeLoadingScreen(this);
    }
}

// 0x80156C04
void CJinxedGame::RenderLoadingScreen() {
    if (showsLoadingScreen) {
        currentLevel = TopLevel(activeLevels);
        s_pLoadingScreen->slot5();
        currentLevel = 0;
        CGame__RenderLoadingScreen(this);
    }
}

// 0x80156C88
void CJinxedGame::DestroyLoadingScreen() {
    if (showsLoadingScreen) {
        showsLoadingScreen = 0;
        DestroyLoadingScreen__5CGameFv(this);
    }
}

// 0x80156CC0
const char* CJinxedGame::LevelDebugDisplayName(const char* name) const { return name; }

// 0x80156CC8
void CJinxedGame::PrepareLevelSelectionList(PrelistedLevels&) {}

extern "C" {
// 0x80156CCC: CJinxedGame::SetLevelEntryTasks
CLevelEntryTasks* SetLevelEntryTasks__11CJinxedGameFv(CJinxedGame* self) {
    if (!self->levelEntryTasks) self->levelEntryTasks = new CLevelEntryTasks;
    return self->levelEntryTasks;
}

}

// 0x80156D2C: CJinxedGame::CreateDeity
void* CJinxedGame::CreateDeity(const char* name, const char* type, const char*) { return new CVexxDeity(name, type); }

extern "C" {
// 0x80156D6C
int CJinxedGame__HeartsInWorld(int world) { return HeartsInWorld[world]; }

// 0x80156D80
int CJinxedGame__AbsoluteHeartNumber(int world, int heart) { return lbl_8027371C[world] + heart; }

// 0x80156D98: CJinxedGame::ExecutePreUpdateTasks
void ExecutePreUpdateTasks__11CJinxedGameFv(CJinxedGame* self) {
    if (self->preUpdateTasks.end() > self->preUpdateTasks.begin()) {
        PreUpdateTasks tasks;
        tasks.swap(self->preUpdateTasks);
        PreUpdateTask* first = tasks.begin();
        PreUpdateTask* end = tasks.end();
        for (PreUpdateTask* task = first; task != end; ++task) (*task)();
    }
}

}

// 0x80156E24
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
CParticleSystemMemory* CJinxedGame::slot52() { return &particleMemory; }

extern "C" {
// 0x80156E2C
void _GLOBAL__I_JinxedGame_cpp() { __sinit_JinxedGame_cpp(1, 65535); }
// 0x80156E58
void _GLOBAL__D_JinxedGame_cpp() { __sinit_JinxedGame_cpp(0, 65535); }

// The actor types that the game can create by name.
CActor* Make__22CAstaniTranslatingTextFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CAsteroidBeltFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__11CAttachmentFPCcPCcPCc(const char*, const char*, const char*);
CActor* CPlayerProxy____ct(const char*, const char*, const char*);
CActor* Make__Q26Bosses12CMonsterYabuFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q26Bosses6CMummyFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q26Bosses10CMummyBallFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q26Bosses12CNormalYabu1FPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q26Bosses12CNormalYabu2FPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q26Bosses6CSumo1FPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q26Bosses6CSumo2FPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q36Bosses12CNormalYabu216CYabuBigFireballFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q36Bosses12CNormalYabu118CYabuShadowWraith2FPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q36Bosses12CNormalYabu118CYabuSmallFireballFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__14CCentralIslandFPCcPCcPCc(const char*, const char*, const char*);
CActor* CTracker____ct(const char*, const char*, const char*);
CActor* Make__7CCloudsFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__15CSimpleCreatureFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__9CBlastBugFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__14CBoulderDasherFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CFlemblossom1FPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CFlemblossom2FPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__6CFlinkFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__8CFlopperFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__8CFlymbeeFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__9CGooBeastFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__11CHobbleTrodFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__5CHulkFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__6CKrunkFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CMiniGooBeastFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__7CModdaxFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__8CPodlingFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__7CPuggleFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__4CRexFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__12CShadowCreepFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CShadowMinionFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CShadowWraithFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__6CSharkFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__6CSliphFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__8CSnickerFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__8CSnuffleFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__7CTikTokFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__8CWhisperFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__10CYabuGuardFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__10CGeneratorFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__9CHudProxyFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__10CLightningFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__18CPlayerLineMonitorFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__7CMeteorFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q38MiniGame20CFallAwayGameReferee17CFallAwayPlatformFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q28MiniGame20CFallAwayGameRefereeFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q28MiniGame11CRingPickupFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q28MiniGame17CRingsGameRefereeFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__Q28MiniGame18CTriggeredPlatformFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__12COuterIslandFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__7CPlanetFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CPlayerObjectFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__12CPlayerProxyFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__23CPlayerProximityMonitorFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__12CScreenSlashFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__12CShardPickupFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__15CSkyColorSphereFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__10CStarFieldFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__4CSunFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CSynchronizedFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__13CTextIteratorFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__8CTrackerFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__12CAccentLightFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__9CWindShipFPCcPCcPCc(const char*, const char*, const char*);
CActor* Make__6CWingsFPCcPCcPCc(const char*, const char*, const char*);
extern const CreationInfo lbl_802734BC[] = {
    {"Astani text", Make__22CAstaniTranslatingTextFPCcPCcPCc},
    {"AsteroidBelt", Make__13CAsteroidBeltFPCcPCcPCc},
    {"Attachment", Make__11CAttachmentFPCcPCcPCc},
    {"AutoAdmin", CPlayerProxy____ct},
    {"Bosses: MonsterYabu", Make__Q26Bosses12CMonsterYabuFPCcPCcPCc},
    {"Bosses: Mummy", Make__Q26Bosses6CMummyFPCcPCcPCc},
    {"Bosses: MummyBall", Make__Q26Bosses10CMummyBallFPCcPCcPCc},
    {"Bosses: NormalYabu1", Make__Q26Bosses12CNormalYabu1FPCcPCcPCc},
    {"Bosses: NormalYabu2", Make__Q26Bosses12CNormalYabu2FPCcPCcPCc},
    {"Bosses: Sumo1", Make__Q26Bosses6CSumo1FPCcPCcPCc},
    {"Bosses: Sumo2", Make__Q26Bosses6CSumo2FPCcPCcPCc},
    {"Bosses: YabuBigFireball", Make__Q36Bosses12CNormalYabu216CYabuBigFireballFPCcPCcPCc},
    {"Bosses: YabuShadowWraith", Make__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFPCcPCcPCc},
    {"Bosses: YabuShadowWraith2", Make__Q36Bosses12CNormalYabu118CYabuShadowWraith2FPCcPCcPCc},
    {"Bosses: YabuSmallFireball", Make__Q36Bosses12CNormalYabu118CYabuSmallFireballFPCcPCcPCc},
    {"CentralIsland", Make__14CCentralIslandFPCcPCcPCc},
    {"CinemaDarby", CTracker____ct},
    {"Clouds", Make__7CCloudsFPCcPCcPCc},
    {"Creature", Make__15CSimpleCreatureFPCcPCcPCc},
    {"Creature: BlastBug", Make__9CBlastBugFPCcPCcPCc},
    {"Creature: BoulderDasher", Make__14CBoulderDasherFPCcPCcPCc},
    {"Creature: Flemblossom1", Make__13CFlemblossom1FPCcPCcPCc},
    {"Creature: Flemblossom2", Make__13CFlemblossom2FPCcPCcPCc},
    {"Creature: Flink", Make__6CFlinkFPCcPCcPCc},
    {"Creature: Flopper", Make__8CFlopperFPCcPCcPCc},
    {"Creature: Flymbee", Make__8CFlymbeeFPCcPCcPCc},
    {"Creature: GooBeast", Make__9CGooBeastFPCcPCcPCc},
    {"Creature: HobbleTrod", Make__11CHobbleTrodFPCcPCcPCc},
    {"Creature: Hulk", Make__5CHulkFPCcPCcPCc},
    {"Creature: Krunk", Make__6CKrunkFPCcPCcPCc},
    {"Creature: MiniGooBeast", Make__13CMiniGooBeastFPCcPCcPCc},
    {"Creature: Moddax", Make__7CModdaxFPCcPCcPCc},
    {"Creature: Podling", Make__8CPodlingFPCcPCcPCc},
    {"Creature: Puggle", Make__7CPuggleFPCcPCcPCc},
    {"Creature: Rex", Make__4CRexFPCcPCcPCc},
    {"Creature: ShadowCreep", Make__12CShadowCreepFPCcPCcPCc},
    {"Creature: ShadowMinion", Make__13CShadowMinionFPCcPCcPCc},
    {"Creature: ShadowWraith", Make__13CShadowWraithFPCcPCcPCc},
    {"Creature: Shark", Make__6CSharkFPCcPCcPCc},
    {"Creature: Sliph", Make__6CSliphFPCcPCcPCc},
    {"Creature: Snicker", Make__8CSnickerFPCcPCcPCc},
    {"Creature: Snuffle", Make__8CSnuffleFPCcPCcPCc},
    {"Creature: TikTok", Make__7CTikTokFPCcPCcPCc},
    {"Creature: Whisper", Make__8CWhisperFPCcPCcPCc},
    {"Creature: YabuGuard", Make__10CYabuGuardFPCcPCcPCc},
    {"Generator", Make__10CGeneratorFPCcPCcPCc},
    {"Hud proxy", Make__9CHudProxyFPCcPCcPCc},
    {"Lightning", Make__10CLightningFPCcPCcPCc},
    {"LineMonitor", Make__18CPlayerLineMonitorFPCcPCcPCc},
    {"Meteor", Make__7CMeteorFPCcPCcPCc},
    {"MiniGame: FallAwayPlatform", Make__Q38MiniGame20CFallAwayGameReferee17CFallAwayPlatformFPCcPCcPCc},
    {"MiniGame: FallAwayReferee", Make__Q28MiniGame20CFallAwayGameRefereeFPCcPCcPCc},
    {"MiniGame: RingPickup", Make__Q28MiniGame11CRingPickupFPCcPCcPCc},
    {"MiniGame: RingsReferee", Make__Q28MiniGame17CRingsGameRefereeFPCcPCcPCc},
    {"MiniGame: TriggeredPlatform", Make__Q28MiniGame18CTriggeredPlatformFPCcPCcPCc},
    {"OuterIsland", Make__12COuterIslandFPCcPCcPCc},
    {"Planet", Make__7CPlanetFPCcPCcPCc},
    {"PLAYER", Make__13CPlayerObjectFPCcPCcPCc},
    {"PlayerProxy", Make__12CPlayerProxyFPCcPCcPCc},
    {"ProximityMonitor", Make__23CPlayerProximityMonitorFPCcPCcPCc},
    {"Screen slash", Make__12CScreenSlashFPCcPCcPCc},
    {"ShardPickup", Make__12CShardPickupFPCcPCcPCc},
    {"SkyColorSphere", Make__15CSkyColorSphereFPCcPCcPCc},
    {"StarField", Make__10CStarFieldFPCcPCcPCc},
    {"Sun", Make__4CSunFPCcPCcPCc},
    {"Synchronized", Make__13CSynchronizedFPCcPCcPCc},
    {"Text Iterator", Make__13CTextIteratorFPCcPCcPCc},
    {"Tracker", Make__8CTrackerFPCcPCcPCc},
    {"Vexx Camera Accent Light", Make__12CAccentLightFPCcPCcPCc},
    {"WindShip", Make__9CWindShipFPCcPCcPCc},
    {"Wings", Make__6CWingsFPCcPCcPCc},
};
extern const int HeartsInWorld[10] = {0, 10, 9, 9, 9, 10, 9, 8, 9, 8};
extern const int lbl_8027371C[11] = {0, 0, 10, 19, 28, 37, 47, 56, 64, 73, 0};
}
