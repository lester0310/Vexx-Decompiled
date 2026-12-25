extern "C" {
extern const char lbl_80274340[];
extern const float lbl_802754E8;
extern const float lbl_802754EC;
extern const float lbl_802754F0;
extern void* lbl_802B2EF0;

void __ct__17CInventoryCounterFPCcPCc(void*, const char*);
void SetPosition__13CScreenSpriteFff(void*, float, float);

char* __ct__13CHeartCounterFv(char* self) {
    __ct__17CInventoryCounterFPCcPCc(self, lbl_80274340);

    float a = lbl_802754E8;
    float b = lbl_802754EC;
    *(float*)(self + 0x5C) = a;
    *(float*)(self + 0x60) = b;
    // Dead reassignment: CSE keeps the field reloads below, post-reload
    // CSE turns them into fmr copies (retail schedule).
    a = b = 0;
    *(void**)(self + 0x4C) = &lbl_802B2EF0;
    SetPosition__13CScreenSpriteFff(self, *(float*)(self + 0x5C), *(float*)(self + 0x60));

    *(float*)(self + 0x54) = *(float*)(self + 0x5C);
    *(float*)(self + 0x58) = lbl_802754F0;
    return self;
}
}
