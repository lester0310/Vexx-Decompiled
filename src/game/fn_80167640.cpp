// Vexx (GJXP51) - Span Area 1: fn_80167640
// Address: 0x80167640 - 0x80167840 (size 0x200)
// Symbol: fn_80167640

struct Trivial30 {
    int x;
    inline Trivial30() {}
};

extern "C" {
extern void* lbl_802B4220;
extern void* m_EmptyData__Q25x_std6string;
extern const float lbl_80279E2C; // 0.0f
extern const float lbl_80279E30;
extern const float lbl_80279E34;

void __ct__6CActorFPCcPCcPCc_800BA2D4(void*, const char*, const char*, const char*);
void fn_80251558(void*);
void fn_80251878(void*);
void __t8safe_ptr1Z6CActor(void*);
void fn_80167074(void*);
void fn_8019A480(void*);
void Initialize__10CGeneratorFv(void*, void*);
void fn_80225974(void*, void*);
void __Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void*, void*);
char* fn_8016673C(char*);
void fn_8020F000(void*);
void fn_80251670(void*);
void fn_80182988(void*);
void fn_800D2B60(void*, float, float, float);

void fn_80167640(char* self, const char* name) {
    char alloc1;
    char alloc2;
    char alloc3;

    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, 0, 0);
    *(void**)(self + 608) = &lbl_802B4220;

    fn_80251558(self + 656);
    fn_80251878(self + 1328);
    __t8safe_ptr1Z6CActor(self + 1400);

    for (int i = 0; i < 30; ++i) {
        // inline empty ctor
    }

    fn_80167074(self + 1992);
    fn_8019A480(self + 2024);

    *(void**)(self + 2080) = m_EmptyData__Q25x_std6string;
    __t8safe_ptr1Z6CActor(self + 2148);

    for (int i = 0; i < 5; ++i) {
        // inline empty ctor
    }

    Initialize__10CGeneratorFv(self + 2636, &alloc1);
    fn_80225974(self + 2688, &alloc2);

    for (int i = 0; i < 3; ++i) {
        // inline empty ctor
    }

    __Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(self + 2756, &alloc3);
    __t8safe_ptr1Z6CActor(self + 2788);

    *(int*)(self + 2840 + 4) = 0;
    *(float*)(self + 2840 + 12) = lbl_80279E2C;
    *(float*)(self + 2840 + 8) = lbl_80279E2C;

    *(int*)(self + 2856) = 0;
    *(float*)(self + 2856 + 4) = lbl_80279E2C;
    *(float*)(self + 2856 + 8) = lbl_80279E30;

    *(float*)(self + 2868) = lbl_80279E2C;
    *(float*)(self + 2868 + 8) = lbl_80279E2C;
    *(float*)(self + 2868 + 4) = lbl_80279E2C;

    __t8safe_ptr1Z6CActor(self + 2884);
    __t8safe_ptr1Z6CActor(self + 3472);
    fn_8016673C(self + 3488);

    for (int i = 0; i < 4; ++i) {
        // inline empty ctor
    }

    fn_8020F000(self + 3832);
    fn_80251670(self + 3944);

    for (int i = 1; i > 0; --i) {
        // inline empty ctor
    }

    fn_80182988(self);

    float f0 = lbl_80279E2C;
    *(float*)(self + 1428) = f0;
    *(float*)(self + 1436) = f0;
    *(float*)(self + 1440) = f0;
    fn_800D2B60(self, f0, lbl_80279E34, f0);

    *(int*)(self + 3924) = 0;
    *(int*)(self + 52) |= 8;
    *(int*)(self + 2660) = 2;
    *(float*)(self + 3928) = f0;
    *(float*)(self + 1444) = f0;
    *(float*)(self + 1448) = f0;
    *(float*)(self + 2120) = f0;
    *(float*)(self + 14420) = f0;
    *(float*)(self + 2116) = f0;
    *(int*)(self + 2124) = 0;
    *(int*)(self + 2132) = 0;
    *(int*)(self + 3936) = 2;
    *(float*)(self + 2676) = f0;
    *(float*)(self + 14336) = f0;
}
}
