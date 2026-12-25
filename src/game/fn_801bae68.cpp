// Vexx (GJXP51) - Span Area 1: fn_801bae68
// Address: 0x801BAE68 - 0x801BB0E4 (size 0x27C)
// Symbol: EnterJumpTurnMode__Q26Bosses12CMonsterYabuFv

struct vector3 {
    float x, y, z;
};

class CActor {
public:
    void SetAnimationMultiplier(float, int);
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
extern void* m_pCitadelRegion__Q26Bosses9CBaseYabu;

void* __cl__Ct8safe_ptr1Z6CActor(void*);
float x_1oversqrt__Ff(float);
float x_frand__Fff(float, float);
void x_sincos__FfRfRf(float, float&, float&);
void FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(vector3*, const vector3*, float, float);
void AddPhysics__6CActorFv(void*);
void ResetTargets__10CGeneralAiFv(void*);
void* Player__6CLevelCFi(void*, int);
void Set__Q210CGeneralAi7CTargetFRC7vector3(void*, const vector3&);
void UseGroundInfo__6CActorFi(void*, int);

void EnterJumpTurnMode__Q26Bosses12CMonsterYabuFv(char* self) {
    if (*(unsigned char*)(self + 1883) == 0) {
        *(int*)(self + 1704) = 0;
        vector3 dir;
        if ((unsigned char)self[1880] != 0) {
            dir = *(vector3*)(self + 1868);
            *(float*)(self + 900) = lbl_80282A50;
        } else {
            char* target = (char*)__cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu);
            vector3* d = &dir;
            const float* pZero = &lbl_80282A54;
            const float* epsilon = &lbl_80282A58;
            dir = *(const vector3*)(target + 72);
            dir.x -= *(float*)(self + 72);
            d->y = *pZero;
            d->z -= *(float*)(self + 80);

            float lenSq = dir.x * dir.x + d->z * d->z;
            bool ok = (lenSq >= *epsilon);
            if (ok) {
                float inv = x_1oversqrt__Ff(lenSq);
                dir.x *= inv;
                d->z *= inv;
            }

            dir.x *= lbl_80282A48;
            float y = d->y * lbl_80282A48;
            float z = d->z * lbl_80282A48;
            d->y = y;
            d->z = z;

            float randAngle = x_frand__Fff(lbl_80282A5C, lbl_80282A60);
            float s, c;
            x_sincos__FfRfRf(randAngle, s, c);

            float rx = c * dir.x + s * d->z;
            float rz = c * d->z - s * dir.x;
            dir.x = rx;
            d->z = rz;

            *(float*)(self + 900) = lbl_80282A4C;
        }

        char* phys = *(char**)(self + 276);
        float g = phys ? *(float*)(phys + 12) : lbl_80282A54;
        char* level = *(char**)(self + 88);
        float dt = -g * *(float*)(level + 56);

        vector3 vel;
        FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(&vel, &dir, lbl_80282A44, dt);

        if (*(char**)(self + 276) == 0) {
            AddPhysics__6CActorFv(self);
        }
        int* dst = (int*)(*(char**)(self + 276) + 28);
        int x = *(const int*)&vel.x;
        int y = *(const int*)&vel.y;
        int z = *(const int*)&vel.z;
        dst[0] = x;
        dst[1] = y;
        dst[2] = z;
    } else {
        ((CActor*)self)->SetAnimationMultiplier(lbl_80282A64, 1);
        *(float*)(self + 900) = lbl_80282A68;
    }

    ResetTargets__10CGeneralAiFv(self);
    char* sub = self + 1368;
    char* player = (char*)Player__6CLevelCFi(*(char**)(self + 88), 0);
    Set__Q210CGeneralAi7CTargetFRC7vector3(sub, *(vector3*)(player + 72));
    UseGroundInfo__6CActorFi(self, 1);

    char* vtbl = *(char**)(self + 608);
    typedef void (*Virt)(void*, float);
    short adj = *(short*)(vtbl + 936);
    Virt fn = *(Virt*)(vtbl + 940);
    fn(self + adj, lbl_80282A54);
}
}
