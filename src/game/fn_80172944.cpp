// Vexx (GJXP51) - Span Area 1: fn_80172944
// Address: 0x80172944 - 0x80172B90 (size 0x24C)
// Symbol: fn_80172944

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A3C8; // 0.0f
extern const float lbl_8027A3CC; // 0.25f
extern const float lbl_8027A3D0; // 5.0f
extern const float lbl_8027A3D4; // 0.15f
extern const vector3 m_ZeroVector__6CActor;

float fn_8016B604(void*);
float x_sqrt__Ff(float);
void fn_801171C0(vector3* out, const vector3* current, const vector3* target, float rate, int flag);
void AddPhysics__6CActorFv(void*);
void fn_8017283C(void*);

void fn_80172944(char* self) {
    char* p324 = *(char**)(self + 324);
    float f13 = p324 ? *(float*)(p324 + 16) : lbl_8027A3C8;
    if (f13 > lbl_8027A3CC) {
        if (*(float*)(self + 1444) != lbl_8027A3C8 || *(float*)(self + 1448) != lbl_8027A3C8) {
            vector3 dir = *(vector3*)(self + 1472);
            float speed = fn_8016B604(self) * lbl_8027A3D0;
            float len = x_sqrt__Ff(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            float scale = (len > lbl_8027A3C8) ? (speed / len) : lbl_8027A3C8;
            dir.x *= scale;
            dir.y *= scale;
            dir.z *= scale;

            char* phys = *(char**)(self + 276);
            vector3 curVel = phys ? *(vector3*)(phys + 28) : m_ZeroVector__6CActor;
            curVel.y = lbl_8027A3C8;

            vector3 outVel;
            fn_801171C0(&outVel, &curVel, &dir, lbl_8027A3D4, 1);

            char* phys2 = *(char**)(self + 276);
            float origY = phys2 ? *(float*)(phys2 + 32) : m_ZeroVector__6CActor.y;

            if (*(char**)(self + 276) == 0) {
                AddPhysics__6CActorFv(self);
            }
            *(vector3*)(*(char**)(self + 276) + 28) = outVel;

            if (*(char**)(self + 276) == 0) {
                AddPhysics__6CActorFv(self);
            }
            *(float*)(*(char**)(self + 276) + 32) = origY;
        }
    }

    if (*(int*)(self + 2124) != 0 && *(int*)(self + 2128) == 0) {
        int count = *(int*)(self + 616) - 1;
        *(int*)(self + 616) = count;
        if (count == 0) {
            typedef void (*Virt)(void*, int);
            char* vtbl = *(char**)(self + 608);
            short adj = *(short*)(vtbl + 608);
            Virt fn = *(Virt*)(vtbl + 612);
            fn(self + adj, 1);
        } else {
            fn_8017283C(self);
        }
    }

    *(float*)(self + 2116) = lbl_8027A3C8;
}
}
