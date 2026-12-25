// Vexx (GJXP51) - CJinxedLevel: a level of the game, with its camera, microphone and entry handling
// Range: 0x80156E84 - 0x801582EC (5224 bytes, 18 functions)

// The CJinxedLevel table is linked from the retail data section, not emitted here.
#pragma interface

#include "game/game_allocator.hpp"
#include "game/jinxed_actor.hpp"
#include "game/jinxed_game.hpp"
#include "game/x_random.hpp"
#include "game/x_string.hpp"

enum LevelFlag { LEVEL_WORLD = 1, LEVEL_FRONT_END = 2, LEVEL_FREE_CAMERA = 16, LEVEL_KEEP = 256 };
enum LevelState { STATE_STANDBY = 1, STATE_BIG = 16, STATE_TRAINING = 32 };

struct CLevelProperties {
    char unknown0[20];
    int flags;  // 20
    int state;  // 24
    char unknown28[80];
    int maxParticles;     // 108
    int maxSwooshPoints;  // 112
};
struct CActorTree {
    CActor* first;
    int unknown4;
    int count;
};
// A color with one byte per channel, red in the top byte.
struct RgbaColor {
    unsigned int rgba;
    float R() const { return (rgba >> 24) / 255.0f; }
    float G() const { return ((rgba << 8) >> 24) / 255.0f; }
    float B() const { return ((rgba << 16) >> 24) / 255.0f; }
    float A() const { return ((rgba << 24) >> 24) / 255.0f; }
};
struct Color {
    float r, g, b, a;
    Color(float R, float G, float B, float A) : r(R), g(G), b(B), a(A) {}
    void Set(float R, float G, float B, float A) {
        r = R;
        g = G;
        b = B;
        a = A;
    }
    void Set(const RgbaColor& c) { Set(c.R(), c.G(), c.B(), c.A()); }
};
struct FlashSettings {
    char unknown0[736];
    RgbaColor color;  // 736
};
struct ParticleManager {
    int unknown0;
    void* unknown4;
};
class CGeneralClock {
public:
    int unknown0[8];
    CGeneralClock(int, int, int, float);
};
class CJinxedCamera : public CActor {
public:
    char unknown616[1408];
    static void* operator new(unsigned int size);
    CJinxedCamera(const char* name, const char*, const char*);
};
class CMicrophone : public CActor {
public:
    char unknown616[8];
    CMicrophone(const char* name, const char*, const char*);
};

class CLevel {
public:
    char unknown0[44];
    const char* fileName;         // 44
    int id;                       // 48
    CLevelProperties properties;  // 52
    char unknown168[4];
    CActorTree* actors;  // 172
    char unknown176[216];
    unsigned int updates;  // 392
    char unknown396[20];
    FlashSettings* flash;  // 416
    CGeneralClock* clock;  // 420
    char unknown424[68];
    ParticleManager* particles;  // 492
    char unknown496[324];
    int parentLevel;  // 820
    char unknown824[24];
    unsigned char hasOwnCamera;  // 848
    char unknown849[11];
    // 860: virtual table
    CLevel(const char* name);
    virtual void Reload(int);
    virtual ~CLevel();
    virtual void Setup();
    virtual void InitializeParticleSystem();
    virtual void EnableParticleSystem();
    virtual void Update(float dt);
    virtual void SetStandby(int);
    virtual void PrepareForLoad(int, const char* name);
    virtual void Render();

    int Flags() const;            // out of line
    void SetState(int state);     // out of line
    void SetClock(CGeneralClock*);
    void SetCamera(CJinxedCamera*);
    void SetIsPortalTarget(int);
    int IsActive() const {
        if (properties.state & STATE_STANDBY) return false;
        return true;
    }
    int CanMoveToStandby() const {
        int flags = properties.flags;
        int state = properties.state;
        if ((flags & LEVEL_WORLD) == 0) return false;
        if ((flags & LEVEL_KEEP) != 0) return false;
        if (state & STATE_STANDBY) return false;
        return true;
    }
};

