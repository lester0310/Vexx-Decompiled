// Vexx (GJXP51)
extern "C" {
extern const float lbl_80281F2C;
extern const char __vt__Q26Bosses6CSumo2[];

void* __nw__FUi(unsigned int);
void __ct__Q26Bosses5CSumoFPCcPCcPCc(void*, void*, void*, void*);

void* Make__Q26Bosses6CSumo2FPCcPCcPCc(void* a, void* b, void* c) {
    char* p = (char*)__nw__FUi(1632);
    __ct__Q26Bosses5CSumoFPCcPCcPCc(p, a, b, c);
    *(const void**)(p + 0x260) = __vt__Q26Bosses6CSumo2;
    *(float*)(p + 0x650) = lbl_80281F2C;
    *(float*)(p + 0x654) = lbl_80281F2C;
    *(float*)(p + 0x658) = lbl_80281F2C;
    return p;
}
}
