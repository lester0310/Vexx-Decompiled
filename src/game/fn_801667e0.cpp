extern "C" {
extern void* _g_JinxedGame;
extern const float lbl_80276FE0;
extern const float lbl_80276FE4;
extern const float lbl_80276FE8;
extern const float lbl_80276FEC;

float fn_800D55A0(void* actor, void* pos);
int fn_8015664C(void* game);
int fn_80156668(void* game);
void fn_80156708(void* game, int val);
int fn_80156684(void* game);
void fn_801566B0(void* game, int val);

void fn_801667E0(char* self, float dt) {
    volatile char pad[4];
    void* game = _g_JinxedGame;
    float zero = lbl_80276FE0;
    *(float*)(self + 4) -= dt;
    if (*(float*)(self + 8) > zero) {
        *(float*)(self + 8) -= dt;
        if (*(float*)(self + 8) <= zero ||
            fn_800D55A0(*(void**)(self + 0x3C), *(char**)(self + 0x3C) + 0x3834) > lbl_80276FE4) {
            *(int*)(*(char**)(self + 0x3C) + 0x3840) = 0;
        }
    }

    if (fn_8015664C(game) > fn_80156668(game)) {
        fn_80156708(game, fn_80156668(game));
    }

    if (fn_80156684(game) != 0) {
        int count = fn_8015664C(game);
        float acc = *(float*)self + dt * lbl_80276FE8;
        *(float*)self = acc;
        float step = lbl_80276FEC;
        if (acc >= step) {
            do {
                acc -= step;
                count--;
            } while (acc >= step);
            *(float*)self = acc;
        }
        if (count <= 0) {
            fn_80156708(game, 0);
            fn_801566B0(game, 0);
            *(int*)(*(char**)(self + 0x3C) + 0x3840) = 0;
        } else {
            fn_80156708(game, count);
        }
    }
}
}
