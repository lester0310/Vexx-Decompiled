// Vexx (GJXP51): fn_80167640
// Address: 0x80167640 - 0x80167840 (size 0x200)
// Player-object constructor (allocated 0x3890 by fn_8019319c; Initialize__13CPlayerObjectFv is
// likely CPlayerObject::Initialize). CActor base, then member subobjects in
// address order; trivial-ctor arrays give the empty bdnz loops.
// Needs -mps-float (one saved FPR, 8 unused frame bytes), a .rodata split
// 0x80279E2C-0x80279E38 (0.0f, 9999999.0f, 50.0f — owned exclusively by this
// unit), and sym_fixups entry Initialize__10CGeneratorFv -> CGenerator::Initialize.
// Body stores are written so each value's last use comes first in retail
// order (sched1 prefers register-killing stores).

typedef unsigned int fn_80167640_size_t;
inline void* operator new(fn_80167640_size_t, void* p) { return p; }

struct Alloc { Alloc() {} };

extern "C" {
extern void* __vt__13CPlayerObject;
extern char* m_EmptyData__Q25x_std6string;

void __ct__6CActorFPCcPCcPCc_800BA2D4(void*, const char*, const char*, const char*);
void fn_80251558(void*);
void fn_80251878(void*);
void __t8safe_ptr1Z6CActor(void*);
void __ct__20CRecentPlayerAttacksFv(void*);
void fn_8019A480(void*);
void Initialize__10CGeneratorFv(void*, const Alloc&);
void __ct__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FRCQ25x_std19allocator_P6CActor_(void*, const Alloc&);
void __Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void*, const Alloc&);
void fn_8016673C(void*);
void __ct__16CInterestManagerFv(void*);
void fn_80251670(void*);
void Initialize__13CPlayerObjectFv(void*);
void fn_800D2B60(void*, float, float, float);
}

struct Base {
    char pad0[52];
    int m_flags;          // 52
    char pad1[608 - 56];
    void* vt;             // 608
    char pad2[656 - 612];
    Base(const char* a, const char* b, const char* c) {
        __ct__6CActorFPCcPCcPCc_800BA2D4(this, a, b, c);
        vt = &__vt__13CPlayerObject;
    }
};

struct M80251558 { char pad[1328 - 656]; M80251558() { fn_80251558(this); } };
struct M80251878 { char pad[1400 - 1328]; M80251878() { fn_80251878(this); } };
struct SafePtr { int p[3]; SafePtr() { __t8safe_ptr1Z6CActor(this); } };
struct Triv { int x; Triv() {} };
struct M80167074 { char pad[32]; M80167074() { __ct__20CRecentPlayerAttacksFv(this); } };
struct M8019A480 { char pad[56]; M8019A480() { fn_8019A480(this); } };
struct XString { char* d; XString() : d(m_EmptyData__Q25x_std6string) {} };
struct Gen {
    char pad0[24];
    int m_18;
    char pad1[12];
    float m_28;
    char pad2[8];
    Gen() { Initialize__10CGeneratorFv(this, Alloc()); }
};
struct M80225974 { char pad[44]; M80225974() { __ct__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FRCQ25x_std19allocator_P6CActor_(this, Alloc()); } };
struct List { char pad[32]; List() { __Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(this, Alloc()); } };
struct F2840 { int a; int b; float c; float d; F2840() { b = 0; c = 0.0f; d = 0.0f; } };
struct F2856 { int a; float b; float c; F2856() : a(0), b(0.0f), c(9999999.0f) {} };
struct F2868 { float x, y, z; F2868() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct M8016673C { char pad[3816 - 3488]; M8016673C() { fn_8016673C(this); } };
struct M8020F000 {
    char pad0[92];
    int m_5c;             // 3924
    float m_60;           // 3928
    int pad1;
    int m_68;             // 3936
    char pad2[4];
    M8020F000() { __ct__16CInterestManagerFv(this); }
};
struct M80251670 { char pad[16]; M80251670() { fn_80251670(this); } };

struct CThing : Base {
    M80251558 m_290;      // 656
    M80251878 m_530;      // 1328
    SafePtr m_578;        // 1400
    int pad_584[4];
    float m_594;          // 1428
    int pad_598;
    float m_59c;          // 1436
    float m_5a0;          // 1440
    float m_5a4;          // 1444
    float m_5a8;          // 1448
    Triv m_a30[30];       // 1452
    char pad_620[1992 - 1572];
    M80167074 m_7c8;      // 1992
    M8019A480 m_7e8;      // 2024
    XString m_820;        // 2080
    char pad_824[2116 - 2084];
    float m_844;          // 2116
    float m_848;          // 2120
    int m_84c;            // 2124
    int pad_850;
    int m_854;            // 2132
    char pad_858[2148 - 2136];
    SafePtr m_864;        // 2148
    Triv m_a5[5];         // 2160
    char pad_884[2636 - 2180];
    Gen m_a4c;            // 2636
    M80225974 m_a80;      // 2688
    Triv m_a3[3];         // 2732
    char pad_ab8[2756 - 2744];
    List m_ac4;           // 2756
    SafePtr m_ae4;        // 2788
    char pad_af0[2840 - 2800];
    F2840 m_b18;          // 2840
    F2856 m_b28;          // 2856
    F2868 m_b34;          // 2868
    char pad_b40[2884 - 2880];
    SafePtr m_b44;        // 2884
    char pad_b50[3472 - 2896];
    SafePtr m_d90;        // 3472
    char pad_d9c[3488 - 3484];
    M8016673C m_da0;      // 3488
    Triv m_a4[4];         // 3816
    M8020F000 m_ef8;      // 3832
    M80251670 m_f68;      // 3944
    Triv m_a1[2];         // 3960
    char pad_f80[14336 - 3968];
    float m_3800;         // 14336
    char pad_3804[14420 - 14340];
    float m_3854;         // 14420
    char pad_3858[14480 - 14424];

    CThing(const char* a, const char* b, const char* c);
};

inline CThing::CThing(const char* a, const char* b, const char* c) : Base(a, b, c) {
    Initialize__13CPlayerObjectFv(this);
    float y = 50.0f;
    m_594 = 0.0f;
    m_59c = 0.0f;
    m_5a0 = 0.0f;
    fn_800D2B60(this, 0.0f, y, 0.0f);
    m_5a4 = 0.0f;
    m_5a8 = 0.0f;
    m_848 = 0.0f;
    m_3854 = 0.0f;
    m_844 = 0.0f;
    m_84c = 0;
    m_854 = 0;
    m_ef8.m_68 = 2;
    m_a4c.m_28 = 0.0f;
    m_3800 = 0.0f;
    m_ef8.m_5c = 0;
    m_a4c.m_18 = 2;
    m_ef8.m_60 = 0.0f;
    m_flags |= 8;
}

extern "C" CThing* fn_80167640(void* self, const char* a, const char* b, const char* c) {
    return ::new (self) CThing(a, b, c);
}
