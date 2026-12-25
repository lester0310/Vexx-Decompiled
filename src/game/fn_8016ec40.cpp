
struct Vec3 {
    float x, y, z;
};

class CPlayerObject {
public:
    void EndAttack();
};

extern "C" {
extern const float lbl_8027A1C0; // 0.0f
extern const float lbl_8027A1C4; // 15.0f
extern const float lbl_8027A1C8; // 0.1f

float ReduceVelocity__13CPlayerObjectFf(void* self, float dt);
int link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor); // result ignored; int return sets arg order
void Fall__13CPlayerObjectFi(void* self, int flag);
void StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(void* self, int flag);
void Clear__20CRecentPlayerAttacks(void* attacks);
void ForwardInWorld__6CActorCFv(Vec3* out, const void* self);
float x_sqrt__Ff(float x);
void SetVelocityOverride__13CPlayerObjectFRC7vector3fi(void* self, const Vec3* vec, int flag, float arg);
void PlayAnyModeAnimationFrom__6CActorFi(void* self, int id);

void FuryAttackAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {
    Vec3 fwd;
    ReduceVelocity__13CPlayerObjectFf(self, dt);

    if (*(int*)(self + 0x84C) == 0) {
        link__t8safe_ptr1Z6CActorP6CActor(self + 0x578, 0);
        Fall__13CPlayerObjectFi(self, 1);
        return;
    }

    if (*(float*)(self + 0xA60) > *(float*)(self + 0x380) ||
        *(int*)(self + 0x590) >= *(int*)(self + 0x388)) {
        *(int*)(self + 0x584) = 1;
    }

    if (*(unsigned char*)(self + 0x6C) == 0)
        return;

    float zero = lbl_8027A1C0;
    float timer = *(float*)(self + 0x588);
    if (timer > zero) {
        *(float*)(self + 0x588) = timer - dt;
        return;
    }
    if (*(int*)(self + 0x584) != 0) {
        typedef void (*VFn)(void*, int);
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 223);
        return;
    }
    const float* pk = &lbl_8027A1C4;
    ((CPlayerObject*)self)->EndAttack();
    StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(self, 1);
    Clear__20CRecentPlayerAttacks(self + 0x7C8);

    ForwardInWorld__6CActorCFv(&fwd, self);
    Vec3* pFwd = &fwd; // set after the call: no cse with &fwd, sched1 hoists it
    float targetLen = *pk;
    float len = x_sqrt__Ff(fwd.x * fwd.x + pFwd->y * pFwd->y + pFwd->z * pFwd->z);
    float t; // set twice: keeps the if/else (jump.c) alive
    float mult;
    if (len > zero) {
        t = targetLen / len;
        mult = t;
    } else {
        mult = zero;
    }
    t = pFwd->x * mult;
    float y = pFwd->y * mult;
    float z = pFwd->z * mult;
    pFwd->x = t;
    pFwd->y = y;
    pFwd->z = z;

    SetVelocityOverride__13CPlayerObjectFRC7vector3fi(self, &fwd, 1, lbl_8027A1C8);

    int anim = 221;
    int state = *(int*)(self + 0x58C);
    if (state == 1) {
        *(int*)(self + 0x58C) = 2;
        anim = 222;
    } else if (state == 2) {
        *(int*)(self + 0x58C) = 1;
    } else {
        *(int*)(self + 0x58C) = 2;
        anim = 222;
    }
    PlayAnyModeAnimationFrom__6CActorFi(self, anim);
    *(float*)(self + 0x588) = *(float*)(self + 0x384);
    *(int*)(self + 0x590) += 1;
}
}
