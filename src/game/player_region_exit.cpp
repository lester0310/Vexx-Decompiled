#include "game/actor_internal.hpp"

extern "C" void ExitWater__13CPlayerObjectFv(void*);
extern "C" void HandleExitFromRegion__6CActorFR7CRegion(void*, void*);

// 0x80168A24: HandleExitFromRegion__13CPlayerObjectFR7CRegion
extern "C" void HandleExitFromRegion__13CPlayerObjectFR7CRegion(void* player, void* region)
{
    char* p = static_cast<char*>(player);
    char* currentRegion = *reinterpret_cast<char**>(p + 0x144);
    if (currentRegion != 0 && *reinterpret_cast<int*>(currentRegion) == 27)
        return;

    char* regData = *reinterpret_cast<char**>(static_cast<char*>(region) + 0x118);
    float waterHeight = regData != 0 ? *reinterpret_cast<float*>(regData + 0x18) : 0.0f;

    if (waterHeight > 0.0f && (p[0x69] & 0x20) == 0)
    {
        ExitWater__13CPlayerObjectFv(player);
        return;
    }

    float* pPhysVel = *reinterpret_cast<float**>(p + 0x200);
    if (pPhysVel != 0 && pPhysVel[1] <= 0.0f)
    {
        if (*reinterpret_cast<void**>(p + 0x114) == 0)
            static_cast<CActor*>(player)->AddPhysics();

        char* phys = *reinterpret_cast<char**>(p + 0x114);
        if (phys != 0)
        {
            *reinterpret_cast<float*>(phys + 0x1C) = 0.0f;
            *reinterpret_cast<float*>(phys + 0x20) = 0.0f;
            *reinterpret_cast<float*>(phys + 0x24) = 0.0f;
        }
        return;
    }

    HandleExitFromRegion__6CActorFR7CRegion(player, region);
}
