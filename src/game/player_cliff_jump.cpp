#include "game/actor_internal.hpp"

extern "C" void fn_80169CA0(void*);

// 0x8016A064: Jump off cliff or ledge wall
extern "C" void fn_8016A064(void* player, float jumpSpeed)
{
    char* p = static_cast<char*>(player);
    fn_80169CA0(player);

    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* phys = *reinterpret_cast<char**>(p + 0x114);
    if (phys != 0)
    {
        *reinterpret_cast<float*>(phys + 0x20) = jumpSpeed;
    }

    *reinterpret_cast<unsigned int*>(p + 0xA6C) = 0x0F;
    *reinterpret_cast<float*>(p + 0x894) = 0.15f;
}
