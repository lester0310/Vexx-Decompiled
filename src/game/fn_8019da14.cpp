extern "C" {
extern const float lbl_8027D8AC; // 0.5f
extern const float lbl_8027D8B0; // 0.0f
extern void* lbl_802A79F8;

bool fn_8019EDB4(void* self, void* actor);
int fn_8019EDD8(void* self, void* a, void* b);
void fn_80176394(void* actor, const void* pos);
void* fn_80198314(void* player);
void fn_801F0798(void* cam, void* target);

static inline float fabsf_custom(float f) {
    return (f < lbl_8027D8B0) ? -f : f;
}

int fn_8019DA14(char* self, char* r31, float dt, int r24, char* r25) {
    int r26 = 0;
    if (r25 != 0) {
        bool hasFlag8 = (*(int*)(r25 + 52) & 8) != 0;
        bool r31_has648 = (*(int*)(r31 + 648) != 0);
        bool r25_has648 = (*(int*)(r25 + 648) != 0);
        if (hasFlag8 && r31_has648 && r25_has648) {
            return 1;
        }
    }
    if (r24 == 8 || r24 == 1) {
        return 1;
    }

    char* r29 = 0;
    if (r25 != 0) {
        if ((*(int*)(r25 + 52) & 8) != 0) {
            r29 = r25;
        }
    }

    if (r29 == r31 || r29 == 0) {
        goto check_finish;
    }

    {
        int r30 = *(int*)(r29 + 1984);
        int prev_r0 = *(int*)(r31 + 652);
        int r27 = (prev_r0 != r30) ? 1 : 0;
        r26 = 0;
        if (r27 == 0) {
            if (fn_8019EDB4(self, r31)) {
                r26 = 1;
            }
        }
        *(int*)(r31 + 652) = r30;

        int r30_1980 = *(int*)(r29 + 1980);
        if (r30_1980 == 0) {
            r30_1980 = *(int*)&lbl_802A79F8;
            if (r30_1980 == 0) {
                r26 = 1;
                goto check_finish;
            }
        }

        if (r27 != 0) {
            goto check_action;
        }

        int cmp;
cmp = fn_8019EDD8(self, r31, r29);
        if (cmp == 1) {
            r26 = 1;
            fn_80176394(r29, r31 + 72);
        } else if (cmp == 2) {
            r26 = 0;
        } else if (cmp == 0) {
            char* r10 = *(char**)(r29 + 324);
            float f13 = (r10 != 0) ? *(float*)(r10 + 16) : lbl_8027D8B0;
            char* r11 = *(char**)(r31 + 324);
            float f0 = (r11 != 0) ? *(float*)(r11 + 16) : lbl_8027D8B0;
            float diff = f13 - f0;
            if (fabsf_custom(diff) < lbl_8027D8AC) {
                r26 = 1;
                if ((1 << (r30 - 1)) != 0) {
                    int r9_31 = *(int*)(r31 + 1980);
                    if ((1 << (r9_31 - 1)) != 0) {
                        int r27_val = (r11 != 0) ? *(int*)r11 : 0;
                        char* vtbl = *(char**)(self + 608);
                        short adj = *(short*)(vtbl + 864);
                        typedef void (*VFn)(void*, void*, void*, int);
                        VFn vfn = *(VFn*)(vtbl + 868);
                        int r6_val = (r10 != 0) ? *(int*)r10 : 0;
                        vfn(self + adj, r31, r29, r6_val);

                        char* vtbl2 = *(char**)(self + 608);
                        short adj2 = *(short*)(vtbl2 + 864);
                        VFn vfn2 = *(VFn*)(vtbl2 + 868);
                        vfn2(self + adj2, r29, r31, r27_val);
                    }
                }
            }
        }

        if (r26 != 0) {
            goto check_finish;
        }

check_action:
        char* r10_act = *(char**)(r29 + 324);
        int action = (r10_act != 0) ? *(int*)r10_act : 0;
        if (action == 57 || action == 58) {
            fn_80176394(r31, r29 + 72);
        } else if (action == 59) {
            if ((1 << (r30 - 1)) != 0) {
                float* h = *(float**)(r31 + 512);
                bool dead = (h == 0 || h[1] <= lbl_8027D8B0);
                if (!dead) {
                    char* vtbl = *(char**)(self + 608);
                    short adj = *(short*)(vtbl + 864);
                    typedef void (*VFn)(void*, void*, void*, int);
                    VFn vfn = *(VFn*)(vtbl + 868);
                    int r6_val = (r10_act != 0) ? *(int*)r10_act : 0;
                    vfn(self + adj, r31, r29, r6_val);
                }
            }
        } else if (action == 91 || action == 61 || action == 191) {
            if ((1 << (r30 - 1)) != 0) {
                float* h = *(float**)(r31 + 512);
                bool dead = (h == 0 || h[1] <= lbl_8027D8B0);
                if (!dead) {
                    char* vtbl = *(char**)(self + 608);
                    short adj = *(short*)(vtbl + 864);
                    typedef void (*VFn)(void*, void*, void*, int);
                    VFn vfn = *(VFn*)(vtbl + 868);
                    int r6_val = (r10_act != 0) ? *(int*)r10_act : 0;
                    vfn(self + adj, r31, r29, r6_val);
                }
            }
        }

        if (r26 == 0) {
            char* vtbl = *(char**)(self + 608);
            short adj = *(short*)(vtbl + 832);
            typedef void (*VFn832)(void*, void*, int, void*, float);
            VFn832 vfn832 = *(VFn832*)(vtbl + 836);
            vfn832(self + adj, r29, r24, r31, dt);
        }
    }

check_finish:
    if (*(int*)(r31 + 648) != 0 && r26 == 0) {
        void* cam = fn_80198314(r31);
        fn_801F0798(cam, r25);
    }
    return r26;
}
}
