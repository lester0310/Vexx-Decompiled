#ifndef GAME_GAME_CLASS_HPP
#define GAME_GAME_CLASS_HPP
// CGame: the game object that every game built on this engine derives from. Game.cpp writes the class table. The names of the methods are from the
// PS2 build; slotNN is an unnamed entry of the table. INFERRED: the members, and the parameters of HandleLoadDataFailed (from CJinxedGame).
#pragma interface "game_class_inlines"
#include "game/x_vector.hpp"

namespace x_std {
struct string;
}
class CActor;
class CLevel;
class CLinkCause;
class CLinkConditional;
class CLinkEvent;
class CMemoryUnitData;
struct CHistories;
struct GameMode { int mode; };

class CActorTypeList;
class CLevelEntryTasks;
class CGameSettings;
class CMascotSavedGame;
class CWorldActor;
class CControllers;
class CTreeFileManager;
class CGeometry;
class CParticleSystemMemory;
struct CLightingParameters;
struct PrelistedLevels;  // x_std::vector<CGame::CPrelistedLevel>
class CSoundManager;

#pragma interface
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
    virtual void Begin(CGameSettings* settings);
    virtual void Update(float dt);
    virtual void Render();
    virtual const char* Name() const = 0;
    virtual const char* Version() const;
    virtual const char* LevelSelectFontName() const;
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
    virtual bool ShouldActorUpdate(CLevel*, CActor*);
    virtual CLevel* CreateLevel(const char*);
    virtual CActor* CreateActor(CLevel*, const char*, const char*, const char*) = 0;
    virtual void* CreateDeity(const char*, const char*, const char*);
    virtual CLinkCause* CreateLinkCause(const char*);
    virtual CLinkEvent* CreateLinkEvent(const char*);
    virtual CLinkConditional* CreateLinkConditional(const char*);
    virtual void GetLightingParameters(CLightingParameters&) const;
    virtual void* CreateMaterial(const char*);
    virtual int AdjustMaterialType(unsigned int) const;
    virtual void* CreateActorModeDetails() const;
    virtual void* CreatePath() const;
    virtual void* CreatePathNode() const;
    virtual void* CreateNavigationNode() const;
    virtual void* CreateNavigationLink() const;
    virtual void* CreateNavigationData() const;
    virtual void HandleNewLevel(CLevel&, int);
    virtual void HandleChangeInConnectedControllers(unsigned int, unsigned int);
    virtual void LoadDebugFrontEndLevel();
    virtual float AdjustedUpdateTime(float) const;
    virtual const char* ReplacementFont(const char*, char*) const;
    virtual void ResetHistories(int);
    virtual void AssignMemoryUnitData(CMemoryUnitData&);
    virtual void HandleSaveDataComplete(CMemoryUnitData&);
    virtual void HandleLoadDataComplete(CMemoryUnitData&);
    virtual void HandleLoadDataFailed(CMemoryUnitData&);
    virtual void HandleDeleteDataComplete(CMemoryUnitData&);
    virtual void HandleCheckAvailableSpaceComplete(CMemoryUnitData&);
    virtual void HandleFormatComplete(CMemoryUnitData&);
    virtual void HandleCheckFileExistComplete(CMemoryUnitData&);
    virtual void Print(const char*, int, int) const;
    virtual void OnHistoryChanged();
    virtual void RestartLevel(const char*);
    virtual CParticleSystemMemory* slot52();

    bool HistoriesExist() const;
    x_std::string MakeDataFileName(const char* name) const;
    void MoveLevelToStandby(void* level);
    void UpdateFakeJoystickInputs();
    void* PushLevel(void* level, int dead, int allowOthers);
    void PopLevel();
    int ScreenWidth();
    int ScreenHeight();
    bool HasPendingLevels();
    void SetLanguage(int language);
};

// Retail has no separate copy of this function
#pragma interface "game_class_inlines"
inline bool CGame::HistoriesExist() const {
    bool exist = true;
    if (!histories) exist = false;
    return exist;
}
#pragma interface

#endif
