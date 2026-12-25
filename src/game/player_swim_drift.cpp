// player_swim_drift (GoFromSwimmingToStanding__13CPlayerObjectFv)
// Levers: dir.Y sum computed into a local before the dir.X store (flips the
// sched1 lis order: lbl_8027A5BC before lbl_8031E3A8); vector3* d pointer temp
// for mixed direct/pointer stores + call arg (mr r8,r9); hoisted
// 'const float* pk = &fPLAYER_COLL_SPHERE_FEET_RADIUS' places the lfs f1 early; -mps-float
// for the 184-byte frame.

#include "game/player.hpp"

extern "C" {
void* FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, void*, void*, int, const vector3*, const vector3*, float);
void SourcePosition__10CCollisionCFv(vector3*, const void*);
void* FluidRegionContaining__6CLevelCFRC7vector3(void*, const vector3*);

extern const vector3 lbl_8031E3A8;
extern const float lbl_8027A5B8;
extern const float lbl_8027A5BC;
extern const float fPLAYER_COLL_SPHERE_FEET_RADIUS;
}

int CPlayerObject::GoFromSwimmingToStanding() {
    int result = 0;
    vector3 dir;
    const vector3* g = &lbl_8031E3A8;
    vector3* d = &dir;
    float ny = g->y + lbl_8027A5B8;
    dir.x = lbl_8027A5BC;
    d->y = ny;
    d->z = lbl_8027A5BC;
    char collision[104];
    const float* pk = &fPLAYER_COLL_SPHERE_FEET_RADIUS;
    void* hit = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        m_level, collision, this, 3, &m_position, d, *pk);
    if (hit != 0) {
        vector3 pos;
        SourcePosition__10CCollisionCFv(&pos, collision);
        float dy = g->y;
        if (dy < lbl_8027A5BC)
            dy = -dy;
        pos.y += dy;
        if (FluidRegionContaining__6CLevelCFRC7vector3(m_level, &pos) == 0) {
            SetPosition(pos);
            result = 1;
            SetMode(1);
            ZeroPitchAndRoll();
        }
    }
    unknown3144 = result;
    return result;
}
