#ifndef GAME_PREDEFINED_LINK_EVENTS_PARTS_HPP
#define GAME_PREDEFINED_LINK_EVENTS_PARTS_HPP
// The parts of other classes that the predefined link events use. The classes have their own files; these are the forms for this file. Class and method
// names are from the PS2 build. Member names are descriptive; unknownN (N is its byte offset) has no evidence for a name yet.
#pragma interface
#include "game/x_std_string.hpp"
#include "game/actor_tree.hpp"
#include "game/camera.hpp"
#include "game/predefined_link_events.hpp"
#include "game/predefined_link_causes.hpp"
#include "game/languages.hpp"
#include "game/widget_class.hpp"
#include "game/x_string.hpp"
#include "game/path_followers.hpp"

class CHistories {
public:
    int Value(unsigned int item) const;
    const char* ItemName(unsigned int item) const;
};

class CGameControllers {
public:
    unsigned int m_connected;  // 0: a bit for each controller, as the next two
    unsigned int m_used;       // 4
    unsigned int m_disabled;   // 8

    int NumberOfConnectedControllers() const;
    int FindController();  // the retail name has an argument, but the caller does not set it
    void SetUsed(int number, int isUsed) __asm__("SetUsed__16CGameControllersFii");        // INFERRED: the names of these three
    void Disable(int number, int isDisabled) __asm__("Disable__16CGameControllersFii");
    void Enable(int number, int isEnabled) __asm__("Enable__16CGameControllersFii");
    void SetAllUsed();
    void SetAllNotUsed();
    void EnableAll();
    void DisableAll();
    void EnableAllRumbles() __asm__("CGameControllers_EnableAllRumbles");
    void DisableAllRumbles() __asm__("CGameControllers_DisableAllRumbles");
    void KillAllRumbles();
    void PauseAllRumbles();
    void ResumeAllRumbles();
};

class CHostInfo {
public:
    int VideoSignal() const;
};

class CSoundManager {
public:
    void PauseAll() __asm__("CSoundManager_PauseAll");
    void ResumeAll() __asm__("CSoundManager_ResumeAll");

    CSounds* m_sounds;  // 0: of the whole game
};

class CActorInstanceValues {
public:
    int FindValue(const CActor& actor) const;
    void SetValue(const CActor& actor, unsigned char value) __asm__("CActorInstanceValues_SetValue");
    void ResetValues() __asm__("CActorInstanceValues_ResetValues");
};

class CFonts {
public:
    int Add(const char* name);
};

class CTextGroup {
public:
    void Load(const char* fileName);
    void Unload();
};
class CTextGroups {
public:
    CTextGroup* Group(short group) const;
};

// What a memory unit has to do, and the result
class CMemoryUnitData {
public:
    struct CSavedGame {
        char unknown0[44];
    };

    CMemoryUnitData() {
        m_unit = 0;
        m_kind = 0;
        m_slot = 0;
        m_data = 0;
        m_path.clear();
        unknown20 = 0;
        m_name.clear();
        m_error = 24;
        m_action = 0;
        unknown212 = 0;
        unknown216 = 0;
        unknown220 = 0;
        unknown224 = 0;
        unknown228 = 0;
    }

    int m_kind;             // 0
    int m_slot;             // 4
    int m_unit;             // 8
    void* m_data;           // 12
    x_std::string m_path;   // 16
    int unknown20;
    x_std::string m_name;   // 24
    int m_action;           // 28
    int m_error;            // 32
    CSavedGame m_games[4];  // 36
    int unknown212, unknown216, unknown220, unknown224, unknown228;
};
class CMemoryUnitManager {
public:
    typedef void (*Callback)(CMemoryUnitData& data, const void* context);

    int SaveData(CMemoryUnitData& data, Callback callback, const void* context);
    int LoadData(CMemoryUnitData& data, Callback callback, const void* context);
    int DeleteData(CMemoryUnitData& data, Callback callback, const void* context);
    int CheckAvailableSpace(CMemoryUnitData& data, Callback callback, const void* context);
    int FormatUnit(CMemoryUnitData& data, Callback callback, const void* context);
    int Function5(CMemoryUnitData& data, Callback callback, const void* context) __asm__("CheckFileExist__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv");  // INFERRED: that they belong to the class
    int Function6(CMemoryUnitData& data, Callback callback, const void* context) __asm__("EnableSerialCheck__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv");
    int Function7(CMemoryUnitData& data, Callback callback, const void* context) __asm__("DisableSerialCheck__18CMemoryUnitManagerFR15CMemoryUnitDataPFR15CMemoryUnitDataPCv_vPCv");

