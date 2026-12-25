
struct Sub {
    int val;
};
struct Obj {
    char pad[0x144];
    Sub* sub;
};

extern "C" {
int IsFlinching__13CPlayerObjectFv(Obj*);
int IsPlayerStunned__Q28MiniGame16CMiniGameRefereeCFP6CActor(void* dummy, Obj* obj) {
    int ret = 0;
    int c = IsFlinching__13CPlayerObjectFv(obj);
    Sub* s2 = (Sub*)c;
    if (c) {
        ret = 1;
    } else {
        Sub* s = obj->sub;
        int v = 0;
        int v2;
        int v3;
        int b = (s == 0);
        s2 = s;
        if (!b) v = s2->val;
        if (v == 0x66) goto yes;
        v2 = 0;
        if (!b) v2 = s2->val;
        if (v2 == 0x67) goto yes;
        v3 = 0;
        s2 = (Sub*)v2;
        if (!b) v3 = s->val;
        s2 = (Sub*)v;
        if (v3 == 0x68) {
        yes:
            ret = 1;
        }
    }
    return ret;
}
}
