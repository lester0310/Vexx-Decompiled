extern "C" {
void* fn_80197AB0(void*);
void fn_80177D00(void*);
void fn_801AC468(void*);

void fn_80177E28(char* self) {
    void* temp = fn_80197AB0(self);
    char* sub = *(char**)(self + 0x144);
    void* res = temp;
    int arg = 0x1a;
    int v = 0;
    bool is_null = (sub == 0);
    if (!is_null) v = *(int*)sub;
    if (v == 0x34) goto is_34;
    {
        char* s = sub;
        int v2 = 0;
        if (!is_null) v2 = *(int*)s;
        if (v2 != 0x35) goto not_35;
    }
is_34:
    fn_80177D00(self);
    goto done;

not_35:
    {
        int v3 = 0;
        if (!is_null) v3 = *(int*)sub;
        if (v3 == 0x3f) arg = 0xd7;
        char* vtbl = *(char**)(self + 0x260);
        short off = *(short*)(vtbl + 0x260);
        typedef void (*VFunc)(void*, int);
        VFunc fn = *(VFunc*)(vtbl + 0x264);
        fn(self + off, arg);
    }

done:
    fn_801AC468(res);
}
}

