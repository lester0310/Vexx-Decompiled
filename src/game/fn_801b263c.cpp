struct Mode {
    int id;
};

extern "C" {
extern const float lbl_80281C64;
extern const float lbl_80281C68;
float fn_801D3288(void*);
void fn_801B18CC(void*);

static inline int GetId(Mode* m, int isNull) {
    if (!isNull) return m->id;
    return 0;
}

void fn_801B263C(char* self) {
    Mode* m = *(Mode**)(self + 0x144);
    int isNull = (m == 0);
    if (GetId(m, isNull) == 26) return;
    int b = 0;
    Mode* m2 = m;
    if (m2 != 0) b = m2->id;
    if (b == 27) return;
    b = 0;
    if (m2 != 0) b = m2->id;
    if (b == 28) return;
    if (GetId(m, isNull) == 24) {
        char* sub = self + 0x5E4;
        float val = *(float*)(sub + 0xC);
        val = (val < lbl_80281C64) ? fn_801D3288(sub) : val;
        if (val < lbl_80281C68)
            *(int*)(self + 0x634) = 1;
    } else {
        fn_801B18CC(self);
    }
}
}
