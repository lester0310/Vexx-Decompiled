extern "C" {
extern void* _g_JinxedGame;
extern const float lbl_8027BEC4;

int VexxPowerLevel__11CJinxedGameCFv(void* game);
int VexxPowerLimit__11CJinxedGameCFv(void* game);
int fn_80178218(void* self);

static inline int IsSpecialMode(char* self) {
    int ret = 0;
    int c = fn_80178218(self);
    int* m2 = (int*)c;
    if (c != 0) {
        ret = 1;
    } else {
        int* m = *(int**)(self + 0x144);
        int either = 0;
        m2 = m;
        int v1 = 0;
        int isNull = (m == 0);
        if (!isNull)
            v1 = *m2;
        int v2;
        if (v1 == 63 || ((v2 = 0), (m2 = (int*)v2), (!isNull ? (v2 = *m) : 0), (m2 = (int*)v1), v2 == 64))
            either = 1;
        if (either != 0)
            ret = 1;
    }
    return ret;
}

int fn_80180470(char* self) {
    int ret = 0;
    int a = VexxPowerLevel__11CJinxedGameCFv(_g_JinxedGame);
    if (a >= VexxPowerLimit__11CJinxedGameCFv(_g_JinxedGame)) {
        float* p512 = *(float**)(self + 0x200);
        int dead = (p512 == 0 || p512[1] <= lbl_8027BEC4);
        if (dead == 0) {
            if (IsSpecialMode(self) == 0) {
                int state = *(int*)(self + 0x8AC);
                if (state != 2) {
                    if (state != 1) {
                        ret = 1;
                    }
                }
            }
        }
    }
    return ret;
}
}
