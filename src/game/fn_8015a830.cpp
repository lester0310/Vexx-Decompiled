// NONMATCHING: 196/192 instructions (-16 bytes)
// BLOCKER: frame-size
// NOTES: ## fn_8015a830 — BLOCKED (closed class 3)

extern "C" {
extern char lbl_802A79F0;
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(void*, void*);

void fn_8015A830(void* self, float arg) {
    char* s = (char*)self;
    void* p = __opP6CActor__Ct8safe_ptr1Z6CActor(s + 616);
    void* cast = 0;

    if (p != 0) {
        char* vt = *(char**)((char*)p + 608);
        short adj = *(short*)(vt + 8);
        typedef void* (*TypeFn)(void*);
        TypeFn getType = *(TypeFn*)(vt + 12);
        void* ti = getType((char*)p + adj);

        int ok = 0;
        if (ti == (void*)&lbl_802A79F0) {
            ok = 1;
        } else if (ti != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
                       (void*)&lbl_802A79F0, *(void**)ti)) {
            ok = 1;
        }
        cast = ok ? p : 0;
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
