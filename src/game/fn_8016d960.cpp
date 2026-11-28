// Vexx (GJXP51) - Span Area 1: fn_8016d960
// Address: 0x8016D960 - 0x8016DD68 (size 0x408)

struct vector3 {
    float x, y, z;
};

extern "C" {
void fn_8016B124(void*, int);
void fn_8016A638(void*);
float x_1oversqrt__Ff(float);
void fn_8017A108(void*, float);
int fn_80251790(void*, int);
void AddPhysics__6CActorFv(void*);
extern vector3 m_ZeroVector__6CActor;
void fn_800D5944(void*, int);
int fn_80179684(void*);
void fn_8017A820(void*, int);
void fn_80178534(void*);

static inline void DispatchVtbl(void* self, int code) {
    char* vtbl = *(char**)((char*)self + 608);
    char* adj = (char*)self + *(short*)(vtbl + 608);
    (*(void (**)(void*, int))(vtbl + 612))(adj, code);
}

void fn_8016D960(void* self, float dt) {
    if ((*(int*)((char*)self + 2668) & 1) != 0) {
        if (*(float*)((char*)self + 2816) <= 0.0f) {
            fn_8016B124(self, 0);
        }
    }

    if ((*(int*)((char*)self + 2668) & 32) != 0) {
        fn_8016A638(self);

        float f28 = *(float*)((char*)self + 736) * 0.017453292f * dt;
        void* r11 = *(void**)((char*)self + 324);
        int val0 = r11 ? *(int*)r11 : 0;

        if (val0 == 83) {
            if (*(float*)((char*)self + 1444) == 0.0f && *(float*)((char*)self + 1448) == 0.0f) {
                vector3 v = *(vector3*)((char*)self + 1472);
                float lenSq = v.x * v.x + v.y * v.y + v.z * v.z;
                if (lenSq >= 1e-07f) {
                    float inv = x_1oversqrt__Ff(lenSq);
                    v.x *= inv;
                    v.y *= inv;
                    v.z *= inv;
                } else {
                    v.x *= 1e+06f;
                    v.y *= 1e+06f;
                    v.z *= 1e+06f;
                    float lSq2 = v.x * v.x + v.y * v.y + v.z * v.z;
                    if (lSq2 >= 1e-07f) {
                        float inv2 = x_1oversqrt__Ff(lSq2);
                        v.x *= inv2;
                        v.y *= inv2;
                        v.z *= inv2;
                    }
                }

                vector3* p2596 = (vector3*)((char*)self + 2596);
                float dot = p2596->x * v.x + p2596->y * v.y + p2596->z * v.z;
                if (dot < 0.0f) {
                    f28 *= (1.0f - (-dot));
                }
            }
        }

        fn_8017A108(self, f28);

        if ((*(int*)((char*)self + 2668) & 2) != 0) {
            if (fn_80251790((char*)self + 1328, 0) == 0) {
                if (*(void**)((char*)self + 276) == 0) {
                    AddPhysics__6CActorFv(self);
                }
                void* phys = *(void**)((char*)self + 276);
                *(float*)((char*)phys + 32) *= *(float*)((char*)self + 732);
            }
        }

        void* obj324 = *(void**)((char*)self + 324);
        int code = obj324 ? *(int*)obj324 : 0;
        if (code != 10) {
            void* phys = *(void**)((char*)self + 276);
            vector3* vel = phys ? (vector3*)((char*)phys + 28) : &m_ZeroVector__6CActor;
            if (vel->y < *(float*)((char*)self + 764)) {
                if (*(int*)((char*)self + 2620) != 172) {
                    if (code != 85) {
                        *(int*)((char*)self + 2620) = 172;
                        fn_800D5944(self, 172);
                    }
                }
            }
        }

        void* phys2 = *(void**)((char*)self + 276);
        vector3* vel2 = phys2 ? (vector3*)((char*)phys2 + 28) : &m_ZeroVector__6CActor;
        if (vel2->y <= 0.0f) {
            *(float*)((char*)self + 2196) = 0.0f;
            if (fn_80179684(self) == 0) {
                void* o324 = *(void**)((char*)self + 324);
                int c = o324 ? *(int*)o324 : 0;
                if (c == 31) {
                    DispatchVtbl(self, 32);
                    return;
                } else if (c == 83) {
                    DispatchVtbl(self, 84);
                    return;
                } else {
                    fn_8017A820(self, 1);
                    void* o324_2 = *(void**)((char*)self + 324);
                    int c2 = o324_2 ? *(int*)o324_2 : 0;
                    if (c2 == 37) {
                        *(float*)((char*)self + 2812) = 0.0f;
                        *(float*)((char*)self + 2816) = 0.5f;
                        *(int*)((char*)self + 2820) = *(int*)((char*)*(void**)((char*)self + 88) + 392);
                    }
                    return;
                }
            }
        } else {
            if ((*(int*)((char*)self + 2668) & 4) == 0) {
                *(float*)((char*)self + 2196) = 1.0f;
            }
            void* o324 = *(void**)((char*)self + 324);
            float f13 = o324 ? *(float*)((char*)o324 + 16) : 0.0f;
            if (f13 > 0.5f) {
                if ((*(char*)((char*)self + 105) & 32) != 0) {
                    fn_80178534(self);
                }
            }
        }
    }
}
}
