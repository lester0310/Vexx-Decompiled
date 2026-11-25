struct Sub {
    int pad;
    int val;
};

extern "C" {
extern const float lbl_8027A648; // 0.0f
extern const float lbl_8027A64C; // 0.1f

int fn_80251790(void* p, int arg);

static inline void CallV(char* self, int arg) {
    typedef void (*VFn)(void*, int);
    char* vt = *(char**)(self + 0x260);
    ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), arg);
}

static inline bool CheckGroup1(Sub* s) {
    int b = (s == 0);
    int v;
    v = 0;
    if (!b) v = s->val;
    if (v == 28) return true;
    v = 0;
    if (!b) v = s->val;
    if (v == 29) return true;
    v = 0;
    if (!b) v = s->val;
    if (v == 37) return true;
    v = 0;
    if (!b) v = s->val;
    if (v == 85) return true;
    v = 0;
    if (!b) v = s->val;
    if (v == 98) return true;
    v = 0;
    if (!b) v = s->val;
    if (v == 10) return true;
    v = 0;
    if (!b) v = s->val;
    if (v == 82) return true;
    v = 0;
    if (!b) v = s->val;
    if (v == 83) return true;
    v = 0;
    if (!b) v = s->val;
    if (v == 61) return true;
    v = 0;
    if (!b) v = s->val;
    if (v == 191) return true;
    return false;
}

static inline bool CheckGroup2(Sub* s) {
    int b = (s == 0);
    int v;
    v = 0;
    if (!b) v = s->val;
    if (v == 91) return true;
    v = 0;
    if (!b) v = s->val;
    if (v == 56) return true;
    v = 0;
    if (!b) v = s->val;
    if (v == 79) return true;
    v = 0;
    if (!b) v = s->val;
    if (v == 81) return true;
    return false;
}

int fn_8017A524(char* self) {
    char* phys = *(char**)(self + 0x144);
    float speed = (phys != 0) ? *(float*)(phys + 0x10) : lbl_8027A648;
    if (speed >= lbl_8027A64C)
        return 0;

    Sub* s = *(Sub**)(self + 0x144);
    if (CheckGroup1(s))
        return 0;

    if (CheckGroup2(s))
        return 0;

    int r3 = 0;
    if (*(int*)(self + 0x8AC) != 2)
        r3 = fn_80251790(self + 0x530, 7);

    if (r3 != 0) {
        CallV(self, 37);
        return 1;
    }

    if (*(int*)(self + 0xD30) != 0) {
        CallV(self, 10);
        return 1;
    }

    if (*(int*)(self + 0x3844) != 0) {
        CallV(self, 31);
        return 1;
    }

    if (*(float*)(self + 0x844) < *(float*)(self + 0x2D4) && *(int*)(self + 0x8AC) != 2) {
        CallV(self, 29);
        return 1;
    }

    CallV(self, 28);
    return 1;
}
}
