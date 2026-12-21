// Vexx (GJXP51) - Span Area 1: fn_80175754
// Address: 0x80175754 - 0x80175974 (size 0x220)
// Symbol: fn_80175754
// PS2 counterpart (suggested): CPlayerObject::GrabCliff(CActor*, const CCollision&)
//   at 0x00170FE0 (tools/ref/vexx_ps2). The GC build ignores its CActor* arg.

// Built with -mps-float (one saved FPR takes 16 bytes). Owns .rodata
// 0x8027A4A8-0x8027A4B0 (0.0f, 0.5f), so the constants must stay literals.

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

static inline vector3 operator-(const vector3& a, const vector3& b) {
    return vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

extern "C" {
extern const float lbl_802A7A7C;   // 0.5f (.data)
extern const vector3 lbl_8031ECF4; // zeroed vector (.bss)

int fn_80188234(void*);                                // JinxCanStandHere
void SetCollides__6CActorFi(void*, int);
int fn_801EE5A4(void*);                                // CanIGrabAWall
int fn_801E968C(void*, const void*);                   // CWallClimber::Start
int fn_801E8C94(void*, float, float, const vector3&);  // CWallClimber::Move
void OrientPlayerOnCliff__13CPlayerObjectFv(void*);
vector3 fn_801744CC(void* self);                       // GetPositionBetweenClimbers
void Move__6CActorFRC7vector3P18CCollisionSubspacei(void*, const vector3&, void*, int);

int fn_80175754(char* self, void* actor, char* colInfo) {
    if (*(float*)(self + 0x894) > 0.0f) {
        return 0;
    }

    char* stateObj = *(char**)(self + 0x144);
    int state = (stateObj != 0) ? *(int*)stateObj : 0;
    if (state == 42 || *(int*)(self + 0x84C) != 0) {
        return 0;
    }

    if (fn_80188234(self) != 0) {
        return 0;
    }

    SetCollides__6CActorFi(self, 0);

    // Is this collision grabbable?
    char* colObj = *(char**)(colInfo + 0x50);
    if (colObj != 0 &&
        ((*(int*)(colObj + 0xC) & 4) != 0 ||
         (*(char**)colInfo != 0 &&
          ((unsigned char*)(*(char**)colInfo))[25] & 8) != 0)) {
        if (fn_801EE5A4(self + 0xF68) != 0) {
            char* vptr = *(char**)(self + 0x260);
            short off = *(short*)(vptr + 0x260);
            void (*fn)(void*, int) = *(void (**)(void*, int))(vptr + 0x264);
            fn(self + off, 52);
        }
        SetCollides__6CActorFi(self, 1);
        return 1;
    }

    if (fn_801E968C(*(void**)(self + 0x9B4), colInfo) == 0 ||
        fn_801E968C(*(void**)(self + 0x9B8), colInfo) == 0) {
        SetCollides__6CActorFi(self, 1);
        return 0;
    }

    int grabbed = 1;
    float spread = lbl_802A7A7C * 0.5f;
    fn_801E8C94(*(void**)(self + 0x9B4), -spread, 0.0f, lbl_8031ECF4);
    fn_801E8C94(*(void**)(self + 0x9B8), spread, 0.0f, lbl_8031ECF4);

    *(int*)(self + 0xA64) = 2;
    OrientPlayerOnCliff__13CPlayerObjectFv(self);

    char* vptr = *(char**)(self + 0x260);
    short off = *(short*)(vptr + 0x260);
    void (*fn)(void*, int) = *(void (**)(void*, int))(vptr + 0x264);
    fn(self + off, 49);

    vector3 climberPos = fn_801744CC(self);
    const vector3& grabPos = climberPos;
    const vector3& playerPos = *(const vector3*)(self + 0x48);
    vector3 delta = grabPos - playerPos;
    Move__6CActorFRC7vector3P18CCollisionSubspacei(self, delta, 0, 0);

    SetCollides__6CActorFi(self, 1);
    *(int*)(self + 0xB10) = grabbed;
    *(int*)(self + 0xB14) = grabbed;
    return 1;
}
}
