// Vexx (GJXP51) - Span Area 1: fn_801bb990
// Address: 0x801BB990 - 0x801BC018 (size 0x688)
// Symbol: fn_801BB990 (fn_801BB990)

struct Vec3 {
    float x, y, z;
};

extern "C" {
extern void* lbl_802A7C9C;
extern void* lbl_802A7CA0;
extern int lbl_8031EB2C;
extern float lbl_8031EB28;
extern int lbl_8031EB34;
extern float lbl_8031EB30;

extern const float lbl_80282AB0; // 3.0f
extern const float lbl_80282AB4; // 2.0944f
extern const float lbl_80282AB8; // 0.0f
extern const float lbl_80282ABC; // 1e-25f
extern const float lbl_80282AC0; // 0.785398f
extern const float lbl_80282AC4; // 0.523599f
extern const float lbl_80282AC8; // 100.0f
extern const float lbl_80282ACC; // 1.5f
extern const float lbl_80282AD0; // 1.0f
extern const float lbl_80282AD4; // 0.5f

void fn_801CE574(void*, void*, int);
void* __cl__Ct8safe_ptr1Z6CActor(void* sp);
void* __rf__17safe_ptrCFv(void* sp);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void* sp);
float x_cos__Ff(float);
float x_1oversqrt__Ff(float);
void ForwardInWorld__6CActorCFv(Vec3*, void*);
void x_sincos__FfRfRf(float, float*, float*);

