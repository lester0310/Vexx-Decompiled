// Vexx (GJXP51) - Span Area 1: fn_8015af68
// Address: 0x8015AF68 - 0x8015B634 (size 0x6CC)
// Symbol: fn_8015AF68 (fn_8015AF68)

extern "C" {
extern void* _g_JinxedGame;

extern const float lbl_802751F0[];
extern const float lbl_80275294; // 0.0f
extern const float lbl_80275298; // 1.0f
extern const float lbl_8027529C; // 0.3f
extern const float lbl_802752A0; // 2.0f
extern const float lbl_802752A4; // -0.005f
extern const float lbl_802752A8; // 0.005f
extern const float lbl_802752AC; // 3.14159f
extern const float lbl_802752B0; // 3.0f

void* Player__11CJinxedGameCFv(void*);
int LivesLeft__13CPlayerObject(void*);
float* fn_0x8022DBB4(float*, const float*);
int fn_8015C440(char*, float*, float*);
float x_frand__Fff(float, float);
float x_sin__Ff(float);
void fn_8015BC3C(char*, float);

void fn_8015AF68(char* self, float dt) {
    void* player = Player__11CJinxedGameCFv(_g_JinxedGame);
    *(int*)(self + 40) = 0;

    float f29;
    if (player != 0) {
        char* p512 = *(char**)((char*)player + 512);
        float f13 = (p512 != 0) ? *(float*)(p512 + 4) : lbl_80275294;
        float f0 = (p512 != 0) ? *(float*)(p512 + 8) : lbl_80275294;
        float f12 = lbl_80275294;
        if (!(f13 <= f12)) {
            f12 = f13;
            if (!(f13 > f0)) {
                f12 = f0;
            }
        }
        f29 = f12;
    } else {
        f29 = lbl_80275294;
    }

    int r27;
    if (player != 0) {
        r27 = LivesLeft__13CPlayerObject(player);
    } else {
        r27 = 0;
    }

    int r25 = 0;
    if (player != 0) {
        if (*(float*)((char*)player + 2096) > lbl_80275294) {
            r25 = 1;
        }
    }

    float old96 = *(float*)(self + 96);
    int r23 = 1;
    int old100 = *(int*)(self + 100);
    int r24 = (f29 != old96);
    if (r27 == old100) {
        r23 = 0;
    }

    float f31 = lbl_80275298;
    if (*(float*)(self + 104) < f31) {
        float f31_st = f31;
        float add = *(float*)(self + 104) + (dt / lbl_8027529C);
        *(float*)(self + 104) = *fn_0x8022DBB4(&f31_st, &add);
    }

    if (dt > lbl_80275294) {
        float f0 = *(float*)(self + 108) + dt;
        float f13 = lbl_80275294;
        if (!(f0 <= f13)) {
            f13 = f0;
            if (!(f0 > f31)) {
                f13 = f31;
            }
        }
        *(float*)(self + 108) = f13;
    }

    float* r26 = (float*)(self + 144);
    float f0_zero = lbl_80275294;
    *(float*)(self + 136) = f0_zero;
    r26[1] = f0_zero;
    *(float*)(self + 144) = f0_zero;

    if (r25 != 0) {
        if (*(int*)(self + 112) != 0) {
            if (*(float*)(self + 116) < lbl_80275298) {
                float f12 = lbl_80275298;
                float f0 = *(float*)(self + 116) + (dt + dt);
                *(float*)(self + 116) = *fn_0x8022DBB4(&f12, &f0);
            }
        }

        float out24 = lbl_80275294;
        if (fn_8015C440(self, (float*)(self + 140), &out24) != 0) {
            float val140 = *(float*)(self + 140);
            *(float*)(self + 136) = val140 / out24;
            if (val140 <= lbl_802752A0) {
                float r1 = x_frand__Fff(lbl_802752A4, lbl_802752A8);
                float r2 = x_frand__Fff(lbl_802752A4, lbl_802752A8);
                *(float*)(self + 144) = r1;
                r26[1] = r2;
            }
        }
    }

    if (player != 0) {
        char* p512 = *(char**)((char*)player + 512);
        float curVal = (p512 != 0) ? *(float*)(p512 + 4) : lbl_80275294;
        if (curVal > lbl_80275294) {
            if (f29 <= lbl_80275298) {
                if (*(int*)(self + 80) == 0) {
                    *(int*)(self + 80) = 1;
                    *(float*)(self + 84) = lbl_802751F0[3];
                }
                float val84 = *(float*)(self + 84) - dt;
                *(float*)(self + 84) = val84;
                if (val84 <= lbl_80275294) {
                    int next80 = 0;
                    int cur80 = *(int*)(self + 80);
                    if (cur80 == 2) {
                        next80 = 3;
                    } else if (cur80 > 2) {
                        if (cur80 == 3) {
                            next80 = 1;
                        }
                    } else if (cur80 == 1) {
                        next80 = 2;
                    }
                    *(int*)(self + 80) = next80;
                    *(float*)(self + 84) = lbl_802751F0[next80 * 3];
                }
                int cur80 = *(int*)(self + 80);
                float sinVal = x_sin__Ff((*(float*)(self + 84) * lbl_802752AC) / lbl_802751F0[cur80 * 3]);
                *(float*)(self + 88) = lbl_802751F0[cur80 * 3 + 1] * sinVal;
            } else {
                if (*(int*)(self + 80) != 0) {
                    *(int*)(self + 80) = 0;
                    *(float*)(self + 84) = lbl_802751F0[0];
                }
            }

            if (r27 != *(int*)(self + 100)) {
                *(float*)(self + 104) = lbl_80275294;
            }

            if (f29 != *(float*)(self + 96) || r27 != *(int*)(self + 100)) {
                *(float*)(self + 96) = f29;
                *(int*)(self + 100) = r27;
                *(float*)(self + 92) = lbl_802752B0;
                *(int*)(self + 40) = 1;
            } else {
                if (*(float*)(self + 92) > lbl_80275294) {
                    float sub = *(float*)(self + 92) - dt;
                    *(int*)(self + 40) = 1;
                    *(float*)(self + 92) = sub;
                    if (sub < lbl_80275294) {
                        *(float*)(self + 92) = lbl_80275294;
                    }
                }
            }

            int r11 = 0;
            if (*(int*)(self + 40) != 0 || *(float*)(self + 96) == lbl_80275298) {
                r11 = 1;
            }
            *(int*)(self + 40) = r11;
            goto after_player_check;
        }
    }

    *(int*)(self + 40) = 1;
    *(float*)(self + 96) = lbl_80275294;
    *(int*)(self + 80) = 0;
    *(float*)(self + 84) = lbl_802751F0[0];

after_player_check:
    *(float*)(self + 760) += dt;

    int condR11 = 0;
    if (r24 != 0 || r23 != 0 || *(int*)(self + 128) != 0 || r25 != 0 || *(int*)(self + 132) != 0) {
        condR11 = 1;
    }

    float f13_124 = *(float*)(self + 124);
    float f12_zero = lbl_80275294;
    int state764 = *(int*)(self + 764);
    *(float*)(self + 124) = f13_124 - dt;
    bool cr7_flag = (condR11 == 0);
    int r9_flag = (f13_124 > f12_zero) ? 1 : 0;

    switch (state764) {
    case 0:
        if (cr7_flag) {
            if (r9_flag == 0) {
                *(float*)(self + 760) = f12_zero;
                *(int*)(self + 764) = 1;
                *(float*)(self + 768) = f12_zero;
            }
        }
        break;
    case 1:
        if (r9_flag != 0) {
            float diff = lbl_80275298 - *(float*)(self + 768);
            *(int*)(self + 764) = 3;
            *(float*)(self + 768) = diff;
            *(float*)(self + 760) = diff * *(float*)(self + 752);
        } else {
            if (*(float*)(self + 760) >= *(float*)(self + 748)) {
                *(int*)(self + 764) = 2;
                *(float*)(self + 768) = lbl_80275298;
                *(float*)(self + 760) = f12_zero;
            } else {
                *(float*)(self + 768) = *(float*)(self + 760) / *(float*)(self + 748);
            }
        }
        break;
    case 2:
        if (!cr7_flag || r9_flag != 0) {
            // nothing
        } else {
            *(float*)(self + 760) = f12_zero;
        }
        if (*(float*)(self + 760) >= *(float*)(self + 756) || r9_flag != 0) {
            *(int*)(self + 764) = 3;
            *(float*)(self + 768) = lbl_80275298;
            *(float*)(self + 760) = lbl_80275294;
        }
        break;
    case 3:
        if (cr7_flag && r9_flag == 0) {
            float f0 = *(float*)(self + 768);
            *(int*)(self + 764) = 1;
            *(float*)(self + 760) = f0 * *(float*)(self + 748);
        } else {
            if (*(float*)(self + 760) >= *(float*)(self + 752)) {
                *(int*)(self + 764) = 0;
                *(float*)(self + 760) = lbl_80275294;
                *(float*)(self + 768) = lbl_80275294;
            } else {
                *(float*)(self + 768) = lbl_80275298 - (*(float*)(self + 760) / *(float*)(self + 752));
            }
        }
        break;
    default:
        break;
    }

    if (condR11 != 0) {
        fn_8015BC3C(self, dt);
    } else {
        *(int*)(self + 720) = 0;
        *(int*)(self + 708) = 0;
    }

    *(int*)(self + 112) = r25;
}
}
