// NONMATCHING: 31/35 instructions (size 124/140)
// BLOCKER: Closed class 6 (retail subfic/adde bool idiom + extra mr)

extern "C" {
int fn_80178218(void*);

int fn_80196A84(char* self) {
    if (fn_80178218(self) != 0) {
        return 1;
    }
    int* sub = *(int**)(self + 0x144);
    int b1 = (sub == 0);
    int v1 = 0;
    if (!b1) {
        v1 = *sub;
    }
    if (v1 == 0x3f) {
        return 1;
    }
    int v2 = 0;
    if (!b1) {
        v2 = *sub;
    }
    if (v2 == 0x40) {
        return 1;
    }
    return 0;
}
}
