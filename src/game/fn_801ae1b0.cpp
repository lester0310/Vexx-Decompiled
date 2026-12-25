extern "C" {
extern const float lbl_8028131C;
void HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(void* self, void* a1, void* a2, float* out);

static inline bool HasPtr(const void* p) {
    return p != 0;
}

static inline int ReadMode(const int* m, int isNull) {
    int v = 0;
    if (!isNull)
        v = *m;
    return v;
}

void HandleAttackFromPlayer__Q26Bosses6CMummyFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(char* self, void* a1, void* a2, float* out) {
    int* pMode = *(int**)(self + 0x144);
    int isNull = (pMode == 0);

    if (ReadMode(pMode, isNull) == 12 ||
        (ReadMode(pMode, isNull) == 8 && *(int*)(self + 0x58C) <= 1)) {
        if (*(int*)(self + 0x598) == 0) {
            float z = lbl_8028131C;
            *out = z;
            *(float*)(self + 0x3A8) = z;
            *(unsigned char*)(self + 0x3AC) = 1;
        }
        *(int*)(self + 0x598) = (*(int*)(self + 0x598) == 0);
        char* mode = *(char**)(self + 0x144);
        if (HasPtr(mode)) {
            *(int*)(mode + 0x24) = 0;
        }
        typedef void (*VFn)(void*, int);
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 8);
    } else {
        *out = lbl_8028131C;
    }

    HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(self, a1, a2, out);
}
}
