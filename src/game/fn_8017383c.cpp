// Vexx (GJXP51) - Span Area 1: fn_8017383c
// Address: 0x8017383C - 0x80173F94 (size 0x758)
// Symbol: fn_8017383C (fn_8017383C)

struct Vec3 {
    float x, y, z;
};

struct HitInfo {
    char data[104];
};

extern "C" {
extern const float lbl_8027A420; // 0.0f
extern const float lbl_8027A424; // 1.0f
extern const float lbl_8031E3C4;
extern const float lbl_8027A428; // 1.0f
extern const float lbl_8027A42C; // 1.0f
extern const float lbl_8027A430; // 1.0f
extern const float lbl_8027A434; // 0.75f
extern const float lbl_8027A438; // 3.14159f
extern const float lbl_8027A43C; // 0.0174533f

void fn_8017A820(void* self, int flag);
void BackwardInWorld__6CActorCFv(Vec3* out, void* self);
float x_sqrt__Ff(float);
int fn_80197160(void* self, Vec3 pos, const Vec3* dir, void* outHit);
float x_acos__Ff(float);
float x_atan2__Fff(float, float);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
float x_ModAngle2__Ff(float);
void SetRotations__6CActorFRC7radian3(void* self, const Vec3* rot);
int fn_801733D8(void* self, void* hit);

void fn_8017383C(char* self, float dt) {
    if (*(int*)(self + 2124) == 0) {
        fn_8017A820(self, 1);
        return;
    }

    float zero = lbl_8027A420;
    float one = lbl_8027A424;

    Vec3 v1;
    v1.x = zero;
    v1.y = zero;
    v1.z = zero;

    Vec3 v2;
    v2.x = zero;
    v2.y = one;
    v2.z = zero;

    Vec3 v3;
    v3.x = *(float*)(self + 3292);
    v3.y = *(float*)(self + 3296);
    v3.z = *(float*)(self + 3300);

    char* p324 = *(char**)(self + 324);
    int mode = (p324 != 0) ? *(int*)p324 : 0;

    Vec3 cross;
    if (mode == 231) {
        cross.x = v2.y * v3.z - v2.z * v3.y;
        cross.y = v2.z * v3.x - v2.x * v3.z;
        cross.z = v2.x * v3.y - v2.y * v3.x;
    } else {
        cross.x = v3.y * v2.z - v3.z * v2.y;
        cross.y = v3.z * v2.x - v3.x * v2.z;
        cross.z = v3.x * v2.y - v3.y * v2.x;
    }

    v1 = cross;
    Vec3 pos = *(Vec3*)(self + 72);
    pos.y += lbl_8031E3C4;

    Vec3 bwd;
    BackwardInWorld__6CActorCFv(&bwd, self);
    float lenSq = bwd.x * bwd.x + bwd.y * bwd.y + bwd.z * bwd.z;
    float len = x_sqrt__Ff(lenSq);
    float inv = (len > zero) ? (lbl_8027A428 / len) : zero;
    bwd.x *= inv;
    bwd.y *= inv;
    bwd.z *= inv;

    Vec3 vDir = v1;
    float dSq = vDir.x * vDir.x + vDir.y * vDir.y + vDir.z * vDir.z;
    float dLen = x_sqrt__Ff(dSq);
    float dInv = (dLen > zero) ? (lbl_8027A42C / dLen) : zero;
    vDir.x *= dInv;
    vDir.y *= dInv;
    vDir.z *= dInv;

    pos.x += vDir.x;
    pos.y += vDir.y;
    pos.z += vDir.z;

    HitInfo hit1;
    if (fn_80197160(self, pos, &bwd, &hit1) == 0) {
        typedef void (*VFn)(void*, int);
        char* vtbl = *(char**)(self + 608);
        short offset = *(short*)(vtbl + 608);
        VFn fn = *(VFn*)(vtbl + 612);
        fn(self + offset, 1);
        return;
    }

    Vec3 bwd2;
    bwd2.x = *(float*)(self + 72);
    bwd2.y = *(float*)(self + 76) + lbl_8031E3C4;
    bwd2.z = *(float*)(self + 80);

    float bSq = bwd2.x * bwd2.x + bwd2.y * bwd2.y + bwd2.z * bwd2.z;
    float bLen = x_sqrt__Ff(bSq);
    float bInv = (bLen > zero) ? (lbl_8027A430 / bLen) : zero;
    bwd2.x *= bInv;
    bwd2.y *= bInv;
    bwd2.z *= bInv;

    HitInfo hit2;
    if (fn_80197160(self, *(Vec3*)(self + 72), &bwd2, &hit2) != 0) {
        Vec3* hitNorm = (Vec3*)((char*)&hit2 + 36);
        float dot = *(float*)(self + 3292) * hitNorm->x + *(float*)(self + 3296) * hitNorm->y + *(float*)(self + 3300) * hitNorm->z;
        float angle = x_acos__Ff(dot);
        if (angle > lbl_8027A434) {
            typedef void (*VFn)(void*, int);
            char* vtbl = *(char**)(self + 608);
            short offset = *(short*)(vtbl + 608);
            VFn fn = *(VFn*)(vtbl + 612);
            fn(self + offset, 230);
            return;
        }
    } else {
        Vec3 v4 = v1;
        float vSq = v4.x * v4.x + v4.y * v4.y + v4.z * v4.z;
        float vLen = x_sqrt__Ff(vSq);
        float vInv = (vLen > zero) ? (lbl_8027A430 / vLen) : zero;
        v4.x *= vInv;
        v4.y *= vInv;
        v4.z *= vInv;

        Vec3 pos2;
        pos2.x = *(float*)(self + 72) + v4.x;
        pos2.y = *(float*)(self + 76) + v4.y;
        pos2.z = *(float*)(self + 80) + v4.z;

        Vec3 bwd3;
        BackwardInWorld__6CActorCFv(&bwd3, self);
        float b3Sq = bwd3.x * bwd3.x + bwd3.y * bwd3.y + bwd3.z * bwd3.z;
        float b3Len = x_sqrt__Ff(b3Sq);
        float b3Inv = (b3Len > zero) ? (lbl_8027A424 / b3Len) : zero;
        bwd3.x *= b3Inv;
        bwd3.y *= b3Inv;
        bwd3.z *= b3Inv;

        HitInfo hit3;
        if (fn_80197160(self, pos2, &bwd3, &hit3) == 0) {
            char* pMode = *(char**)(self + 324);
            int mVal = (pMode != 0) ? *(int*)pMode : 0;
            int nextMode = (mVal == 232) ? 234 : 233;
            typedef void (*VFn)(void*, int);
            char* vtbl = *(char**)(self + 608);
            short offset = *(short*)(vtbl + 608);
            VFn fn = *(VFn*)(vtbl + 612);
            fn(self + offset, nextMode);
            return;
        }
    }

    float yaw = x_atan2__Fff(*(float*)(self + 3292), *(float*)(self + 3300)) + lbl_8027A438;
    Vec3 curAngles;
    if (*(int*)(self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&curAngles, self + 248);
    } else {
        curAngles = *(Vec3*)(self + 264);
    }

    float diffYaw = x_ModAngle2__Ff(yaw - curAngles.y);
    *(float*)(self + 1436) = diffYaw;
    float maxTurn = *(float*)(self + 676) * lbl_8027A43C * dt;

    if (diffYaw != zero) {
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&curAngles, self + 248);
        } else {
            curAngles = *(Vec3*)(self + 264);
        }
        diffYaw = x_ModAngle2__Ff(*(float*)(self + 1436));
        *(float*)(self + 1436) = diffYaw;

        if (maxTurn != zero) {
            float absDiff = (diffYaw < zero) ? -diffYaw : diffYaw;
            if (absDiff > maxTurn) {
                float step = (diffYaw < zero) ? -maxTurn : maxTurn;
                *(float*)(self + 1436) = diffYaw - step;
                curAngles.y += step;
            } else {
                curAngles.y += diffYaw;
                *(float*)(self + 1436) = zero;
            }
        } else {
            curAngles.y += diffYaw;
        }

        SetRotations__6CActorFRC7radian3(self, &curAngles);
    }

    int resMode = fn_801733D8(self, self + 3256);
    char* curP = *(char**)(self + 324);
    int curM = (curP != 0) ? *(int*)curP : 0;
    if (resMode != curM) {
        typedef void (*VFn)(void*, int);
        char* vtbl = *(char**)(self + 608);
        short offset = *(short*)(vtbl + 608);
        VFn fn = *(VFn*)(vtbl + 612);
        fn(self + offset, resMode);
    }
}
}
