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
    *(void**)(obj + 0x260) = &lbl_802BA310;
    *(unsigned char*)(obj + 0x3B3) = 1;
    *(unsigned char*)(obj + 0x3B2) = 0;
    *(int*)(obj + 0x580) = 0;
    *(int*)(obj + 0x584) = 0;
    *(int*)(obj + 0x588) = 0;
    *(int*)(obj + 0x58C) = 0;
    *(float*)(obj + 0x590) = lbl_80281514;
    float f18 = lbl_80281518;
    *(float*)(obj + 0x594) = f18;
    *(float*)(obj + 0x598) = f18;
    *(int*)(obj + 0x59C) = 0;
    *(int*)(obj + 0x5A0) = 0;
    *(int*)(obj + 0x5A4) = 0;

    float* p0 = (float*)(obj + 0x5A8);
    float* p1 = (float*)(obj + 0x5B4);
    float* p2 = (float*)(obj + 0x5C0);
    float* p3 = (float*)(obj + 0x5CC);

    float v0 = lbl_8028151C;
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
