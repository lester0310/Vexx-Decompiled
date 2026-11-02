#include "game/level_internal.hpp"

extern "C" {
unsigned int fn_8013A490(const char* name);
}

extern "C" void fn_80052464()
{
}

void CLevel::SetUpdated(int bUpdate)
{
    pad[0x34C] = (char)bUpdate;
}

void CLevel::SetPendingReload(int bReload)
{
    pad[0x34D] = (char)bReload;
}

void CLevel::SetAllowsOthersToUpdate(int bAllow)
{
    pad[0x34E] = (char)bAllow;
}

void CLevel::SetDead(int bDead)
{
    pad[0x34F] = (char)bDead;
}

void CLevel::SetIsPortalTarget(int bTarget)
{
    pad[0x350] = (char)bTarget;
}

void CLevel::SetPendingStandby(int bStandby)
{
    pad[0x352] = (char)bStandby;
}

void CLevel::SetRendered(int bRender)
{
    pad[0x353] = (char)bRender;
}

void CLevel::SetWasJustMovedOffStandby(int bMoved)
{
    pad[0x354] = (char)bMoved;
}

unsigned int CLevel::HashedId(const char* name)
{
    return fn_8013A490(name);
}
