#include "game/view.hpp"

extern "C" {
extern const float lbl_8027CD84;
void AddPhysics__6CActorFv(void*);
vector3 WorldDirection__6CActorCFRC7vector3(void*, const vector3&);

void WallJumpSetup__13CPlayerObjectFR6CActor(char* self) {
    vector3 v;
    vector3* pv = &v;
    v.X = lbl_8027CD84;
    pv->Y = *(float*)(self + 0x2c8);
    pv->Z = -*(float*)(self + 0x2cc);

    if (*(void**)(self + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }

    char* phys = *(char**)(self + 0x114);
    vector3* pDest = (vector3*)(phys + 0x1c);
    *pDest = WorldDirection__6CActorCFRC7vector3(self, *pv);
    *(int*)(self + 0xa6c) = 0x24;
}
}
