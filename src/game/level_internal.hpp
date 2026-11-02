#ifndef GAME_LEVEL_INTERNAL_HPP
#define GAME_LEVEL_INTERNAL_HPP

#include "game/view.hpp"

// Forward declarations
class CActor;
class CLevel;
class CCamera;

class CLevel
{
public:
    void SetFocus(int cameraIndex, CActor* pActor, int unk);
    void UpdateLevelLoad();
    int  LastActorId() const;
    bool WasJustLoaded();
    bool ResourcesHaveBeenLoaded() const;
    void RemoveFromRenderList(CActor& actor);

    void SetUpdated(int bUpdate);
    void SetPendingReload(int bReload);
    void SetAllowsOthersToUpdate(int bAllow);
    void SetDead(int bDead);
    void SetIsPortalTarget(int bTarget);
    void SetPendingStandby(int bStandby);
    void SetRendered(int bRender);
    void SetWasJustMovedOffStandby(int bMoved);
    static unsigned int HashedId(const char* name);

public:
    char pad[0x100];
};

class CLevelFragment
{
public:
    void SetRendered(int bRender);
    void SetUpdated(int bUpdate);
    void SetActor(CActor* pActor);

public:
    char pad[0x80];
};

#endif // GAME_LEVEL_INTERNAL_HPP
