// Vexx (GJXP51) - CJinxedLevel: a level of the game, with its camera, microphone and entry handling
// Range: 0x80156E84 - 0x801582EC (5224 bytes, 18 functions)

// The compiler makes the table of CJinxedLevel; it is linked through JinxedLevel_table.

#include "game/game_allocator.hpp"
#include "game/jinxed_actor.hpp"
#include "game/jinxed_game.hpp"
#include "game/x_random.hpp"
#include "game/x_string.hpp"

enum LevelFlag { LEVEL_WORLD = 1, LEVEL_FRONT_END = 2, LEVEL_FREE_CAMERA = 16, LEVEL_KEEP = 256 };
enum LevelState { STATE_STANDBY = 1, STATE_BIG = 16, STATE_TRAINING = 32 };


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
struct CDeity {
    char unknown0[736];
    RgbaColor color;  // 736
};
struct CParticleContainer {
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

#include "game/level.hpp"

inline int IsActive(const CLevel* level) {
    if (level->m_properties.m_state & STATE_STANDBY) return false;
    return true;
}
inline int CanMoveToStandby(const CLevel* level) {
    int flags = level->m_properties.m_flags;
    int state = level->m_properties.m_state;
    if ((flags & LEVEL_WORLD) == 0) return false;
    if ((flags & LEVEL_KEEP) != 0) return false;
    if (state & STATE_STANDBY) return false;
    return true;
}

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
    virtual void Reload(int load);
    virtual ~CJinxedLevel();
    virtual void Setup();
    virtual void EnableParticleSystem();
    virtual void Update(float time);
    virtual void PrepareForPlayerEntry(int isEntering);
    virtual void PrepareForLevelLoad(CActor* portal, const char* targetFileName);
    virtual void Render();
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
const int& max_i___5x_stdFRCiRCi(const int&, const int&);  // x_min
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
void AddStandbyChild__6CLevelFi(CLevel*, int id);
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
void WorldActor_MoveToLevel__FPvP6CLevel(CWorldActor*, CLevel*);
CActor* WorldActor_Get__FPv(CWorldActor*);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void RemoveAllSounds__7CSoundsFv(void*);
void SetStandby__6CLevelFi(CLevel*, int);  // CGame::MoveLevelToStandby
void KillAllRumbles__16CGameControllersFv(CControllers*);
int FindController__16CGameControllersFUi(CControllers*);
void SetJoystick__6CActorFRC9CJoystick(CActor*, const ControllerMessage&);
void RenderPlayerShadow__14CShadowManagerFi(ShadowManager*, int);
void CJinxedLevel__PrepareForPlayerEntry(CJinxedLevel*);
void __sinit_JinxedLevel_cpp(int, int);
void Initialize__12CJinxedLevelFv(CJinxedLevel*);
void Reset__12CJinxedLevelFv(CJinxedLevel*);
extern MaterialManager* _g_pMaterialManager;
extern int Time__13DebugSettings;  // the time of day chosen in the options
// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word.
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;  // 0x8031D008

extern const ModeParticleLimits lbl_802739B0[5];
extern const char AdministratorAtr__13ResourceNames[];  // "$\\Data\\Actors\\Devices\\AutoSpawnAdministrator\\AutoSpawnAdministrator.atr"
extern const char PlayerAtr__13ResourceNames[];  // "$\\Data\\Actors\\Jinx\\Jinx.atr"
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
    if (players > 0 && !self->m_isPortalTarget) {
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
    CActor* microphone = FirstActorByName__10CActorTreeCFPCc(self->m_actors, name).actor;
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
const char* BigLevelFileNames[13] = {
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
    const char** list = BigLevelFileNames;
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


// CJinxedLevel::EnableParticleSystem: sets the particle limits for the game mode and the size of the level.
void CJinxedLevel::EnableParticleSystem() {
    const ModeParticleLimits& row = lbl_802739B0[_g_Game->mode->mode];
    CLevelProperties& properties = m_properties;
    bool big = false;
    int world;
    if ((world = Flags() & LEVEL_WORLD) && IsBigLevel(m_name)) big = true;
    ParticleLimits limits = !world ? row.other : (big ? row.big : row.world);
    if (properties.m_particleLimit <= 0) properties.m_particleLimit = limits.particles;
    if (properties.m_swooshLimit <= 0) properties.m_swooshLimit = limits.swooshPoints;
    if (world) {
        properties.m_particleLimit = max_i___5x_stdFRCiRCi(properties.m_particleLimit, limits.particles);
        properties.m_swooshLimit = max_i___5x_stdFRCiRCi(properties.m_swooshLimit, limits.swooshPoints);
    }
    x_printf__FPCce("Particle limits: %i particles, %i swoosh points\n", properties.m_particleLimit, properties.m_swooshLimit);
    EnableParticleSystem__6CLevelFv(this);
    SetMemory__15CParticleSystemFP21CParticleSystemMemory(m_particles->unknown4, reinterpret_cast<int>(_g_JinxedGame->slot52()));
}

// 0x8015705C
void CJinxedLevel::Setup() {
    CJinxedGame* game = _g_JinxedGame;
    bool standby = m_properties.m_state & STATE_STANDBY;
    if (IsWorldLevel(m_name))
        SetState(m_properties.m_state | STATE_BIG);
    else if (IsTrainingLevel(m_name))
        SetState(m_properties.m_state | STATE_TRAINING);
    if (standby) {
        char path[260];
        GetDataFileName__5CGameCFPCcPc(_g_Game, lbl_80274118, path);
        void* info = AddTypeInfoFromFile__14CActorTypeListFPCc(game->actorTypes, path);
        if (info) AddReference__14CActorTypeInfoCFPC6CLevel(info, this);
    }
    if (m_parentId) {
        const bool world = (Flags() & LEVEL_WORLD) && !standby;
        const bool popup = !world && x_strstr(m_name, "darbypopuphead.atr");
        if (world || popup) {
            CLevel* parent = FindLevelById__5CGameFi(game, m_parentId);
            bool parentActive = false;
            if (parent && (parent->Flags() & LEVEL_WORLD)) parentActive = IsActive(parent);
            if (parentActive || popup) AddStandbyChild__6CLevelFi(parent, m_id);
        }
    }
    x_srand(x_irand(0, 0x7FFFFFFF) ^ game->frame);
    SetupClock(this);
    SetupCamera(this);
    SetupMicrophone(this);
    if (m_properties.m_flags & LEVEL_WORLD) {
        Color color(0.0f, 0.0f, 0.0f, 1.0f);
        if (m_deity) color.Set(m_deity->color);
        ActivateScreenFlash__6CLevelFffffffffRC7vector3PC7CCamera(this, color.r, color.g, color.b, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                    vector3(0.0f, 0.0f, 0.0f), 0);
        CActor* administrator = CreateActor__6CLevelCFPCcPCc(this, "Admin", AdministratorAtr__13ResourceNames);
        this->administrator.link(administrator);
        if (!administrator)
            LogWarning__5CGameFPCce(game, "Unable to spawn administrator.");
        else
            AddActor__6CLevelFP6CActorP6CActor(this, administrator, 0);
    }
    Setup__6CLevelFv(this);
    if (game->levelEntryTasks) CLevelEntryTask__Execute(game->levelEntryTasks, this);
    if (Flags() & LEVEL_FRONT_END) {
        CConstDeepIterator actor(m_actors->count ? m_actors->first : 0);
        for (; !actor.AtEnd(); __pp__Q210CActorTree18CConstDeepIteratorFv(&actor))
            AddPublicSetting__6CActorFQ26CActor17PublicSettingType(actor.actor, 0x80000);
    }
    CActor* player = Player__6CLevelCFi(this, 0);
    if (player) entryPosition = player->position;
}

// CJinxedLevel::Update
void CJinxedLevel::Update(float dt) {
    if (mustPreparePlayer) {
        mustPreparePlayer = 0;
        CJinxedLevel__PrepareForPlayerEntry(this);
    }
    if (!playerEntered) {
        int world = WorldNumber(m_name);
        if (world) {
            struct History { char unknown0[20]; short id; };
            int item = (static_cast<History*>(GameHistory__11CJinxedGameCFv(_g_JinxedGame))->id << 16) | 52;
            SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, item, world, 0, 0, 1, this);
        }
        if (m_frame > 1 && Player__6CLevelCFi(this, 0)) {
            int trigger = 512;
            TriggerLinks__6CLevelFsP6CActorPCv(this, 28, 0, &trigger);
            playerEntered = 1;
            if ((Flags() & LEVEL_WORLD) && !(Flags() & LEVEL_FREE_CAMERA))
                WorldActor_MoveToLevel__FPvP6CLevel(_g_JinxedGame->worldActor, this);
        }
    } else if (!cameraEntered && m_frame > 2 && Player__6CLevelCFi(this, 0) && Camera__6CLevelCFi(this, 0)) {
        int trigger = 1024;
        TriggerLinks__6CLevelFsP6CActorPCv(this, 28, 0, &trigger);
        if (!Microphone__6CLevelCFi(this, 0)) SetupMicrophone(this);
        cameraEntered = 1;
    }
    switch (Time__13DebugSettings) {
    case 0: break;
    case 1: Set__13CGeneralClockFfiii(m_clock, 0.0f, 0, 12, 0); break;
    case 2: Set__13CGeneralClockFfiii(m_clock, 0.0f, 0, 18, 0); break;
    case 3: Set__13CGeneralClockFfiii(m_clock, 0.0f, 0, 0, 0); break;
    case 4: Set__13CGeneralClockFfiii(m_clock, 0.0f, 0, 6, 0); break;
    }
    Update__6CLevelFf(this, dt);
}
extern "C" {

// 0x80157A28: makes sure that the level has a player and a camera.
void CJinxedLevel__PrepareForPlayerEntry(CJinxedLevel* self) {
    if (!Player__6CLevelCFi(self, 0)) {
        CActor* player = CreateActor__6CLevelCFPCcPCc(self, "jinx", PlayerAtr__13ResourceNames);
        SpawnActor__6CLevelFP6CActorP6CActor(self, player, 0);
        SetPosition__6CActorFRC7vector3(player, self->entryPosition);
    }
    if (!Camera__6CLevelCFi(self, 0)) SetupCamera(self);
}

// String of an inline function in a shared header, emitted by this file.
extern const char lbl_80273970[] = "Blocking on an async load for CRC=%x.\n";
}


// Called before another level is loaded: a world that is not in memory needs the memory of the other worlds.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CJinxedLevel::PrepareForLevelLoad(CActor*, const char* fileName) {
    if (IsWorldLevel(fileName)) {
        CJinxedGame* game = _g_JinxedGame;
        if (!FindLevelByFileName__5CGameCFPCc(game, fileName)) {
            struct PlayerFields { char unknown0[504]; void* unknown504; };
            if (Player__6CLevelCFi(this, 0) && reinterpret_cast<PlayerFields*>(Player__6CLevelCFi(this, 0))->unknown504)
                RemoveAllSounds__7CSoundsFv(reinterpret_cast<PlayerFields*>(Player__6CLevelCFi(this, 0))->unknown504);
            for (int i = 0; i < int(game->activeLevels.size()); ++i) {
                CLevel* level = game->activeLevels[i];
                if (CanMoveToStandby(level)) SetStandby__6CLevelFi(level, 1);
            }
            for (int i = 0; i < int(game->standbyLevels.size()); ++i) {
                CLevel* level = game->standbyLevels[i];
                if (CanMoveToStandby(level)) SetStandby__6CLevelFi(level, 1);
            }
        }
    }
}
extern "C" {

// The static initializers of this unit.
void __sinit_JinxedLevel_cpp(int initialize, int priority) {
    if (priority == 65535 && initialize) staticObject.m_value = 0;
}
}

// 0x80157DC0
CJinxedLevel::CJinxedLevel(const char* name) : CLevel(name) { Initialize__12CJinxedLevelFv(this); }

// 0x80157E3C
CJinxedLevel::~CJinxedLevel() {
    CActor* actor = WorldActor_Get__FPv(_g_JinxedGame->worldActor);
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

}
// CJinxedLevel::Reload
void CJinxedLevel::Reload(int argument) {
    CActor* actor = WorldActor_Get__FPv(_g_JinxedGame->worldActor);
    if (actor && actor->level == this) RemoveActor__6CLevelFP6CActor(this, actor);
    ResetState(this);
    Reload__6CLevelFv(this, argument);
}
extern "C" {

// CJinxedLevel::SetupMicrophone
void SetupMicrophone__12CJinxedLevelFv(CJinxedLevel* self) { SetupMicrophone(self); }

}
// CJinxedLevel::Render
void CJinxedLevel::Render() {
    if (m_frame > 1) {
        if (_g_pMaterialManager->shadows && (Flags() & LEVEL_WORLD)) {
            _g_pMaterialManager->shadows->enabled = 0;
            RenderPlayerShadow__14CShadowManagerFi(_g_pMaterialManager->shadows, 0);
        } else {
            _g_pMaterialManager->shadows->enabled = 1;
        }
        CLevel::Render();
    }
}

// The level goes on standby or comes back from it.
void CJinxedLevel::PrepareForPlayerEntry(int standby) {
    playerEntered = 0;
    cameraEntered = 0;
    if (standby) {
        CActor* player = Player__6CLevelCFi(this, 0);
        if (player) player->Reset();
        CActor* camera = Camera__6CLevelCFi(this, 0);
        if (camera) camera->Reset();
    } else {
        SetIsPortalTarget(0);
        mustPreparePlayer = 1;
        CActor* player = Player__6CLevelCFi(this, 0);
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
extern "C" {

// 0x80158298
int CJinxedLevel__NumberOfSpawnedGooBeasts(CJinxedLevel* self) { return self->spawnedGooBeasts; }

// 0x801582A0
void CJinxedLevel__IncreaseSpawnedGooBeastCount(CJinxedLevel* self) { ++self->spawnedGooBeasts; }

// 0x801582B0
void CJinxedLevel__DecreaseSpawnedGooBeastCount(CJinxedLevel* self) { --self->spawnedGooBeasts; }

// Runs the static initializers of this unit.
void _GLOBAL__I_JinxedLevel_cpp() { __sinit_JinxedLevel_cpp(1, 65535); }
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
