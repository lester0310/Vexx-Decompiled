extern "C" {
extern char lbl_80274310;
extern const float lbl_802754DC;
extern const float lbl_802754E0;
extern const float lbl_802754E4;
extern char lbl_802B2F50;
void __ct__17CInventoryCounterFPCcPCc(void* self, void* arg);
void SetPosition__13CScreenSpriteFff(void* self, float a, float b);

void* __ct__16CFragmentCounterFv(char* self) {
    __ct__17CInventoryCounterFPCcPCc(self, &lbl_80274310);
    float a = lbl_802754DC;
    float b = lbl_802754E0;
    *(float*)(self + 0x5C) = a;
    *(float*)(self + 0x60) = b;
    // Dead reassignment: CSE keeps the field reloads below, post-reload
    // CSE turns them into fmr copies (retail schedule).
    a = b = 0;
    *(void**)(self + 0x4C) = &lbl_802B2F50;
    SetPosition__13CScreenSpriteFff(self, *(float*)(self + 0x5C), *(float*)(self + 0x60));
    *(float*)(self + 0x54) = *(float*)(self + 0x5C);
    *(float*)(self + 0x58) = lbl_802754E4;
    return self;
}
}