    char unknown0[260];
    int m_isPending;           // 260
    CLevel* const* m_context;  // 264: of the callback; its first word is the level that waits
    char unknown268[28];
    int m_isReady;             // 296
};

class CStreamingFiles {
public:
    char unknown0[108];
    // 108: the method table
    virtual void Slot1();
    virtual int OpenStream(int stream, const char* name);
};
class CStreamingVideoManager {
public:
    int Play(const char* name, float volume);
    void Stop();

    char unknown0[28];
    char m_name[264];  // 28
    int m_stream;      // 292
};

class CGame {
public:
    // What to load, and how
    struct CLevelCreationInfo {
        CLevelCreationInfo();

        x_std::string m_level;  // 0
        int m_isHidden;         // 4
        int m_isPaused;         // 8
        int m_isAlone;          // 12
        int m_saves;            // 16
        int unknown20;
        int unknown24;
        int unknown28;
        int unknown32;
        int unknown36;
        x_std::string m_entry;  // 40
    };

    void NarrateLink(CActor* actor, const char* format, ...);
    void LogWarning(const char* format, ...);
    int ScreenWidth();
    int ScreenHeight();
    const char* FingeredLevelFileName() const;
    void SetFingeredLevelFileName(const char* name);
    CLevel* FindLevelByFileName(const char* name) const;
    CLevel* FindStandbyLevelByFileName(const char* name) const;
    int IsLevelPushScheduled();
    int HistoryItemValue(unsigned int item);
    const char* DataFileName(const char* name) const;
    x_std::string MakeDataFileName(const char* name) const;
    static void NormalizePath(x_std::string& path);
    void ChangeToDataFileName(x_std::string& name) const;
    void SetHistoryItem(unsigned int item, int value, int clears, int, int isReported, CLevel* level);
    void AddToHistoryItem(unsigned int item, int value, int isReported, CLevel* level);
    void SetLanguage(int language);
    void PushLevelSoon(const CLevelCreationInfo& info);
    void CleanLevels();
    void ClearPendingLevels();
    void PushPendingLevel(const char* level, int saves, int isAlone);
    void PopLevels();
    void PopLevel() __asm__("CGame_PopLevel");
    void UsePendingLevel(int);
    void PrepareStandbyLevel(const char* level, int, int, CActor* actor, unsigned int parent);
    void DeleteStandbyLevel(const char* level);
    void DeleteStandbyLevels(unsigned int type, unsigned int subtype);
    void MoveLevelToStandby(const char* level);
    void MoveLevelsToStandby(unsigned int type, unsigned int subtype);
    void CancelLevelLoad(const char* level);
    void RemoveLevelsExcept(CLevel* level);

    char unknown0[132];
    float m_frameTime;                       // 132
    char unknown136[16];
    CHostInfo* m_host;                       // 152
    CStreamingFiles* m_files;                // 156
    CActorInstanceValues* m_instanceValues;  // 160
    CFonts* m_fonts;                         // 164
    char unknown168[8];
    CHistories* m_histories;                 // 176
    char unknown180[16];
    CTextGroups* m_textGroups;               // 196
    char unknown200[4];
    CMemoryUnitManager* m_memoryUnits;       // 204
    CSoundManager* m_sounds;                 // 208
    CGameControllers* m_controllers;         // 212
    int m_language;                          // 216: Languages::LanguageType, also the number of the sound in a video
    char unknown220[40];
    // 260: the method table
    virtual ~CGame();                                                 // 1
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int DefaultSoundUpdateDistance() const;                   // 8
#define SLOTS(a, b, c) virtual void Slot##a(); virtual void Slot##b(); virtual void Slot##c();
    SLOTS(9, 10, 11) SLOTS(12, 13, 14) SLOTS(15, 16, 17) SLOTS(18, 19, 20) SLOTS(21, 22, 23) SLOTS(24, 25, 26)
    virtual void Slot27();
    virtual unsigned int MaterialBits(int material) const;            // 28: INFERRED: the name
    virtual void Slot29();
    SLOTS(30, 31, 32) SLOTS(33, 34, 35) SLOTS(36, 37, 38)
#undef SLOTS
    virtual void Slot39();
    virtual void ResetHistories(int keepsSaved);                      // 40
    virtual void AssignMemoryUnitData(CMemoryUnitData& data);         // 41
    virtual void HandleSaveDataComplete(CMemoryUnitData& data);       // 42
    virtual void HandleLoadDataComplete(CMemoryUnitData& data);       // 43
    virtual void HandleLoadDataFailed(CMemoryUnitData& data);         // 44: INFERRED: the names without a PS2 name (44, 46-48)
    virtual void HandleDeleteDataComplete(CMemoryUnitData& data);     // 45
    virtual void HandleCheckSpaceComplete(CMemoryUnitData& data);     // 46
    virtual void HandleFormatUnitComplete(CMemoryUnitData& data);     // 47
    virtual void HandleFunction5Complete(CMemoryUnitData& data);      // 48
};

