#ifndef GAME_JINXED_GAME_HPP
#define GAME_JINXED_GAME_HPP

// CGame, CJinxedGame and their history tables, as seen by the CJinxedGame, CJinxedLevel and CMascotSavedGame units.
// Virtual function names come from the PS2 build where one was found; slotNN is an unnamed entry of the virtual table.

#include "game/x_vector.hpp"

class CActor;
class CLevel;
class CLinkCause;
class CLinkConditional;
class CMemoryUnitData;

struct CHistoryValue {
    int value;
    int limit;
};
extern "C" {
bool fn_80046B20(const void* history, int item);          // CHistory::ItemSaveFlagSet, items count from 1
void fn_80223C08(CHistoryValue* value, int limit);         // clamps the value to its limit
}

struct CHistory {
    x_std::vector<CHistoryValue> values;
    int NumberOfItems() const { return values.last - values.first; }
};
struct CHistories {
    x_std::vector<CHistory*> histories;
    int NumberOfHistories() const { return histories.last - histories.first; }
};

// A link event with virtual functions: the destructor, then Apply.
class CLinkEvent {
public:
    char unknown0[40];
    virtual ~CLinkEvent();
    virtual void Apply(CActor*, CActor*, CActor*);
};

struct GameMode { int mode; };

class CActorTypeList;
class CLevelEntryTasks;
class CMascotSavedGame;
class CWorldActor;
class CControllers;
class CTreeFileManager;
class CSoundManager;

class CGame {
public:
    char unknown0[8];
    x_std::vector<CLevel*> activeLevels;   // 8
    x_std::vector<CLevel*> standbyLevels;  // 24
    char unknown40[104];
    unsigned int frame;  // 144
    char unknown148[4];
    GameMode* mode;  // 152
    struct GameSettings* settings;  // 156
    char unknown160[16];
    CHistories* histories;  // 176
    char unknown180[20];
    CTreeFileManager* treeFiles;  // 200
    void* unknown204;
    CSoundManager* sounds;  // 208
    CControllers* controllers;  // 212
    int unknown216;
    CActorTypeList* actorTypes;  // 220
    char unknown224[36];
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

class CJinxedGame : public CGame {
public:
    char unknown264[176];
    CMascotSavedGame* savedGame;         // 440
    CLevelEntryTasks* levelEntryTasks;   // 444
    char unknown448[20];
    CWorldActor* worldActor;  // 468
    float playTime;           // 472
};

extern CJinxedGame* _g_JinxedGame;
extern CGame* _g_Game;

#endif
