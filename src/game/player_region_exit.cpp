#include "game/player.hpp"

// 0x80168A24: HandleExitFromRegion__13CPlayerObjectFR7CRegion
void CPlayerObject::HandleExitFromRegion(CRegion& region) {
    CActorMode* currentRegion = m_mode.Get();
    int currentRegionType = 0;
    if (currentRegion != 0)
        currentRegionType = currentRegion->m_current;
    if (currentRegionType == 27)
        return;

    // A region is an actor. Its density is above 0 when it is a fluid.
    CFloatingPhysics* fluid = reinterpret_cast<CActor&>(region).m_floatingPhysics.Get();
    float waterHeight = fluid != 0 ? fluid->m_density : 0.0f;

    if (waterHeight > 0.0f && (unknown105 & 0x20) == 0)
    {
        ExitWater();
        return;
    }

    CActorHealth* pPhysVel = m_health.Get();
    int resetPhysics = 0;
    if (pPhysVel == 0)
        resetPhysics = 1;
    else if (pPhysVel->m_health <= 0.0f)
        resetPhysics = 1;

    if (resetPhysics != 0)
    {
        if (m_physics == 0)
            AddPhysics();

        CBasicPhysics* phys = m_physics;
        vector3* velocity = &phys->m_velocity;
        velocity->z = 0.0f;
        velocity->y = 0.0f;
        velocity->x = 0.0f;
        return;
    }

    CActor::HandleExitFromRegion(region);
}
