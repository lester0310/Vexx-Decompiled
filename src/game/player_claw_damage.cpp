extern "C" {
extern void* _g_JinxedGame;
extern const float lbl_8027BEC4;

int fn_8015664C(void* game);
int fn_80156668(void* game);
int fn_80178218(void* self);

static inline int IsSpecialMode(char* self) {
    int ret = 0;
    if (fn_80178218(self) != 0) {
        ret = 1;
    } else {
        int* m = *(int**)(self + 0x144);
        int either = 0;
        int v1 = 0;
        int isNull = (m == 0);
        int* m2 = m;
        if (!isNull)
            v1 = *m2;
        if (v1 == 63) {
            either = 1;
        } else {
            int v2 = 0;
            if (!isNull)
                v2 = *m;
            if (v2 == 64)
                either = 1;
        }
        if (either != 0)
            ret = 1;
    }
    return ret;
}

int fn_80180470(char* self) {
    int ret = 0;
    int a = fn_8015664C(_g_JinxedGame);
    if (a >= fn_80156668(_g_JinxedGame)) {
        float* p512 = *(float**)(self + 0x200);
        int dead = (p512 == 0 || p512[1] <= lbl_8027BEC4);
        if (dead == 0) {
            if (IsSpecialMode(self) == 0) {
                int state = *(int*)(self + 0x8AC);
                if (state != 2 && state != 1) {
                    ret = 1;
                }
            }
        }
    }
    return ret;
}
}
