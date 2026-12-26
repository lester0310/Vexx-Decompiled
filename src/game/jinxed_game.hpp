#ifndef GAME_JINXED_GAME_HPP
#define GAME_JINXED_GAME_HPP

// JinxedGame.cpp writes the table of CJinxedGame.
#pragma interface "jinxed_game_inlines"

// CJinxedGame and its history tables, as seen by the CJinxedGame, CJinxedLevel and CMascotSavedGame units.
// Virtual function names come from the PS2 build where one was found; slotNN is an unnamed entry of the virtual table.

#include "game/x_vector.hpp"

class CActor;
class CLevel;
class CLinkCause;
class CLinkConditional;
class CMemoryUnitData;

struct CHistoryValue;
extern "C" {
bool ItemSaveFlagSet__8CHistoryCFi(const void* history, int item);          // CHistory::ItemSaveFlagSet, items count from 1
void LimitTo__13CHistoryValueFi(CHistoryValue* value, int limit);         // clamps the value to its limit
}
struct CHistoryValue {
    int value;
    int limit;
    void Set(int newValue) {
        value = newValue;
        LimitTo__13CHistoryValueFi(this, limit);
    }
};

struct CHistory {
    x_std::vector<CHistoryValue> values;
    int unknown16;
    short id;  // 20
    int NumberOfItems() const { return values.last - values.first; }
    CHistoryValue& Item(int item) { return values[item - 1]; }  // items count from 1
    unsigned int ItemId(int item) const { return (id << 16) | item; }
};
struct CHistories {
    x_std::vector<CHistory*> histories;
    int NumberOfHistories() const { return histories.last - histories.first; }
};

#ifndef GAME_LINK_EVENT_HPP
// A link event with virtual functions: the destructor, then Apply.
class CLinkEvent {
public:
    char unknown0[40];
    virtual ~CLinkEvent();
    virtual void Apply(CActor*, CActor*, CActor*);
};
#endif

#include "game/game_class.hpp"
#pragma interface "jinxed_game_inlines"

// Owns one object and deletes it.
template <class T> class x_ptr {
public:
    T* object;
    x_ptr() : object(0) {}
    ~x_ptr() { delete object; }
    x_ptr& operator=(T* newObject) {
        delete object;
        object = newObject;
        return *this;
    }
    operator T*() const { return object; }
    T* operator->() const { return object; }
    bool Exists() const {
        bool exists = true;
        if (!object) exists = false;
        return exists;
    }
};

typedef void (*PreUpdateTask)();
struct TaskListAllocator { TaskListAllocator() {} };
// x_std::vector<void (*)()>. Its members are out of line, in the container unit.
struct PreUpdateTasks {
    TaskListAllocator alloc;
    PreUpdateTask* first;
    PreUpdateTask* last;
    PreUpdateTask* capacity;
    PreUpdateTasks(const TaskListAllocator& a = TaskListAllocator());
    ~PreUpdateTasks();
    PreUpdateTask* begin() { return first; }
    PreUpdateTask* end() { return last; }
    void push_back(const PreUpdateTask& task);
    void swap(PreUpdateTasks& other);
};

class CParticleSystemMemory {
public:
    int unknown0[73];
    CParticleSystemMemory();
    ~CParticleSystemMemory();
};

class CLevelEntryTasks {
public:
    int unknown0[4];
    CLevelEntryTasks();
    ~CLevelEntryTasks();
};
#ifndef GAME_WORLD_ACTOR_DEFINED
class CWorldActor {
public:
    int unknown0[4];
    CWorldActor();
    ~CWorldActor();
};
#endif

class CGeometry;

#pragma interface
class CJinxedGame : public CGame {
public:
    float unknown264, unknown268;
    int unknown272, unknown276, unknown280, unknown284, unknown288, unknown292, unknown296, unknown300, unknown304;
    int unknown308, unknown312, unknown316, unknown320, unknown324, unknown328, unknown332, unknown336, unknown340;
    int unknown344, unknown348, unknown352, unknown356, unknown360, unknown364, unknown368, unknown372;
    CHistory* gameHistory;       // 376
    CHistory* cheatHistory;      // 380
    CHistory* inventoryHistory;  // 384
    CHistory* heartHistory;      // 388
    CHistory* optionsHistory;    // 392
    CHistory* frontEndHistory;   // 396
    int unknown400[9];
    int unknown436;
    CMascotSavedGame* savedGame;               // 440
    x_ptr<CLevelEntryTasks> levelEntryTasks;   // 444
    int topmostLevel;                          // 448
    PreUpdateTasks preUpdateTasks;             // 452
    x_ptr<CWorldActor> worldActor;             // 468
    float playTime;                            // 472
    CParticleSystemMemory particleMemory;      // 476

    CJinxedGame();
    virtual ~CJinxedGame();
    virtual void Begin(CGameSettings*);
    virtual void Update(float);
    virtual const char* Name() const;
    virtual const char* Version() const;  // in jinxed_world_actor.cpp
    virtual int DefaultSoundUpdateDistance() const;
    virtual void InitializeLoadingScreen();
    virtual void UpdateLoadingScreen();
    virtual void RenderLoadingScreen();
    virtual void DestroyLoadingScreen();
    virtual void InitializeFileSystem();
    virtual int ShadowMaterial(int) const;
    virtual CGeometry* ShadowMesh(int) const;
    virtual const char* StartupLevelFileName() const;
    virtual void PrepareLevelSelectionList(PrelistedLevels&);
    virtual const char* LevelDebugDisplayName(const char*) const;
    virtual CLevel* CreateLevel(const char*);
    virtual CActor* CreateActor(CLevel*, const char*, const char*, const char*);
    virtual void* CreateDeity(const char*, const char*, const char*);
    virtual CLinkCause* CreateLinkCause(const char*);
    virtual CLinkEvent* CreateLinkEvent(const char*);
    virtual CLinkConditional* CreateLinkConditional(const char*);
    virtual void GetLightingParameters(CLightingParameters&) const;
    virtual void* CreateMaterial(const char*);
    virtual void* CreatePath() const;
    virtual void* CreatePathNode() const;
    virtual void* CreateNavigationNode() const;
    virtual void* CreateNavigationLink() const;
    virtual void* CreateNavigationData() const;
    virtual void HandleChangeInConnectedControllers(unsigned int, unsigned int);
    virtual const char* ReplacementFont(const char*, char*) const;
    virtual void ResetHistories(int);
    virtual void AssignMemoryUnitData(CMemoryUnitData&);
    virtual void HandleSaveDataComplete(CMemoryUnitData&);
    virtual void HandleLoadDataComplete(CMemoryUnitData&);
    virtual void HandleLoadDataFailed(CMemoryUnitData&);
    virtual void HandleDeleteDataComplete(CMemoryUnitData&);
    virtual void HandleCheckAvailableSpaceComplete(CMemoryUnitData&);
    virtual void HandleCheckFileExistComplete(CMemoryUnitData&);
    virtual void OnHistoryChanged();
    virtual CParticleSystemMemory* slot52();

    static int HeartsInWorld(int world);  // the worlds and hearts count from 1
    static int AbsoluteHeartNumber(int world, int heart);
    int HeartWasPickedUp(int world, int heart) const;
    CActor* Player() const;
    CHistory* InventoryHistory() const;
    CHistory* HeartHistory() const;
    CLevelEntryTasks* SetLevelEntryTasks();
    int SetSaveGamesHeartsChecked();

    static int m_ShadowMaterials[2];
    static CGeometry* m_ShadowMeshes[2];
};

extern CJinxedGame* _g_JinxedGame;
extern CGame* _g_Game;

#endif
