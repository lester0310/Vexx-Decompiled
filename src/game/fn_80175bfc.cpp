// Vexx (GJXP51) - Span Area 1: fn_80175bfc
// Address: 0x80175BFC - 0x80176224 (size 0x628)
// Symbol: fn_80175BFC (fn_80175BFC)

extern "C" {
extern const float lbl_8027A4D0; // 0.0f
extern const double lbl_8027A4D8;
extern const float lbl_8027A4E0; // 0.99999f
extern const float lbl_8027A4E4; // 1e+06f
extern const char lbl_8027A4C0[]; // "podl"
extern void* lbl_802A7A00;
extern void* _g_JinxedGame;
extern void* lbl_802A7D00;

int fn_80196A84(void*);
char* x_strstr__FPCcT0(const char*, const char*);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);
float* fn_800D231C(void*);
int fn_80043CC8(void*, void*);
void fn_800CB9A0(void*, void*, void*);
int FollowBehavior__13CJinxedCameraCFv(void*);
void fn_8017E6E0(void*);
void fn_80197860(void*, int);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(void*, void*);
void fn_801C9414(void*, void*);
void SetHealthInHistory__13CPlayerObjecti(void*, int);

void fn_80175BFC(char* self, char* arg1, void* arg2) {
    float fval = *(float*)arg1;
    if (fval > lbl_8027A4D0) {
        if ((float)(int)fval != fval) {
            fval = (float)(int)(fval + lbl_8027A4E0);
        }
    }

    int type = *(int*)(arg1 + 4);
    int r29 = 0;
    int r31 = 0;

    switch (type) {
    case 0:
        if (fn_80196A84(self) != 0) {
            r29 = 119;
        }
        break;
    case 1:
        r29 = 121;
        r31 = 1;
        break;
    case 2:
        r29 = 121;
        fval = lbl_8027A4E4;
        r31 = 1;
        break;
    case 3:
        r29 = 120;
        break;
    case 4:
        r29 = 119;
        break;
    case 5:
        r29 = 122;
        r31 = 1;
        break;
    case 6:
        r29 = 123;
        break;
    case 8:
    case 9:
        r29 = 124;
        r31 = 1;
        break;
    case 10:
        {
            char* p88 = *(char**)(self + 88);
            const char* name = *(const char**)(p88 + 44);
            r29 = 130;
            if (x_strstr__FPCcT0(name, lbl_8027A4C0) != 0) {
                r31 = 1;
            }
        }
        break;
    default:
        r29 = 0;
        r31 = 0;
        break;
    }

    if (r31 != 0) {
        RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 8192);
        float* pF = fn_800D231C(self);
        pF[6] = lbl_8027A4D0;
        *(float*)(self + 2100) = lbl_8027A4D0;
    }

    int r27 = 0;
    if (r31 == 0) {
        unsigned int flags = *(unsigned int*)(self + 64);
        if ((flags & 8192) == 0 &&
            *(float*)(self + 2100) <= lbl_8027A4D0 &&
            (flags & 0x40000) != 0 &&
            *(unsigned char*)(self + 46) != 0 &&
            *(int*)&lbl_802A7A00 == 0 &&
            fn_80043CC8(_g_JinxedGame, *(void**)(self + 1464)) == 0 &&
            *(int*)(self + 2220) != 2)
        {
            int* p144 = *(int**)(self + 324);
            int m0 = (p144 != 0) ? *p144 : 0;
            if (m0 != 27) {
                char* p512 = *(char**)(self + 512);
                float f13 = (p512 != 0) ? *(float*)(p512 + 24) : lbl_8027A4D0;
                if (f13 > lbl_8027A4D0) {
                    r27 = 1;
                }
            } else {
                r27 = 1;
            }
        } else {
            r27 = 1;
        }
    }

    char* p88 = *(char**)(self + 88);
    if ((*(int*)(p88 + 76) & 1) != 0) {
        r27 = 1;
    }

    char* p512 = *(char**)(self + 512);
    if (p512 == 0 || *(float*)(p512 + 4) <= lbl_8027A4D0) {
        r27 = 1;
    }

    if (fval < lbl_8027A4D0) {
        fn_800CB9A0(self, arg1, arg2);
    } else if (r27 == 0) {
        float* pF = fn_800D231C(self);
        pF[6] = 0.0f;
        int camFollow = FollowBehavior__13CJinxedCameraCFv(*(void**)(self + 88));
        if ((camFollow & 16) != 0) {
            char* pCam = *(char**)(self + 88);
            char* p940 = *(char**)(pCam + 940);
            char* p608 = *(char**)(p940 + 608);
            short off = *(short*)(p608 + 824);
            void (*fn)(char*, char*, int, int, float) = *(void (**)(char*, char*, int, int, float))(p608 + 828);
            fn(p940 + off, self, *(int*)(arg1 + 4), *(int*)(arg1 + 8), fval);
            fval = 0.0f;
            r31 = 1;
        }

        if (*(int*)(self + 3376) == 0) {
            int* p144 = *(int**)(self + 324);
            int m0 = (p144 != 0) ? *p144 : 0;
            if (m0 != 7) {
                goto check_r31;
            }
        }
        fn_8017E6E0(self);
        {
            char* p608 = *(char**)(self + 608);
            short off = *(short*)(p608 + 608);
            void (*fn)(char*, int) = *(void (**)(char*, int))(p608 + 612);
            fn(self + off, 1);
        }

    check_r31:
        if (r31 == 0) {
            *(int*)(self + 640) = 0;
            *(int*)(self + 632) = 0;
            *(int*)(self + 636) = 0;
            fn_80197860(self, r29);
            *(float*)arg1 = fval;
            fn_800CB9A0(self, arg1, arg2);
            fn_80197860(self, 0);

            char* cur512 = *(char**)(self + 512);
            if (cur512 != 0 && *(float*)(cur512 + 4) > lbl_8027A4D0) {
                int aType = *(int*)(arg1 + 4);
                if (aType >= 6) {
                    if (aType <= 7) {
                        if (*(char**)(arg1 + 8) != self) {
                            char* p608_a = *(char**)(self + 608);
                            short off_a = *(short*)(p608_a + 608);
                            void (*fn_a)(char*, int) = *(void (**)(char*, int))(p608_a + 612);
                            fn_a(self + off_a, 0);

                            char* p608_b = *(char**)(self + 608);
                            short off_b = *(short*)(p608_b + 608);
                            void (*fn_b)(char*, int) = *(void (**)(char*, int))(p608_b + 612);
                            fn_b(self + off_b, 111);
                        }
                    } else if (aType == 10) {
                        char* p608_c = *(char**)(self + 608);
                        short off_c = *(short*)(p608_c + 608);
                        void (*fn_c)(char*, int) = *(void (**)(char*, int))(p608_c + 612);
                        fn_c(self + off_c, 0);

                        char* p608_d = *(char**)(self + 608);
                        short off_d = *(short*)(p608_d + 608);
                        void (*fn_d)(char*, int) = *(void (**)(char*, int))(p608_d + 612);
                        fn_d(self + off_d, 130);
                    }
                }
            }

            char* p512_check = *(char**)(self + 512);
            if (p512_check != 0 && *(float*)(p512_check + 4) > lbl_8027A4D0) {
                if (*(int*)(arg1 + 4) == 0) {
                    char* targetActor = *(char**)(arg1 + 8);
                    if (targetActor != 0) {
                        char* p608 = *(char**)(targetActor + 608);
                        short off = *(short*)(p608 + 8);
                        void* (*dynFn)(char*) = *(void* (**)(char*))(p608 + 12);
                        void* dynInfo = dynFn(targetActor + off);

                        int isHierarchy = 0;
                        if (dynInfo == &lbl_802A7D00) {
                            isHierarchy = 1;
                        } else if (dynInfo != 0) {
                            if (dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(&lbl_802A7D00, *(void**)dynInfo) != 0) {
                                isHierarchy = 1;
                            }
                        }

                        void* casted = (isHierarchy != 0) ? targetActor : 0;
                        if (casted != 0) {
                            fn_801C9414(casted, self);
                        }
                    }
                }
            }
        }
    }

    char* final512 = *(char**)(self + 512);
    if (final512 != 0 && *(float*)(final512 + 4) > lbl_8027A4D0) {
        float h = (final512 != 0) ? *(float*)(final512 + 4) : lbl_8027A4D0;
        SetHealthInHistory__13CPlayerObjecti(self, (int)h);
    }
}
}
