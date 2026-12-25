// Vexx (GJXP51) - Span Area 1: fn_801b4e40
// Address: 0x801B4E40 - 0x801B4ED4 (size 0x94)
// Symbol: EnterPunchMode__Q26Bosses6CSumo1Fv (EnterPunchMode__Q26Bosses6CSumo1Fv)

extern "C" {
extern const float lbl_80281F04;
extern const float lbl_80281F08;

void* __cl__Ct8safe_ptr1Z6CActor(void*);
void Set__Q210CGeneralAi7CTargetFRC7vector3(void*, void*);
void fn_801D3518(void*, int);

void EnterPunchMode__Q26Bosses6CSumo1Fv(char* self) {
    char* dest = self + 1368;
    *(float*)(self + 900) = lbl_80281F04;

    void* p = __cl__Ct8safe_ptr1Z6CActor(self + 1408);
    Set__Q210CGeneralAi7CTargetFRC7vector3(dest, (char*)p + 72);
    fn_801D3518(self + 1340, 0);
    fn_801D3518(self + 1312, 0);

    *(float*)(self + 1644) = lbl_80281F08;

    int* q = *(int**)(self + 324);
    bool flag = q != 0;
    if (flag) {
        *(int*)((char*)q + 36) = 1;
    }
}
}