// The groups of actors of a level that are loaded by themselves
class CLevelFragment {
public:
    void SetUpdated(int isUpdated);
    void SetRendered(int isRendered);
    void Load() __asm__("Load__14CLevelFragmentFv");  // INFERRED: the name
    void Unload();
};
class CLevelFragments {
public:
    CLevelFragment* FindByNickName(const char* name);
};

class CPortal;
class CPortalManager {
public:
    void AddCrossPortalActor(CActor* actor);
    void RemoveCrossPortalActor(CActor* actor);
};

// CPaths: the paths of a level by their names
class CPaths {
public:
    CPath* PathWithName(const char* name) const;
};

class CActorKeySequence {
public:
    int AddToSequence(const char* keys);
    void SetSequence(const char* keys);
    void AddToTriggerSequence(const char* keys);
    void SetTriggerSequence(const char* keys);
};

class CDamageInfo {
public:
    CDamageInfo(float amount, int kinds, CActor* source, CParticle* particle);
    void SetCollision(const CCollision* collision) { m_collision = collision; }

    float m_amount;                // 0
    int m_kinds;                   // 4
    CActor* m_source;              // 8
    CParticle* m_particle;         // 12
    const CCollision* m_collision; // 16
    int unknown20;
};

// The parts of CParticle that this file uses. particle_types.hpp has the whole class, with its own forms of other classes.
class CParticle {
public:
    struct CFollowerLinks {
        CParticle* m_previous;
        CParticle* m_next;
    };

    CLevel* Level() const;
    int Direction(vector3& direction);
    const void* GetTrackingId() const;
    void Place(const vector3& position, const radian3& angles, float scale);
    void AddVelocity(const vector3& velocity) __asm__("CParticle_AddVelocity");
    void SetIsAlive(int isAlive);
    void KillButWaitForChildren();
    int ClipToCollisionSurface() __asm__("CParticle_ClipToCollisionSurface");
    void BounceEvent(const CCollision* collision, float normalFactor, float tangentFactor);

    char unknown0[8];
    unsigned int m_flags;       // 8: 1 for a CEmit
    char unknown12[4];
    vector3 m_position;         // 16
    char unknown28[8];
    vector3 m_velocity;         // 36
    char unknown48[8];
    float m_scale;              // 56
    char unknown60[8];
    const struct CPartDef* m_definition;  // 68
    CParticleContainer* m_container;      // 72
    char unknown76[44];
    matrix4 m_base;             // 120
    int unknown184;
    unsigned int m_gameSpecificData;  // 188
    char unknown192[8];
    vector3 m_newPosition;      // 200
    char unknown212[12];
    radian3 m_angles;           // 224
    char unknown236[200];
    CFollowerLinks m_followers; // 436
    CSounds* m_sounds;          // 444
    char unknown448[4];
    // 452: the method table
    virtual ~CParticle();
#define SLOTS(a, b, c, d, e) virtual void Slot##a(); virtual void Slot##b(); virtual void Slot##c(); virtual void Slot##d(); virtual void Slot##e();
    SLOTS(2, 3, 4, 5, 6) SLOTS(7, 8, 9, 10, 11) SLOTS(12, 13, 14, 15, 16)
#undef SLOTS
    virtual CActor* GetActorFromRoot() const;                  // 17
    virtual void Slot18();
    virtual void Slot19();
    virtual void PlaySound(const CSoundInfo& sound, int slot); // 20

    vector3 Position() const { return m_position; }
    void UnlinkFollowers() {
        if (m_followers.m_next)
            m_followers.m_next->m_followers.m_previous = m_followers.m_previous;
        if (m_followers.m_previous)
            m_followers.m_previous->m_followers.m_next = m_followers.m_next;
        m_followers.m_next = 0;
        m_followers.m_previous = 0;
    }
};
struct CPartDef {
    int unknown0;
    x_std::string m_name;  // 4
};
class CEmit : public CParticle {
public:
    void Place(const vector3& position, const radian3& angles, float scale);
    void AddVelocity(const vector3& velocity);
};

