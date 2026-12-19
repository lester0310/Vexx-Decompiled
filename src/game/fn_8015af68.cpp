// Vexx (GJXP51) - Span Area 1: fn_8015af68
// Address: 0x8015AF68 - 0x8015B634 (size 0x6CC)
// Symbol: fn_8015AF68 (fn_8015AF68)
// Built with -mps-float: retail saves paired-single halves of f29-f31 (+24 B frame).

struct AnimEntry {
    float f00;
    float f04;
    float f08;
};

extern "C" {
extern void* _g_JinxedGame;

extern AnimEntry lbl_802751F0[];
extern const float lbl_80275294; // 0.0f
extern const float lbl_80275298; // 1.0f
extern const float lbl_8027529C; // 0.3f
extern const float lbl_802752A0; // 2.0f
extern float lbl_802752A4; // -0.005f
extern float lbl_802752A8; // 0.005f
extern const float lbl_802752AC; // 3.14159f
extern const float lbl_802752B0; // 3.0f

void* Player__11CJinxedGameCFv(void*);
int LivesLeft__13CPlayerObject(void*);
float* fn_0x8022DBB4(float*, const float*);
int fn_8015C440(char*, float*, float*);
float x_frand__Fff(float, float);
float x_sin__Ff(float);
void fn_8015BC3C(char*, float);

static inline float Clamp(float v, float lo, float hi) {
    return (v <= lo) ? lo : ((v >= hi) ? hi : v);
}

void fn_8015AF68(char* self, float dt) {
    void* player = Player__11CJinxedGameCFv(_g_JinxedGame);
    *(int*)(self + 40) = 0;

    float f29;
    if (player != 0) {
        // Loop weighting raises v/hi above Clamp's lo/res in ProDG global.c (f0=hi, f13=v, f12=lo/res).
        float f13;
        if ((*(char**)((char*)player + 512)) != 0) {
            do {
                do {
                    do {
                        f13 = *(float*)((*(char**)((char*)player + 512)) + 4);
                    } while (0);
                } while (0);
            } while (0);
        } else {
            f13 = lbl_80275294;
        }
        float f0;
        if ((*(char**)((char*)player + 512)) != 0) {
            do {
                do {
                    do {
                        do {
                            f0 = *(float*)((*(char**)((char*)player + 512)) + 8);
                        } while (0);
                    } while (0);
                } while (0);
            } while (0);
        } else {
            f0 = lbl_80275294;
        }
        f29 = Clamp(f13, lbl_80275294, f0);
    } else {
        f29 = lbl_80275294;
    }

    int lives;
    if (player != 0) {
        lives = LivesLeft__13CPlayerObject(player);
    } else {
        lives = 0;
    }

    int has2096 = 0;
    if (player != 0) {
        if (*(float*)((char*)player + 2096) > lbl_80275294) {
            has2096 = 1;
        }
    }

    float old96 = *(float*)(self + 96);
    int livesChanged = 1;
    int old100 = *(int*)(self + 100);
    int valChanged = (f29 != old96);
    if (lives == old100) {
        livesChanged = 0;
    }

    float one = lbl_80275298;
    if (*(float*)(self + 104) < one) {
        float one_st = one;
        float add = *(float*)(self + 104) + (dt / lbl_8027529C);
        *(float*)(self + 104) = *fn_0x8022DBB4(&one_st, &add);
    }

    if (dt > lbl_80275294) {
        *(float*)(self + 108) = Clamp(*(float*)(self + 108) + dt, lbl_80275294, one);
    }

    // Separate r11 clear base and r26 copy across calls (playbook row 128).
    float* r11 = (float*)(self + 144);
    float zero = lbl_80275294;
    *(float*)(self + 136) = zero;
    r11[1] = zero;
    *(float*)(self + 144) = zero;
    float* p144 = r11;

    if (has2096 != 0) {
        r11 = 0;
        if (*(int*)(self + 112) != 0) {
            const float* po = &lbl_80275298;
            float cur116;
            do {
                cur116 = *(float*)(self + 116);
            } while (0);
            if (cur116 < *po) {
                float one_st = *po;
                float add = cur116 + (dt + dt);
                *(float*)(self + 116) = *fn_0x8022DBB4(&one_st, &add);
            }
        } else {
            *(float*)(self + 116) = zero;
        }

        float out24 = lbl_80275294;
        if (fn_8015C440(self, (float*)(self + 140), &out24) != 0) {
            float val140 = *(float*)(self + 140);
            *(float*)(self + 136) = val140 / out24;
            if (val140 <= lbl_802752A0) {
                float r1 = x_frand__Fff(lbl_802752A4, lbl_802752A8);
                float r2 = x_frand__Fff(lbl_802752A4, lbl_802752A8);
                *(float*)(self + 144) = r1;
                p144[1] = r2;
            }
        }
    }

    if (player != 0) {
        char* p512 = *(char**)((char*)player + 512);
        float curVal = (p512 != 0) ? *(float*)(p512 + 4) : lbl_80275294;
        if (curVal > lbl_80275294) {
            if (f29 > lbl_80275298) {
                if (*(int*)(self + 80) != 0) {
                    *(int*)(self + 80) = 0;
                    *(float*)(self + 84) = lbl_802751F0[0].f00;
                }
            } else {
                if (*(int*)(self + 80) == 0) {
                    *(int*)(self + 80) = 1;
                    *(float*)(self + 84) = lbl_802751F0[1].f00;
                }
                float val84 = *(float*)(self + 84) - dt;
                *(float*)(self + 84) = val84;
                if (val84 <= lbl_80275294) {
                    int next80 = 0;
                    switch (*(int*)(self + 80)) {
                    case 1:
                        next80 = 2;
                        break;
                    case 2:
                        next80 = 3;
                        break;
                    case 3:
                        next80 = 1;
                        break;
                    default:
                        break;
                    }
                    *(int*)(self + 80) = next80;
                    *(float*)(self + 84) = lbl_802751F0[next80].f00;
                }
                float sinVal = x_sin__Ff((*(float*)(self + 84) * lbl_802752AC) / lbl_802751F0[*(int*)(self + 80)].f00);
                *(float*)(self + 88) = lbl_802751F0[*(int*)(self + 80)].f04 * sinVal;
            }

            if (lives != *(int*)(self + 100)) {
                *(float*)(self + 104) = lbl_80275294;
            }

            if (f29 != *(float*)(self + 96) || lives != *(int*)(self + 100)) {
                *(float*)(self + 96) = f29;
                *(int*)(self + 100) = lives;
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
    *(float*)(self + 84) = lbl_802751F0[0].f00;

after_player_check:
    *(float*)(self + 760) += dt;

    int condR11 = 0;
    if (valChanged != 0 || livesChanged != 0 || *(int*)(self + 128) != 0 || has2096 != 0 || *(int*)(self + 132) != 0) {
        condR11 = 1;
    }

    float f13_124 = *(float*)(self + 124);
    float f12_zero = lbl_80275294;
    int state764 = *(int*)(self + 764);
    *(float*)(self + 124) = f13_124 - dt;
    int active = (f13_124 > f12_zero);

    switch (state764) {
    case 0:
        if (condR11 && !active) {
            *(float*)(self + 768) = f12_zero;
            *(int*)(self + 764) = 1;
            *(float*)(self + 760) = f12_zero;
        }
        break;
    case 1:
        if (active) {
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
        if (condR11 && !active) {
            *(float*)(self + 760) = f12_zero;
        } else if (*(float*)(self + 760) >= *(float*)(self + 756) || active) {
            *(int*)(self + 764) = 3;
            *(float*)(self + 768) = lbl_80275298;
            *(float*)(self + 760) = lbl_80275294;
        }
        break;
    case 3:
        if (condR11 && !active) {
            float f0 = *(float*)(self + 768);
            *(int*)(self + 764) = 1;
            *(float*)(self + 760) = f0 * *(float*)(self + 748);
        } else {
            if (*(float*)(self + 760) >= *(float*)(self + 752)) {
                *(float*)(self + 768) = lbl_80275294;
                *(int*)(self + 764) = 0;
                *(float*)(self + 760) = lbl_80275294;
            } else {
                *(float*)(self + 768) = lbl_80275298 - (*(float*)(self + 760) / *(float*)(self + 752));
            }
        }
        break;
    default:
        break;
    }

    if (!condR11) {
        *(int*)(self + 708) = 0;
        *(int*)(self + 720) = 0;
    } else {
        fn_8015BC3C(self, dt);
    }

    *(int*)(self + 112) = has2096;
}
}
