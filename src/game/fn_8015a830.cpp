extern "C" {
extern char lbl_802A79F0;
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(void*, void*);

void fn_8015A830(void* self, float arg) {
    volatile int stack_pad[2];
    char* s = (char*)self;
    void* p = __opP6CActor__Ct8safe_ptr1Z6CActor(s + 616);
    void* cast;

    if (p != 0) {
        char* vt = *(char**)((char*)p + 608);
        short adj = *(short*)(vt + 8);
        typedef void* (*TypeFn)(void*);
        TypeFn getType = *(TypeFn*)(vt + 12);
        void* ti = getType((char*)p + adj);

        const void* targetType = &lbl_802A79F0;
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