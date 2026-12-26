#ifndef GAME_JINXED_GAME_HPP
#define GAME_JINXED_GAME_HPP

// The virtual tables are linked from the retail data section, not emitted by the units that include this file.
#pragma interface

// CGame, CJinxedGame and their history tables, as seen by the CJinxedGame, CJinxedLevel and CMascotSavedGame units.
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
void fn_80223C08(CHistoryValue* value, int limit);         // clamps the value to its limit
}
struct CHistoryValue {
    int value;
    int limit;
    void Set(int newValue) {
        value = newValue;
        fn_80223C08(this, limit);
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

struct GameMode { int mode; };

class CActorTypeList;
class CLevelEntryTasks;
class CGameSettings;
class CMascotSavedGame;
class CWorldActor;
class CControllers;
class CTreeFileManager;
class CSoundManager;

class CGame {
public:
    CLevel* currentLevel;
    int unknown4;
    x_std::vector<CLevel*> activeLevels;   // 8
    x_std::vector<CLevel*> standbyLevels;  // 24
    char unknown40[104];
    unsigned int frame;  // 144
    char unknown148[4];
    GameMode* mode;  // 152
    class CGameSettings* settings;  // 156
    void* actorValues;  // 160
    char unknown164[12];
    CHistories* histories;  // 176
    char unknown180[16];
    class CTextGroups* textGroups;  // 196
    CTreeFileManager* treeFiles;  // 200
    void* unknown204;
    CSoundManager* sounds;  // 208
    CControllers* controllers;  // 212
    int unknown216;
    CActorTypeList* actorTypes;  // 220
    unsigned char showsLoadingScreen;  // 224
    char unknown225[35];
    CGame(const char* name);
    // 260: virtual table
    virtual ~CGame();
    virtual void Begin(void* settings);
    virtual void Update(float dt);
    virtual void Render();
    virtual const char* Name() const;
    virtual const char* Version();
    virtual void slot07();
    virtual float DefaultSoundUpdateDistance() const;
    virtual void InitializeLoadingScreen();
    virtual void UpdateLoadingScreen();
    virtual void RenderLoadingScreen();
    virtual void slot12();
    virtual void InitializeFileSystem();
    virtual void* ShadowMaterial(int) const;
    virtual void* ShadowMesh(int) const;
    virtual const char* StartupLevelFileName() const;
    virtual void slot17();
    virtual int slot18();
    virtual bool ShouldActorUpdate(CLevel*, CActor*);
    virtual CLevel* CreateLevel(const char*);
    virtual CActor* CreateActor(CLevel*, const char*, const char*, const char*);
    virtual void* CreateDeity(const char*, const char*, const char*);
    virtual CLinkCause* CreateLinkCause(const char*);
    virtual CLinkEvent* CreateLinkEvent(const char*);
    virtual CLinkConditional* CreateLinkConditional(const char*);
    virtual void slot26();
    virtual void* CreateMaterial(const char*);
    virtual void slot28();
    virtual void slot29();
    virtual void* slot30();
    virtual void* CreatePathNode() const;
    virtual void* CreateNavigationNode() const;
    virtual void* CreateNavigationLink() const;
    virtual void* CreateNavigationData() const;
    virtual void HandleNewLevel();
    virtual void HandleChangeInConnectedControllers(unsigned int, unsigned int);
    virtual void slot37();
    virtual void slot38();
    virtual const char* ReplacementFont(const char*, char*) const;
    virtual void ResetHistories();
    virtual void AssignMemoryUnitData(CMemoryUnitData&);
    virtual void HandleSaveDataComplete(CMemoryUnitData&);
    virtual void HandleLoadDataComplete(CMemoryUnitData&);
    virtual void slot44();
    virtual void HandleDeleteDataComplete(CMemoryUnitData&);
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual int slot52();

    bool HistoriesExist() const {
        bool exist = true;
        if (!histories) exist = false;
        return exist;
    }
};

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
