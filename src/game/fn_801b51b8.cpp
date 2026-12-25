// Vexx (GJXP51) - Span Area 1: fn_801b51b8
// Address: 0x801B51B8 - 0x801B5234 (size 0x7C)
// Symbol: EnterKnockoutMode__Q26Bosses6CSumo1Fv (EnterKnockoutMode__Q26Bosses6CSumo1Fv)

extern "C" {
void* __rf__17safe_ptrCFv(void*);
extern unsigned int SCREEN_FADE1_CAUSE_NAME_2874;

void EnterKnockoutMode__Q26Bosses6CSumo1Fv(void* self) {
    char* target = (char*)__rf__17safe_ptrCFv((char*)self + 0x654);
    *(unsigned int*)(target + 0x21C) &= ~8;

    char* vtable1 = *(char**)((char*)self + 0x260);
    short offset1 = *(short*)(vtable1 + 0x6B8);
    typedef void (*Fn1)(void*);
    Fn1 fn1 = *(Fn1*)(vtable1 + 0x6BC);
    fn1((char*)self + offset1);

    char* vtable2 = *(char**)((char*)self + 0x260);
    short offset2 = *(short*)(vtable2 + 0x68);
    typedef void (*Fn2)(void*, int, void*, unsigned int);
    Fn2 fn2 = *(Fn2*)(vtable2 + 0x6C);
    fn2((char*)self + offset2, 6, self, SCREEN_FADE1_CAUSE_NAME_2874);
}
}
