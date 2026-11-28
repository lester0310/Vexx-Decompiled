// Vexx (GJXP51) - Span Area 1: fn_801b9e0c
// Address: 0x801B9E0C - 0x801BA230 (size 0x424)

struct vector3 {
    float x, y, z;
};

extern "C" {
void* Player__6CLevelCFi(void*, int);
int fn_80198354(void*);
int x_rand2__Fii(int, int);
void fn_801BA230(void*);
int fn_801BF7CC(void*, float);
int fn_801BF8A4(void*);
void fn_801D3288(void*);
float x_1oversqrt__Ff(float);
void* __cl__Ct8safe_ptr1Z6CActor(void*);
int ContainsPoint__7CRegionCFRC7vector3(void*, const vector3*);

extern float lbl_8031EB6C;
extern int lbl_8031EB0C;
extern float lbl_8031EB08;
extern vector3 m_ZeroVector__6CActor;
extern void* lbl_8031EB48;

int fn_801B9E0C(void* self) {
    void* player = Player__6CLevelCFi(*(void**)((char*)self + 88), 0);
    void* p512 = *(void**)((char*)player + 512);
    float f13 = p512 ? *(float*)((char*)p512 + 24) : 0.0f;
    if (f13 >= 0.0001f) {
        return 0;
    }

    float dz = *(float*)((char*)self + 80) - *(float*)((char*)player + 80);
    float dx = *(float*)((char*)self + 72) - *(float*)((char*)player + 72);
    float distSq = dz * dz + dx * dx;

    float* p1648 = (float*)((char*)self + 1648);
    if (p1648[3] <= p1648[2] && fn_80198354(player) == 0) {
        void* s512 = *(void**)((char*)self + 512);
        float h = s512 ? *(float*)((char*)s512 + 4) : 0.0f;
        if (h < 3.0f) {
            float h2 = s512 ? *(float*)((char*)s512 + 4) : 0.0f;
            if (h2 < 2.0f || x_rand2__Fii(0, 1) == 0) {
                *(int*)((char*)self + 1700) = 4;
            }
        }
        fn_801BA230(self);
        return 0;
    }

    if (*(char*)((char*)self + 1882) == 0) {
        float* p1632 = (float*)((char*)self + 1632);
        if (p1632[3] > p1632[2]) {
            if (fn_801BF7CC(self, 0.392699f) != 0) {
                return 1;
            }
        }

        float* p1616 = (float*)((char*)self + 1616);
        if (p1616[3] > p1616[2]) {
            if (fn_801BF8A4(self) != 0) {
                return 1;
            }
        }
    }

    if (distSq < lbl_8031EB6C + 1.0f) {
        char* vtbl = *(char**)((char*)self + 608);
        char* adj = (char*)self + *(short*)(vtbl + 608);
        (*(void (**)(void*, int))(vtbl + 612))(adj, 7);
        return 0;
    }

    void* r9_324 = *(void**)((char*)self + 324);
    int c = r9_324 ? *(int*)r9_324 : 0;
    if (c == 7) {
        return 0;
    }

    if (lbl_8031EB0C == 0) {
        lbl_8031EB0C = 1;
        lbl_8031EB08 = 7.0f * 7.0f;
    }

    if (distSq >= lbl_8031EB08) {
        return 0;
    }

    if (x_rand2__Fii(0, 99) > 19) {
        return 0;
    }

    float* p1664 = (float*)((char*)self + 1664);
    if (p1664[3] < 0.0f) {
        fn_801D3288((char*)self + 1664);
    }
    if (p1664[3] >= 0.785398f) {
        return 0;
    }

    void* pPhys = *(void**)((char*)player + 276);
    vector3* pVel = pPhys ? (vector3*)((char*)pPhys + 28) : &m_ZeroVector__6CActor;
    float pSpeedSq = pVel->x * pVel->x + pVel->y * pVel->y + pVel->z * pVel->z;
    if (pSpeedSq <= 4.0f) {
        return 0;
    }

    vector3 dir;
    dir.x = *(float*)((char*)player + 72) - *(float*)((char*)self + 72);
    dir.y = 0.0f;
    dir.z = *(float*)((char*)player + 80) - *(float*)((char*)self + 80);

    float lenSq = dir.x * dir.x + dir.z * dir.z;
    if (lenSq >= 1e-25f) {
        float inv = x_1oversqrt__Ff(lenSq);
        dir.x *= inv;
        dir.z *= inv;
    }
    dir.x *= 11.0f;
    dir.y = 0.0f;
    dir.z *= 11.0f;

    vector3 pt;
    pt.x = dir.x + *(float*)((char*)player + 72);
    pt.y = dir.y + *(float*)((char*)player + 76);
    pt.z = dir.z + *(float*)((char*)player + 80);

    void* region = __cl__Ct8safe_ptr1Z6CActor(&lbl_8031EB48);
    if (ContainsPoint__7CRegionCFRC7vector3(region, &pt) == 0) {
        return 0;
    }

    *(vector3*)((char*)self + 1868) = dir;
    *(char*)((char*)self + 1880) = 1;

    char* vtbl = *(char**)((char*)self + 608);
    char* adj = (char*)self + *(short*)(vtbl + 608);
    (*(void (**)(void*, int))(vtbl + 612))(adj, 34);
    return 0;
}
}
