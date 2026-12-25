struct Vec3 {
    float x, y, z;
    inline float dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    inline void Normalize(const float* q, const Vec3* p);
};

extern "C" {
extern const float lbl_8027A610;
extern const float lbl_8027A614;
extern const float lbl_8027A618;

Vec3 ForwardInWorld__6CActorCFv(const void* self);
float x_1oversqrt__Ff(float x);
float x_cos__Ff(float angle);
}

// Reading x/y through separate single-use pointers (nonzero offsets) keeps
// cse from forwarding the just-stored values; combine later folds each
// address to r1+N and reload_cse turns the loads into retail's fmr copies.
inline void Vec3::Normalize(const float* q, const Vec3* p) {
    float vx = q[-1];
    float vy = p->y;
    float vz = z;
    float inv;
    float sq = vx * vx + vy * vy + vz * vz;
    if (sq >= lbl_8027A614) {
        inv = x_1oversqrt__Ff(sq);
        x *= inv;
        y *= inv;
        z *= inv;
    } else {
        float sx = vx * lbl_8027A618;
        float sy = vy * lbl_8027A618;
        float sz = vz * lbl_8027A618;
        float sq2 = sx * sx + sy * sy + sz * sz;
        if (sq2 >= lbl_8027A614) {
            inv = x_1oversqrt__Ff(sq2);
            x = sx * inv;
            y = sy * inv;
            z = sz * inv;
        }
    }
}

extern "C" int PlayerFacingWall__13CPlayerObjectCFRC7vector3RCf(const void* self, const Vec3* targetDir, const float* anglePtr) {
    Vec3 fwd = ForwardInWorld__6CActorCFv(self);
    Vec3 dir;
    const Vec3* pd = &dir;
    const float* qd = &dir.y;
    dir.x = targetDir->x;
    dir.y = lbl_8027A610;
    dir.z = targetDir->z;
    float pad[6];
    dir.Normalize(qd, pd);
    dir.x = -dir.x;
    dir.y = -dir.y;
    dir.z = -dir.z;
    if (fwd.dot(dir) < x_cos__Ff(*anglePtr))
        return 0;
    return 1;
}
