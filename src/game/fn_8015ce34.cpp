extern "C" {
extern const char lbl_802742DC[];
extern const float lbl_802754D0;
extern const float lbl_802754D4;
extern const float lbl_802754D8;
extern void* lbl_802B2FB0;

void* __ct__17CInventoryCounterFPCcPCc(void* self, const char* name);
void SetPosition__13CScreenSpriteFff(void* self, float a, float b);

void* __ct__13CShardCounterFv(char* self) {
    __ct__17CInventoryCounterFPCcPCc(self, lbl_802742DC);
    float a = lbl_802754D0;
    float b = lbl_802754D4;
    *(float*)(self + 0x5c) = a;
    *(float*)(self + 0x60) = b;
    // Dead reassignment: CSE keeps the field reloads below, post-reload
    // CSE turns them into fmr copies (retail schedule).
    a = b = 0;
    *(void**)(self + 0x4c) = &lbl_802B2FB0;
    SetPosition__13CScreenSpriteFff(self, *(float*)(self + 0x5c), *(float*)(self + 0x60));
    *(float*)(self + 0x54) = *(float*)(self + 0x5c);
    *(float*)(self + 0x58) = lbl_802754D8;
    return self;
}
}
