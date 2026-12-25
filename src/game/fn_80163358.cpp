// Vexx (GJXP51) - Span Area 1: __ct__21CSpecialCaseLinkEventFv
// Address: 0x80163358 - 0x801633B4 (size 0x5C)
// Symbol: __ct__21CSpecialCaseLinkEventFv (__ct__21CSpecialCaseLinkEventFv)



extern "C" {
extern void* __vt__21CSpecialCaseLinkEvent;
extern const float lbl_80276A58;
void* __ct__10CLinkEventFv(void*);

void* __ct__21CSpecialCaseLinkEventFv(char* self) {
    __ct__10CLinkEventFv(self);
    *(void**)(self + 0x28) = &__vt__21CSpecialCaseLinkEvent;
    *(int*)(self + 0x2c) = 0;
    *(float*)(self + 0x30) = lbl_80276A58;
    *(float*)(self + 0x34) = lbl_80276A58;
    *(float*)(self + 0x38) = lbl_80276A58;
    *(float*)(self + 0x3c) = lbl_80276A58;
    return self;
}
}
