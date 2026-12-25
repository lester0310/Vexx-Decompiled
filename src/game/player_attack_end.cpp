#include "game/safe_ptr.hpp"
#include "game/view.hpp"

extern "C" float fn_800D5650(const void*, const void*);
extern "C" float lbl_802A7B10;
extern "C" float lbl_802A7B14;

extern "C" int CheckForCarriedActorDisappearing__13CPlayerObjectFv(void* player)
{
    char* p = static_cast<char*>(player);
    if (*reinterpret_cast<int*>(p + 0xD2C) != 0 &&
        *reinterpret_cast<int*>(p + 0xD30) == 0)
    {
        *reinterpret_cast<int*>(p + 0xD2C) = 0;
        *reinterpret_cast<unsigned int*>(p + 0x44) &= ~0x01000000U;
        char* table = *reinterpret_cast<char**>(p + 0x260);
        short adjustment = *reinterpret_cast<short*>(table + 0x260);
        typedef void (*ChangeMode)(void*, int);
        ChangeMode changeMode = *reinterpret_cast<ChangeMode*>(table + 0x264);
        changeMode(p + adjustment, 1);
        return 1;
    }
    return 0;
}

extern "C" int ActorProximityAllowsActivation__13CPlayerObjectCFRC6CActor(const void* player, const void* actor)
{
    const float* a = reinterpret_cast<const float*>(static_cast<const char*>(player) + 0x48);
    const float* b = reinterpret_cast<const float*>(static_cast<const char*>(actor) + 0x48);
    struct Vec {float x,y,z;};
    Vec delta; Vec* d=&delta; *d=*(const Vec*)b;
    const Vec* base=(const Vec*)a;
    d->x-=base->x; d->y-=base->y; d->z-=base->z;
    if (x_sqrt(d->x*d->x + d->y*d->y + d->z*d->z) < lbl_802A7B10)
        if (fn_800D5650(player, actor) < lbl_802A7B14) return 1;
    return 0;
}

// Begin an attack and clear the tracked actor except in two player modes.
extern "C" void StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(void* player, int attack)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0x7BC) = attack;
    ++*reinterpret_cast<unsigned int*>(p + 0x7C0);
    *reinterpret_cast<int*>(p + 0x7C4) = 0;
    const int* mode = *reinterpret_cast<const int* const*>(p + 0x144);
    bool missing=mode==0;
    int current = !missing ? *mode : 0;
    if(current!=0xDC) { int second=0; if(!missing)second=*mode; if(second!=0xDF) reinterpret_cast<safe_ptr<CActor>*>(p+0x578)->link(0); }
}


// EndAttack writes state 4; the remaining attack-state meanings are unknown.
extern "C" void fn_80197478(void* player)
{
    char* p = static_cast<char*>(player);
    *reinterpret_cast<int*>(p + 0x7C4) = 4;
}
