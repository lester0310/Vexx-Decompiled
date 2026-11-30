extern "C" {
extern const float lbl_8027C138;
extern const float lbl_8027C13C;
extern const float lbl_8027C140;

int fn_80178218(void* self);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);

static inline int IsSpecialMode(char* self) {
    int ret = 0;
    int c = fn_80178218(self);
    int* m2 = (int*)c;
    if (c != 0) {
        ret = 1;
    } else {
        int* m = *(int**)(self + 0x144);
        int v1 = 0;
        m2 = m;
        int either = 0;
        int isNull = (m == 0);
        if (!isNull)
            v1 = *m2;
        if (v1 == 63) {
            either = 1;
        } else {
            int v2 = 0;
            m2 = (int*)v2;
            if (!isNull)
                v2 = *m;
            m2 = (int*)v1;
            if (v2 == 64)
                either = 1;
        }
        if (either != 0)
            ret = 1;
    }
    return ret;
}

void fn_8018338C(char* self, float arg) {
    if (IsSpecialMode(self) != 0) {
        if (arg <= lbl_8027C138) {
            *(float*)(self + 0x830) = lbl_8027C13C;
        } else {
            *(float*)(self + 0x830) = arg;
        }
        float tmp[3];
        tmp[0] = lbl_8027C140;
        float v = max__H1Zf_5x_stdRCX01T1_RCX01(*(float*)(self + 0x828), tmp[0]);
        *(float*)(self + 0x828) = v;
        float limit = *(float*)(self + 0x830);
        if (v < limit) {
            do {
                v += v;
            } while (v < limit);
            *(float*)(self + 0x828) = v;
        }
    }
}
}