// Where a new particle belongs
class CSpawnParticleVars {
public:
    CSpawnParticleVars() { Construct(); }
    void Construct() __asm__("Clear__18CSpawnParticleVarsFv");  // INFERRED: the name
    void Clear() {
        m_isPositionOnly = 0;
        unknown4 = 0;
        m_actor.Link(0);
        m_trackingId = 0;
        m_gameSpecificData = 0;
    }

    int m_isPositionOnly;              // 0
    int unknown4;
    CLinkedRef m_actor;                // 8
    int m_hotPoint;                    // 20
    const void* m_trackingId;          // 24
    unsigned int m_gameSpecificData;   // 28
};
class CParticleContainer {
public:
    CParticle* SpawnParticle(const void* trackingId, const char* name, const vector3& position);
    CParticle* SpawnParticle(const char* name, int, const matrix4& matrix, const CSpawnParticleVars* vars);

    char unknown0[17032];
    vector3 m_surfaceNormal;  // 17032
    char unknown17044[128];
    CActor* m_surfaceActor;   // 17172: that the particle touches
};

// A lightning between two actors. INFERRED: the names of the members
class CLightning : public CActor {
public:
    struct CBranch {
        char unknown0[40];
        int m_lifetime;  // 40: below 0 for the main branch
    };
    struct CNode {
        CNode* m_next;
        CNode* m_previous;
        CLightning* m_lightning;
    };
    // x_std::list. The library has its functions.
    struct CList {
        struct iterator {
            bool operator!=(const iterator& other) const { return m_node != other.m_node; }
            CLightning* operator*() const { return m_node->m_lightning; }
            void operator++() { m_node = m_node->m_next; }

            CNode* m_node;
        };
        iterator begin() __asm__("begin__Q25x_std54list_P10CLightning_Q25x_std24allocator_P10CLightning__Fv");
        iterator end() __asm__("end__Q25x_std54list_P10CLightning_Q25x_std24allocator_P10CLightning__Fv");
    };
    struct CBranches {
        CBranch& front() __asm__("front__Q25x_std72list_Q210CLightning7CBranch_Q25x_std33allocator_Q210CLightning7CBranch__Fv");
        int m_words[5];
    };

    static CLightning* Make(const char* name, const char* className, const char* geometryFileName);
    void SetActors(CActor* from, CActor* to);
    void SetLifetime(int lifetime) { m_branches.front().m_lifetime = lifetime; }
    void SetSpawnedBranchLifetimeRange(int lowest, int highest);
    void SetSpawnedBranchNumSegmentRange(int lowest, int highest) __asm__("CLightning_SetSpawnedBranchNumSegmentRange");

    x_std::string m_swoosh;    // 616
    CBranches m_branches;      // 620
    ActorRef m_from;           // 640
    ActorRef m_to;             // 652
    int m_fromHotPoint;        // 664
    int m_toHotPoint;          // 668
    vector3 m_fromPosition;    // 672
    vector3 m_toPosition;      // 684
    float m_waveHeight;        // 696
    float m_spread;            // 700
    float m_length;            // 704: distance between two nodes
    float m_lengthSpread;      // 708
    int m_minimumSteps;        // 712
    char unknown716[20];
    int m_hasBranches;         // 736
};
extern CLightning::CList m_LightningManager__10CLightning;  // CLightning::instances

// The library that plays the sounds
struct AAA_PARM_NAME {
    AAA_PARM_NAME(int parameter) : m_value(parameter) {}

    int m_value;
};

// The messages on the screen. vexx_text_message.hpp and TimedDebugMessage.cpp have the classes.
class CTextMessage : public CWidget {
public:
    CTextMessage(const char* text, float time, float scale, int font, int horizontal, float x, float y, int vertical);
};
class CTimedDebugMessage : public CWidget {
public:
    CTimedDebugMessage(const char* text, float time);
};

class CRegion : public CActor {
public:
    virtual void Merge(CActor* other, bool isAdded);  // 98: INFERRED: the name of the second parameter
};

class CSpringManager {
public:
    static void RegisterActor(CActor* actor, CActor* source, int spring, float damping, float mass);
};

class CShadowManager {
public:
    void ResetLimits() {
        m_upperLimit = 100000000.0f;
        m_lowerLimit = -100000000.0f;
    }

    char unknown0[1068];
    float m_upperLimit;  // 1068
    float m_lowerLimit;  // 1072
};
class CMaterialManager {
public:
    int unknown0;
    CShadowManager* m_shadows;  // 4
};
extern CMaterialManager* _g_pMaterialManager;

extern CGame* _g_Game;
#endif
