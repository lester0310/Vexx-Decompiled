// Vexx (GJXP51) - Span Area 1: fn_801a2c04
// Address: 0x801A2C04 - 0x801A2C84 (size 0x80)
// Symbol: fn_801A2C04 (fn_801A2C04)

extern "C" {
extern int lbl_802A7B90;
extern void* lbl_8031FDE0[];

void fn_801A2C04(void) {
    if (lbl_802A7B90 != 0) {
        char** cur = (char**)lbl_8031FDE0;
        char** end = (char**)((char*)cur + 0x28);
        do {
            void* obj = *cur++;
            if (obj != 0) {
                char* vtable = *(char**)((char*)obj + 0x4C);
                short offset = *(short*)(vtable + 8);
                typedef void (*Callback)(void*, int);
                Callback cb = *(Callback*)(vtable + 0xC);
                cb((char*)obj + offset, 3);
            }
        } while ((int)cur <= (int)end);
        int zero = 0;
        lbl_802A7B90 = zero;
    }
}
}
