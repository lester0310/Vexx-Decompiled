// Vexx (GJXP51) - Span Area 1: OnFireAdvance__13CPlayerObjectFR6CActorf
// Address: 0x80172944 - 0x80172B90 (size 0x24C)
// Symbol: OnFireAdvance__13CPlayerObjectFR6CActorf

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A3C8; // 0.0f
extern const float lbl_8027A3CC; // 0.25f
extern const float lbl_8027A3D0; // 5.0f
extern const float lbl_8027A3D4; // 0.15f
extern const vector3 m_ZeroVector__6CActor;

float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(void*);
float x_sqrt__Ff(float);
void LinearVector3Blend__FRC7vector3RC7vector3fi(vector3* out, const vector3* current, const vector3* target, float rate, int flag);
void AddPhysics__6CActorFv(void*);
void SetupFireBounce__13CPlayerObjectFv(void*);

void OnFireAdvance__13CPlayerObjectFR6CActorf(char* self) {
    char* p324 = *(char**)(self + 324);
    float f13 = p324 ? *(float*)(p324 + 16) : lbl_8027A3C8;
    if (f13 > lbl_8027A3CC) {
        float zero = lbl_8027A3C8;
        bool bothZero = *(float*)(self + 1444) == zero && *(float*)(self + 1448) == zero;
        if (!bothZero) {
            vector3 dir;
            vector3* d = &dir;
            *d = *(vector3*)(self + 1472);
            float speed = CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(self) * lbl_8027A3D0;
            float len = x_sqrt__Ff(dir.x * dir.x + d->y * d->y + d->z * d->z);
            if (len > zero) {
                // Keep the speed in f31 across the square root call.
                do {
                    len = speed / len;
                } while (0);
            } else {
                len = zero;
            }
            float x = d->x * len;
            float y = d->y * len;
            float z = d->z * len;
            d->x = x;
            d->y = y;
            d->z = z;

            char* phys = *(char**)(self + 276);
            vector3 curVel = *(phys ? (vector3*)(phys + 28) : &m_ZeroVector__6CActor);
            curVel.y = lbl_8027A3C8;

            vector3 outVel;
            LinearVector3Blend__FRC7vector3RC7vector3fi(&outVel, &curVel, &dir, lbl_8027A3D4, 1);

            char* phys2 = *(char**)(self + 276);
            const vector3* vel = phys2 ? (vector3*)(phys2 + 28) : &m_ZeroVector__6CActor;
            float origY = vel->y;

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
        if (count != 0) {
            SetupFireBounce__13CPlayerObjectFv(self);
        } else {
            typedef void (*Virt)(void*, int);
            char* vtbl = *(char**)(self + 608);
            short adj = *(short*)(vtbl + 608);
            Virt fn = *(Virt*)(vtbl + 612);
            fn(self + adj, 1);
        }
    }

    *(float*)(self + 2116) = lbl_8027A3C8;
}
}
