extern "C" {
extern void* _g_JinxedGame;

extern const float lbl_802757B4; // 0.0f
extern const float lbl_802757B8; // 3.0f
extern const float lbl_802757BC; // 0.02f
extern const float lbl_802757C0; // 0.9f
extern const float lbl_802757C4; // 1.0f
extern const float lbl_802757C8; // 0.58f

void* fn_800438AC(void* game, int, int, int);
int fn_8015664C(void* game);
int fn_80156668(void* game);
void* fn_8015637C(void* game);
unsigned int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void* list);
void fn_80223C08(void* node);
void fn_8015EDB0(void* self, int arg);
void fn_80156708(void* game, int arg);
void fn_8015ECD8(void* self, float dt);
const int& fn_8022F1F8(const int& a, const int& b);
float* fn_0x8022DBB4(float* a, const float* b);

void fn_8015DFD4(char* self, float dt) {
    void* game = _g_JinxedGame;
    void* r26 = fn_800438AC(game, 1, 0, 0);
    if (!r26) {
        return;
    }

    int r23 = fn_8015664C(game);
    int r27 = fn_80156668(game);
    bool r24 = (*(float*)(self + 124) > lbl_802757B4);

    int r30_v = fn_8015664C(game);
    int r3_v = fn_80156668(game);
    bool r25 = (r30_v >= r3_v);

    char* r3_game = (char*)fn_8015637C(game);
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
            char* g3 = (char*)fn_8015637C(game);
            char* g3_4 = *(char**)(g3 + 4);
            *(int*)(g3_4 + 912) = 0;
            fn_80223C08(g3_4 + 912 + 4);
            *(int*)(self + 128) = 0;
        }
    } else {
        *(float*)(self + 136) -= dt;
    }

    if (r28 > 0) {
        fn_8015EDB0(self, r28);
        int cur = fn_8015664C(game);
        fn_80156708(game, cur + r28);
    }

    fn_8015ECD8(self, dt);

    int r30;
    int r10 = *(int*)(self + 144);
    if (r10 > 0) {
        int val = (r10 / 100) - 1;
        int limit = 6;
        r30 = fn_8022F1F8(val, limit);
    } else {
        r30 = -1;
    }

    int r11_val;
    if (r27 > 0) {
        int val = (r27 / 100) - 1;
        int limit = 6;
        r11_val = fn_8022F1F8(val, limit);
    } else {
        r11_val = -1;
    }

    if (r11_val > r30 && r11_val <= 5) {
        for (int r3 = r30 + 1; r3 <= r11_val; ++r3) {
            *(float*)(self + 152 + r3 * 4) = lbl_802757BC;
        }
    }

    *(int*)(self + 140) = r23;
    *(int*)(self + 144) = r27;

    if (!r25) {
        *(float*)(self + 124) = lbl_802757B4;
    } else if (r24) {
        float f0 = *(float*)(self + 124) - dt;
        *(float*)(self + 124) = f0;
        if (f0 <= lbl_802757B4) {
            do {
                f0 += lbl_802757C0;
            } while (f0 <= lbl_802757B4);
            *(float*)(self + 124) = f0;
        }
    } else {
        *(float*)(self + 124) = lbl_802757C0;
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
                *(float*)(self + 108) = lbl_802757B4;
                *(int*)(self + 112) = 1;
                *(float*)(self + 116) = lbl_802757B4;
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
                *(float*)(self + 108) = lbl_802757B4;
                *(int*)(self + 112) = 2;
                *(float*)(self + 116) = lbl_802757C4;
            } else {
                *(float*)(self + 116) = *(float*)(self + 108) / *(float*)(self + 96);
            }
            break;
        case 2:
            if (!r9_gt) {
                *(float*)(self + 108) = lbl_802757B4;
            } else {
                *(float*)(self + 108) = lbl_802757B4;
                *(int*)(self + 112) = 3;
                *(float*)(self + 116) = lbl_802757C4;
            }
            break;
        case 3:
            if (!r9_gt) {
                *(int*)(self + 112) = 1;
                *(float*)(self + 108) = *(float*)(self + 116) * *(float*)(self + 96);
            } else if (*(float*)(self + 108) >= *(float*)(self + 100)) {
                *(float*)(self + 108) = lbl_802757B4;
                *(int*)(self + 112) = 0;
                *(float*)(self + 116) = lbl_802757B4;
            } else {
                float f13_div = *(float*)(self + 108) / *(float*)(self + 100);
                *(float*)(self + 116) = lbl_802757C4 - f13_div;
            }
            break;
        default:
            break;
    }

    float* cur = (float*)(self + 152);
    float* end = (float*)(self + 176);
    while (cur != end) {
        if (*cur < lbl_802757C4) {
            float add = *cur + (dt / lbl_802757C8);
            float limit = lbl_802757C4;
            float* clamped = fn_0x8022DBB4(&add, &limit);
            *cur = *clamped;
        }
        cur++;
    }
}
}
