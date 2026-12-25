#include "game/view.hpp"
#include "game/safe_ptr.hpp"

extern "C" {
extern const float lbl_80280FA8; // 0.2f

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, void*, void*, int, const vector3*, const vector3*, float);
void SourcePosition__10CCollisionCFv(vector3*, const void*);
void SetPosition__6CActorFRC7vector3(void*, const vector3*);
void ResetFollowCoordinates__18CThirdPersonCameraFi(void*, int);

void fn_801ABF44(char* self) {
    safe_ptr<CActor>& sp = *(safe_ptr<CActor>*)(self + 0x6f8);
    CActor* target = sp;
    if (target != 0) {
        vector3 diff;
        target = sp;
        char* vtab = *(char**)((char*)target + 0x260);
        short offset = *(short*)(vtab + 0x2e0);
        void (*getPos)(vector3*, void*) = *(void (**)(vector3*, void*))(vtab + 0x2e4);
        getPos(&diff, (char*)target + offset);

        const vector3* selfPos = (const vector3*)(self + 0x48);
        vector3 delta = *selfPos - diff;

        char collision[104];
        char* pcol = collision;
        void* level = *(void**)(self + 0x58);
        CActor* t2 = sp;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, pcol, t2, 3, &diff, &delta, lbl_80280FA8) != 0) {
            vector3 sourcePos;
            SourcePosition__10CCollisionCFv(&sourcePos, pcol);
            SetPosition__6CActorFRC7vector3(self, &sourcePos);
            ResetFollowCoordinates__18CThirdPersonCameraFi(self, 1);
        }
    }
}
}