struct ListAllocator { ListAllocator() {} };
// x_std::list<safe_ptr<CActor> > and x_std::vector<vector3>. Their members are out of line, in the container units.
struct ActorList : CGameClassAllocator {
    int unknown0[4];
    ActorList(const ListAllocator& a = ListAllocator());
    ~ActorList();
    void clear();
};
struct ActorHandles : ActorList {
    ~ActorHandles() {}
};
struct PointVector {
    int unknown0[4];
    PointVector(const ListAllocator& a = ListAllocator());
    ~PointVector();
    void clear();
};

class CJinxedLevel : public CLevel {
public:
    vector3 entryPosition;  // 864
    int spawnedGooBeasts;   // 876
    ActorHandles actors880;
    ActorHandles actors900;
    ActorHandles actors920;
    int unknown940;
    PointVector points;               // 944
    safe_ptr<CActor> administrator;   // 960
    int playerEntered;                // 972
    int cameraEntered;                // 976
    int mustPreparePlayer;            // 980

    CJinxedLevel(const char* name);
    virtual ~CJinxedLevel();
};

struct ParticleLimits { short particles, swooshPoints; };
// The particle limits of a game mode: world levels that are big, other world levels and all other levels.
struct ModeParticleLimits {
    char mode;
    ParticleLimits big;
    ParticleLimits world;
    ParticleLimits other;
};
// Walks over all actors of a level; a null actor is the end.
struct CConstDeepIterator {
    CActor* actor;
    CConstDeepIterator() {}
    CConstDeepIterator(CActor* first) : actor(first) {}
    bool AtEnd() const {
        bool more = true;
        if (!actor) more = false;
        return !more;
    }
};
struct ShadowManager { int enabled; };
struct MaterialManager {
    int unknown0;
    ShadowManager* shadows;
};
struct ControllerMessage {
    int unknown0;
    int controller;
};

