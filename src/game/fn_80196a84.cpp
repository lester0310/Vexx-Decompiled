// NONMATCHING: retail-sized 35 instructions; two local values receive swapped registers.
struct Sub {
    int pad;
    int val;
};

extern "C" {
int fn_80178218(void*);

int fn_80196A84(void* self) {
    int ret = 0;
    int c = fn_80178218(self);
    Sub* s2 = (Sub*)c;
    if (c != 0) {
        ret = 1;
    } else {
        Sub* s = *(Sub**)((char*)self + 0x144);
        int v = 0; int either=0;
        int b = (s == 0);
        s2 = s;
        if (!b) v = s2->pad;
        if (v == 0x3F) {
            either = 1;
        } else {
            int v2 = 0;
            s2 = (Sub*)v2;
            if (!b) v2 = s->pad;
            s2 = (Sub*)v;
            if (v2 == 0x40) {
                either = 1;
            }
        }
        if(either) ret=1;
    }
    return ret;
}
}
