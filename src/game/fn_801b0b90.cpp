// Vexx (GJXP51)
#include "game/view.hpp"

extern "C" {
extern const float lbl_80281640;
extern const float lbl_80281644;

void UseGroundInfo__6CActorFi(void*, int);
void SetGravityEffect__6CActorf(void*, float);
void AddPhysics__6CActorFv(void*);
void SetActive__6CActorFi(void*, int);

void ExitBounceMode__Q26Bosses10CMummyBallFv(char* self) {
    UseGroundInfo__6CActorFi(self, 0);
    SetGravityEffect__6CActorf(self, lbl_80281640);
    if (*(void**)(self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }
    char* phys = *(char**)(self + 276);
    vector3* vel = (vector3*)(phys + 28);
    vel->Z = lbl_80281644;
    vel->Y = lbl_80281644;
    vel->X = lbl_80281644;
    SetActive__6CActorFi(*(void**)(self + 1420), 0);
}
}
