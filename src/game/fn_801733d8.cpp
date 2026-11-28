// Vexx (GJXP51) - Span Area 1: fn_801733d8
// Address: 0x801733D8 - 0x80173618 (size 0x240)
// Symbol: fn_801733D8

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A408; // 0.0f
extern const float lbl_8027A40C; // 1e-07f
extern const float lbl_8027A410; // 1e+06f
extern const float lbl_8027A414; // 0.0174533f

float x_1oversqrt__Ff(float);
float x_acos__Ff(float);
void RightwardInWorld__6CActorCFv(vector3* out, void* self);

static inline void NormalizeVec(vector3& v) {
    float lenSq = v.x * v.x + v.y * v.y + v.z * v.z;
    if (lenSq > lbl_8027A40C) {
        float inv = x_1oversqrt__Ff(lenSq);
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    } else {
        float sx = v.x * lbl_8027A410;
        float sy = v.y * lbl_8027A410;
        float sz = v.z * lbl_8027A410;
        float lenSq2 = sx * sx + sy * sy + sz * sz;
        if (lenSq2 > lbl_8027A40C) {
            float inv = x_1oversqrt__Ff(lenSq2);
            v.x = sx * inv;
            v.y = sy * inv;
            v.z = sz * inv;
        }
    }
}

int fn_801733D8(char* self, char* other) {
    if (*(float*)(self + 1444) == lbl_8027A408 && *(float*)(self + 1448) == lbl_8027A408) {
        return 1;
    }

    vector3 negDir;
    negDir.x = - *(float*)(other + 36);
    negDir.y = - *(float*)(other + 40);
    negDir.z = - *(float*)(other + 44);

    vector3 facing = *(vector3*)(self + 1472);
    NormalizeVec(facing);

    float dot = negDir.x * facing.x + negDir.y * facing.y + negDir.z * facing.z;
    float angle = x_acos__Ff(dot);

    float absAngle = angle;
    if (absAngle < lbl_8027A408) {
        absAngle = -absAngle;
    }

    if (absAngle < *(float*)(self + 1316) * lbl_8027A414) {
        return 230;
    }

    float checkAngle = angle;
    if (checkAngle < lbl_8027A408) {
        checkAngle = -checkAngle;
    }

    if (checkAngle < *(float*)(self + 1320) * lbl_8027A414) {
        vector3 right;
        RightwardInWorld__6CActorCFv(&right, self);
        float dotRight = right.x * *(float*)(self + 1472) + right.y * facing.y + right.z * facing.z;
        if (dotRight < lbl_8027A408) {
            return 231;
        }
        return 232;
    }

    return 1;
}
}
