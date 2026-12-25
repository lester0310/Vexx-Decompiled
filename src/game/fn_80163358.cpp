// Vexx (GJXP51) - Span Area 1: fn_80163358
// Address: 0x80163358 - 0x801633B4 (size 0x5C)
// Symbol: fn_80163358 (fn_80163358)



extern "C" {
extern void* lbl_802B3D70;
extern const float lbl_80276A58;
void* __ct__10CLinkEventFv(void*);

void* fn_80163358(char* self) {
    __ct__10CLinkEventFv(self);
    *(void**)(self + 0x28) = &lbl_802B3D70;
    *(int*)(self + 0x2c) = 0;
    *(float*)(self + 0x30) = lbl_80276A58;
    *(float*)(self + 0x34) = lbl_80276A58;
    *(float*)(self + 0x38) = lbl_80276A58;
    *(float*)(self + 0x3c) = lbl_80276A58;
    return self;
}
}
