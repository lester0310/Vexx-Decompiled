struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A610;
extern const float lbl_8027A614;
extern const float lbl_8027A618;

Vec3 ForwardInWorld__6CActorCFv(const void* self);
float x_1oversqrt__Ff(float x);
float x_cos__Ff(float angle);

int fn_80179810(const void* self, const Vec3* targetDir, const float* anglePtr) {
    Vec3 fwd = ForwardInWorld__6CActorCFv(self);
    Vec3 dir;
    volatile char pad[20];
    dir.x = targetDir->x;
    dir.y = lbl_8027A610;
    dir.z = targetDir->z;

    float eps = lbl_8027A614;
    float sq = dir.y * dir.y + dir.x * dir.x + dir.z * dir.z;
    if (sq >= eps) {
        float inv = x_1oversqrt__Ff(sq);
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
    } else {
        float scale = lbl_8027A618;
        float sx = dir.x * scale;
        float sy = dir.y * scale;
        float sz = dir.z * scale;
        float sq2 = sy * sy + sx * sx + sz * sz;
        if (sq2 >= eps) {
            float inv = x_1oversqrt__Ff(sq2);
            dir.z = sz * inv;
            dir.x = sx * inv;
            dir.y = sy * inv;
        }
    }

    dir.x = -dir.x;
    dir.y = -dir.y;
    dir.z = -dir.z;

    float dot = fwd.y * dir.y + fwd.x * dir.x + fwd.z * dir.z;
    if (dot < x_cos__Ff(*anglePtr))
        return 0;
    return 1;
}
}
