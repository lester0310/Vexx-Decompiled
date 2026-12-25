// Vexx (GJXP51) - Span Area 1: text_iterator_render
// Address: 0x801A0F64 - 0x801A1028 (size 0xC4)
// Symbol: fn_801A0F64

extern "C" {
extern int lbl_802A7B90;
extern void* lbl_8031FDE0[];
extern const char* ButtonGraphics__13ResourceNames[];
void* __nw__FUi(unsigned int);
void* __ct__13CScreenSpriteFi(void*, int);

static inline void VCall20(void* obj, int arg1, const char* str) {
    char* vtable = *(char**)((char*)obj + 0x4C);
    short offset = *(short*)(vtable + 0x20);
    typedef void (*Func)(void*, int, const char*);
    Func func = *(Func*)(vtable + 0x24);
    func((char*)obj + offset, arg1, str);
}

void fn_801A0F64(void) {
    if (lbl_802A7B90 != 0) return;
    for (int i = 0; i < 11; i++) {
        void* mem = __nw__FUi(0x50);
        void* obj = __ct__13CScreenSpriteFi(mem, 1);
        lbl_8031FDE0[i] = obj;
        *(int*)((char*)obj + 0x14) = 4;
        VCall20(lbl_8031FDE0[i], 0, ButtonGraphics__13ResourceNames[i]);
        *(int*)((char*)lbl_8031FDE0[i] + 0x40) = 0;
        *(int*)((char*)lbl_8031FDE0[i] + 0x40) = 1;
        *(int*)((char*)lbl_8031FDE0[i] + 0x10) = 0;
    }
    lbl_802A7B90 = 1;
}
}
