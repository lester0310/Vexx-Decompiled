extern "C" {
extern char* lbl_802A7BFC;
extern char* lbl_802A7C00;

void Begin__9CCreatureFv(void*);
int x_strcmp__FPCcT0(const char*, const char*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
void fn_802256C0(void*);

static inline bool HasPtr(const void* p) { return p != 0; }
static inline char* First(char* list) {
    char* r = 0;
    if (*(int*)(list + 8) != 0) {
        r = *(char**)list;
    }
    return r;
}

void fn_801B2574(char* self) {
    Begin__9CCreatureFv(self);

    char* level = *(char**)(self + 0x58);
    char* iter = First(*(char**)(level + 0xAC));
    char** p = &iter;

    goto test;
    for (;;) {
        if (x_strcmp__FPCcT0(*(const char**)(iter + 0x74), lbl_802A7BFC) == 0) {
            link__t8safe_ptr1Z6CActorP6CActor(self + 0x648, iter);
        } else if (x_strcmp__FPCcT0(*(const char**)(iter + 0x74), lbl_802A7C00) == 0) {
            link__t8safe_ptr1Z6CActorP6CActor(self + 0x654, iter);
        }
        fn_802256C0(p);
test:
        if (!HasPtr(iter)) break;
    }
}
}
