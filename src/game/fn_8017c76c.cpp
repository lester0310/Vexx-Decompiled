struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        y = f;
        z = f;
        x = f;
    }
};

extern "C" {
extern const float lbl_8027A6D4; // 0.0f
extern const float lbl_8027A6D8; // 1e-7f
extern const float lbl_8027A6DC; // 1e6f

void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
void AddPhysics__6CActorFv(void* self);
void ForwardInWorld__6CActorCFv(Vec3* out, const void* self);
float x_atan2__Fff(float y, float x);
float x_sqrt__Ff(float x);
void SetRotations__6CActorFRC7radian3(void* self, const Vec3* rot);
float x_1oversqrt__Ff(float x);

void fn_8017C76C(char* self, const char* col) {
    Vec3 rot; // 8(r1)
    Vec3 fwd; // 24(r1)
    volatile char pad[20];

    if (*(int*)(self + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 0xF8);
    } else {
        rot = *(const Vec3*)(self + 0x108);
    }

    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);
    float zero = lbl_8027A6D4;
    ((Vec3*)(*(char**)(self + 0x114) + 0x1C))->Zero(zero);

    ForwardInWorld__6CActorCFv(&fwd, self);
    *(Vec3*)(self + 0xA18) = fwd;
    *(float*)(self + 0xA1C) = zero;

    Vec3* normal = (Vec3*)(self + 0xA24);
    const Vec3* colNorm = (const Vec3*)(col + 0x24);
    *normal = *colNorm;

    rot.y = x_atan2__Fff(colNorm->x, colNorm->z);
    rot.x = -x_atan2__Fff(normal->y, x_sqrt__Ff(normal->z * normal->z + normal->x * normal->x));
    SetRotations__6CActorFRC7radian3(self, &rot);

    normal->y = zero;

    float x = normal->x;
    float y = normal->y;
    float z = normal->z;
    float sq = y * y + x * x + z * z;
    float eps = lbl_8027A6D8;
    if (sq >= eps) {
        float inv = x_1oversqrt__Ff(sq);
        normal->x *= inv;
        normal->y *= inv;
        normal->z *= inv;
    } else {
        float scale = lbl_8027A6DC;
        float sy = y * scale;
        float sx = x * scale;
        float sz = z * scale;
        float sq2 = sy * sy + sx * sx + sz * sz;
        if (sq2 >= eps) {
            float inv = x_1oversqrt__Ff(sq2);
            normal->x = sx * inv;
            normal->z = sz * inv;
            normal->y = sy * inv;
        }
    }

    typedef void (*VFn)(void*, int);
    char* vt = *(char**)(self + 0x260);
    ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 82);
}
}
