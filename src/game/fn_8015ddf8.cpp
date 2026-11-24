extern "C" {
extern char* _g_Game;
extern char lbl_802B33D0;
extern const char lbl_80274454[];
extern const char lbl_80274488[];
extern const char lbl_80275790[];
extern const float lbl_80275794; // 0.0f
extern const float lbl_80275798; // 0.01f
extern const float lbl_8027579C; // 0.9f
extern const float lbl_802757A0; // -0.1f
extern const float lbl_802757A4; // 0.1f
extern const float lbl_802757A8; // 0.2f
extern const float lbl_802757AC; // 1.0f
extern const float lbl_802757B0; // 3.0f

void fn_8012FF64(void* obj, int arg);
void fn_80226014(float* first, float* last, const float& val);
void fn_80130168(void* obj, int idx, const char* name);
void* __nw__FUi(unsigned int size);
void fn_80130264(void* obj, float a, float b);
float fn_800B2A1C(void* mgr, const char* name);

void* fn_8015DDF8(char* self, const char* name1, const char* name2) {
    fn_8012FF64(self, 1);
    *(void**)(self + 0xCC) = 0;
    *(void**)(self + 0x4C) = &lbl_802B33D0;

    float zero = lbl_80275794;
    *(float*)(self + 0x7C) = zero;

    float fillVal = lbl_80275798;
    volatile char pad[8];
    fn_80226014((float*)(self + 0x98), (float*)(self + 0xB0), fillVal);

    *(int*)(self + 0x14) = 4;
    if (name1 == 0)
        name1 = lbl_80274454;
    fn_80130168(self, 0, name1);
    *(int*)(self + 0x10) = 0;

    if (name2 == 0)
        name2 = lbl_80274488;

    char* sub = (char*)__nw__FUi(80);
    fn_8012FF64(sub, 1);

    char* oldSub = *(char**)(self + 0xCC);
    if (oldSub != 0) {
        typedef void (*DtorFn)(void*, int);
        char* vt = *(char**)(oldSub + 0x4C);
        ((DtorFn)*(void**)(vt + 0x0C))(oldSub + *(short*)(vt + 0x08), 3);
    }

    *(char**)(self + 0xCC) = sub;
    *(int*)(sub + 0x14) = 5;

    {
        typedef void (*VFn3)(void*, int, const char*);
        char* s = *(char**)(self + 0xCC);
        char* vt = *(char**)(s + 0x4C);
        ((VFn3)*(void**)(vt + 0x24))(s + *(short*)(vt + 0x20), 0, name2);
    }

    *(int*)(*(char**)(self + 0xCC) + 0x10) = 0;

    float f9 = lbl_8027579C;
    float f1 = lbl_802757A4;
    *(float*)(self + 0x5C) = f1;
    *(float*)(self + 0x58) = f9;
    *(float*)(self + 0x6C) = zero;
    *(float*)(self + 0x74) = zero;
    *(float*)(self + 0x78) = zero;
    *(float*)(self + 0x54) = lbl_802757A0;
    *(float*)(self + 0x60) = lbl_802757A8;
    *(float*)(self + 0x64) = lbl_802757AC;
    *(float*)(self + 0x68) = lbl_802757B0;
    *(int*)(self + 0x70) = 1;
    *(float*)(self + 0x50) = f9;
    fn_80130264(self, f9, f1);

    char* pA4 = *(char**)(_g_Game + 0xA4);
    char* p04 = *(char**)(pA4 + 4);
    *(float*)(self + 0x94) = fn_800B2A1C(*(void**)(p04 + 4), lbl_80275790);

    *(int*)(self + 0x84) = 0;
    *(float*)(self + 0x88) = zero;
    *(int*)(self + 0x90) = 0;
    *(int*)(self + 0x8C) = 0;
    *(int*)(self + 0xC8) = 0;
    *(int*)(self + 0x80) = 0;
    return self;
}
}
