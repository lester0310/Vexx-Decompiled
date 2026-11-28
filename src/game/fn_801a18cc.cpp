// Vexx (GJXP51) - Span Area 1: fn_801a18cc
// Address: 0x801A18CC - 0x801A20C0 (size 0x7F4)
// Symbol: fn_801A18CC (fn_801A18CC)

extern "C" {
extern const float lbl_8027DEA0; // 0.0f
extern const float lbl_8027DEA4; // 120.0f
extern const double lbl_8027DEA8; // 176
extern const float lbl_8027DEB0; // 0.5f
extern const float lbl_8027DEB4; // 4.0f
extern const float lbl_8027DEB8; // 0.05f
extern char lbl_8031FB30[];

void Update__6CActorFf(void*, float);
void fn_801A3278(void*, float, float);
int fn_800D2424(void*);
void __pp__Q210CActorTree18CConstDeepIteratorFv(void*);
int fn_801A32F8(void*, int);

void fn_801A18CC(char* self, float dt) {
    Update__6CActorFf(self, dt);

    char* r29 = *(char**)(self + 124);
    if (*(int*)(self + 684) != 0 || *(int*)(self + 648) != *(int*)(self + 644)) {
        int r11 = 0;
        if (*(int*)(self + 728) == 0 || *(float*)(self + 716) > lbl_8027DEA0) {
            r11 = 1;
        }
        if (r11 == 0 && *(int*)(self + 748) == 0) {
            *(float*)(self + 688) += *(float*)(r29 + 680);
        }
    }

    int r8_664 = *(int*)(self + 664);
    int r0_660 = *(int*)(self + 660);
    int r9_656 = *(int*)(self + 656);
    int sum = r8_664 + r0_660;

    if (sum < r9_656) {
        if (*(int*)(self + 704) != 0 || *(int*)(self + 712) > sum) {
            float f11 = *(float*)(self + 708);
            float f13 = dt * lbl_8027DEA4 + f11;
            float f10 = *(float*)(self + 668);
            *(float*)(self + 708) = f13;
            int new664 = (int)(f13 / f10);
            int diff = new664 - r8_664;
            *(int*)(self + 664) = new664;
            if (diff > 1) {
                int r8_next = r8_664 + 1;
                *(int*)(self + 664) = r8_next;
                *(float*)(self + 708) = ((float)r8_next) * f10;
            }
            if (*(int*)(self + 704) == 0) {
                float targetF = (float)*(int*)(self + 664) * *(float*)(self + 668);
                if (*(float*)(self + 708) > targetF) {
                    *(float*)(self + 708) = targetF;
                }
            }
            if (*(int*)(self + 712) < *(int*)(self + 664) + *(int*)(self + 660) - 1) {
                *(int*)(self + 704) = 0;
                *(float*)(self + 708) = (float)*(int*)(self + 664) * *(float*)(self + 668);
            }
        }
    }

    fn_801A3278(self, *(float*)(r29 + 628), *(float*)(r29 + 632));

    *(float*)(self + 636) += dt;
    *(float*)(self + 696) += dt;

    if (*(float*)(self + 636) > lbl_8027DEB0) {
        if (*(int*)(self + 648) < *(int*)(self + 644)) {
            char* p700 = *(char**)(self + 700);
            int idx = *(int*)(self + 648);
            if (p700[idx] == 7) {
                *(int*)(self + 684) = 1;
                int canPress = 0;
                if (*(void**)(r29 + 552) != 0 && fn_800D2424(r29) != 0) {
                    canPress = 1;
                }
                if (canPress != 0) {
                    char* p552 = *(char**)(r29 + 552);
                    int padIdx = *(int*)(p552 + 8);
                    int btn = *(int*)(lbl_8031FB30 + 32 + padIdx * 84);
                    if ((btn & 4096) != 0) {
                        *(int*)(self + 684) = 0;
                        *(int*)(self + 648) += 1;
                        *(float*)(self + 688) = lbl_8027DEA0;
                        *(int*)(r29 + 616) = 0;

                        int flag = 2;
                        char* tree = *(char**)(*(char**)(self + 88) + 172);
                        char* it = (tree != 0 && *(int*)(tree + 8) != 0) ? *(char**)tree : 0;
                        while (it != 0) {
                            char* vtbl = *(char**)(it + 608);
                            short offset = *(short*)(vtbl + 104);
                            typedef void (*VFn)(void*, int, void*, int*);
                            VFn fn = *(VFn*)(vtbl + 108);
                            fn(it + offset, 50, 0, &flag);
                            __pp__Q210CActorTree18CConstDeepIteratorFv(&it);
                        }
                    }
                }
            } else {
                if (*(int*)(self + 736) != 0) {
                    *(float*)(self + 652) += dt * lbl_8027DEB4;
                } else {
                    *(float*)(self + 652) += dt;
                }
            }

            while (*(float*)(self + 652) >= lbl_8027DEB8 && *(int*)(self + 648) < *(int*)(self + 644)) {
                *(float*)(self + 652) -= lbl_8027DEB8;
                int curIdx = *(int*)(self + 648);
                if (p700[curIdx] == 10) {
                    if (*(int*)(self + 712) < *(int*)(self + 664) + *(int*)(self + 660) - 1) {
                        *(int*)(self + 648) += 1;
                        *(int*)(self + 712) += 1;
                    } else {
                        *(int*)(self + 704) = 1;
                        break;
                    }
                }

                int curIdx2 = *(int*)(self + 648);
                if (p700[curIdx2] != 7) {
                    float* arr = *(float**)(self + 692);
                    arr[curIdx2] = *(float*)(self + 696);
                    *(int*)(self + 648) += 1;
                }

                int curIdx3 = *(int*)(self + 648);
                if (curIdx3 < *(int*)(self + 644) && p700[curIdx3] == 7) {
                    int flag = 1;
                    char* tree = *(char**)(*(char**)(self + 88) + 172);
                    char* it = (tree != 0 && *(int*)(tree + 8) != 0) ? *(char**)tree : 0;
                    while (it != 0) {
                        char* vtbl = *(char**)(it + 608);
                        short offset = *(short*)(vtbl + 104);
                        typedef void (*VFn)(void*, int, void*, int*);
                        VFn fn = *(VFn*)(vtbl + 108);
                        fn(it + offset, 50, 0, &flag);
                        __pp__Q210CActorTree18CConstDeepIteratorFv(&it);
                    }
                    break;
                }
            }
        }
    }

    if (*(int*)(self + 648) == *(int*)(self + 644)) {
        int canCheck = 0;
        if (*(void**)(r29 + 552) != 0 && fn_800D2424(r29) != 0) {
            canCheck = 1;
        }
        if (canCheck != 0) {
            if (*(int*)(self + 748) != 0) {
                char* p552 = *(char**)(r29 + 552);
                int padIdx = *(int*)(p552 + 8);
                int btn = *(int*)(lbl_8031FB30 + 32 + padIdx * 84);

                if ((btn & 8192) != 0 && fn_801A32F8(self, 4) != 0) {
                    *(int*)(self + 768) = 4;
                }
                if ((btn & 4096) != 0 && fn_801A32F8(self, 3) != 0) {
                    *(int*)(self + 768) = 3;
                }
                if ((btn & 2048) != 0 && fn_801A32F8(self, 2) != 0) {
                    *(int*)(self + 768) = 2;
                }
                if ((btn & 1024) != 0 && fn_801A32F8(self, 1) != 0) {
                    *(int*)(self + 768) = 1;
                }

                int choice = *(int*)(self + 768);
                if (choice != 0) {
                    *(int*)(self + 676) = 1;
                    int evVal = 3;
                    switch (choice) {
                    case 1: evVal = 3; break;
                    case 2: evVal = 4; break;
                    case 3: evVal = 5; break;
                    case 4: evVal = 6; break;
                    }
                    char* tree = *(char**)(*(char**)(self + 88) + 172);
                    char* it = (tree != 0 && *(int*)(tree + 8) != 0) ? *(char**)tree : 0;
                    while (it != 0) {
                        char* vtbl = *(char**)(it + 608);
                        short offset = *(short*)(vtbl + 104);
                        typedef void (*VFn)(void*, int, void*, int*);
                        VFn fn = *(VFn*)(vtbl + 108);
                        fn(it + offset, 50, 0, &evVal);
                        __pp__Q210CActorTree18CConstDeepIteratorFv(&it);
                    }
                }
            } else {
                int r11 = 0;
                if (*(int*)(self + 728) == 0 || *(float*)(self + 716) > lbl_8027DEA0) {
                    r11 = 1;
                }
                if (r11 == 0) {
                    char* p552 = *(char**)(r29 + 552);
                    int padIdx = *(int*)(p552 + 8);
                    int btn = *(int*)(lbl_8031FB30 + 32 + padIdx * 84);
                    if ((btn & 4096) != 0) {
                        *(int*)(self + 676) = 1;
                    }
                } else {
                    *(float*)(self + 640) += dt;
                    if (*(float*)(self + 640) >= *(float*)(self + 716)) {
                        *(int*)(self + 676) = 1;
                    }
                }
            }
        }
    }
}
}
