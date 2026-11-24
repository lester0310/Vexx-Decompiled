
struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A7DC; // 0.3f
extern const float lbl_8027A7E0; // 0.1f
extern const float lbl_8027A7E4; // 0.5f

void BackwardInWorld__6CActorCFv(Vec3* out, const void* self);
void SetPosition__6CActorFRC7vector3(void* self, const Vec3* pos);
void AddPhysics__6CActorFv(void* self);

void fn_8017F78C(char* self) {
    Vec3 tmp;   // 8(r1)
    Vec3 back1; // 24(r1)
    Vec3 back2; // 40(r1)

    BackwardInWorld__6CActorCFv(&back1, self);
    float s1 = lbl_8027A7DC;
    tmp.x = back1.x * s1;
    tmp.y = back1.y * s1;
    tmp.z = back1.z * s1;

    const Vec3* pos = (const Vec3*)(self + 0x48);
    Vec3* pTmp = &tmp;
    back1.z = pos->z + pTmp->z;
    back1.y = pos->y + pTmp->y;
    back1.x = pos->x + pTmp->x;
    SetPosition__6CActorFRC7vector3(self, &back1);

    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);
    char* phys = *(char**)(self + 0x114);

    BackwardInWorld__6CActorCFv(&back2, self);
    float s2 = lbl_8027A7E0;
    back1.x = back2.x * s2;
    back1.y = back2.y * s2;
    back1.z = back2.z * s2;

    Vec3* vel = (Vec3*)(phys + 0x1C);
    vel->x += back1.x;
    vel->y += back1.y;
    vel->z += back1.z;

    *(float*)(self + 0xCB4) = lbl_8027A7E4;

    typedef void (*VFn)(void*, int);
    char* vt = *(char**)(self + 0x260);
    ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 30);
}
}
