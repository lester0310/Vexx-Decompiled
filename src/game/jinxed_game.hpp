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

class CGame {
public:
    char unknown0[152];
    GameMode* mode;  // 152
    char unknown156[20];
    CHistories* histories;  // 176
    char unknown180[80];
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

    bool HistoriesExist() const {
        bool exist = true;
        if (!histories) exist = false;
        return exist;
    }
};

class CJinxedGame : public CGame {
public:
    char unknown264[208];
    float playTime;  // 472
};

extern CJinxedGame* _g_JinxedGame;
extern CGame* _g_Game;

#endif
