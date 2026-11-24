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

void fn_80184624(char* self) {
    Vec3 rot;     // 8(r1)
    Vec3 vec;     // 24(r1)
    Vec3 fwd;     // 40(r1)
    volatile char pad[4];

    typedef void (*VFn)(void*, int);
    char* vt = *(char**)(self + 0x260);
    ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 66);

    if (*(int*)(self + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 0xF8);
    } else {
        rot = *(const Vec3*)(self + 0x108);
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
    float len = x_sqrt__Ff(vec.y * vec.y + vec.x * vec.x + vec.z * vec.z);
    float zero = lbl_8027C1D8;
    float mult = (len > zero) ? (targetLen / len) : zero;
    vec.x *= mult;
    vec.y *= mult;
    vec.z *= mult;

    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);
    *(Vec3*)(*(char**)(self + 0x114) + 0x1C) = vec;
}
}
