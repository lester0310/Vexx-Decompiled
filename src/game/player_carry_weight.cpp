struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027C1D0; // -1.39626f
extern const float lbl_8027C1D4; // 5.0f
extern const float lbl_8027C1D8; // 0.0f

void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
void SetRotations__6CActorFRC7radian3(void* self, const Vec3* rot);
void ForwardInWorld__6CActorCFv(Vec3* out, const void* self);
float x_sqrt__Ff(float x);
void AddPhysics__6CActorFv(void* self);

void DiveFromWaterSurface__13CPlayerObjectFv(char* self) {
    Vec3 rot;     // 8(r1)
    Vec3 vec;     // 24(r1)
    Vec3 fwd;     // 40(r1)
    typedef void (*VFn)(void*, int);
    char* vt = *(char**)(self + 0x260);
    ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 66);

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
    rot.x = lbl_8027C1D0;
    SetRotations__6CActorFRC7radian3(self, &rot);

    char* phys = *(char**)(self + 0x114);
    ForwardInWorld__6CActorCFv(&fwd, self);
    float s = *(float*)(self + 0x3AC);
    vec.x = fwd.x * s;
    vec.y = fwd.y * s;
    vec.z = fwd.z * s;

    Vec3* pForce = (Vec3*)(phys + 0x28);
    pForce->x += vec.x;
    pForce->y += vec.y;
    pForce->z += vec.z;

    ForwardInWorld__6CActorCFv(&vec, self);
    float targetLen = lbl_8027C1D4;
    float len = x_sqrt__Ff(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
    float zero = lbl_8027C1D8;
    if (len > zero)
        len = targetLen / len;
    else
        len = zero;
    vec.x *= len;
    vec.y *= len;
    vec.z *= len;

    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);
    char* dst = *(char**)(self + 0x114) + 0x1C;
    int vx = *(int*)&vec.x;
    int vy = *(int*)&vec.y;
    int vz = *(int*)&vec.z;
    *(int*)(dst + 0) = vx;
    *(int*)(dst + 4) = vy;
    *(int*)(dst + 8) = vz;
}
}
