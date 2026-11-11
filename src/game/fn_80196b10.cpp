// Vexx (GJXP51) - Span Area 1: fn_80196b10
// Address: 0x80196B10 - 0x80196B8C (size 0x7C)
// Symbol: fn_80196B10 (fn_80196B10)

struct Sub {
    int pad;
    int val;
};

extern "C" {
int fn_801782D8(void*);

int fn_80196B10(void* self) {
    int ret = 0;
    if (fn_801782D8(self) != 0) {
        ret = 1;
    } else {
        Sub* s = *(Sub**)((char*)self + 0x144);
        int v = 0;
        int b = (s == 0);
        Sub* s2 = s;
        if (!b) v = s2->val;
        if (v == 0x3F) {
            ret = 1;
        } else {
            int v2 = 0;
            if (!b) v2 = s->val;
            if (v2 == 0x40) {
                ret = 1;
            }
        }
    }
    return ret;
}
}
