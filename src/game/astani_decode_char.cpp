extern "C" {
extern const float lbl_80275080; // 0.0f
extern const float lbl_80275084; // 1.0f

char* fn_800F07F0(void*);
int compare__Q25x_std6stringCFPCc(const void*, const char*);
void* __as__Q25x_std6stringFPCc(void*, const char*);
void fn_800D6AB4(void*, float);
void fn_800F02DC(void*);

void fn_80159E28(char* self) {
    char* str29 = self + 0x340;
    const char* r30 = fn_800F07F0(self);

    bool b = compare__Q25x_std6stringCFPCc(str29, r30) != 0;
    if (b) {
        __as__Q25x_std6stringFPCc(str29, r30);
        *(float*)(self + 0x348) = lbl_80275080;
    }

    float f0 = *(float*)(self + 0x348);
    float f1 = lbl_80275084;
    if (f0 < f1) {
        *(int*)(self + 0x2f8) = *(int*)(self + 0x344);
        fn_800D6AB4(self, f1 - f0);

        char* vtab = *(char**)(self + 0x260);
        short offset = *(short*)(vtab + 0x378);
        void (*fn)(void*) = *(void (**)(void*))(vtab + 0x37c);
        fn(self + offset);

        fn_800F02DC(self);
    }

    const float* pf0 = &lbl_80275080;
    float current = *(float*)(self + 0x348);
    if (current > *pf0) {
        *(int*)(self + 0x2f8) = 0;
        fn_800D6AB4(self, current);

        char* vtab = *(char**)(self + 0x260);
        short offset = *(short*)(vtab + 0x378);
        void (*fn)(void*) = *(void (**)(void*))(vtab + 0x37c);
        fn(self + offset);

        fn_800F02DC(self);
    }
}
}