extern "C" {
int x_printf__FPCce(const char*, ...);
const int& fn_80225DFC(const int&, const int&);  // x_min
void EnableParticleSystem__6CLevelFv(CLevel*);                       // CLevel::EnableParticleSystem
void SetMemory__15CParticleSystemFP21CParticleSystemMemory(void*, int);
void Setup__6CLevelFv(CLevel*);         // CLevel::Setup
void Update__6CLevelFf(CLevel*, float);  // CLevel::Update
void Reload__6CLevelFv(CLevel*, int);    // CLevel::Reload
char* GetDataFileName__5CGameCFPCcPc(CGame*, const char* name, char* path);
void* AddTypeInfoFromFile__14CActorTypeListFPCc(CActorTypeList*, const char* path);
void AddReference__14CActorTypeInfoCFPC6CLevel(void*, CLevel*);
CLevel* FindLevelById__5CGameFi(CGame*, int id);  // CGame::FindLevel
CLevel* FindLevelByFileName__5CGameCFPCc(CGame*, const char*);
void fn_800525D8(CLevel*, int id);
void Set__13CGeneralClockFfiii(CGeneralClock*, float, int, int, int);  // CGeneralClock::Set
int LogWarning__5CGameFPCce(CGame*, const char*, ...);
CConstDeepIterator FirstActorByName__10CActorTreeCFPCc(const CActorTree*, const char*, ...);
void __pp__Q210CActorTree18CConstDeepIteratorFv(CConstDeepIterator*);
void SetMicrophone__6CLevelFP11CMicrophone(CLevel*, CActor*);  // CLevel::SetMicrophone
int ActivateScreenFlash__6CLevelFffffffffRC7vector3PC7CCamera(CLevel*, float, float, float, float, float, float, float, float, const vector3&, CActor*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(CActor*, int);
void CLevelEntryTask__Execute(CLevelEntryTasks*, CLevel*);
void* GameHistory__11CJinxedGameCFv(CJinxedGame*);  // CJinxedGame::GameHistory
void SetHistoryItem__5CGameFUiiiiiP6CLevel(CGame*, int item, int value, int, int, int, void*);
void TriggerLinks__6CLevelFsP6CActorPCv(CLevel*, short link, CActor*, const void*);  // CLevel::TriggerLinks
void fn_801591F0(CWorldActor*, CLevel*);
CActor* fn_8015936C(CWorldActor*);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void fn_80080DC0(void*);
void fn_80050268(CLevel*, int);  // CGame::MoveLevelToStandby
void KillAllRumbles__16CGameControllersFv(CControllers*);
int FindController__16CGameControllersFUi(CControllers*);
void SetJoystick__6CActorFRC9CJoystick(CActor*, const ControllerMessage&);
void fn_80218088(ShadowManager*, int);
void CJinxedLevel__PrepareForPlayerEntry(CJinxedLevel*);
void fn_80157D98(int, int);
void Initialize__12CJinxedLevelFv(CJinxedLevel*);
void Reset__12CJinxedLevelFv(CJinxedLevel*);
extern MaterialManager* _g_pMaterialManager;
extern int lbl_8030A8B0;  // the time of day chosen in the options
extern int lbl_8031D00C;

extern const ModeParticleLimits lbl_802739B0[5];
extern const char lbl_80273E14[];  // "$\\Data\\Actors\\Devices\\AutoSpawnAdministrator\\AutoSpawnAdministrator.atr"
extern const char lbl_802740C8[];  // "$\\Data\\Actors\\Jinx\\Jinx.atr"
extern const char lbl_80274118[];  // "$\\Data\\Actors\\Cinema_actors\\Cinema_vexx\\Cinema_vexx.atr"
}

extern "C" {
// Strings of the inline functions in x_debug.hpp and x_file.hpp, emitted by this file.
extern const char lbl_80273748[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp\0OS HALTED in DebugHalt()\n";
extern const char lbl_80273790[] = "Filename not saved in release builds.";
}

static inline void SetupClock(CLevel* self) {
    const float scale = 16.0f;
    CGeneralClock* clock = new CGeneralClock(60, 60, 24, scale);
    Set__13CGeneralClockFfiii(clock, 0.0f, 0, 12, 0);
    self->SetClock(clock);
}
static inline void SetupCamera(CLevel* self) {
    int players = PlayerCount__6CLevelCFv(self);
    if (players > 0 && !self->hasOwnCamera) {
        CJinxedCamera* camera = new CJinxedCamera("JinxedCamera", 0, 0);
        SpawnActor__6CLevelFP6CActorP6CActor(self, camera, 0);
        self->SetCamera(camera);
        if (!(self->Flags() & LEVEL_FREE_CAMERA)) {
            if (players != 1) LogWarning__5CGameFPCce(_g_Game, "There are %i players in the level.", players);
            CActor* player = Player__6CLevelCFi(self, 0);
            camera->SetPlayer(player, 1);
        }
    }
}
static inline void SetupMicrophone(CLevel* self) {
    const char* name = "Microphone";
    CActor* microphone = FirstActorByName__10CActorTreeCFPCc(self->actors, name).actor;
    if (!microphone) {
        microphone = new CMicrophone(name, 0, 0);
        SpawnActor__6CLevelFP6CActorP6CActor(self, microphone, 0);
    } else {
        RemoveActor__6CLevelFP6CActor(self, microphone);
        SpawnActor__6CLevelFP6CActorP6CActor(self, microphone, 0);
    }
    SetMicrophone__6CLevelFP11CMicrophone(self, microphone);
}

extern "C" {
// The file names of the levels that belong to a world, in world order.
const char* lbl_802A7910[9] = {
    "ac1.atr",
    "dragonsreach.atr",
    "ac3.atr",
    "castle_interior.atr",
    "lower_island.atr",
    "daggercrag.atr",
    "world3_ext.atr",
    "world6.atr",
    "level3.atr",
};
// The training level.
const char* lbl_802A7934[1] = {"sundial1.atr"};
// The big levels, which get other particle limits.
const char* lbl_802A7938[13] = {
    "lower_island.atr",
    "ac1.atr",
    "ac3.atr",
    "daggercrag.atr",
    "dragonsreach.atr",
    "castle_interior.atr",
    "world3_ext.atr",
    "level3.atr",
    "world6.atr",
    "training_level.atr",
    "h2o_sculpture.atr",
    "podling_garden.atr",
    "endgamefinal.atr",
};
}

// The file name at the end of a path.
static inline const char* FileNameOfPath(const char* path) {
    const char* end = path + x_strlen(path);
    while (end >= path && *end != '\\' && *end != '/') --end;
    return end < path ? path : end + 1;
}
// True if a level is one of the big levels, which get other particle limits.
static inline bool IsBigLevel(const char* path) {
    bool found = false;
    const char* name = FileNameOfPath(path);
    const char** list = lbl_802A7938;
    const char** end = list + 13;
    const char** entry = list;
    while (!found && entry != end) found = x_stricmp(name, *entry++) == 0;
    return found;
}
static inline bool IsWorldLevel(const char* path) {
    const char* name = FileNameOfPath(path);
    const char** list = lbl_802A7910;
    const char** end = list + 9;
    const char** entry = list;
    bool found = false;
    while (!found && entry != end) found = x_stricmp(name, *entry++) == 0;
    return found;
}
static inline bool IsTrainingLevel(const char* path) {
    const char* name = FileNameOfPath(path);
    const char** list = lbl_802A7934;
    const char** end = list + 1;
    const char** entry = list;
    bool found = false;
    while (!found && entry != end) found = x_stricmp(name, *entry++) == 0;
    return found;
}
// The number of a level in the list of worlds, from 1; 0 for all other levels.
static inline int WorldNumber(const char* path) {
    int number = 0;
    const char* name = FileNameOfPath(path);
    const char** list = lbl_802A7910;
    const char** end = list + 9;
    const char** entry = list;
    bool found = false;
    while (!found && entry != end) {
        if (x_stricmp(name, *entry) == 0) {
            found = true;
            number = entry - list + 1;
        }
        ++entry;
    }
    return number;
}

extern "C" {

// CJinxedLevel::EnableParticleSystem: sets the particle limits for the game mode and the size of the level.
void EnableParticleSystem__12CJinxedLevelFv(CJinxedLevel* self) {
    const ModeParticleLimits& row = lbl_802739B0[_g_Game->mode->mode];
    CLevelProperties& properties = self->properties;
    bool big = false;
    int world;
    if ((world = self->Flags() & LEVEL_WORLD) && IsBigLevel(self->fileName)) big = true;
    ParticleLimits limits = !world ? row.other : (big ? row.big : row.world);
    if (properties.maxParticles <= 0) properties.maxParticles = limits.particles;
    if (properties.maxSwooshPoints <= 0) properties.maxSwooshPoints = limits.swooshPoints;
    if (world) {
        properties.maxParticles = fn_80225DFC(properties.maxParticles, limits.particles);
        properties.maxSwooshPoints = fn_80225DFC(properties.maxSwooshPoints, limits.swooshPoints);
    }
    x_printf__FPCce("Particle limits: %i particles, %i swoosh points\n", properties.maxParticles, properties.maxSwooshPoints);
    EnableParticleSystem__6CLevelFv(self);
    SetMemory__15CParticleSystemFP21CParticleSystemMemory(self->particles->unknown4, _g_JinxedGame->slot52());
}

// 0x8015705C
void Setup__12CJinxedLevelFv(CJinxedLevel* self) {
    CJinxedGame* game = _g_JinxedGame;
    bool standby = self->properties.state & STATE_STANDBY;
    if (IsWorldLevel(self->fileName))
        self->SetState(self->properties.state | STATE_BIG);
    else if (IsTrainingLevel(self->fileName))
        self->SetState(self->properties.state | STATE_TRAINING);
    if (standby) {
        char path[260];
        GetDataFileName__5CGameCFPCcPc(_g_Game, lbl_80274118, path);
        void* info = AddTypeInfoFromFile__14CActorTypeListFPCc(game->actorTypes, path);
        if (info) AddReference__14CActorTypeInfoCFPC6CLevel(info, self);
    }
    if (self->parentLevel) {
        const bool world = (self->Flags() & LEVEL_WORLD) && !standby;
        const bool popup = !world && x_strstr(self->fileName, "darbypopuphead.atr");
        if (world || popup) {
            CLevel* parent = FindLevelById__5CGameFi(game, self->parentLevel);
            bool parentActive = false;
            if (parent && (parent->Flags() & LEVEL_WORLD)) parentActive = parent->IsActive();
            if (parentActive || popup) fn_800525D8(parent, self->id);
        }
    }
    x_srand(x_rand2(0, 0x7FFFFFFF) ^ game->frame);
    SetupClock(self);
    SetupCamera(self);
    SetupMicrophone(self);
    if (self->properties.flags & LEVEL_WORLD) {
        Color color(0.0f, 0.0f, 0.0f, 1.0f);
        if (self->flash) color.Set(self->flash->color);
        ActivateScreenFlash__6CLevelFffffffffRC7vector3PC7CCamera(self, color.r, color.g, color.b, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                    vector3(0.0f, 0.0f, 0.0f), 0);
        CActor* administrator = CreateActor__6CLevelCFPCcPCc(self, "Admin", lbl_80273E14);
        self->administrator.link(administrator);
        if (!administrator)
            LogWarning__5CGameFPCce(game, "Unable to spawn administrator.");
        else
            AddActor__6CLevelFP6CActorP6CActor(self, administrator, 0);
    }
    Setup__6CLevelFv(self);
    if (game->levelEntryTasks) CLevelEntryTask__Execute(game->levelEntryTasks, self);
    if (self->Flags() & LEVEL_FRONT_END) {
        CConstDeepIterator actor(self->actors->count ? self->actors->first : 0);
        for (; !actor.AtEnd(); __pp__Q210CActorTree18CConstDeepIteratorFv(&actor))
            AddPublicSetting__6CActorFQ26CActor17PublicSettingType(actor.actor, 0x80000);
    }
    CActor* player = Player__6CLevelCFi(self, 0);
    if (player) self->entryPosition = player->position;
}

// CJinxedLevel::Update
void Update__12CJinxedLevelFf(CJinxedLevel* self, float dt) {
    if (self->mustPreparePlayer) {
        self->mustPreparePlayer = 0;
        CJinxedLevel__PrepareForPlayerEntry(self);
    }
    if (!self->playerEntered) {
        int world = WorldNumber(self->fileName);
        if (world) {
            struct History { char unknown0[20]; short id; };
            int item = (static_cast<History*>(GameHistory__11CJinxedGameCFv(_g_JinxedGame))->id << 16) | 52;
            SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, item, world, 0, 0, 1, self);
        }
        if (self->updates > 1 && Player__6CLevelCFi(self, 0)) {
            int trigger = 512;
            TriggerLinks__6CLevelFsP6CActorPCv(self, 28, 0, &trigger);
            self->playerEntered = 1;
            if ((self->Flags() & LEVEL_WORLD) && !(self->Flags() & LEVEL_FREE_CAMERA))
                fn_801591F0(_g_JinxedGame->worldActor, self);
        }
    } else if (!self->cameraEntered && self->updates > 2 && Player__6CLevelCFi(self, 0) && Camera__6CLevelCFi(self, 0)) {
        int trigger = 1024;
        TriggerLinks__6CLevelFsP6CActorPCv(self, 28, 0, &trigger);
        if (!Microphone__6CLevelCFi(self, 0)) SetupMicrophone(self);
        self->cameraEntered = 1;
    }
    switch (lbl_8030A8B0) {
    case 0: break;
    case 1: Set__13CGeneralClockFfiii(self->clock, 0.0f, 0, 12, 0); break;
    case 2: Set__13CGeneralClockFfiii(self->clock, 0.0f, 0, 18, 0); break;
    case 3: Set__13CGeneralClockFfiii(self->clock, 0.0f, 0, 0, 0); break;
    case 4: Set__13CGeneralClockFfiii(self->clock, 0.0f, 0, 6, 0); break;
    }
    Update__6CLevelFf(self, dt);
}

// 0x80157A28: makes sure that the level has a player and a camera.
void CJinxedLevel__PrepareForPlayerEntry(CJinxedLevel* self) {
    if (!Player__6CLevelCFi(self, 0)) {
        CActor* player = CreateActor__6CLevelCFPCcPCc(self, "jinx", lbl_802740C8);
        SpawnActor__6CLevelFP6CActorP6CActor(self, player, 0);
        SetPosition__6CActorFRC7vector3(player, self->entryPosition);
    }
    if (!Camera__6CLevelCFi(self, 0)) SetupCamera(self);
}

// String of an inline function in a shared header, emitted by this file.
extern const char lbl_80273970[] = "Blocking on an async load for CRC=%x.\n";
}

extern "C" {

// Called before another level is loaded: a world that is not in memory needs the memory of the other worlds.
void fn_80157B64(CJinxedLevel* self, int, const char* fileName) {
    if (IsWorldLevel(fileName)) {
        CJinxedGame* game = _g_JinxedGame;
        if (!FindLevelByFileName__5CGameCFPCc(game, fileName)) {
            struct PlayerFields { char unknown0[504]; void* unknown504; };
            if (Player__6CLevelCFi(self, 0) && reinterpret_cast<PlayerFields*>(Player__6CLevelCFi(self, 0))->unknown504)
                fn_80080DC0(reinterpret_cast<PlayerFields*>(Player__6CLevelCFi(self, 0))->unknown504);
            for (int i = 0; i < int(game->activeLevels.size()); ++i) {
                CLevel* level = game->activeLevels[i];
                if (level->CanMoveToStandby()) fn_80050268(level, 1);
            }
            for (int i = 0; i < int(game->standbyLevels.size()); ++i) {
                CLevel* level = game->standbyLevels[i];
                if (level->CanMoveToStandby()) fn_80050268(level, 1);
            }
        }
    }
}

// The static initializers of this unit.
void fn_80157D98(int initialize, int priority) {
    if (priority == 65535 && initialize) lbl_8031D00C = 0;
}
}

// 0x80157DC0
CJinxedLevel::CJinxedLevel(const char* name) : CLevel(name) { Initialize__12CJinxedLevelFv(this); }

// 0x80157E3C
CJinxedLevel::~CJinxedLevel() {
    CActor* actor = fn_8015936C(_g_JinxedGame->worldActor);
    if (actor && actor->level == this) RemoveActor__6CLevelFP6CActor(this, actor);
}

extern "C" {

// CJinxedLevel::Initialize
void Initialize__12CJinxedLevelFv(CJinxedLevel* self) {
    Reset__12CJinxedLevelFv(self);
    KillAllRumbles__16CGameControllersFv(_g_JinxedGame->controllers);
}

// CJinxedLevel::Reset
void Reset__12CJinxedLevelFv(CJinxedLevel* self) {
    self->unknown940 = 0;
    self->spawnedGooBeasts = 0;
    self->actors880.clear();
    self->actors900.clear();
    self->actors920.clear();
    self->points.clear();
    self->administrator.link(0);
    self->playerEntered = 0;
    self->cameraEntered = 0;
    self->mustPreparePlayer = 0;
    self->entryPosition.Set(0.0f, 5.0f, 0.0f);
}

// The same work as CJinxedLevel::Reset; retail has it inlined in Reload.
static inline void ResetState(CJinxedLevel* self) {
    self->unknown940 = 0;
    self->spawnedGooBeasts = 0;
    self->actors880.clear();
    self->actors900.clear();
    self->actors920.clear();
    self->points.clear();
    self->administrator.link(0);
    self->playerEntered = 0;
    self->cameraEntered = 0;
    self->mustPreparePlayer = 0;
    self->entryPosition.Set(0.0f, 5.0f, 0.0f);
}

// CJinxedLevel::Reload
void Reload__12CJinxedLevelFv(CJinxedLevel* self, int argument) {
    CActor* actor = fn_8015936C(_g_JinxedGame->worldActor);
    if (actor && actor->level == self) RemoveActor__6CLevelFP6CActor(self, actor);
    ResetState(self);
    Reload__6CLevelFv(self, argument);
}

// CJinxedLevel::SetupMicrophone
void SetupMicrophone__12CJinxedLevelFv(CJinxedLevel* self) { SetupMicrophone(self); }

// CJinxedLevel::Render
void Render__12CJinxedLevelFv(CJinxedLevel* self) {
    if (self->updates > 1) {
        if (_g_pMaterialManager->shadows && (self->Flags() & LEVEL_WORLD)) {
            _g_pMaterialManager->shadows->enabled = 0;
            fn_80218088(_g_pMaterialManager->shadows, 0);
        } else {
            _g_pMaterialManager->shadows->enabled = 1;
        }
        self->CLevel::Render();
    }
}

// The level goes on standby or comes back from it.
void PrepareForPlayerEntry__12CJinxedLevelFi(CJinxedLevel* self, int standby) {
    self->playerEntered = 0;
    self->cameraEntered = 0;
    if (standby) {
        CActor* player = Player__6CLevelCFi(self, 0);
        if (player) player->Reset();
        CActor* camera = Camera__6CLevelCFi(self, 0);
        if (camera) camera->Reset();
    } else {
        self->SetIsPortalTarget(0);
        self->mustPreparePlayer = 1;
        CActor* player = Player__6CLevelCFi(self, 0);
        if (player) {
            int controller = FindController__16CGameControllersFUi(_g_JinxedGame->controllers);
            if (controller != 8) {
                ControllerMessage message;
                message.controller = controller;
                SetJoystick__6CActorFRC9CJoystick(player, message);
            }
        }
    }
}

// 0x80158298
int CJinxedLevel__NumberOfSpawnedGooBeasts(CJinxedLevel* self) { return self->spawnedGooBeasts; }

// 0x801582A0
void CJinxedLevel__IncreaseSpawnedGooBeastCount(CJinxedLevel* self) { ++self->spawnedGooBeasts; }

// 0x801582B0
void CJinxedLevel__DecreaseSpawnedGooBeastCount(CJinxedLevel* self) { --self->spawnedGooBeasts; }

// Runs the static initializers of this unit.
void fn_801582C0() { fn_80157D98(1, 65535); }
}

extern "C" {
// The constants of SetupClock's own copy, which the linker removed because every call is inlined.
extern const float lbl_802739A8[2] = {16.0f, 0.0f};

extern const ModeParticleLimits lbl_802739B0[5] = {
    {0, {1000, 1000}, {400, 400}, {20, 20}},
    {1, {1000, 1000}, {400, 400}, {20, 20}},
    {2, {1000, 200}, {400, 100}, {20, 20}},
    {3, {1000, 200}, {400, 100}, {20, 20}},
    {4, {1000, 200}, {400, 100}, {20, 20}},
};
}
