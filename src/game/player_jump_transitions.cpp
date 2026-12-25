#include "game/actor_internal.hpp"

extern "C" void AddPhysics__6CActorFv(void*);
extern "C" const float lbl_8027CD0C;
extern "C" const float lbl_8027CD10;
extern "C" const float lbl_8027CD14;
extern "C" float lbl_8027CD18;
extern "C" const float lbl_8027CD1C;
extern "C" void* ZeroPitchAndRoll__13CPlayerObjectFv(void* player);
extern "C" void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void* player);
extern "C" void fn_8017A108(void* player, float value);
extern "C" void fn_80251C3C(void* list, void* first);

// The preceding jump setup selects the configured vertical speed and records
// whether the previous mode was 0x56 before entering the jump state.
extern "C" void JumpSetup__13CPlayerObjectFR6CActor(void* player)
{
    char* p = static_cast<char*>(player);
    ZeroPitchAndRoll__13CPlayerObjectFv(player);
    float verticalSpeed = *reinterpret_cast<float*>(p + 0x2B4);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        AddPhysics__6CActorFv(player);
    char* physics = *reinterpret_cast<char**>(p + 0x114);
    *reinterpret_cast<float*>(physics + 0x20) = verticalSpeed;
    *reinterpret_cast<unsigned int*>(p + 0xA6C) = 0x0F;
    const char* mode = *reinterpret_cast<const char* const*>(p + 0x144);
    int previousMode = mode != 0 ? *reinterpret_cast<const int*>(mode + 4) : 0;
    if(previousMode==0x56) *reinterpret_cast<int*>(p+0x598)=1;else *reinterpret_cast<int*>(p+0x598)=0;
    *reinterpret_cast<float*>(p + 0x894) = lbl_8027CD0C;
}

// JumpExit: the object at 0x288 owns a contiguous 16-byte-entry list.
// Only its first entry is removed, and only when its first word is nonzero.
extern "C" void fn_80193DE4(void* player)
{
    char* p = static_cast<char*>(player);
    if ((*reinterpret_cast<unsigned int*>(p + 0xA6C) & 0x20U) != 0)
        *reinterpret_cast<float*>(p + 0x59C) = lbl_8027CD10;

    char* owner = *reinterpret_cast<char**>(p + 0x288);
    bool valid=owner!=0;
    if(valid)
    {
        char* list = owner + 0x2B0;
        char* first = *reinterpret_cast<char**>(list + 4);
        char* end = *reinterpret_cast<char**>(list + 8);
        int remove=0; if(end>first)remove=(*reinterpret_cast<unsigned int*>(first)==0);
        if(remove)
            fn_80251C3C(list, first);
    }
}

// Starts the adjacent jump transition with the configured vertical speed.
extern "C" void DoubleJumpSetup__13CPlayerObjectFR6CActor(void* player)
{
    char* p = static_cast<char*>(player);
    float verticalSpeed = *reinterpret_cast<float*>(p + 0x2C4);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        AddPhysics__6CActorFv(player);

    char* physics = *reinterpret_cast<char**>(p + 0x114);
    *reinterpret_cast<float*>(physics + 0x20) = verticalSpeed;
    *reinterpret_cast<unsigned int*>(p + 0xA6C) = 0x0F;
    *reinterpret_cast<float*>(p + 0x894) = lbl_8027CD14;
    float zero=lbl_8027CD18;
    int stopped=(*reinterpret_cast<float*>(p+0x5A4)==zero && *reinterpret_cast<float*>(p+0x5A8)==zero);
    if(!stopped)
    {
        CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(player);
        fn_8017A108(player, zero);
    }
}

extern "C" void FallSetup__13CPlayerObjectFR6CActor(void*)
{
}

extern "C" void FallExit__13CPlayerObjectFR6CActor(void* player)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0x598) = 0;
    *reinterpret_cast<float*>(p + 0xAF8) = lbl_8027CD1C;
}
