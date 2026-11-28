// Vexx (GJXP51) - Span Area 1: fn_801bae68
// Address: 0x801BAE68 - 0x801BB0E4 (size 0x27C)
// Symbol: fn_801BAE68

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_80282A44; // 0.75f
extern const float lbl_80282A48; // 17.5f
extern const float lbl_80282A4C; // 2.0f
extern const float lbl_80282A50; // 4.0f
extern const float lbl_80282A54; // 0.0f
extern const float lbl_80282A58; // 1e-25f
extern const float lbl_80282A5C; // -0.392699f
extern const float lbl_80282A60; // 0.392699f
extern const float lbl_80282A64; // 1.25f
extern const float lbl_80282A68; // 6.0f
extern void* lbl_8031EB48;

void* __cl__Ct8safe_ptr1Z6CActor(void*);
float x_1oversqrt__Ff(float);
float x_frand__Fff(float, float);
void x_sincos__FfRfRf(float, float&, float&);
void fn_800BA160(vector3*, const vector3*, float, float);
void AddPhysics__6CActorFv(void*);
void SetAnimationMultiplier__6CActorfi(void*, float, int);
void fn_801CF960(void*);
void* Player__6CLevelCFi(void*, int);
void fn_801D3550(void*, const vector3&);
void UseGroundInfo__6CActorFi(void*, int);

void fn_801BAE68(char* self) {
    if ((unsigned char)self[1883] == 0) {
        *(int*)(self + 1704) = 0;
        vector3 dir;
        if ((unsigned char)self[1880] != 0) {
            dir = *(vector3*)(self + 1868);
            *(float*)(self + 900) = lbl_80282A50;
        } else {
            char* target = (char*)__cl__Ct8safe_ptr1Z6CActor(&lbl_8031EB48);
            dir.x = *(float*)(target + 72) - *(float*)(self + 72);
            dir.y = lbl_80282A54;
            dir.z = *(float*)(target + 80) - *(float*)(self + 80);

            float lenSq = dir.x * dir.x + dir.z * dir.z;
            if (lenSq >= lbl_80282A58) {
                float inv = x_1oversqrt__Ff(lenSq);
                dir.x *= inv;
                dir.z *= inv;
            }

            dir.x *= lbl_80282A48;
            dir.y *= lbl_80282A48;
            dir.z *= lbl_80282A48;

            float randAngle = x_frand__Fff(lbl_80282A5C, lbl_80282A60);
            float s, c;
            x_sincos__FfRfRf(randAngle, s, c);

            float rx = c * dir.x + s * dir.z;
            float rz = c * dir.z - s * dir.x;
            dir.x = rx;
            dir.z = rz;

            *(float*)(self + 900) = lbl_80282A4C;
        }

        char* phys = *(char**)(self + 276);
        float g = phys ? *(float*)(phys + 12) : lbl_80282A54;
        char* level = *(char**)(self + 88);
        float dt = -g * *(float*)(level + 56);

        vector3 vel;
        fn_800BA160(&vel, &dir, lbl_80282A44, dt);

        if (*(char**)(self + 276) == 0) {
            AddPhysics__6CActorFv(self);
        }
        *(vector3*)(*(char**)(self + 276) + 28) = vel;
    } else {
        SetAnimationMultiplier__6CActorfi(self, lbl_80282A64, 1);
        *(float*)(self + 900) = lbl_80282A68;
    }

    fn_801CF960(self);
    char* player = (char*)Player__6CLevelCFi(*(char**)(self + 88), 0);
    fn_801D3550(self + 1368, *(vector3*)(player + 72));
    UseGroundInfo__6CActorFi(self, 1);

    char* vtbl = *(char**)(self + 608);
    typedef void (*Virt)(void*, float);
    short adj = *(short*)(vtbl + 936);
    Virt fn = *(Virt*)(vtbl + 940);
    fn(self + adj, lbl_80282A54);
}
}
