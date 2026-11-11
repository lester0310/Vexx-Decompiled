
struct Sub {
    int val;
};
struct Obj {
    char pad[0x144];
    Sub* sub;
};

extern "C" {
int fn_80196720(Obj*);
int fn_8019ED20(void* dummy, Obj* obj) {
    int ret = 0;
    if (fn_80196720(obj)) {
        ret = 1;
    } else {
        Sub* s = obj->sub;
        int v = 0;
        int v2;
        int v3;
        int b = (s == 0);
        Sub* s2 = s;
        if (!b) v = s2->val;
        if (v == 0x66) goto yes;
        v2 = 0;
        if (!b) v2 = s2->val;
        if (v2 == 0x67) goto yes;
        v3 = 0;
        if (!b) v3 = s->val;
        if (v3 == 0x68) {
        yes:
            ret = 1;
        }
    }
    return ret;
}
}
