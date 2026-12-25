struct Sub {
    int val;
};

struct Obj {
    char pad[0x144];
    Sub* sub;
};

extern "C" {
int IsFlinching__13CPlayerObjectFv(Obj* obj) {
    Sub* s = obj->sub;
    int v = 0;
    int ret = 0;
    int b = (s == 0);
    if (!b) v = s->val;
    if (v == 0x69) goto yes;
    int v2;
    v2 = 0;
    if (!b) v2 = s->val;
    if (v2 == 0x6a) {
    yes:
        ret = 1;
    }
    return ret;
}
}
