

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A610;
extern const float lbl_8027A614;
extern const float lbl_8027A618;

float x_1oversqrt__Ff(float x);
float x_cos__Ff(float angle);
}

static inline float dot(const vector3& v, const vector3& o) { return v.x * o.x + v.y * o.y + v.z * o.z; }

static inline void Normalize(vector3& v, const float* q, const vector3* p) {
float vx = q[-1];
float vy = p->y;
float vz = v.z;
float inv;
float sq = vx * vx + vy * vy + vz * vz;
if (sq >= lbl_8027A614) {
    inv = x_1oversqrt__Ff(sq);
    v.x *= inv;
    v.y *= inv;
    v.z *= inv;
} else {
    float sx = vx * lbl_8027A618;
    float sy = vy * lbl_8027A618;
    float sz = vz * lbl_8027A618;
    float sq2 = sx * sx + sy * sy + sz * sz;
    if (sq2 >= lbl_8027A614) {
        inv = x_1oversqrt__Ff(sq2);
        v.x = sx * inv;
        v.y = sy * inv;
        v.z = sz * inv;
    }
}
}

// Reading x/y through separate single-use pointers (nonzero offsets) keeps
// cse from forwarding the just-stored values; combine later folds each
// address to r1+N and reload_cse turns the loads into retail's fmr copies.
int CPlayerObject::PlayerFacingWall(const vector3& targetDir, const float& anglePtr) const {
    vector3 fwd = ForwardInWorld();
    vector3 dir;
    const vector3* pd = &dir;
    const float* qd = &dir.y;
    dir.x = targetDir.x;
    dir.y = lbl_8027A610;
    dir.z = targetDir.z;
    float pad[6];
    Normalize(dir, qd, pd);
    dir.x = -dir.x;
    dir.y = -dir.y;
    dir.z = -dir.z;
    if (dot(fwd, dir) < x_cos__Ff(anglePtr))
        return 0;
    return 1;
}
