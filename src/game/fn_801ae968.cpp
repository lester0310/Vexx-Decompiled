extern "C" {
extern char lbl_802BA310;
extern const float lbl_80281514;
extern const float lbl_80281518;
extern const float lbl_8028151C;
extern const float lbl_80281520;
extern const float lbl_80281524;
extern const float lbl_80281528;

void* __nw__FUi(unsigned int size);
void fn_801CF80C(void* obj, void* a, void* b, void* c);
void fn_80226014(float* first, float* last, const float& val);

void* fn_801AE968(void* a, void* b, void* c) {
    char* obj = (char*)__nw__FUi(0x5D8);
    fn_801CF80C(obj, a, b, c);
    float v0;
    int zero = 0;
    float* p1 = (float*)(obj + 0x5B4);
    float zeroFloat = lbl_80281518;
    float fillValue = *(const volatile float*)&lbl_8028151C;
    float initialValue = lbl_80281514;

    *(unsigned char*)(obj + 0x3B3) = 1;
    *(int*)(obj + 0x5A4) = zero;
    *(void**)(obj + 0x260) = &lbl_802BA310;
    float* p0 = (float*)(obj + 0x5A8);
    float* p3 = (float*)(obj + 0x5CC);
    *(int*)(obj + 0x580) = zero;
    *(int*)(obj + 0x584) = zero;
    *(unsigned char*)(obj + 0x3B2) = zero;
    *(int*)(obj + 0x588) = zero;
    *(float*)(obj + 0x598) = zeroFloat;
    *(int*)(obj + 0x58C) = zero;
    *(int*)(obj + 0x59C) = zero;
    *(volatile float*)(obj + 0x594) = zeroFloat;
    *(int*)(obj + 0x5A0) = zero;
    *(float*)(obj + 0x590) = initialValue;

    v0 = fillValue;
    float* p2 = (float*)(obj + 0x5C0);
    fn_80226014(p0, p1, v0);
    float v1 = lbl_80281520;
    fn_80226014(p1, p2, v1);
    float v2 = lbl_80281524;
    fn_80226014(p2, p3, v2);
    float v3 = lbl_80281528;
    fn_80226014(p3, (float*)(obj + 0x5D8), v3);
    return obj;
}
}
