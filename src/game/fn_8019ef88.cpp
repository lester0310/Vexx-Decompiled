extern "C" {
extern void* m_EmptyData__Q25x_std6string;
extern char lbl_802B7348;
extern char* _g_JinxedGame;
extern const char lbl_80273C84[];
extern const float lbl_8027D9D4; // 0.0f
extern const float lbl_8027D9D8; // 0.25f
extern const float lbl_8027D9DC; // 2.5f
extern const float lbl_8027D9E0; // 3.0f
extern const float lbl_8027D9E4; // -1.0f

void fn_8019CDCC(void* self, int arg);
void __t8safe_ptr1Z6CActor(void* sp);
int FindHistoryItem__10CHistoriesCFPCcUs(void* hist, const char* name, unsigned short id);
void fn_80043B9C(void* game, int item, int a, int b, int c, int d, int e);
void fn_80226014(float* first, float* last, const float& val);
void fn_80253248(void** first, void** last, void* const& val);

void* fn_8019EF88(char* self) {
    float v0;
    void* v1;
    void* v2;
    volatile char pad[8];
    float* pV0 = &v0;
    void** pV1 = &v1;
    void** pV2 = &v2;

    char* sp = self + 0x3D8;
    fn_8019CDCC(self, 3);

    *(void**)(self + 0x260) = &lbl_802B7348;
    *(void**)(self + 0x390) = m_EmptyData__Q25x_std6string;

    for (int i = 3; i >= 0; i--) {
        __t8safe_ptr1Z6CActor(sp);
        sp += 12;
    }

    float zero = lbl_8027D9D4;
    *(int*)(self + 0x3A8) = 20;
    *(float*)(self + 0x3B0) = lbl_8027D9DC;
    *(float*)(self + 0x3B4) = lbl_8027D9E0;
    *(int*)(self + 0x3A4) = 20;
    *(float*)(self + 0x3AC) = lbl_8027D9D8;
    *(float*)(self + 0x388) = zero;
    *(float*)(self + 0x38C) = zero;
    *(float*)(self + 0x394) = zero;
    *(float*)(self + 0x398) = zero;
    *(int*)(self + 0x39C) = 0;
    *(int*)(self + 0x3A0) = 0;
    *(int*)(self + 0x3C8) = 0;

    const char* name = lbl_80273C84;
    for (unsigned short id = 30; id <= 33; id++) {
        char* game = _g_JinxedGame;
        int item = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)(game + 0xB0), name, id);
        fn_80043B9C(game, item, 0, 0, 0, 1, 0);
    }

    *(float*)(self + 0x3D0) = zero;
    *(int*)(self + 0x3CC) = 0;
    *(int*)(self + 0x3D4) = 0;
    *(int*)(self + 0x408) = 0;

    *pV0 = lbl_8027D9E4;
    fn_80226014((float*)(self + 0x3B8), (float*)(self + 0x3C8), *pV0);

    void** mid = (void**)(self + 0x378);
    *pV1 = 0;
    fn_80253248((void**)(self + 0x360), mid, *pV1);
    *pV2 = 0;
    fn_80253248(mid, (void**)(self + 0x388), *pV2);

    return self;
}
}
