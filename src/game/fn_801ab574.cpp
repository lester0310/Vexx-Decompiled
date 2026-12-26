struct vector3 {
    float x, y, z;
};

#include "game/collision_record.hpp"

extern "C" {
extern const float lbl_80280F40; // 0.0f
extern const float lbl_80280F44; // 0.5f
extern const float lbl_80280F48; // 4.0f
extern const float lbl_80280F4C; // 0.2f

void HandleUserInducedMovementEnding__14CBlendedCameraFv();
void Setup__20CCosineInterpolationFfff(void* p, float cur, float a, float b);
int fn_801ACA04(void* self);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(const void* actorRef);
void BackwardInWorld__6CActorCFv(vector3*, const void* actor);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, CCollision& col, void* actor, int flags, const vector3& pos, const vector3& dir, float radius);
void ResetFollowCoordinates__18CThirdPersonCameraFi(void* self, int arg);
void fn_802153F8(int a, const vector3* pos);

void fn_801AB574(char* self) {
    HandleUserInducedMovementEnding__14CBlendedCameraFv();
    Setup__20CCosineInterpolationFfff(self + 1984, *(float*)(self + 1984), lbl_80280F40, lbl_80280F44);

    void* actorRef;
    if (fn_801ACA04(self) && (actorRef = self + 1784, __opP6CActor__Ct8safe_ptr1Z6CActor(actorRef))) {
        vector3 destination;
        vector3 offsetOrOrigin;
        vector3 backward;
        vector3 end;
        CCollision col;
        vector3 dir;

        vector3* dest = &destination;
        CCollision* hit = &col;
        destination = *(vector3*)((char*)__opP6CActor__Ct8safe_ptr1Z6CActor(actorRef) + 72);
        BackwardInWorld__6CActorCFv(&backward, __opP6CActor__Ct8safe_ptr1Z6CActor(actorRef));
        offsetOrOrigin.x = backward.x * lbl_80280F48;
        offsetOrOrigin.y = backward.y * lbl_80280F48;
        offsetOrOrigin.z = backward.z * lbl_80280F48;
        destination.x += offsetOrOrigin.x;
        dest->y += offsetOrOrigin.y;
        dest->z += offsetOrOrigin.z;

        offsetOrOrigin = *(vector3*)((char*)__opP6CActor__Ct8safe_ptr1Z6CActor(actorRef) + 72);
        end = destination;

        void* level = *(void**)(self + 88);
        void* act = __opP6CActor__Ct8safe_ptr1Z6CActor(actorRef);

        dir.x = end.x - offsetOrOrigin.x;
        dir.y = end.y - offsetOrOrigin.y;
        dir.z = end.z - offsetOrOrigin.z;

        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                level, *hit, act, 3, offsetOrOrigin, dir, lbl_80280F4C) != 0) {
            ResetFollowCoordinates__18CThirdPersonCameraFi(self, 1);
        } else {
            fn_802153F8(fn_801ACA04(self), dest);
        }
    } else {
        ResetFollowCoordinates__18CThirdPersonCameraFi(self, 1);
    }
}
}
