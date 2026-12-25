struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_80281358; // 0.4f
extern const float lbl_8028135C; // 0.0f
extern const float lbl_80281360; // -5.0f
extern const float lbl_80281364; // 5.0f
extern const float lbl_80281368; // 1e-25f
extern const float lbl_8028136C; // 0.1f

void fn_801D3518(void* ptr, int a);
char* Player__6CLevelCFi(void* level, int idx);
float SignedDistanceToBoundary__7CRegionCFRC7vector3(void* target, const Vec3* pos);
void SetPosition__6CActorFRC7vector3(void* self, const Vec3* pos);
float x_1oversqrt__Ff(float x);

void AdvanceSlamAttackJumpMode__Q26Bosses6CMummyFf(char* self, float dt) {
    struct {
        Vec3 targetPos;         // 8(r1)
        int pad0;
        Vec3 delta;             // 24(r1)
    } loc;

    char* phys = *(char**)(self + 0x144);
    float speed = (phys != 0) ? *(float*)(phys + 0x10) : lbl_8028135C;
    if (speed > lbl_80281358) {
        typedef void (*VFn1)(void*, float);
        char* vt = *(char**)(self + 0x260);
        ((VFn1)*(void**)(vt + 0x3AC))(self + *(short*)(vt + 0x3A8), lbl_8028135C);
        fn_801D3518(self + 0x558, 0);
    }

    if (*(unsigned char*)(self + 0x6C) == 0)
        return;

    float zero = lbl_8028135C;
    if (*(float*)(self + 0x590) < zero) {
        *(float*)(self + 0x590) = zero;
        Vec3* pt = &loc.targetPos;
        const float* pneg5 = &lbl_80281360;
        // Taking &5.0f here makes its high part a multi-block pseudo: sched1
        // then sees no lis in the scale block, and local-alloc's
        // update_equiv_regs re-inserts it just before the 5.0f load. That
        // shortens y's quantity span so y wins f12 over z (retail f12/f11).
        const float* pfive = &lbl_80281364;
        char* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
        *pt = *(const Vec3*)(player + 0x48);

        if (SignedDistanceToBoundary__7CRegionCFRC7vector3(*(void**)(self + 0x584), pt) < *pneg5) {
            loc.targetPos.y = *(float*)(self + 0x4C);
            SetPosition__6CActorFRC7vector3(self, pt);
            return;
        }

        Vec3* pd = &loc.delta;
        const float* threshold = &lbl_80281368;
        *pd = *pt;
        const Vec3* objPos1 = (const Vec3*)(*(char**)(self + 0x584) + 0x48);
        loc.delta.x -= objPos1->x;
        loc.delta.y -= objPos1->y;
        loc.delta.z -= objPos1->z;
        loc.delta.y = zero;

        float sq = loc.delta.x * loc.delta.x + loc.delta.z * loc.delta.z;
        bool ok = (sq >= *threshold);
        if (ok) {
            float inv = x_1oversqrt__Ff(sq);
            loc.delta.x *= inv;
            loc.delta.z *= inv;
        }

        float five = *pfive;
        loc.delta.y *= five;
        loc.delta.x *= five;
        loc.delta.z *= five;

        const Vec3* objPos2 = (const Vec3*)(*(char**)(self + 0x584) + 0x48);
        float myY = *(float*)(self + 0x4C);
        loc.delta.x += objPos2->x;
        loc.delta.y += objPos2->y;
        loc.delta.z += objPos2->z;
        loc.delta.y = myY;

        SetPosition__6CActorFRC7vector3(self, pd);
    } else {
        *(float*)(self + 0x590) += dt;
        if (*(float*)(self + 0x590) > lbl_8028136C) {
            typedef void (*VFn2)(void*, int);
            char* vt = *(char**)(self + 0x260);
            ((VFn2)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 22);
        }
    }
}
}
