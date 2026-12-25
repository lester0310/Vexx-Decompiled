extern "C" {
extern const float lbl_8027A1A8;
extern const float lbl_8027A1AC;

void ReduceVelocity__13CPlayerObjectFf(char* self);
void Fall__13CPlayerObjectFi(char* self, int arg);

static inline int ReadMode(const int* m, int isNull) {
    int v = 0;
    if (!isNull)
        v = *m;
    return v;
}

void PunchAttackAdvance__13CPlayerObjectFR6CActorf(char* self) {
    ReduceVelocity__13CPlayerObjectFf(self);

    if (*(int*)(self + 0x84C) == 0) {
        Fall__13CPlayerObjectFi(self, 1);
        return;
    }

    int* pMode = *(int**)(self + 0x144);
    int m = 0;
    int* pUse = pMode;
    int isNull = (pMode == 0);
    if (!isNull)
        m = *pUse;
    if (m == 57 || ReadMode(pUse, isNull) == 58 || ReadMode(pUse, isNull) == 59) {
        do {
        } while (0);
        int* pM = *(int**)(self + 0x144);
        int* pT = pM;
        float thresh = lbl_8027A1A8;
        int m2 = (pM != 0) ? *pM : 0;
        if (m2 == 58)
            goto mode58;
        if (m2 <= 58)
            goto mode57;
        if (m2 == 59)
            goto mode59;
    mode57 : {
        float t = *(float*)(self + 0x348) + thresh;
        thresh = t;
    }
        goto modeDone;
    mode58 : {
        float t = *(float*)(self + 0x34C) + thresh;
        thresh = t;
    }
        goto modeDone;
    mode59:
        thresh = *(float*)(self + 0x350);
    modeDone:;

        float time = (pT != 0) ? *(float*)((char*)pT + 16) : lbl_8027A1AC;
        if (time > thresh) {
            float zero = lbl_8027A1AC;
            int atRest = 0;
            if (*(float*)(self + 0x5A4) == zero) {
                atRest = (*(float*)(self + 0x5A8) == zero);
            }
            if (atRest == 0) {
                typedef void (*VFn)(void*, int);
                char* vtbl = *(char**)(self + 0x260);
                ((VFn)*(void**)(vtbl + 0x264))(self + *(short*)(vtbl + 0x260), 5);
                return;
            }
        }
    }

    if (*(int*)(self + 0xA34) != 0) {
        typedef void (*VFn)(void*, int);
        char* vtbl = *(char**)(self + 0x260);
        ((VFn)*(void**)(vtbl + 0x264))(self + *(short*)(vtbl + 0x260), 1);
    }
}
}
