// player_swim_drift (GoFromSwimmingToStanding__13CPlayerObjectFv)
// Levers: dir.Y sum computed into a local before the dir.X store (flips the
// sched1 lis order: lbl_8027A5BC before lbl_8031E3A8); vector3* d pointer temp
// for mixed direct/pointer stores + call arg (mr r8,r9); hoisted
// 'const float* pk = &lbl_802A7A20' places the lfs f1 early; -mps-float
// for the 184-byte frame.

#include "game/actor_internal.hpp"

extern "C" {
void* FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, void*, void*, int, const vector3*, const vector3*, float);
void SourcePosition__10CCollisionCFv(vector3*, const void*);
void* FluidRegionContaining__6CLevelCFRC7vector3(void*, const vector3*);
void SetPosition__6CActorFRC7vector3(void*, const vector3*);
void ZeroPitchAndRoll__13CPlayerObjectFv(void*);

extern const vector3 lbl_8031E3A8;
extern const float lbl_8027A5B8;
extern const float lbl_8027A5BC;
extern const float lbl_802A7A20;
}

extern "C" int GoFromSwimmingToStanding__13CPlayerObjectFv(void* self) {
    char* p = (char*)self;
    int result = 0;
    vector3 dir;
    const vector3* g = &lbl_8031E3A8;
    vector3* d = &dir;
    float ny = g->Y + lbl_8027A5B8;
    dir.X = lbl_8027A5BC;
    d->Y = ny;
    d->Z = lbl_8027A5BC;
    char collision[104];
    const float* pk = &lbl_802A7A20;
    void* hit = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        *(void**)(p + 88), collision, p, 3, (const vector3*)(p + 72), d, *pk);
    if (hit != 0) {
        vector3 pos;
        SourcePosition__10CCollisionCFv(&pos, collision);
        float dy = g->Y;
        if (dy < lbl_8027A5BC)
            dy = -dy;
        pos.Y += dy;
        if (FluidRegionContaining__6CLevelCFRC7vector3(*(void**)(p + 88), &pos) == 0) {
            SetPosition__6CActorFRC7vector3(p, &pos);
            result = 1;
            char* vtable = *(char**)(p + 608);
            short offset = *(short*)(vtable + 608);
            typedef void (*Callback)(void*, int);
            Callback callback = *(Callback*)(vtable + 612);
            callback(p + offset, 1);
            ZeroPitchAndRoll__13CPlayerObjectFv(p);
        }
    }
    *(int*)(p + 3144) = result;
    return result;
}
