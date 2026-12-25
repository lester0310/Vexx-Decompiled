#include "game/CDamageInfo.hpp"

extern "C" {
extern const float lbl_8027CF04;
extern const float lbl_8027CF08;

void link__t8safe_ptr1Z6CActorP6CActor(void*);
void ClearShove__6CActorFv(void*);

void StartCrushResponse__13CPlayerObjectFP6CActor(char* self) {
    const float* pDmg = &lbl_8027CF08;
    *(float*)(self + 0xd8c) = lbl_8027CF04;
    link__t8safe_ptr1Z6CActorP6CActor(self + 0xd90);
    float dmg = *pDmg;
    *(unsigned int*)(self + 0x44) |= 2;
    CDamageInfo damage(dmg, 2);
    char* vtbl = *(char**)(self + 0x260);
    short offset = *(short*)(vtbl + 0x1d8);
    void (*handler)(void*, CDamageInfo*, int) = *(void (**)(void*, CDamageInfo*, int))(vtbl + 0x1dc);
    handler(self + offset, &damage, 1);
    ClearShove__6CActorFv(self);
}
}
