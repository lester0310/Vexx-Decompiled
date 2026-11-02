#include "game/actor_internal.hpp"

extern "C" void fn_80168304(void*);
extern "C" int fn_8017DF58(const void*);
extern "C" void fn_80178218(void*);

// 0x8016859C: Detect ledge/cliff geometry and evaluate reachability
extern "C" int fn_8016859C(void* player, float reachDist)
{
    char* p = static_cast<char*>(player);
    fn_80168304(player);

    if (reachDist <= 0.0f)
        return 0;

    int groundMode = fn_8017DF58(player);
    if (groundMode != 0)
    {
        fn_80178218(player);
        return 1;
    }

    float* pReach = reinterpret_cast<float*>(p + 0x5C0);
    if (pReach[1] < -0.5f)
        return 0;

    return 1;
}
