// Vexx (GJXP51) - Span Area 1: fn_801b4c34
// Address: 0x801B4C34 - 0x801B4CC0 (size 0x8C)
// Symbol: SelectKnockoutAnim__Q26Bosses6CSumo1Fi (SelectKnockoutAnim__Q26Bosses6CSumo1Fi)

extern "C" {
void SelectKnockoutAnim__Q26Bosses6CSumo1Fi(void* self, int arg) {
    switch (arg) {
    case 0: {
        char* vtable = *(char**)((char*)self + 0x260);
        short offset = *(short*)(vtable + 0x260);
        typedef void (*Callback)(void*, int);
        Callback cb = *(Callback*)(vtable + 0x264);
        cb((char*)self + offset, 0x1D);
        break;
    }
    case 1: {
        char* vtable = *(char**)((char*)self + 0x260);
        short offset = *(short*)(vtable + 0x260);
        typedef void (*Callback)(void*, int);
        Callback cb = *(Callback*)(vtable + 0x264);
        cb((char*)self + offset, 0x1E);
        break;
    }
    case 2: {
        char* vtable = *(char**)((char*)self + 0x260);
        short offset = *(short*)(vtable + 0x260);
        typedef void (*Callback)(void*, int);
        Callback cb = *(Callback*)(vtable + 0x264);
        cb((char*)self + offset, 0x17);
        break;
    }
    }
}
}
