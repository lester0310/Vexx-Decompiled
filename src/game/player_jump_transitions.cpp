#include "game/actor_internal.hpp"

extern "C" void fn_80197A34(void* player);
extern "C" void fn_8016A638(void* player);
extern "C" void fn_8017A108(void* player, float value);
extern "C" void fn_80251C3C(void* list, void* first);

// The preceding jump setup selects the configured vertical speed and records
// whether the previous mode was 0x56 before entering the jump state.
extern "C" void fn_80193D54(void* player)
{
    char* p = static_cast<char*>(player);
    fn_80197A34(player);
    float verticalSpeed = *reinterpret_cast<float*>(p + 0x2B4);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();
    char* physics = *reinterpret_cast<char**>(p + 0x114);
    *reinterpret_cast<float*>(physics + 0x20) = verticalSpeed;
    *reinterpret_cast<unsigned int*>(p + 0xA6C) = 0x0F;
    const char* mode = *reinterpret_cast<const char* const*>(p + 0x144);
    int previousMode = mode != 0 ? *reinterpret_cast<const int*>(mode + 4) : 0;
    *reinterpret_cast<int*>(p + 0x598) = previousMode == 0x56;
    *reinterpret_cast<float*>(p + 0x894) = 0.1f;
}

// JumpExit: the object at 0x288 owns a contiguous 16-byte-entry list.
// Only its first entry is removed, and only when its first word is nonzero.
extern "C" void fn_80193DE4(void* player)
{
    char* p = static_cast<char*>(player);
    if ((*reinterpret_cast<unsigned int*>(p + 0xA6C) & 0x20U) != 0)
        *reinterpret_cast<float*>(p + 0x59C) = 0.0f;

    char* owner = *reinterpret_cast<char**>(p + 0x288);
    if (owner != 0)
    {
        char* list = owner + 0x2B0;
        char* first = *reinterpret_cast<char**>(list + 4);
        char* end = *reinterpret_cast<char**>(list + 8);
        if (end > first && *reinterpret_cast<unsigned int*>(first) != 0)
            fn_80251C3C(list, first);
    }
}

// Starts the adjacent jump transition with the configured vertical speed.
extern "C" void fn_80193E64(void* player)
{
    char* p = static_cast<char*>(player);
    float verticalSpeed = *reinterpret_cast<float*>(p + 0x2C4);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        static_cast<CActor*>(player)->AddPhysics();

    char* physics = *reinterpret_cast<char**>(p + 0x114);
    *reinterpret_cast<float*>(physics + 0x20) = verticalSpeed;
    *reinterpret_cast<unsigned int*>(p + 0xA6C) = 0x0F;
    *reinterpret_cast<float*>(p + 0x894) = 0.1f;
    if (*reinterpret_cast<float*>(p + 0x5A4) != 0.0f ||
        *reinterpret_cast<float*>(p + 0x5A8) != 0.0f)
    {
        fn_8016A638(player);
        fn_8017A108(player, 0.0f);
    }
}

extern "C" void fn_80193F08(void*)
{
}

extern "C" void fn_80193F0C(void* player)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0x598) = 0;
    *reinterpret_cast<float*>(p + 0xAF8) = -1.0f;
}
