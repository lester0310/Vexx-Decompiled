
extern "C" {
extern const char lbl_802742DC[];
extern const float lbl_802754D0;
extern const float lbl_802754D4;
extern const float lbl_802754D8;
extern void* lbl_802B2FB0;

void* fn_8015C578(void* self, const char* name);
void fn_80130264(void* self, float a, float b);

void* fn_8015CE34(char* self) {
    fn_8015C578(self, lbl_802742DC);
    float a = lbl_802754D0;
    float b = lbl_802754D4;
    *(float*)(self + 0x5c) = a;
    *(float*)(self + 0x60) = b;
    *(void**)(self + 0x4c) = &lbl_802B2FB0;
    fn_80130264(self, a, b);
    *(float*)(self + 0x54) = *(float*)(self + 0x5c);
    *(float*)(self + 0x58) = lbl_802754D8;
    return self;
}
}
