// Vexx (GJXP51) - Span Area 1: fn_801a1028
// Address: 0x801A1028 - 0x801A18CC (size 0x8A4)
// Symbol: fn_801A1028 (fn_801A1028)

extern "C" {
extern const float lbl_8027DE80; // 0.0f
extern const float lbl_8027DE84; // 20.0f
extern const float lbl_8027DE88; // 1.0f
extern const float lbl_8027DE8C; // 3.14159f
extern const float lbl_8027DE90; // 0.5f
extern const double lbl_8027DE98; // 176
extern char lbl_8031FB30[];
extern void* m_Messages__19CTextMessageHandler;
extern void* _g_JinxedGame;
extern float lbl_80320858;
extern float lbl_8032085C;
extern int lbl_80320860;
extern int lbl_80320864;

void* Player__6CLevelCFi(void*, int);
void fn_800D6044(void*);
void fn_801A2EF8(void*);
int fn_800D2424(void*);
int fn_800D247C(void*);
void Update__6CActorFf(void*, float);
void fn_800D29A0(void*, void*);
void fn_800D5FD4(void*);
void* fn_80253484(void*, void*);
void* __rf__17safe_ptrCFv(void*);
void fn_801A2F10(void*);
void DetachChild__6CActorFP6CActor(void*, void*);
void fn_800D29F4(void*, void*);
void* fn_80253518(void*, void*, void*);
void fn_801E68BC(void*);
void fn_801E6E48(void*);
float x_cos__Ff(float);
int fn_801A2EEC(void*, float, float);

namespace CGame {
    int ScreenWidth();
    int ScreenHeight();
}

void fn_801A1028(char* self, float dt) {
    *(float*)(self + 680) = dt;

    if (*(int*)(self + 688) != 0) {
        float f0 = *(float*)(self + 684) - dt;
        *(float*)(self + 684) = f0;
        if (f0 <= lbl_8027DE80) {
            void* level = *(void**)(self + 88);
            void* player = Player__6CLevelCFi(level, 0);
            fn_800D6044(player);
            fn_801A2EF8(self);
        }
    }

    int canControl = 0;
    if (*(void**)(self + 552) != 0 && fn_800D2424(self) != 0) {
        canControl = 1;
    }

    if (canControl != 0) {
        char* p636 = *(char**)(self + 636);
        if (p636 != 0) {
            int r10 = 0;
            if (*(int*)(p636 + 728) == 0 || *(float*)(p636 + 716) > lbl_8027DE80) {
                r10 = 1;
            }
            if (r10 == 0) {
                char* p552 = *(char**)(self + 552);
                int padIdx = *(int*)(p552 + 8);
                int btn = *(int*)(lbl_8031FB30 + 24 + padIdx * 84);
                if ((btn & 4096) != 0) {
                    if (*(int*)(self + 616) != 0) {
                        dt *= lbl_8027DE84;
                    }
                } else {
                    *(int*)(self + 616) = 1;
                }
            }
        }
    }

    Update__6CActorFf(self, dt);

    char* msgs = (char*)m_Messages__19CTextMessageHandler;
    if (msgs != 0) {
        char* curMsg = *(char**)(self + 636);
        if (curMsg == 0) {
            char** finish = *(char***)(msgs + 8);
            char** start = *(char***)(msgs + 4);
            if (finish > start) {
                char* nextMsg = *start;
                *(int*)(self + 616) = 1;
                *(char**)(self + 636) = nextMsg;
                fn_800D29A0(self, nextMsg);

                if (*(int*)(nextMsg + 728) != 0) {
                    void* level = *(void**)(self + 88);
                    if (level != 0 && Player__6CLevelCFi(level, 0) != 0) {
                        void* plyr = Player__6CLevelCFi(level, 0);
                        if (*(void**)((char*)plyr + 552) != 0 && fn_800D247C(plyr) != 0) {
                            if (fn_800D2424(plyr) != 0) {
                                *(int*)(nextMsg + 732) = 1;
                            }
                            fn_800D5FD4(Player__6CLevelCFi(level, 0));
                            fn_801A2EF8(self);
                        }
                    }
                }
                fn_80253484(m_Messages__19CTextMessageHandler, *(char***)((char*)m_Messages__19CTextMessageHandler + 4));
            }
        } else {
            if (*(int*)(curMsg + 740) != 0) {
                int count = (int)(*(char**)(msgs + 8) - *(char**)(msgs + 4)) >> 2;
                if (count > 1) {
                    *(int*)(curMsg + 676) = 1;
                }
            }

            char* msg636 = *(char**)(self + 636);
            if (*(int*)(msg636 + 676) != 0) {
                if (*(void**)(msg636 + 624) != 0 && *(int*)(msg636 + 680) == 0) {
                    void* target = __rf__17safe_ptrCFv((char*)msg636 + 616);
                    char* vtbl = *(char**)((char*)target + 608);
                    short offset = *(short*)(vtbl + 104);
                    typedef void (*VFn)(void*, int, void*, void*);
                    VFn fn = *(VFn*)(vtbl + 108);
                    int unused = 0;
                    fn((char*)target + offset, 50, 0, &unused);
                }

                if (*(int*)(msg636 + 728) != 0 && *(int*)(msg636 + 732) != 0) {
                    void* level = *(void**)(self + 88);
                    if (level != 0 && Player__6CLevelCFi(level, 0) != 0) {
                        fn_801A2F10(self);
                    }
                }

                DetachChild__6CActorFP6CActor(self, msg636);
                fn_800D29F4(self, msg636);

                if (msg636 != 0) {
                    char* vtbl = *(char**)(msg636 + 608);
                    short delta = *(short*)(vtbl + 728);
                    void (*fn)(void*, int) = *(void (**)(void*, int))(vtbl + 732);
                    fn(msg636 + delta, 3);
                }

                void* pos = fn_80253518(m_Messages__19CTextMessageHandler, *(char***)((char*)m_Messages__19CTextMessageHandler + 8), self + 636);
                if (pos != *(void**)((char*)m_Messages__19CTextMessageHandler + 8)) {
                    fn_80253484(m_Messages__19CTextMessageHandler, pos);
                }

                *(int*)(self + 636) = 0;
                char* m2 = (char*)m_Messages__19CTextMessageHandler;
                if (*(char***)(m2 + 8) > *(char***)(m2 + 4)) {
                    char* nextM = **(char***)(m2 + 4);
                    *(int*)(self + 616) = 1;
                    *(char**)(self + 636) = nextM;

                    if (nextM != 0) {
                        if (*(int*)(nextM + 740) != 0) {
                            int cnt = (int)(*(char**)(m2 + 8) - *(char**)(m2 + 4)) >> 2;
                            while (cnt > 1) {
                                fn_80253484(m_Messages__19CTextMessageHandler, *(char***)((char*)m_Messages__19CTextMessageHandler + 4));
                                char* m3 = (char*)m_Messages__19CTextMessageHandler;
                                if (*(char***)(m3 + 8) > *(char***)(m3 + 4)) {
                                    *(char**)(self + 636) = **(char***)(m3 + 4);
                                } else {
                                    *(int*)(self + 636) = 0;
                                }
                                char* chk = *(char**)(self + 636);
                                if (chk == 0 || *(int*)(chk + 740) == 0) break;
                                cnt = (int)(*(char**)((char*)m_Messages__19CTextMessageHandler + 8) - *(char**)((char*)m_Messages__19CTextMessageHandler + 4)) >> 2;
                            }
                        }

                        char* finalM = *(char**)(self + 636);
                        if (finalM != 0) {
                            fn_800D29A0(self, finalM);
                            fn_80253484(m_Messages__19CTextMessageHandler, *(char***)((char*)m_Messages__19CTextMessageHandler + 4));
                            void* level = *(void**)(self + 88);
                            if (level != 0 && Player__6CLevelCFi(level, 0) != 0 && *(int*)(finalM + 728) != 0) {
                                void* plyr = Player__6CLevelCFi(level, 0);
                                if (*(void**)((char*)plyr + 552) != 0 && fn_800D247C(plyr) != 0) {
                                    if (fn_800D2424(plyr) != 0) {
                                        *(int*)(finalM + 732) = 1;
                                    }
                                    fn_800D5FD4(Player__6CLevelCFi(level, 0));
                                    fn_801A2EF8(self);
                                }
                            }
                        }
                    }
                }

                if (*(void**)(self + 636) == 0) {
                    *(int*)(self + 636) = 0;
                    *(int*)(self + 672) = 3;
                    fn_801E68BC(*(void**)(self + 88));
                    fn_801E6E48(*(void**)(self + 88));
                }
            }
        }
    }

    float f1 = *(float*)(self + 668) + dt;
    int state = *(int*)(self + 672);
    *(float*)(self + 668) = f1;

    switch (state) {
    case 0:
        if (*(void**)(self + 636) != 0) {
            *(int*)(self + 672) = 1;
            *(float*)(self + 668) = lbl_8027DE80;
            *(float*)(self + 676) = lbl_8027DE80;
        }
        break;
    case 1:
        if (f1 >= *(float*)(self + 656)) {
            *(int*)(self + 672) = 2;
            *(float*)(self + 676) = lbl_8027DE88;
            *(float*)(self + 668) = lbl_8027DE80;
        } else {
            *(float*)(self + 676) = f1 / *(float*)(self + 656);
        }
        break;
    case 2:
        if (*(void**)(self + 636) != 0) {
            *(float*)(self + 668) = lbl_8027DE80;
        } else if (f1 >= *(float*)(self + 664)) {
            *(int*)(self + 672) = 3;
            *(float*)(self + 676) = lbl_8027DE88;
            *(float*)(self + 668) = lbl_8027DE80;
        }
        break;
    case 3:
        if (*(void**)(self + 636) != 0) {
            *(int*)(self + 672) = 1;
            *(float*)(self + 668) = *(float*)(self + 676) * *(float*)(self + 656);
        } else if (f1 >= *(float*)(self + 660)) {
            *(int*)(self + 672) = 0;
            *(float*)(self + 668) = lbl_8027DE80;
            *(float*)(self + 676) = lbl_8027DE80;
        } else {
            *(float*)(self + 676) = lbl_8027DE88 - (f1 / *(float*)(self + 660));
        }
        break;
    }

    if (*(int*)(self + 672) != 0) {
        float f1_val = *(float*)(self + 676) * lbl_8027DE8C;
        float cos1 = x_cos__Ff(f1_val);
        float t1 = (lbl_8027DE88 - cos1) * lbl_8027DE90;
        float interpX = t1 * (*(float*)(self + 648) - *(float*)(self + 640)) + *(float*)(self + 640);

        float f2_val = *(float*)(self + 676) * lbl_8027DE8C;
        float cos2 = x_cos__Ff(f2_val);
        float t2 = (lbl_8027DE88 - cos2) * lbl_8027DE90;
        float interpY = t2 * (*(float*)(self + 652) - *(float*)(self + 644)) + *(float*)(self + 644);

        float screenW = (float)CGame::ScreenWidth();
        float posX = screenW * interpX;

        float screenH = (float)CGame::ScreenHeight();
        float posY = screenH * interpY;

        fn_801A2EEC(self, posX, posY);

        float r31_x = posY + *(float*)(self + 624) - lbl_8027DE88;
        float r30_y = posX + *(float*)(self + 620) - lbl_8027DE88;

        int r8 = (int)posY;
        int r9 = (int)posX;
        int r10 = (int)r31_x;
        int r11 = (int)r30_y;

        lbl_80320858 = (float)r8;
        lbl_8032085C = (float)r9;
        lbl_80320860 = (r10 >= 0) ? r10 : 0;
        lbl_80320864 = (r11 >= 0) ? r11 : 0;

        int maxH = CGame::ScreenHeight() - 1;
        if (lbl_80320858 > (float)maxH) {
            lbl_80320858 = (float)maxH;
        }

        int maxW = CGame::ScreenWidth() - 1;
        if (lbl_8032085C > (float)maxW) {
            lbl_8032085C = (float)maxW;
        }
    }
}
}
