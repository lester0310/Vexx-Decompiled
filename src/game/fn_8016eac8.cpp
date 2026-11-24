extern "C" {
extern const float lbl_8027A1A8;
extern const float lbl_8027A1AC;

void fn_8016A064(char* self);
void fn_8017A820(char* self, int arg);

static inline int ReadMode(const int* m, int isNull) {
    int v = 0;
    if (!isNull)
        v = *m;
    return v;
}

void fn_8016EAC8(char* self) {
    fn_8016A064(self);

    if (*(int*)(self + 0x84C) == 0) {
        fn_8017A820(self, 1);
        return;
    }

    int* pMode = *(int**)(self + 0x144);
    int isNull = (pMode == 0);

    int m = ReadMode(pMode, isNull);
    if (m == 57 || ReadMode(pMode, isNull) == 58 || ReadMode(pMode, isNull) == 59) {
        float thresh = lbl_8027A1A8;
        int m2 = pMode != 0 ? *pMode : 0;
        if (m2 == 58) {
            thresh += *(float*)(self + 0x34C);
        } else if (m2 > 58) {
            if (m2 == 59) {
                thresh = *(float*)(self + 0x350);
            }
        } else {
            thresh += *(float*)(self + 0x348);
        }

        float time = (pMode != 0) ? *(float*)((char*)pMode + 16) : lbl_8027A1AC;
        if (time > thresh) {
            float zero = lbl_8027A1AC;
            int notAtRest = 0;
            if (*(float*)(self + 0x5A4) == zero) {
                notAtRest = (*(float*)(self + 0x5A8) != zero);
            }
            if (!notAtRest) {
                typedef void (*VFn)(void*, int);
                char* vtbl = *(char**)(self + 0x260);
                short offset = *(short*)(vtbl + 0x260);
                VFn fn = *(VFn*)(vtbl + 0x264);
                fn(self + offset, 5);
                return;
            }
        }
    }

    if (*(int*)(self + 0xA34) != 0) {
        typedef void (*VFn)(void*, int);
        char* vtbl = *(char**)(self + 0x260);
        short offset = *(short*)(vtbl + 0x260);
        VFn fn = *(VFn*)(vtbl + 0x264);
        fn(self + offset, 1);
    }
}
}
