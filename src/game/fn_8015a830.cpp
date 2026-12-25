extern "C" {
extern char m_dynamic_cast_info__8CGameHUD;
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(void*, void*);

void Update__9CHudProxyFf(void* self, float arg) {
    char* s = (char*)self;
    void* p = __opP6CActor__Ct8safe_ptr1Z6CActor(s + 616);
    void* cast;

    if (p != 0) {
        char* vt = *(char**)((char*)p + 608);
        short adj = *(short*)(vt + 8);
        typedef void* (*TypeFn)(void*);
        TypeFn getType = *(TypeFn*)(vt + 12);
        void* ti = getType((char*)p + adj);

        const void* targetType = &m_dynamic_cast_info__8CGameHUD;
        int isType = (targetType == ti) ||
            (ti != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
                (void*)targetType, *(void**)ti) != 0);
        if (isType == 0) {
            cast = 0;
        } else {
            cast = p;
        }
    } else {
        cast = 0;
    }

    if (cast != 0) {
        char* vt = *(char**)((char*)cast + 608);
        short adj = *(short*)(vt + 16);
        typedef void (*CallFn)(void*, float);
        CallFn fn = *(CallFn*)(vt + 20);
        fn((char*)cast + adj, arg);
    }
}
}