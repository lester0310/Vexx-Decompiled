extern "C" {
extern void* _g_JinxedGame;

extern const float lbl_802757B4; // 0.0f
extern const float lbl_802757B8; // 3.0f
extern const float lbl_802757BC; // 0.02f
extern const float lbl_802757C0; // 0.9f
extern const float lbl_802757C4; // 1.0f
extern const float lbl_802757C8; // 0.58f

void* TopmostLevel__5CGameCFUiii(void* game, int, int, int);
int VexxPowerLevel__11CJinxedGameCFv(void* game);
int VexxPowerLimit__11CJinxedGameCFv(void* game);
void* GameHistory__11CJinxedGameCFv(void* game);
unsigned int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void* list);
void fn_80223C08(void* list, void* node);
void fn_8015EDB0(void* self, int arg);
void SetVexxPowerLevel__11CJinxedGameFi(void* game, int arg);
void fn_8015ECD8(void* self, float dt);
const int& fn_8022F1F8(const int& a, const int& b);
float* fn_0x8022DBB4(float* a, const float* b);

void Update__9CPowerBarFf(char* self, float dt) {
    struct { int v1, l1, v2, l2; float add, lim; int pad[6]; } fr;
    void* game = _g_JinxedGame;
    void* r26 = TopmostLevel__5CGameCFUiii(game, 1, 0, 0);
    if (!r26) {
        return;
    }

    int r23 = VexxPowerLevel__11CJinxedGameCFv(game);
    int r27 = VexxPowerLimit__11CJinxedGameCFv(game);
    bool r24 = (*(float*)(self + 124) > lbl_802757B4);

    int r30_v = VexxPowerLevel__11CJinxedGameCFv(game);
    int r3_v = VexxPowerLimit__11CJinxedGameCFv(game);
    bool r25 = (r30_v >= r3_v);

    char* r3_game = (char*)GameHistory__11CJinxedGameCFv(game);
    char* r9 = *(char**)(r3_game + 4);
    int r11 = *(int*)(self + 128);
    int r0 = *(int*)(r9 + 912);
    int r28 = r0 - r11;
    *(int*)(self + 128) = r0;

    if (r0 > 0) {
        if (r11 <= 0) {
            *(int*)(self + 132) = 0;
        }
        *(float*)(self + 136) = lbl_802757B8;
        unsigned int sz = size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor((char*)r26 + 920);
        if (sz == 0) {
            char* lst = *(char**)((char*)GameHistory__11CJinxedGameCFv(game) + 4) + 912;
            *(int*)lst = 0;
            fn_80223C08(lst, *(void**)(lst + 4));
            *(int*)(self + 128) = 0;
        }
    } else {
        *(float*)(self + 136) -= dt;
    }

    if (r28 > 0) {
        fn_8015EDB0(self, r28);
        int cur = VexxPowerLevel__11CJinxedGameCFv(game);
        SetVexxPowerLevel__11CJinxedGameFi(game, cur + r28);
    }

    fn_8015ECD8(self, dt);

    int r30;
    int r10 = *(int*)(self + 144);
    if (r10 > 0) {
        fr.v1 = (r10 / 100) - 1;
        fr.l1 = 6;
        r30 = fn_8022F1F8(fr.v1, fr.l1);
    } else {
        r30 = -1;
    }

    int r11_val;
    if (r27 > 0) {
        fr.v2 = (r27 / 100) - 1;
        fr.l2 = 6;
        r11_val = fn_8022F1F8(fr.v2, fr.l2);
    } else {
        r11_val = -1;
    }

    float* arr = (float*)(self + 152);
    if (r11_val > r30 && r11_val <= 5) {
        for (int r3 = r30 + 1; r3 <= r11_val; ++r3) {
            arr[r3] = lbl_802757BC;
        }
    }

    *(int*)(self + 140) = r23;
    *(int*)(self + 144) = r27;

    if (!r25) {
        *(float*)(self + 124) = lbl_802757B4;
    } else if (!r24) {
        *(float*)(self + 124) = lbl_802757C0;
    } else {
        float f0 = *(float*)(self + 124) - dt;
        *(float*)(self + 124) = f0;
        if (f0 <= lbl_802757B4) {
            do {
                f0 += lbl_802757C0;
            } while (f0 <= lbl_802757B4);
            *(float*)(self + 124) = f0;
        }
    }

    float f0_120 = *(float*)(self + 120);
    float f13_108 = *(float*)(self + 108);
    *(float*)(self + 120) = f0_120 - dt;
    *(float*)(self + 108) = f13_108 + dt;
    bool r9_gt = (f0_120 > lbl_802757B4);

    int mode = *(int*)(self + 112);
    switch (mode) {
        case 0:
            if (!r9_gt) {
                *(float*)(self + 116) = lbl_802757B4;
                *(int*)(self + 112) = 1;
                *(float*)(self + 108) = lbl_802757B4;
            }
            break;
        case 1:
            if (r9_gt) {
                float f12 = *(float*)(self + 116);
                float f0_sub = lbl_802757C4 - f12;
                *(int*)(self + 112) = 3;
                *(float*)(self + 116) = f0_sub;
                *(float*)(self + 108) = f0_sub * *(float*)(self + 100);
            } else if (*(float*)(self + 108) >= *(float*)(self + 96)) {
                *(int*)(self + 112) = 2;
                *(float*)(self + 116) = lbl_802757C4;
                *(float*)(self + 108) = lbl_802757B4;
            } else {
                *(float*)(self + 116) = *(float*)(self + 108) / *(float*)(self + 96);
            }
            break;
        case 2:
            if (!r9_gt) {
                *(float*)(self + 108) = lbl_802757B4;
            } else {
                *(int*)(self + 112) = 3;
                *(float*)(self + 116) = lbl_802757C4;
                *(float*)(self + 108) = lbl_802757B4;
            }
            break;
        case 3:
            if (!r9_gt) {
                *(int*)(self + 112) = 1;
                *(float*)(self + 108) = *(float*)(self + 116) * *(float*)(self + 96);
            } else if (*(float*)(self + 108) >= *(float*)(self + 100)) {
                *(float*)(self + 116) = lbl_802757B4;
                *(int*)(self + 112) = 0;
                *(float*)(self + 108) = lbl_802757B4;
            } else {
                float f13_div = *(float*)(self + 108) / *(float*)(self + 100);
                *(float*)(self + 116) = lbl_802757C4 - f13_div;
            }
            break;
        default:
            break;
    }

    float* cur = arr;
    float* end = (float*)(self + 176);
    while (cur != end) {
        if (*cur < lbl_802757C4) {
            fr.add = *cur + (dt / lbl_802757C8);
            fr.lim = lbl_802757C4;
            float* clamped = fn_0x8022DBB4(&fr.add, &fr.lim);
            *cur = *clamped;
        }
        cur++;
    }
}
}
