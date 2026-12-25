struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        z = f;
        y = f;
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

void GrabWall__13CPlayerObjectFRC10CCollision(char* self, const char* col) {
    Vec3 rot; // 8(r1)
    Vec3 fwd; // 24(r1)
    if (*(int*)(self + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 0xF8);
    } else {
        const Vec3* src = (const Vec3*)(self + 0x108);
        int x = *(const int*)&src->x;
        int y = *(const int*)&src->y;
        int z = *(const int*)&src->z;
        *(int*)&rot.x = x;
        *(int*)&rot.y = y;
        *(int*)&rot.z = z;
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
    float len = x_sqrt__Ff(normal->x * normal->x + normal->z * normal->z);
    rot.x = -x_atan2__Fff(normal->y, len);
    SetRotations__6CActorFRC7radian3(self, &rot);

    *(float*)(self + 0xA28) = zero;

    float inv = 0.0f;
    float x = normal->x;
    float y = normal->y;
    float z = normal->z;
    float t = x * x;
    t += y * y;
    float sq = t + z * z;
    float eps = lbl_8027A6D8;
    if (sq >= eps) {
        inv = x_1oversqrt__Ff(sq);
        normal->x *= inv;
        normal->y *= inv;
        normal->z *= inv;
    } else {
        float scale = lbl_8027A6DC;
        float sx = x * scale;
        float sy = y * scale;
        float sz = z * scale;
        float sq2 = sx * sx + sy * sy + sz * sz;
        if (sq2 >= eps) {
            inv = x_1oversqrt__Ff(sq2);
            normal->x = sx * inv;
            normal->y = sy * inv;
            normal->z = sz * inv;
        }
    }

    typedef void (*VFn)(void*, int);
    char* vt = *(char**)(self + 0x260);
    ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 82);
}
}
