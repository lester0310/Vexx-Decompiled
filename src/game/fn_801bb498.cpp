// Vexx (GJXP51) - Span Area 1: fn_801bb498
// Address: 0x801BB498 - 0x801BB820 (size 0x388)

struct vector3 {
    float x, y, z;
};

extern "C" {
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
void* __cl__Ct8safe_ptr1Z6CActor(void*);
float x_1oversqrt__Ff(float);
void fn_801D3550(void*, void*);
void fn_801C7148(void*, float);
void fn_801C4A18(void*, float);

extern int lbl_8031EB24;
extern float lbl_8031EB20;
extern void* lbl_8031EB48;
extern void* lbl_802A7C9C;

void fn_801BB498(void* self, float dt) {
    void* r3 = *(void**)((char*)self + 520);
    void* actor = 0;
    if (r3 != 0) {
        actor = __opP6CActor__Ct8safe_ptr1Z6CActor((char*)r3 + 36);
    }

    if (actor != 0) {
        void* sptr = (char*)self + 1416;
        if (*(void**)((char*)sptr + 8) == 0) {
            void* r3_2 = *(void**)((char*)self + 520);
            void* a2 = 0;
            if (r3_2 != 0) {
                a2 = __opP6CActor__Ct8safe_ptr1Z6CActor((char*)r3_2 + 36);
            }
            link__t8safe_ptr1Z6CActorP6CActor(sptr, a2);
        }
    }

    if (lbl_8031EB24 == 0) {
        lbl_8031EB24 = 1;
        lbl_8031EB20 = 30.0f * 30.0f;
    }

    if ((*(unsigned int*)((char*)self + 1428) & 0xFFFF0000) != 0) {
        void* target = __cl__Ct8safe_ptr1Z6CActor(&lbl_8031EB48);
        vector3 diff;
        diff.x = *(float*)((char*)self + 72) - *(float*)((char*)target + 72);
        diff.y = *(float*)((char*)self + 76) - *(float*)((char*)target + 76);
        diff.z = *(float*)((char*)self + 80) - *(float*)((char*)target + 80);

        float distSq = diff.y * diff.y + diff.x * diff.x + diff.z * diff.z;
        if (distSq > lbl_8031EB20) {
            char* vtbl = *(char**)((char*)self + 608);
            char* adj = (char*)self + *(short*)(vtbl + 104);
            (*(void (**)(void*, int, void*, void*))(vtbl + 108))(adj, 6, self, lbl_802A7C9C);
            fn_801C4A18(self, dt);
            return;
        }
    }

    void* r11 = *(void**)((char*)self + 1400);
    if (r11 != 0) {
        if (*(char*)((char*)self + 1430) == 0) {
            vector3 diff;
            diff.x = *(float*)((char*)self + 72) - *(float*)((char*)r11 + 72);
            diff.y = *(float*)((char*)self + 76) - *(float*)((char*)r11 + 76);
            diff.z = *(float*)((char*)self + 80) - *(float*)((char*)r11 + 80);

            float d2 = diff.y * diff.y + diff.x * diff.x + diff.z * diff.z;
            if (d2 < 25.0f) {
                *(char*)((char*)self + 1430) = 1;
                vector3* p1404 = (vector3*)((char*)self + 1404);
                *p1404 = *(vector3*)((char*)self + 72);
                p1404->x -= *(float*)((char*)self + 196);
                p1404->y -= *(float*)((char*)self + 200);
                p1404->z -= *(float*)((char*)self + 204);

                float lenSq = p1404->x * p1404->x + p1404->y * p1404->y + p1404->z * p1404->z;
                if (lenSq >= 1e-25f) {
                    float inv = x_1oversqrt__Ff(lenSq);
                    p1404->x *= inv;
                    p1404->y *= inv;
                    p1404->z *= inv;
                }
                p1404->x *= 1000.0f;
                p1404->y *= 1000.0f;
                p1404->z *= 1000.0f;

                p1404->x += *(float*)((char*)r11 + 72);
                p1404->y += *(float*)((char*)r11 + 76);
                p1404->z += *(float*)((char*)r11 + 80);

                fn_801D3550((char*)self + 1340, p1404);
            } else {
                vector3 v;
                v = *(vector3*)((char*)r11 + 72);
                void* tgt = __cl__Ct8safe_ptr1Z6CActor((char*)self + 1416);
                unsigned int* list = (unsigned int*)((char*)tgt + 1552);
                if (list[2] > list[1]) {
                    float dy = *(float*)((char*)self + 76) - *(float*)((char*)r11 + 76);
                    float dy3 = dy * dy * dy * 0.2f;
                    v.y = *(float*)((char*)self + 76) - dy3;
                }
                fn_801D3550((char*)self + 1340, &v);
            }
        } else {
            fn_801D3550((char*)self + 1340, (char*)self + 1404);
        }
    } else {
        fn_801D3550((char*)self + 1340, (char*)self + 1404);
    }

    fn_801C7148(self, dt);
    fn_801C4A18(self, dt);
}
}