void fn_801BB990(char* self, char* arg1, int arg2) {
    fn_801CE574(self, arg1, arg2);

    if (arg2 == 8) {
        char* vtbl = *(char**)(self + 608);
        short off = *(short*)(vtbl + 104);
        void (*fn)(char*, int, void*, void*) = *(void (**)(char*, int, void*, void*))(vtbl + 108);
        fn(self + off, 6, self, lbl_802A7C9C);
        return;
    }
    if (arg2 == 7) {
        char* vtbl = *(char**)(self + 608);
        short off = *(short*)(vtbl + 104);
        void (*fn)(char*, int, void*, void*) = *(void (**)(char*, int, void*, void*))(vtbl + 108);
        fn(self + off, 6, self, lbl_802A7C9C);
        return;
    }

    char* sp = self + 1416;
    int r23 = 0;
    char* target = (char*)__cl__Ct8safe_ptr1Z6CActor(sp);
    char* actor = 0;

    if (*(void**)(sp + 8) != 0) {
        unsigned int* p1552 = (unsigned int*)(target + 1552);
        if (p1552[2] > p1552[1]) {
            actor = *(char**)(*(char**)(target + 1568) + 4);
        } else {
            actor = target;
        }

        *(int*)(self + 1400) = 0;
        float dz = *(float*)(self + 80) - *(float*)(actor + 80);
        float dx = *(float*)(self + 72) - *(float*)(actor + 72);
        float distSq = dx * dx + dz * dz;

        if (distSq <= lbl_80282AB0 * lbl_80282AB0) {
            char* vtbl = *(char**)(self + 608);
            short off = *(short*)(vtbl + 104);
            void (*fn)(char*, int, void*, void*) = *(void (**)(char*, int, void*, void*))(vtbl + 108);
            fn(self + off, 6, self, lbl_802A7C9C);
        } else {
            if (lbl_8031EB2C == 0) {
                lbl_8031EB28 = x_cos__Ff(lbl_80282AB4);
                lbl_8031EB2C = 1;
            }

            Vec3 dir1;
            dir1.x = *(float*)(actor + 72) - *(float*)(self + 72);
            dir1.y = *(float*)(actor + 76) - *(float*)(arg1 + 76);
            dir1.z = *(float*)(actor + 80) - *(float*)(arg1 + 80);

            Vec3 dir2;
            dir2.x = *(float*)(arg1 + 72) - *(float*)(self + 72);
            dir2.y = *(float*)(arg1 + 76) - *(float*)(self + 76);
            dir2.z = *(float*)(arg1 + 80) - *(float*)(self + 80);

            dir1.y = lbl_80282AB8;

            float len1 = dir1.x * dir1.x + dir1.z * dir1.z;
            bool ok1 = (len1 >= lbl_80282ABC);
            if (ok1) {
                float inv1 = x_1oversqrt__Ff(len1);
                dir1.x *= inv1;
                dir1.z *= inv1;
            }

            dir2.y = lbl_80282AB8;
            float len2 = dir2.x * dir2.x + dir2.z * dir2.z;
            bool ok2 = (len2 >= lbl_80282ABC);
            if (ok2) {
                float inv2 = x_1oversqrt__Ff(len2);
                dir2.x *= inv2;
                dir2.z *= inv2;
            }

            float dot = dir2.x * dir1.x + dir2.y * dir1.y + dir2.z * dir1.z;
            if (dot < lbl_8031EB28) {
                if (lbl_8031EB34 == 0) {
                    lbl_8031EB30 = x_cos__Ff(lbl_80282AC0);
                    lbl_8031EB34 = 1;
                }

                Vec3 vToActor;
                vToActor.x = *(float*)(actor + 72) - *(float*)(arg1 + 72);
                vToActor.y = *(float*)(actor + 76) - *(float*)(arg1 + 76);
                vToActor.z = *(float*)(actor + 80) - *(float*)(arg1 + 80);

                Vec3 fwd;
                ForwardInWorld__6CActorCFv(&fwd, arg1);

                vToActor.y = lbl_80282AB8;
                float lA = vToActor.x * vToActor.x + vToActor.z * vToActor.z;
                bool okA = (lA >= lbl_80282ABC);
                if (okA) {
                    float invA = x_1oversqrt__Ff(lA);
                    vToActor.x *= invA;
                    vToActor.z *= invA;
                }

                fwd.y = lbl_80282AB8;
                float lF = fwd.x * fwd.x + fwd.z * fwd.z;
                bool okF = (lF >= lbl_80282ABC);
                if (okF) {
                    float invF = x_1oversqrt__Ff(lF);
                    fwd.x *= invF;
                    fwd.z *= invF;
                }

                float dotF = fwd.x * vToActor.x + fwd.y * vToActor.y + fwd.z * vToActor.z;
                if (dotF > lbl_8031EB30) {
                    r23 = 1;
                }
            }
        }
    }

    if (r23 != 0) {
        *(int*)(self + 548) &= ~128;
        *(Vec3*)(self + 1404) = *(Vec3*)(actor + 72);
        self[1429] = 1;
        *(float*)(self + 1408) += lbl_80282ACC;
        *(int*)(self + 548) |= 8;

        unsigned int* p1552 = (unsigned int*)(target + 1552);
        if (p1552[2] <= p1552[1]) {
            char* p512 = *(char**)(target + 512);
            float f13 = (p512 != 0) ? *(float*)(p512 + 4) : lbl_80282AB8;
            if (f13 == lbl_80282AD0) {
                *(float*)(self + 1408) += lbl_80282AD4;
                char* ref = (char*)__rf__17safe_ptrCFv(sp);
                char* vtbl = *(char**)(ref + 608);
                short off = *(short*)(vtbl + 104);
                void (*fn)(char*, int, void*, void*) = *(void (**)(char*, int, void*, void*))(vtbl + 108);
                void* casted = __opP6CActor__Ct8safe_ptr1Z6CActor(sp);
                fn(ref + off, 6, casted, lbl_802A7CA0);

                char* ref2 = (char*)__rf__17safe_ptrCFv(sp);
                char* vtbl2 = *(char**)(ref2 + 608);
                short off2 = *(short*)(vtbl2 + 608);
                void (*fn2)(char*, int) = *(void (**)(char*, int))(vtbl2 + 612);
                fn2(ref2 + off2, 30);

                *(int*)(self + 548) &= ~32;
                *(int*)(self + 540) |= 64;
            }
        }
    } else if (arg2 != 7) {
        Vec3 d;
        d.x = (*(float*)(arg1 + 72) - *(float*)(self + 72)) * lbl_80282AC8;
        d.y = (*(float*)(arg1 + 76) - *(float*)(self + 76)) * lbl_80282AC8;
        d.z = (*(float*)(arg1 + 80) - *(float*)(self + 80)) * lbl_80282AC8;

        float s, c;
        x_sincos__FfRfRf(lbl_80282AC4, &s, &c);

        float rotX = c * d.x + s * d.z;
        float rotZ = -s * d.x + c * d.z;

        *(Vec3*)(self + 1404) = *(Vec3*)(self + 72);
        *(float*)(self + 1404) += rotX;
        *(float*)(self + 1408) += d.y;
        *(float*)(self + 1412) += rotZ;

        self[1428] = 1;
        *(int*)(self + 548) |= 8;
    }
}
}
