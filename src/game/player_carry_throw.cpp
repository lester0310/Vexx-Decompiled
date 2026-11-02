#include "game/actor_internal.hpp"

// 0x80183DDC: Throw carried object forward with trajectory velocity
extern "C" void fn_80183DDC(void* player, float throwSpeed, float arcHeight)
{
    char* p = static_cast<char*>(player);
    void* carried = *reinterpret_cast<void**>(p + 0x288);
    if (carried != 0)
    {
        char* a = static_cast<char*>(carried);
        if (*reinterpret_cast<void**>(a + 0x114) == 0)
            static_cast<CActor*>(carried)->AddPhysics();

        char* phys = *reinterpret_cast<char**>(a + 0x114);
        if (phys != 0)
        {
            *reinterpret_cast<float*>(phys + 0x1C) = throwSpeed;
            *reinterpret_cast<float*>(phys + 0x20) = arcHeight;
        }
        *reinterpret_cast<void**>(p + 0x288) = 0;
    }
    *reinterpret_cast<int*>(p + 0x8AC) = 0;
}
