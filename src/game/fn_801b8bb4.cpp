// Vexx (GJXP51) - Span Area 1: fn_801b8bb4
// Address: 0x801B8BB4 - 0x801B8FD4 (size 0x420)

extern "C" {
extern int lbl_802A7D04;
void fn_800D6328(void*, int);
void Update__6CActorFf(void*, float);
void fn_800D62F0(void*, int);
void* Player__6CLevelCFi(void*, int);
void fn_801D3288(void*);
int x_rand2__Fii(int, int);
void fn_801C7148(void*, float);
void fn_801C4A18(void*, float);

extern float lbl_8031EB70;

void fn_801B8BB4(void* self, float dt) {
    if (lbl_802A7D04 != 0) {
        fn_800D6328(self, 6);
        void* r9 = *(void**)((char*)self + 324);
        int c = r9 ? *(int*)r9 : 0;
        if (c != 1) {
            char* vtbl = *(char**)((char*)self + 608);
            char* adj = (char*)self + *(short*)(vtbl + 608);
            (*(void (**)(void*, int))(vtbl + 612))(adj, 1);
        }
        Update__6CActorFf(self, dt);
        return;
    }

    void* r0 = *(void**)((char*)self + 324);
    void* r10 = r0 ? *(void**)((char*)r0 + 12) : 0;
    if (r10 != 0 && (*(int*)((char*)*(void**)((char*)r0 + 12) + 12) & 8) != 0) {
        fn_800D6328(self, 6);
    } else {
        fn_800D62F0(self, 6);
    }

    void* player = Player__6CLevelCFi(*(void**)((char*)self + 88), 0);
    void* p512 = *(void**)((char*)player + 512);
    int dead = 0;
    if (p512 == 0 || *(float*)((char*)p512 + 4) <= 0.0f) {
        dead = 1;
    }

    if (dead != 0) {
        void* o324 = *(void**)((char*)self + 324);
        int c = o324 ? *(int*)o324 : 0;
        if (c == 32 || c == 8 || c == 13) {
            // b 0x3fc
        } else if (c == 4 || c == 7) {
            char* vtbl = *(char**)((char*)self + 608);
            char* adj = (char*)self + *(short*)(vtbl + 608);
            (*(void (**)(void*, int))(vtbl + 612))(adj, 13);
        } else if (*(char*)((char*)self + 108) != 0) {
            char* vtbl = *(char**)((char*)self + 608);
            char* adj = (char*)self + *(short*)(vtbl + 608);
            (*(void (**)(void*, int))(vtbl + 612))(adj, 13);
        }
    } else {
        *(float*)((char*)self + 1676) = -1.0f;
        void* o324 = *(void**)((char*)self + 324);
        int c = o324 ? *(int*)o324 : 0;
        if (c != 1 && c != 19 && c != 24 && c != 25) {
            if (c == 4 || c == 7) {
                void* pl = Player__6CLevelCFi(*(void**)((char*)self + 88), 0);
                float dz = *(float*)((char*)self + 80) - *(float*)((char*)pl + 80);
                float dx = *(float*)((char*)self + 72) - *(float*)((char*)pl + 72);
                float d2 = dz * dz + dx * dx;
                if (d2 <= lbl_8031EB70) {
                    if (*(float*)((char*)self + 1676) < 0.0f) {
                        fn_801D3288((char*)self + 1664);
                    }
                    if (*(float*)((char*)self + 1676) > 1.5708f) {
                        if (*(int*)((char*)self + 1704) <= 0) {
                            void* r9_324 = *(void**)((char*)self + 324);
                            int c2 = r9_324 ? *(int*)((char*)r9_324 + 4) : 0;
                            if (c2 != 29) {
                                if (x_rand2__Fii(0, 99) <= 59) {
                                    *(char*)((char*)self + 1883) = 1;
                                    *(int*)((char*)self + 1704) += 1;
                                }
                            }
                        }
                        char* vtbl = *(char**)((char*)self + 608);
                        char* adj = (char*)self + *(short*)(vtbl + 608);
                        (*(void (**)(void*, int))(vtbl + 612))(adj, 34);
                    }
                }
            }

            *(float*)((char*)self + 1612) += dt;
            *(float*)((char*)self + 1628) += dt;
            *(float*)((char*)self + 1644) += dt;
            *(float*)((char*)self + 1660) += dt;

            char* vtbl = *(char**)((char*)self + 608);
            char* adj = (char*)self + *(short*)(vtbl + 976);
            (*(void (**)(void*, float))(vtbl + 980))(adj, dt);

            void* r9_324 = *(void**)((char*)self + 324);
            int code = r9_324 ? *(int*)r9_324 : 0;
            if (code == 4 || code == 7) {
                fn_801C7148(self, dt);
            }

            char* vtbl2 = *(char**)((char*)self + 608);
            char* adj2 = (char*)self + *(short*)(vtbl2 + 952);
            (*(void (**)(void*))(vtbl2 + 956))(adj2);
        }
    }

    fn_801C4A18(self, dt);
}
}
