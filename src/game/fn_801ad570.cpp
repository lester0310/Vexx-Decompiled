// Vexx (GJXP51) - Span Area 1: fn_801ad570
// Address: 0x801AD570 - 0x801AD754 (size 0x1E4)
// Symbol: fn_801AD570

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_802810D8; // 0.0f
extern const float lbl_802810DC; // 0.0f
extern const float lbl_802810E0;

char* fn_80116DA4(void* self);
void SetPosition__6CActorFRC7vector3(void* self, const vector3& pos);
float x_1oversqrt__Ff(float);

void fn_801AD570(char* self) {
    char* target = fn_80116DA4(self);
    if (target == 0) {
        return;
    }

    SetPosition__6CActorFRC7vector3(self, *(const vector3*)(target + 0x48));

    vector3 selfPos = *(vector3*)(self + 0x48);
    char* t2 = fn_80116DA4(self);
    vector3 targetPos = *(vector3*)(t2 + 0x54C);

    vector3 diff;
    diff.x = selfPos.x - targetPos.x;
    diff.y = selfPos.y - targetPos.y;
    diff.z = selfPos.z - targetPos.z;

    *(vector3*)(self + 0x2D8) = diff;
    *(float*)(self + 0x2DC) = lbl_802810D8;

    vector3 d = *(vector3*)(self + 0x2D8);
    float lenSq = d.y * d.y + d.x * d.x + d.z * d.z;
    if (lenSq > lbl_802810DC) {
        float invLen = x_1oversqrt__Ff(lenSq);
        *(float*)(self + 0x2D8) *= invLen;
        *(float*)(self + 0x2DC) *= invLen;
        *(float*)(self + 0x2E0) *= invLen;
    } else {
        float sc = lbl_802810E0;
        float fx = d.x * sc;
        float fy = d.y * sc;
        float fz = d.z * sc;
        float scSq = fy * fy + fx * fx + fz * fz;
        if (scSq > lbl_802810DC) {
            float invSc = x_1oversqrt__Ff(scSq);
            *(float*)(self + 0x2D8) = fx * invSc;
            *(float*)(self + 0x2E0) = fz * invSc;
            *(float*)(self + 0x2DC) = fy * invSc;
        }
    }

    char* t3 = fn_80116DA4(self);
    vector3 v = *(vector3*)(t3 + 0x54C);
    *(vector3*)(self + 0x30C) = v;
    *(int*)(self + 0x2F4) = 1;
}
}
