// Vexx (GJXP51) - Span Area 1: fn_801bb0e4
// Address: 0x801BB0E4 - 0x801BB498 (size 0x3B4)

extern "C" {
void AddPhysics__6CActorFv(void*);
int x_rand2__Fii(int, int);
void fn_801D3288(void*);
void* Player__6CLevelCFi(void*, int);

extern float lbl_8031EB6C;
extern float lbl_8031EB70;
extern float lbl_8031EB74;

static inline void DispatchVtbl(void* self, int code) {
    char* vtbl = *(char**)((char*)self + 608);
    char* adj = (char*)self + *(short*)(vtbl + 608);
    (*(void (**)(void*, int))(vtbl + 612))(adj, code);
}

void fn_801BB0E4(void* self) {
    void* r9 = *(void**)((char*)self + 324);
    float s = r9 ? *(float*)((char*)r9 + 16) : 0.0f;
    if (s > 0.5f) {
        void* r9_524 = *(void**)((char*)self + 524);
        void* r10 = r9_524 ? *(void**)((char*)r9_524 + 12) : 0;
        if (r10 != 0) {
            void* r11 = r9_524 ? *(void**)((char*)r9_524 + 12) : 0;
            if (*(int*)((char*)r11 + 20) != 0) {
                if (*(void**)((char*)self + 276) == 0) {
                    AddPhysics__6CActorFv(self);
                }
                void* pPhys = *(void**)((char*)self + 276);
                *(float*)((char*)pPhys + 28) = 0.0f;
                *(float*)((char*)pPhys + 32) = 0.0f;
                *(float*)((char*)pPhys + 36) = 0.0f;

                char* vtbl = *(char**)((char*)self + 608);
                char* adj = (char*)self + *(short*)(vtbl + 928);
                (*(void (**)(void*))(vtbl + 932))(adj);
            }
        }
    }

    if (*(char*)((char*)self + 108) == 0) {
        return;
    }

    if (*(char*)((char*)self + 1881) != 0) {
        *(char*)((char*)self + 1881) = 0;
        DispatchVtbl(self, 26);
        return;
    }

    int res = 0;
    if (*(char*)((char*)self + 1880) != 0) {
        *(char*)((char*)self + 1880) = 0;
        int r = x_rand2__Fii(0, 1);
        if (r == 0) {
            float f1 = *(float*)((char*)self + 1676);
            if (f1 < 0.0f) {
                fn_801D3288((char*)self + 1664);
            }
            if (f1 < 0.392699f) {
                void* pl = Player__6CLevelCFi(*(void**)((char*)self + 88), 0);
                float dz = *(float*)((char*)self + 80) - *(float*)((char*)pl + 80);
                float dx = *(float*)((char*)self + 72) - *(float*)((char*)pl + 72);
                float d2 = dz * dz + dx * dx;
                if (d2 <= lbl_8031EB6C && d2 <= lbl_8031EB70) {
                    DispatchVtbl(self, 21);
                    res = 1;
                }
            }
        } else if (r == 1) {
            float f1 = *(float*)((char*)self + 1676);
            if (f1 < 0.0f) {
                fn_801D3288((char*)self + 1664);
            }
            if (f1 < 1.0472f) {
                void* pl = Player__6CLevelCFi(*(void**)((char*)self + 88), 0);
                float dz = *(float*)((char*)self + 80) - *(float*)((char*)pl + 80);
                float dx = *(float*)((char*)self + 72) - *(float*)((char*)pl + 72);
                float d2 = dz * dz + dx * dx;
                if (d2 < lbl_8031EB74) {
                    DispatchVtbl(self, 20);
                    res = 1;
                }
            }
        } else {
            return;
        }
    } else if (*(char*)((char*)self + 1883) != 0) {
        int r = x_rand2__Fii(0, 1);
        if (r == 0) {
            float f1 = *(float*)((char*)self + 1676);
            if (f1 < 0.0f) {
                fn_801D3288((char*)self + 1664);
            }
            if (f1 < 0.785398f) {
                void* pl = Player__6CLevelCFi(*(void**)((char*)self + 88), 0);
                float dz = *(float*)((char*)self + 80) - *(float*)((char*)pl + 80);
                float dx = *(float*)((char*)self + 72) - *(float*)((char*)pl + 72);
                float d2 = dz * dz + dx * dx;
                if (d2 <= lbl_8031EB6C && d2 <= lbl_8031EB70) {
                    DispatchVtbl(self, 21);
                    res = 1;
                }
            }
        } else {
            float f1 = *(float*)((char*)self + 1676);
            if (f1 < 0.0f) {
                fn_801D3288((char*)self + 1664);
            }
            if (f1 < 1.0472f) {
                void* pl = Player__6CLevelCFi(*(void**)((char*)self + 88), 0);
                float dz = *(float*)((char*)self + 80) - *(float*)((char*)pl + 80);
                float dx = *(float*)((char*)self + 72) - *(float*)((char*)pl + 72);
                float d2 = dz * dz + dx * dx;
                if (d2 < lbl_8031EB74) {
                    DispatchVtbl(self, 20);
                    res = 1;
                }
            }
        }
    } else {
        DispatchVtbl(self, 4);
        return;
    }

    if (res == 0) {
        DispatchVtbl(self, 4);
    }
}
}
