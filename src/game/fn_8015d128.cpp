// NONMATCHING: 77/79 instructions (+8 bytes)
// BLOCKER: constant-pool
// NOTES: int-to-float magic relocates to local .rodata; retail lbl_80275578

// Vexx (GJXP51) - Span Area 1: fn_8015d128
// Address: 0x8015D128 - 0x8015D264 (size 0x13C)
// Symbol: fn_8015D128 (fn_8015D128)
// BLOCKED: named constant pool (int->float magic references local .rodata, not lbl_80275578)

extern "C" {
extern char lbl_802B3070[];
extern char lbl_802742A8[];
extern const float lbl_80275568;
extern const float lbl_8027556C;
extern const float lbl_80275570;

void fn_8012FF64(void* self, int arg);
void fn_80130270(void* self, float a, float b);
int fn_80130168(void* self, int arg, const char* name);

void* fn_8015D128(void* self, const char* name) {
    char* p = static_cast<char*>(self);

    fn_8012FF64(self, 1);
    *(void**)(p + 0x4C) = lbl_802B3070;

    if (name == 0 || name[0] == 0) {
        name = lbl_802742A8;
    }

    float* v = reinterpret_cast<float*>(p + 0x5C);
    *(int*)(p + 0x14) = 0;
    float c0 = lbl_80275568;
    fn_80130270(self, c0, c0);

    float c1 = lbl_8027556C;
    float c2 = lbl_80275570;
    *(int*)(p + 0x50) = 3;
    *(float*)(p + 0x54) = c1;
    *(float*)(p + 0x58) = c2;
    v[1] = c1;
    v[0] = c1;

    if (fn_80130168(self, 0, name) != 0) {
        *(int*)(p + 0x10) = 0;
        int* q = *(int**)(p + 4);
        int flag = 0;
        if (q[0] != -1) {
            flag = 1;
        }
        int x = 1;
        int y = 1;
        if (flag) {
            x = q[1];
            y = q[2];
        }
        v[0] = static_cast<float>(x);
        v[1] = static_cast<float>(y);
    }

    return self;
}
}
