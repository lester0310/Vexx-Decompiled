// Vexx (GJXP51) - Span Area 1: fn_801aa780
// Address: 0x801AA780 - 0x801AA9A8 (size 0x228)
// Symbol: fn_801AA780

extern "C" {
extern void* _g_pMaterialManager;
extern const double lbl_80280B10;
extern const float lbl_80280B18; // 0.5f
extern const float lbl_80280B1C; // 0.0f
extern const float lbl_80280B20; // 23.999f
extern const float lbl_80280AAC[24];

void* fn_800D2ACC(void*);
void* fn_80075208(void*, int, int, int);
void* fn_80075280(void*, int, int);
float x_ceil__Ff(float);

void fn_801AA780(char* self, int a2, int a3, int a4, int a5) {
    void* p = fn_800D2ACC(self);
    if (p == 0) return;

    if (*(int*)fn_800D2ACC(self) != 1) return;

    char* m92 = *(char**)((char*)p + 92);
    char* cur = *(char**)(m92 + 20);
    char* end = *(char**)(m92 + 24);
    if (((end - cur) >> 4) == 0) return;

    char* level = *(char**)(self + 88);
    char* info = *(char**)(level + 420);

    int r27 = *(int*)(cur + 4);

    int r0 = *(int*)(info + 4);
    int r10 = *(int*)(info + 24);
    int r8 = *(int*)(info + 20);
    int r9 = *(int*)(info + 8);
    int r29 = *(int*)info;
    float f12 = *(float*)(info + 16);

    float num = (float)(r9 * (r8 + r0 * r10));
    float den = (float)(r0 * r9 * r29);
    float f30 = (f12 + num) / den;

    char* mat = (char*)fn_80075208(_g_pMaterialManager, r27, 0, 0);

    *(short*)(mat + 20) = 1;
    *(float*)(mat + 32) = lbl_80280B1C;
    *(float*)(mat + 52) = lbl_80280B1C;
    *(float*)(mat + 36) = lbl_80280B1C;
    *(float*)(mat + 48) = f30 + lbl_80280B18;

    float stackTable[24];
    for (int i = 0; i < 24; ++i) {
        stackTable[i] = lbl_80280AAC[i];
    }

    float f31 = f30 * lbl_80280B20;
    float ceilVal = x_ceil__Ff(f31);
    float frac = f31 - ceilVal;

    int idx = (int)ceilVal;
    if (idx > 23) {
        idx = 23;
    }

    int nextIdx = (idx + 1) % 24;
    float v1 = stackTable[idx];
    float v2 = stackTable[nextIdx];
    float finalVal = frac * (v2 - v1) + v1;

    char* matInfo = (char*)fn_80075280(_g_pMaterialManager, r27, 0);
    if (*(short*)(matInfo + 8) > 1) {
        char* sub = *(char**)(matInfo + 12);
        if (sub != 0) {
            *(float*)(sub + 68) = finalVal;
        }
    }
}
}
