// MATCHING: 94/94 instructions (376 bytes)
// 0x801683AC: initialize target tracking and orientation matrix context

extern "C" {
extern float lbl_802A7A84;       // NON-const -> hoists r27 & emits insn 57 lfs f27, 0(r27)
extern float lbl_802A7AC8;
extern float lbl_802A7ACC;
extern float lbl_802A7AD0;
extern float lbl_802A7AD4;
extern const float lbl_80279ED0;

void* x_memset__FPvii(void*, int, int);
void* __nw__FUi(unsigned int);
float x_cos__Ff(float);
void* fn_801E94B4(void*, void*, float, float, int, float, int, float, int, float);

// 0x801683AC
void fn_801683AC(void* player, void* targetContext)
{
    int stack_pad[10];
    (void)stack_pad;
    char* p = static_cast<char*>(player);
    x_memset__FPvii(p + 0x9B4, 0, 12);

    void* mem1 = __nw__FUi(88);
    float k = lbl_80279ED0;
    float a0 = lbl_802A7A84;
    float c1 = x_cos__Ff(lbl_802A7AC8 * k);
    float c2 = x_cos__Ff(lbl_802A7ACC * k);
    float c3 = x_cos__Ff(lbl_802A7AD0 * k);
    float c4 = x_cos__Ff(lbl_802A7AD4 * k);
    void* res1 = fn_801E94B4(
        mem1, targetContext, a0, c1, 7, c2, 1, c3, 4, c4);
    *reinterpret_cast<void**>(p + 0x9B4) = res1;

    void* mem2 = __nw__FUi(88);
    float a1 = lbl_802A7A84;
    float d1 = x_cos__Ff(lbl_802A7AC8 * k);
    float d2 = x_cos__Ff(lbl_802A7ACC * k);
    float d3 = x_cos__Ff(lbl_802A7AD0 * k);
    float d4 = x_cos__Ff(lbl_802A7AD4 * k);
    void* res2 = fn_801E94B4(
        mem2, targetContext, a1, d1, 7, d2, 1, d3, 4, d4);
    *reinterpret_cast<void**>(p + 0x9B8) = res2;
}
}
