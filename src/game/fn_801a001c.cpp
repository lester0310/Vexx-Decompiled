// Vexx (GJXP51) - Span Area 1: fn_801a001c
// Address: 0x801A001C - 0x801A00AC (size 0x90)
// Symbol: fn_801A001C (fn_801A001C)

extern "C" {
extern void* lbl_802B7348;
extern void* m_EmptyData__Q25x_std6string;
void Delete__Q25x_std6stringFv(void*);
void destroy_safe_actor_pointer(void*, int) __asm__("_._t8safe_ptr1Z6CActor");
void fn_8019E768(void*, int);

void fn_801A001C(char* self, int flag) {
    *(void**)(self + 0x260) = &lbl_802B7348;

    register char* start asm("r0") = self + 0x3D8;
    if (start != 0) {
        char* cur = self + 0x408;
        if (start != cur) {
            char* base = start;
            do {
                cur -= 12;
                destroy_safe_actor_pointer(cur, 0);
            } while (base != cur);
        }
    }

    void* str = *(void**)(self + 0x390);
    void* empty = m_EmptyData__Q25x_std6string;
    char* str_obj = self + 0x390;
    if (str != empty) {
        Delete__Q25x_std6stringFv(str_obj);
    }

    fn_8019E768(self, flag);
}
}
