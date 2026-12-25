// Vexx (GJXP51) - Span Area 1: fn_801b5304
// Address: 0x801B5304 - 0x801B5380 (size 0x7C)
// Symbol: EnterKnockout2Mode__Q26Bosses6CSumo1Fv (EnterKnockout2Mode__Q26Bosses6CSumo1Fv)

extern "C" {
void* __rf__17safe_ptrCFv(void*);
extern unsigned int SCREEN_FADE2_CAUSE_NAME_2906;

void EnterKnockout2Mode__Q26Bosses6CSumo1Fv(void* self) {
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
    fn2((char*)self + offset2, 6, self, SCREEN_FADE2_CAUSE_NAME_2906);
}
}
