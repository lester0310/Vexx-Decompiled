// Vexx (GJXP51) - Span 9: fog_debug_fonts_spatial_trees_suite
// Address: 0x801236B8 - 0x8013890C (size 0x15254, 86,612 bytes)
// Functions: 350 functions

namespace Rendering {
class CBufferedLineSegmentVertexes {
public:
    void Render();
};
}

class CActorInstanceValues {
public:
    void __ct();
    void SetValue();
    void ResetValues();
};

class CCompiledTextPart {
public:
    void Get();
};

class CDefraggingMemoryManager {
public:
    void FindBestFit();
};

class CEmitSimple {
public:
    void Render();
};

class CFonts {
public:
    void __ct();
};

class CMaterialList {
public:
    void __ct();
};

class CPerformance {
public:
    void CreateByParsing();
};

class CPortal {
public:
    // Retail symbol CPortal::GetAttachedActor is defined below as
    // platform_portal_get_attached_actor and renamed by tools/symfix.py.
};

class CRenderCounter {
public:
    // Retail symbol CRenderCounter::operatorplusequal is defined below as
    // platform_render_counter_plus_equal and renamed by tools/symfix.py.
};

class x_bitmap {
public:
    void SetupBitmap();
};

// Cross-unit helper stubs called by the wrappers below. They are defined (as
// blr stubs) in other units; declaring them here with the signatures the call
// sites need lets the fog unit reference them. Link resolves them across TUs.
// safe_remove_particle_references is renamed to the retail symbol
// CParticle::RemoveParticleReferences by tools/symfix.py (the literal :: name
// is not a valid C identifier).
extern "C" {
void safe_remove_particle_references(void*);
void fn_80247DC0(void*, void*, void*);
void fn_80247F00(void*, void*);
void fn_80248F2C(void*, void*);
void fn_80248E4C(void*, void*);
void fn_0x802215B8(void*, void*);
void fn_800A48FC(void*, void*);
}

// Minimal CParticle view for fn_8012BAF8: RemoveParticleReferences is defined
// in scene_effects_swoosh_runtime_suite as CParticle::RemoveParticleReferences;
// the safe_ name is renamed to the retail symbol by tools/symfix.py. The
// [0x48] field holds a pointer whose [+0x4440] word is the particle array.
class CParticle {
public:
    void* pad00;
    void* pad04;
    void* pad08;
    void* pad0C;
    void* pad10;
    void* pad14;
    void* pad18;
    void* pad1C;
    void* pad20;
    void* pad24;
    void* pad28;
    void* pad2C;
    void* pad30;
    void* pad34;
    void* pad38;
    void* pad3C;
    void* pad40;
    void* pad44;
    void* ptr48;              // 0x48: pointer read by fn_8012BAF8
    void* array0;             // 0x50
    char pad54[4368];         // 0x50..0x110F
    void* particleArray;      // 0x1110 placeholder (accessed via raw offset)
};

extern "C" {
// 0x801236B8 (1024 bytes): fn_801236B8 — (int, int) signature for the wrapper
// call sites below; body still a stub (Tier E).
void fn_801236B8(int, int) {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80123AB8 (44 bytes): fn_80123AB8 — wrapper: fn_801236B8(1, 0xFFFF). The
// unsigned 0xFFFF constant materializes as li r4,0 + ori r4,r4,0xffff (retail).
void fn_80123AB8() {
    fn_801236B8(1, 0xFFFF);
}
}

extern "C" {
// 0x80123AE4 (44 bytes): fn_80123AE4 — wrapper: fn_801236B8(0, 0xFFFF).
void fn_80123AE4() {
    fn_801236B8(0, 0xFFFF);
}
}

extern "C" {
// 0x80123B10 (256 bytes): fn_80123B10
void fn_80123B10() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80123C10 (884 bytes): fn_80123C10 — (int, int) signature for the wrapper
// call sites below; body still a stub (Tier E).
void fn_80123C10(int, int) {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80123F84 (28 bytes): fn_80123F84
void fn_80123F84(void* self) {
    volatile int* f = (volatile int*)self;
    f[4] = 0;
    f[0] = 0;
    f[1] = 0;
    f[2] = 0;
    f[3] = 0;
}
}

extern "C" {
// 0x80123FA0 (32 bytes): fn_80123FA0
void fn_80123FA0(void* self) {
    volatile int* field0 = (volatile int*)self;
    field0[5] = 0;
    field0[0] = 0;
    field0[1] = 0;
    field0[2] = 0;
    field0[3] = 0;
    field0[4] = 0;
}
}

extern "C" {
extern void* lbl_802A64C0[];

// 0x80123FC0 (76 bytes): fn_80123FC0 — type setter: for an index in [0, 7]
// that differs from the current value (self[2]), store the new index and point
// self[0] at the matching lbl_802A64C0 table entry; returns 1 on change.
int fn_80123FC0(void* self) {
    unsigned int idx = ((unsigned int*)self)[1];
    int result = 0;
    if (idx <= 7u) {
        result = 1;
        if (idx == ((unsigned int*)self)[2]) {
            result = 0;
        }
        if (result != 0) {
            ((unsigned int*)self)[2] = idx;
            ((void**)self)[0] = lbl_802A64C0[idx];
        }
    }
    return result;
}
}

extern "C" {
// 0x8012400C (44 bytes): fn_8012400C — wrapper: fn_80123C10(1, 0xFFFF).
void fn_8012400C() {
    fn_80123C10(1, 0xFFFF);
}
}

extern "C" {
extern void* fn_8012ECAC(void*);
extern char lbl_8030AABC[];
extern char lbl_8030AAD0[];
extern char lbl_8030AAE4[];
extern char lbl_8030AAF8[];
extern char lbl_8030AB0C[];
extern char lbl_8030AB20[];
extern char lbl_8030AB34[];

// 0x80124038 (136 bytes): fn_80124038 — reset seven 20-byte fog buffers
// (each zeroed by fn_8012ECAC, five ints), gated on a2 == 0xFFFF and
// a1 != 0. The 0xFFFF constant materializes as li+ori (unsigned 16-bit
// lever); the two nested guards both branch to the shared exit, matching
// retail's cmpw/bne + cmpwi/beq shape. The seven buffer addresses are
// each a lis/addi pair feeding r3.
void fn_80124038(int a1, int a2) {
    if (a2 == 0xFFFF) {
        if (a1 != 0) {
            fn_8012ECAC(lbl_8030AABC);
            fn_8012ECAC(lbl_8030AAD0);
            fn_8012ECAC(lbl_8030AAE4);
            fn_8012ECAC(lbl_8030AAF8);
            fn_8012ECAC(lbl_8030AB0C);
            fn_8012ECAC(lbl_8030AB20);
            fn_8012ECAC(lbl_8030AB34);
        }
    }
}
}

extern "C" {
// 0x801240C0 (44 bytes): fn_801240C0 — wrapper: fn_80124038(1, 0xFFFF).
void fn_801240C0() {
    fn_80124038(1, 0xFFFF);
}
}

extern "C" {
// 0x801240EC (284 bytes): fn_801240EC
void fn_801240EC() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80124208 (156 bytes): fn_80124208
void fn_80124208() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801242A4 (172 bytes): fn_801242A4
void fn_801242A4() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80124350 (52 bytes): fn_80124350
void fn_80124350() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80124384 (256 bytes): fn_80124384
void fn_80124384() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80124484 (248 bytes): fn_80124484
void fn_80124484() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void fn_80247CB0(void*, void*);
extern void fn_80247C40(void*, void*);

// 0x8012457C (72 bytes): CFonts::__ct — two container helpers with stack-slot
// arguments (slot 1 at r1+8 passed uninitialized, slot 2 at r1+12 zeroed);
// returns self. Retail :: name via safe-name wrapper + sym_fixups rename.
void* safe_cfonts_ctor(void* self) {
    char a;
    fn_80247CB0(self, &a);
    int b = 0;
    fn_80247C40(self, &b);
    return self;
}
}

extern "C" {
// 0x801245C4 (144 bytes): fn_801245C4
void fn_801245C4() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80124654 (176 bytes): fn_80124654
void fn_80124654() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80124704 (1904 bytes): fn_80124704
void fn_80124704() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80124E74 (1828 bytes): fn_80124E74
void fn_80124E74() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80125598 (964 bytes): fn_80125598
void fn_80125598() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012595C (52 bytes): fn_8012595C — two empty 50-iteration counter loops
// (li 50; mtctr; bdnz), then self[0] = 0 and self[804] = 1; returns self
// (mr r3,r11 between the stores).
void* fn_8012595C(void* self) {
    int i;
    for (i = 0; i < 50; i++) {
    }
    for (i = 0; i < 50; i++) {
    }
    int* p = (int*)self;
    p[0] = 0;
    p[201] = 1;
    return self;
}
}

extern "C" {
extern void __builtin_delete(void*);

// 0x80125990 (64 bytes): fn_80125990 — call Render(self), then delete self if
// the low bit of flags is set (retail: bl Render; andi. r30,1; beq; bl
// __builtin_delete). ProDG keeps self and flags in callee-saved r31/r30 across
// the call (stmw r30/lmw r30), matching retail without register pins.
void fn_80125990(void* self, unsigned int flags) {
    ((Rendering::CBufferedLineSegmentVertexes*)self)->Render();
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}

extern "C" { extern int fn_80125ACC(int, void*, void*, int); }

// 0x801259D0 (76 bytes): Rendering::CBufferedLineSegmentVertexes::Render —
// if the vertex count at self[0] is > 0, emit the batch through fn_80125ACC
// (count, self+4, self+604, self[804]) and reset the count to zero. The
// loaded count doubles as the compare value and the call's first argument.
void Rendering::CBufferedLineSegmentVertexes::Render() {
    char* self = (char*)this;
    int count = *(int*)self;
    if (count > 0) {
        fn_80125ACC(count, self + 4, self + 604, ((int*)self)[201]);
        *(int*)self = 0;
    }
}

extern "C" {
// 0x80125A1C (176 bytes): fn_80125A1C
void fn_80125A1C() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" { extern unsigned int fn_80011F2C(unsigned int); extern int fn_80013D48(int, void*, void*); }

// 0x80125ACC (112 bytes): fn_80125ACC — guard on count and second arg;
// flag word differs by fourth arg, then forward the three args.
int fn_80125ACC(int a, void* b, void* c, int d) {
    if (a != 0 && b != 0) {
        if (d != 0) {
            fn_80011F2C(0x05535535U);
        } else {
            fn_80011F2C(0x05555533U);
        }
        return fn_80013D48(a, b, c);
    }
}

extern "C" {
// 0x80125B3C (220 bytes): fn_80125B3C — variadic (retail callers show the
// variadic crclr); body still a stub.
bool fn_80125B3C(void*, void*, ...) {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
    return false;
}
}

extern "C" {
// 0x80125C18 (340 bytes): fn_80125C18
void fn_80125C18() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80125D6C (232 bytes): ApplyDistanceFogSettings__4CFogCFv
void ApplyDistanceFogSettings__4CFogCFv() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80125E54 (796 bytes): fn_80125E54
void fn_80125E54() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80126170 (164 bytes): fn_80126170
void fn_80126170() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void __builtin_delete(void*);

// 0x80126214 (40 bytes): fn_80126214 — conditional delete: if the flag's low
// bit is set, delete self (retail: andi. r4,1; beq; bl __builtin_delete).
void fn_80126214(void* self, unsigned int flags) {
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}

extern "C" {
// 0x8012623C (8 bytes): SetFlags__4CFogFUi — CFog::SetFlags(unsigned): stw r4, 0(r3)
void SetFlags__4CFogFUi(void* self, unsigned int flags) {
    *(unsigned int*)self = flags;
}
}

extern "C" {
// 0x80126244 (12 bytes): fn_80126244 — stfs f1, 0x2c(r3); stfs f1, 0x4(r3)
// volatile keeps retail's store order (compiler reordered the disjoint stores).
void fn_80126244(void* self, float value) {
    *(volatile float*)((char*)self + 0x2c) = value;
    *(volatile float*)((char*)self + 0x4) = value;
}
}

extern "C" {
// 0x80126250 (8 bytes): fn_80126250 — stfs f1, 0x2c(r3)
void fn_80126250(void* self, float value) {
    *(float*)((char*)self + 0x2c) = value;
}
}

extern "C" {
// 0x80126258 (20 bytes): fn_80126258 — stfs f1,0x24; f2,0x28; f1,0x8; f2,0xc
// volatile keeps retail's store order.
void fn_80126258(void* self, float a, float b) {
    *(volatile float*)((char*)self + 0x24) = a;
    *(volatile float*)((char*)self + 0x28) = b;
    *(volatile float*)((char*)self + 0x8) = a;
    *(volatile float*)((char*)self + 0xc) = b;
}
}

extern "C" {
// 0x8012626C (12 bytes): fn_8012626C — stfs f2, 0x28(r3); stfs f1, 0x24(r3)
// volatile keeps retail's store order.
void fn_8012626C(void* self, float a, float b) {
    *(volatile float*)((char*)self + 0x28) = b;
    *(volatile float*)((char*)self + 0x24) = a;
}
}

extern "C" { extern void fn_80231544(void*); extern bool fn_80125B3C(void*, void*, ...);

// 0x80126278 (92 bytes): fn_80126278 — set all three floats at self+20/24/28,
// normalize via fn_80231544, then fn_80125B3C writes a word stored to +48 and +16.
void fn_80126278(void* self, float a, float b, float c) {
    char* s = (char*)self;
    char* base = s + 20;
    *(float*)base = a;
    *(float*)(base + 4) = b;
    *(float*)(base + 8) = c;
    fn_80231544(base);
    int v;
    fn_80125B3C(&v, self);
    *(volatile int*)(s + 48) = v;
    *(volatile int*)(s + 16) = v;
}
}

extern "C" {
// 0x801262D4 (12 bytes): fn_801262D4 — lwz r0, 0(r4); stw r0, 0x30(r3)
void fn_801262D4(void* self, const void* source) {
    *(int*)((char*)self + 0x30) = *(const int*)source;
}
}

extern "C" {
// 0x801262E0 (100 bytes): fn_801262E0 — set float at self+20, preserving +24/+28.
void fn_801262E0(void* self, float a) {
    char* s = (char*)self;
    float keep24 = *(volatile float*)(s + 24);
    float keep28 = *(volatile float*)(s + 28);
    char* base = s + 20;
    *(volatile float*)base = a;
    *(volatile float*)(base + 4) = keep24;
    *(volatile float*)(base + 8) = keep28;
    fn_80231544(base);
    int v;
    fn_80125B3C(&v, self);
    *(volatile int*)(s + 48) = v;
    *(volatile int*)(s + 16) = v;
}
}

extern "C" {
// 0x80126344 (92 bytes): fn_80126344 — set float at self+24, preserving +28.
void fn_80126344(void* self, float a) {
    char* s = (char*)self;
    float keep28 = *(volatile float*)(s + 28);
    char* base = s + 20;
    *(float*)(base + 4) = a;
    *(volatile float*)(base + 8) = keep28;
    fn_80231544(base);
    int v;
    fn_80125B3C(&v, self);
    *(volatile int*)(s + 48) = v;
    *(volatile int*)(s + 16) = v;
}
}

extern "C" {
// 0x801263A0 (92 bytes): fn_801263A0 — set float at self+28, preserving +24.
void fn_801263A0(void* self, float a) {
    char* s = (char*)self;
    float keep24 = *(float*)(s + 24);
    char* base = s + 20;
    *(volatile float*)(base + 8) = a;
    *(volatile float*)(base + 4) = keep24;
    fn_80231544(base);
    int v;
    fn_80125B3C(&v, self);
    *(volatile int*)(s + 48) = v;
    *(volatile int*)(s + 16) = v;
}
}

extern "C" {
// 0x801263FC (140 bytes): Apply__4CFogCFv
void Apply__4CFogCFv() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern float lbl_8026EBB0;
extern int lbl_802B1528[];

// 0x80126488 (136 bytes): fn_80126488 — ctor: install the lbl_802B1528
// singleton at self[0x44], then zero eight floats (lbl_8026EBB0), seven
// int words and six bytes, and set the two flag bytes self[0x1f]/self[0x43]
// to -1. A volatile char base pins the retail store/addi interleave; the
// float is loaded once into an FPR and reused (retail f0). Returns self.
void* fn_80126488(void* self) {
    volatile char* p = (volatile char*)self;
    char* base1c = (char*)self + 0x1c;
    char* base40 = (char*)self + 0x40;
    float z = lbl_8026EBB0;
    *(volatile void**)(p + 0x44) = lbl_802B1528;
    *(volatile float*)(p + 0x00) = z;
    *(volatile float*)(p + 0x04) = z;
    *(volatile float*)(p + 0x08) = z;
    *(volatile float*)(p + 0x0c) = z;
    base1c[3] = (char)-1;
    p[0x1c] = 0;
    base1c[2] = 0;
    base1c[1] = 0;
    *(volatile float*)(p + 0x3c) = z;
    *(volatile int*)(p + 0x20) = 0;
    *(volatile int*)(p + 0x24) = 0;
    *(volatile int*)(p + 0x28) = 0;
    *(volatile int*)(p + 0x2c) = 0;
    *(volatile float*)(p + 0x30) = z;
    *(volatile float*)(p + 0x34) = z;
    *(volatile float*)(p + 0x38) = z;
    base40[3] = (char)-1;
    p[0x40] = 0;
    base40[2] = 0;
    base40[1] = 0;
    *(volatile int*)(p + 0x18) = 0;
    *(volatile int*)(p + 0x10) = 0;
    *(volatile int*)(p + 0x14) = 0;
    return self;
}
}

extern "C" {
// 0x80126510 (56 bytes): fn_80126510
void fn_80126510() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80126548 (12 bytes): fn_80126548 — lwz r0, 0(r4); stw r0, 0x1c(r3)
void fn_80126548(void* self, const void* source) {
    *(int*)((char*)self + 0x1c) = *(const int*)source;
}
}

extern "C" {
// 0x80126554 (4 bytes): fn_80126554
void fn_80126554() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern int lbl_802B1528[];

// 0x80126558 (52 bytes): fn_80126558 — self[0x44] = &lbl_802B1528 (.data
// singleton), then conditional delete on flags & 1.
void fn_80126558(void* self, unsigned int flags) {
    ((void**)self)[17] = lbl_802B1528;
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}

extern "C" {
// 0x8012658C (292 bytes): fn_8012658C
void fn_8012658C() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void fn_80248448(void*, void*);
extern void fn_802484DC(void*, void*);

// 0x801266B0 (64 bytes): CActorInstanceValues::__ct — constructs the two
// member vectors (fn_80248448 at +0, fn_802484DC at +0x10) with stack
// allocator refs (adjacent byte slots r1+8/r1+9); returns this (the caller
// chains on r3 after __nw).
void* safe_actor_instance_values_ctor(void* self) {
    char a;
    char b;
    fn_80248448(self, &a);
    fn_802484DC((char*)self + 0x10, &b);
    return self;
}
}

extern "C" { extern void fn_80247D2C(void*, int); extern void fn_80248470(void*, int);

// 0x801266F0 (84 bytes): fn_801266F0 — tear down sub-objects, delete if flag&1.
void fn_801266F0(void* self, int flag) {
    fn_80247D2C((char*)self + 16, 2);
    fn_80248470(self, 2);
    if (flag & 1) {
        __builtin_delete(self);
    }
}
}

extern "C" {
// 0x80126744 (60 bytes): fn_80126744 — two-call wrapper: fn_80247DC0(this,
// arg2, arg3) then fn_80247F00(this+0x10, arg3). ProDG saves arg3 in r29 and
// self in r30 across the calls (stmw r29-r31 frame).
void fn_80126744(void* self, void* arg2, void* arg3) {
    fn_80247DC0(self, arg2, arg3);
    fn_80247F00((char*)self + 0x10, arg3);
}
}

extern "C" {
// 0x80126780 (144 bytes): fn_80126780
void fn_80126780() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

// 0x80126810 (152 bytes): CActorInstanceValues::SetValue
void CActorInstanceValues::SetValue() {
    // Fog, debug fonts and spatial tree routine
}

extern "C" {
// 0x801268A8 (132 bytes): fn_801268A8
void fn_801268A8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void fn_80247CE8(void*);
extern void fn_80248504(void*);

// 0x8012692C (52 bytes): CActorInstanceValues::ResetValues — clears both
// member vectors: fn_80247CE8(self) then fn_80248504(self+0x10); self is
// preserved in callee-saved r30 across the calls (stmw frame).
void safe_actor_instance_values_reset(void* self) {
    fn_80247CE8(self);
    fn_80248504((char*)self + 0x10);
}
}

extern "C" {
// 0x80126960 (300 bytes): fn_80126960
void fn_80126960() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80126A8C (180 bytes): __ct__9CTreeFileFPCv
void __ct__9CTreeFileFPCv() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80126B40 (172 bytes): FindFileByName__9CTreeFileCFPCc
void FindFileByName__9CTreeFileCFPCc() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern const char lbl_8026EE14[];

// 0x80126BEC (20 bytes): fn_80126BEC — mulli r0,r3,0xc; base lbl_8026EE14; add
void* fn_80126BEC(unsigned int index) {
    return (void*)((const char*)lbl_8026EE14 + index * 12);
}
}

extern "C" {
// 0x80126C00 (312 bytes): RemoveActorNames__10CActorTreeFP6CActor
void RemoveActorNames__10CActorTreeFP6CActor() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80126D38 (220 bytes): RemoveActor__10CActorTreeFP6CActor
void RemoveActor__10CActorTreeFP6CActor() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80126E14 (152 bytes): __pp__Q210CActorTree18CConstDeepIteratorFv
void __pp__Q210CActorTree18CConstDeepIteratorFv() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void* __nw__FUi(unsigned int);
extern void fn_80248B94(void*, void*);
extern int fn_801270EC(void*);
extern const char* fn_801270F4(const char*);

// 0x80126EAC (116 bytes): fn_80126EAC — zero three words, allocate two
// 16-byte sub-objects via __nw__FUi and initialize each with fn_80248B94;
// store them at +12 and +16; return self.
void* fn_80126EAC(void* self) {
    char* s = (char*)self;
    *(volatile int*)(s + 8) = 0;
    *(volatile int*)s = 0;
    *(volatile int*)(s + 4) = 0;
    void* first = __nw__FUi(16);
    fn_80248B94(first, (void*)&fn_801270EC);
    *(void**)(s + 12) = first;
    void* second = __nw__FUi(16);
    fn_80248B94(second, (void*)&fn_801270F4);
    *(void**)(s + 16) = second;
    return self;
}
}

extern "C" {
// 0x80126F20 (160 bytes): fn_80126F20
void fn_80126F20() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80126FC0 (32 bytes): AddActor__10CActorTreeFP6CActor — tail call to
// CInlineList<CActor,CActorSiblingLinks>::push_back (instantiated in
// engine_camera_mesh_transform_suite; symfix renames the safe reference).
extern void safe_inline_list_push_back_actor(void* list, void* item);

void AddActor__10CActorTreeFP6CActor(void* self, void* actor) {
    safe_inline_list_push_back_actor(self, actor);
}
}

extern "C" {
// 0x80126FE0 (188 bytes): AddActorNames__10CActorTreeFP6CActor
void AddActorNames__10CActorTreeFP6CActor() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void* fn_80248AA8(void*, void*);

// 0x8012709C (80 bytes): FirstActorByName__10CActorTreeCFPCc — search via
// fn_80248AA8(((void**)arg2)[3], arg3); store the found actor's first word
// (result[0], or 0 when not found) at self[0]; returns self.
void* FirstActorByName__10CActorTreeCFPCc(void* self, void* arg2, void* arg3) {
    void* result = fn_80248AA8(((void**)arg2)[3], arg3);
    if (result == 0) {
        ((void**)self)[0] = 0;
    } else {
        ((void**)self)[0] = ((void**)result)[0];
    }
    return self;
}
}

extern "C" {
// 0x801270EC (8 bytes): fn_801270EC — lwz r3, 0x74(r3)
int fn_801270EC(void* self) {
    return *(int*)((char*)self + 0x74);
}
}

extern "C" {
// 0x801270F4 (32 bytes): fn_801270F4
extern "C" const char* ClassName__6CActorCFv(const char* self);

const char* fn_801270F4(const char* self) {
    return ClassName__6CActorCFv(self);
}
}

extern "C" {
// 0x80127114 (384 bytes): CreateByParsing__9CHotPointFR15CTextFileParser
void CreateByParsing__9CHotPointFR15CTextFileParser() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80127294 (52 bytes): fn_80127294
void fn_80127294() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801272C8 (52 bytes): fn_801272C8 — call fn_80248E4C(self, &stack slot)
// with an uninitialized local; ProDG keeps self in r30 and returns it.
void* fn_801272C8(void* self) {
    char slot[8];
    fn_80248E4C(self, slot);
    return self;
}
}

extern "C" {
extern void fn_80248C8C(void*, int);
extern void fn_80127348(void*);

// 0x801272FC (76 bytes): fn_801272FC — init via fn_80127348(self), attach via
// fn_80248C8C(self, 2), then delete self if the low bit of flags is set.
void fn_801272FC(void* self, int flags) {
    fn_80127348(self);
    fn_80248C8C(self, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}

extern "C" {
// 0x80127348 (132 bytes): fn_80127348 — (void*) signature for the fn_801272FC
// call site; body still a stub.
void fn_80127348(void*) {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801273CC (32 bytes): fn_801273CC
extern "C" int fn_80248D28();

int fn_801273CC() {
    return fn_80248D28();
}
}

extern "C" {
extern void fn_80248E84(void*, void*);

// 0x801273EC (40 bytes): fn_801273EC — CHotPoints::Add: store the point in a
// stack slot and pass its address (retail: stw r4,8(r1); addi r4,r1,8; bl).
void fn_801273EC(void* self, void* point) {
    void* tmp = point;
    fn_80248E84(self, &tmp);
}
}

extern "C" {
// 0x80127414 (168 bytes): FindIndex__10CHotPointsCFPCc
void FindIndex__10CHotPointsCFPCc() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801274BC (192 bytes): AddByParsing__10CHotPointsFR15CTextFileParser
void AddByParsing__10CHotPointsFR15CTextFileParser() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012757C (60 bytes): fn_8012757C — CMaterialChanges::Find(int): scans
// the 8-byte entries between self[4] and self[8] for a first word == i.
// Retail rotates the loop (b into the condition) and reloads the tail
// pointer from self[8] each iteration; the found check follows the pointer
// increment (retail: addi then cmpwi/bne).
void* fn_8012757C(void* self, int i) {
    char** p = (char**)((unsigned int*)self)[1];
    void* found = 0;
    if (p != (char**)((unsigned int*)self)[2]) {
        do {
            if (*(int*)p == i) {
                found = p;
            }
            p = (char**)((char*)p + 8);
            if (found) {
                break;
            }
        } while (p != (char**)((unsigned int*)self)[2]);
    }
    return found;
}
}

extern "C" {
// 0x801275B8 (284 bytes): fn_801275B8
void fn_801275B8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void fn_0x80223C28(void*, void*);
extern void fn_802490F0(void*, void*);

// 0x801276D4 (64 bytes): CMaterialList::__ct — same two-call shape as
// CActorInstanceValues::__ct (fn_0x80223C28 at +0, fn_802490F0 at +0x10,
// stack allocator refs at r1+8/r1+9); returns this.
void* safe_material_list_ctor(void* self) {
    char a;
    char b;
    fn_0x80223C28(self, &a);
    fn_802490F0((char*)self + 0x10, &b);
    return self;
}
}

extern "C" { extern void fn_80249118(void*, int); extern void __dt__Q25x_std7stringsFv(void*, int);

// 0x80127714 (84 bytes): fn_80127714 — tear down sub-objects, delete if flag&1.
void fn_80127714(void* self, int flag) {
    fn_80249118((char*)self + 16, 2);
    __dt__Q25x_std7stringsFv(self, 2);
    if (flag & 1) {
        __builtin_delete(self);
    }
}
}

extern "C" {
// 0x80127768 (60 bytes): fn_80127768 — two-call wrapper: fn_0x802215B8(this,
// arg2) then fn_80248F2C(this+0x10, arg2). Same stmw r29-r31 shape as
// fn_80126744.
void fn_80127768(void* self, void* arg2) {
    fn_0x802215B8(self, arg2);
    fn_80248F2C((char*)self + 0x10, arg2);
}
}

extern "C" {
// 0x801277A4 (164 bytes): fn_801277A4
void fn_801277A4() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80127848 (1216 bytes): fn_80127848
void fn_80127848() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80127D08 (272 bytes): fn_80127D08
void fn_80127D08() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80127E18 (276 bytes): fn_80127E18
void fn_80127E18() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

// 0x80127F2C (464 bytes): CPerformance::CreateByParsing
void CPerformance::CreateByParsing() {
    // Fog, debug fonts and spatial tree routine
}

extern "C" {
// 0x801280FC (488 bytes): fn_801280FC
void fn_801280FC() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801282E4 (724 bytes): fn_801282E4
void fn_801282E4() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801285B8 (260 bytes): fn_801285B8
void fn_801285B8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801286BC (304 bytes): fn_801286BC
void fn_801286BC() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801287EC (240 bytes): fn_801287EC
void fn_801287EC() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801288DC (1048 bytes): fn_801288DC
void fn_801288DC() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80128CF4 (1056 bytes): fn_80128CF4 — (void*) -> void* signature for the
// fn_80129AC0 call site; body still a stub.
void* fn_80128CF4(void*) {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80129114 (1148 bytes): fn_80129114
void fn_80129114() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80129590 (1092 bytes): fn_80129590 — (int, int) signature for the wrapper
// call sites below; body still a stub (Tier E).
void fn_80129590(int, int) {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801299D4 (16 bytes): fn_801299D4 — lwz r9,4(r3); lwz r11,0(r9); lwz r3,-8(r11)
int fn_801299D4(void* self) {
    void* field = *(void**)((char*)self + 4);
    void* next = *(void**)field;
    return *(int*)((char*)next - 8);
}
}

extern "C" {
// 0x801299E4 (12 bytes): retail symbol CPortal::GetAttachedActor —
// lwz r9, 0x4(r3); lwz r3, 0x4(r9). Safe name renamed by tools/symfix.py.
void* platform_portal_get_attached_actor(void* self) {
    return *(void**)((char*)(*(void**)((char*)self + 4)) + 4);
}
}

extern "C" {
extern int x_memcpy__FPvPCvi(void*, const void*, int);

// 0x801299F0 (80 bytes): fn_801299F0 — copy one byte from self[0] +
// self[4] into a stack byte, bump self[4], return the byte.
int fn_801299F0(void* self) {
    char* s = (char*)self;
    int offset = *(int*)(s + 4);
    char tmp;
    x_memcpy__FPvPCvi(&tmp, (char*)*(int*)s + offset, 1);
    *(int*)(s + 4) += 1;
    return (unsigned char)tmp;
}
}

extern "C" {
// 0x80129A40 (4 bytes): fn_80129A40
void fn_80129A40() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80129A44 (124 bytes): fn_80129A44
void fn_80129A44() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80129AC0 (76 bytes): fn_80129AC0 — returns 1 when self[0x24] == 0, else 0
// when self[0x30] == 0, else fn_80128CF4(self). Single-exit shape: the result
// pseudo is initialised to 0 before the first test (retail: li r9,0 after the
// first load) and set to 1 only on the self[0x24] == 0 path.
void* fn_80129AC0(void* self) {
    void* result = 0;
    if (((int*)self)[9] == 0) {
        result = (void*)1;
    } else if (((int*)self)[12] != 0) {
        result = fn_80128CF4(self);
    }
    return result;
}
}

extern "C" {
// 0x80129B0C (152 bytes): fn_80129B0C
void fn_80129B0C() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80129BA4 (44 bytes): fn_80129BA4 — wrapper: fn_80129590(1, 0xFFFF).
void fn_80129BA4() {
    fn_80129590(1, 0xFFFF);
}
}

extern "C" {
// 0x80129BD0 (192 bytes): fn_80129BD0
void fn_80129BD0() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80129C90 (1792 bytes): fn_80129C90
void fn_80129C90() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012A390 (184 bytes): fn_8012A390
void fn_8012A390() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern int fn_800B8098(void*, void*);
extern int lbl_8026F430[];

// 0x8012A448 (56 bytes): fn_8012A448 — IsProperty: dispatches through
// fn_800B8098 with the AngularPhysics property-table label; bool result via
// cmpwi/li/bne/li.
int fn_8012A448(void* self, void* parser) {
    return fn_800B8098(self, lbl_8026F430) != 0;
}
}

extern "C" {
// 0x8012A480 (172 bytes): fn_8012A480
void fn_8012A480() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012A52C (172 bytes): fn_8012A52C
void fn_8012A52C() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012A5D8 (40 bytes): __ct__16CTumblingPhysicsFv
void __ct__16CTumblingPhysicsFv() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern float lbl_8026F68C;

// 0x8012A600 (40 bytes): fn_8012A600 — CFloatingPhysics ctor: zero six floats
// at offsets 4..0x18 from lbl_8026F68C (0.0); field 0 untouched. Self-return
// keeps the base copy (mr r11,r3); retail store order 0x18,4,0xc,8,0x10,0x14.
void* fn_8012A600(void* self) {
    volatile float* p = (volatile float*)self;
    p[6] = lbl_8026F68C;
    p[1] = lbl_8026F68C;
    p[3] = lbl_8026F68C;
    p[2] = lbl_8026F68C;
    p[4] = lbl_8026F68C;
    p[5] = lbl_8026F68C;
    return self;
}
}

extern "C" {
// 0x8012A628 (136 bytes): fn_8012A628
void fn_8012A628() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern int lbl_8026F62C[];

// 0x8012A6B0 (56 bytes): fn_8012A6B0 — IsProperty: same shape as fn_8012A448
// with the FloatingPhysics property-table label.
int fn_8012A6B0(void* self, void* parser) {
    return fn_800B8098(self, lbl_8026F62C) != 0;
}
}

extern "C" {
// 0x8012A6E8 (1784 bytes): Spawn__7CEffectFP15CParticleSystemfiRC7matrix4P9CParticleUiPC18CSpawnParticleVars
void Spawn__7CEffectFP15CParticleSystemfiRC7matrix4P9CParticleUiPC18CSpawnParticleVars() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void fn_80249198(void*, void*);
extern void Clear__7CEffectFv(void*);

// 0x8012ADE0 (72 bytes): __ct__7CEffectFv — CEffect ctor: zero self[0], init
// the list at self+8 via fn_80249198 (stack slot at r1+8 passed as the
// allocator ref), then Clear__7CEffectFv(self); returns self.
void* __ct__7CEffectFv(void* self) {
    ((volatile int*)self)[0] = 0;
    char a;
    char* pa = &a;
    char* list = (char*)self;
    list += 8;
    fn_80249198(list, pa);
    Clear__7CEffectFv(self);
    return self;
}
}

extern "C" {
extern void fn_80249264(void*, void*);

// 0x8012AE28 (60 bytes): AddEffectItem — CEffect::AddEffectItem(const
// CEffectItem&): push_back into the list at self+8 via the x_std
// instantiation fn_80249264 (list<CEffectItem>::push_back), then increment
// the effect's item count at self[1].
void AddEffectItem__7CEffectFRC11CEffectItem(void* self, void* item) {
    fn_80249264((char*)self + 8, item);
    ((unsigned int*)self)[1] = ((unsigned int*)self)[1] + 1;
}
}

extern "C" {
extern void fn_802491D0(void*);
extern void __as__11CStringHashFRCQ25x_std6string(void*, void*);
extern void Delete__Q25x_std6stringFv(void*);
extern int m_EmptyData__Q25x_std6string;
extern float lbl_8026F740;

// 0x8012AE64 (120 bytes): Clear__7CEffectFv — zero +4, clear the string at
// +8, assign m_EmptyData into a stack temp and delete it if it changed,
// then set the float at +28 from lbl_8026F740.
void Clear__7CEffectFv(void* self) {
    char* s = (char*)self;
    *(int*)(s + 4) = 0;
    fn_802491D0(s + 8);
    int tmp = m_EmptyData__Q25x_std6string;
    __as__11CStringHashFRCQ25x_std6string(self, &tmp);
    if (tmp != m_EmptyData__Q25x_std6string) {
        Delete__Q25x_std6stringFv(&tmp);
    }
    *(float*)(s + 28) = lbl_8026F740;
}
}

extern "C" {
// 0x8012AEDC (244 bytes): fn_8012AEDC
void fn_8012AEDC(void* self) {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012AFD0 (64 bytes): fn_8012AFD0 — zero three fields, call the unit-local
// helper fn_8012AEDC, return self. ProDG keeps self live across the call in a
// callee-saved register (stmw/lmw frame); retail store order 0x38, 0x0, 0x34.
void* fn_8012AFD0(void* self) {
    volatile int* p = (volatile int*)self;
    p[14] = 0;
    p[0] = 0;
    p[13] = 0;
    fn_8012AEDC(self);
    return self;
}
}

extern "C" {
// 0x8012B010 (64 bytes): fn_8012B010
void fn_8012B010() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern const char lbl_802A6530[];
extern int lbl_802A6534[];
extern int x_strcmp__FPCcT0(const char*, const char*);

// 0x8012B050 (100 bytes): fn_8012B050 — scan the 8-byte (name, value)
// table at lbl_802A6530 for 168 bytes; return the matching value, else
// the fallback word at lbl_802A6534.
int fn_8012B050(const char* name) {
    const char* const* entry = (const char* const*)lbl_802A6530;
    const char* end = lbl_802A6530 + 168;
    do {
        if (x_strcmp__FPCcT0(name, entry[0]) == 0) {
            return (int)entry[1];
        }
        entry += 2;
    } while ((const char*)entry <= end);
    return lbl_802A6534[0];
}
}

extern "C" {
// 0x8012B0B4 (284 bytes): fn_8012B0B4
void fn_8012B0B4() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012B1D0 (292 bytes): fn_8012B1D0
void fn_8012B1D0() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012B2F4 (280 bytes): Spawn__11CEmitSimpleFRC14CSpawnParticle
void Spawn__11CEmitSimpleFRC14CSpawnParticle() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012B40C (340 bytes): fn_8012B40C
void fn_8012B40C() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012B560 (328 bytes): fn_8012B560
void fn_8012B560() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012B6A8 (288 bytes): fn_8012B6A8
void fn_8012B6A8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012B7C8 (404 bytes): fn_8012B7C8
void fn_8012B7C8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

// 0x8012B95C (328 bytes): CEmitSimple::Render
void CEmitSimple::Render() {
    // Fog, debug fonts and spatial tree routine
}

extern "C" {
extern void __ct__5CEmitFv(void*);
extern char _11CEmitSimple_virtual_table[];

// 0x8012BAA4 (84 bytes): __ct__11CEmitSimpleFv — base ctor, install the
// vtable at +452, zero +536/+540, set bit 1 at +8; return self.
void* __ct__11CEmitSimpleFv(void* self) {
    __ct__5CEmitFv(self);
    int flags = *(int*)((char*)self + 8) | 2;
    *(void**)((char*)self + 452) = _11CEmitSimple_virtual_table;
    *(int*)((char*)self + 536) = 0;
    *(int*)((char*)self + 8) = flags;
    *(int*)((char*)self + 540) = 0;
    return self;
}
}

extern "C" {
// 0x8012BAF8 (60 bytes): fn_8012BAF8 — remove particle references, then call
// fn_800A48FC with the [0x44] particle-array pointer and self. Mirrors the
// matched fn_8008DA34 shape in scene_effects_swoosh_runtime_suite.
void fn_8012BAF8(void* self) {
    safe_remove_particle_references(self);
    void* p48 = ((CParticle*)self)->ptr48;
    fn_800A48FC(*(void**)((char*)p48 + 0x4440), self);
}
}

extern "C" {
// 0x8012BB34 (232 bytes): fn_8012BB34
void fn_8012BB34() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void fn_800A5874(void*, int);
extern void fn_800A4184(void*, void*);

// 0x8012BC1C (100 bytes): fn_8012BC1C — walk 68-byte records from arr+8
// to arr+416 calling fn_800A5874(p, 2), then call fn_800A4184 through
// the object at self+72's field at +17472 with arr.
void fn_8012BC1C(void* self, void* arr) {
    char* p = (char*)arr + 8;
    char* end = (char*)arr + 416;
    while (p < end) {
        fn_800A5874(p, 2);
        p += 68;
    }
    fn_800A4184(*(void**)((char*)*(void**)((char*)self + 72) + 17472), arr);
}
}

extern "C" {
// 0x8012BC80 (168 bytes): fn_8012BC80
void fn_8012BC80() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void x_memset__FPvii(void*, int, int);

// 0x8012BD28 (72 bytes): fn_8012BD28 — CPPStatBuffer ctor (suggested name):
// zero self[0] and self[0x88], then memset(self+8, 0, 128); returns self.
// The memset destination is computed after the first store so the scheduler
// interleaves it like retail (store 0, addi, store 0x88, li, li, bl).
void* fn_8012BD28(void* self) {
    volatile int* p = (volatile int*)self;
    p[0] = 0;
    char* buf = (char*)self + 8;
    p[34] = 0;
    x_memset__FPvii(buf, 0, 128);
    return self;
}
}

extern "C" {
extern float lbl_8026FCA8;
extern void link__t8safe_ptr1Z6CActorP6CActor(void*, int);

// 0x8012BD70 (124 bytes): Clear__14CSpawnParticleFf — zero the word fields
// in retail store order, set the two floats, set two flag words to 1,
// link the safe_ptr at +116, then zero +136/+132.
void Clear__14CSpawnParticleFf(void* self, float a) {
    char* s = (char*)self;
    int zero = 0;
    float g = *(volatile float*)&lbl_8026FCA8;
    *(volatile int*)s = zero;
    *(volatile int*)(s + 4) = zero;
    *(volatile int*)(s + 8) = zero;
    *(volatile int*)(s + 12) = zero;
    *(volatile int*)(s + 24) = zero;
    *(volatile int*)(s + 28) = zero;
    *(volatile int*)(s + 96) = zero;
    *(volatile int*)(s + 100) = zero;
    *(volatile float*)(s + 16) = a;
    *(volatile float*)(s + 20) = g;
    *(volatile int*)(s + 140) = 1;
    *(volatile int*)(s + 104) = 1;
    link__t8safe_ptr1Z6CActorP6CActor(s + 116, 0);
    *(volatile int*)(s + 136) = 0;
    *(volatile int*)(s + 132) = 0;
}
}

extern "C" {
// 0x8012BDEC (244 bytes): fn_8012BDEC
void fn_8012BDEC() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012BEE0 (468 bytes): fn_8012BEE0
void fn_8012BEE0() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012C0B4 (364 bytes): fn_8012C0B4
void fn_8012C0B4() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012C220 (168 bytes): fn_8012C220
void fn_8012C220() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012C2C8 (372 bytes): fn_8012C2C8
void fn_8012C2C8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012C43C (660 bytes): fn_8012C43C
void fn_8012C43C() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012C6D0 (500 bytes): fn_8012C6D0
void fn_8012C6D0() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012C8C4 (252 bytes): __ct__24CDefraggingMemoryManagerFUiPFR14CMemoryManagerPvUi_vPvb
void __ct__24CDefraggingMemoryManagerFUiPFR14CMemoryManagerPvUi_vPvb() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012C9C0 (192 bytes): fn_8012C9C0
void fn_8012C9C0() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012CA80 (8 bytes): fn_8012CA80 — mr r3, r4: returns the second argument
void* fn_8012CA80(void* first, void* second) {
    return second;
}
}

extern "C" {
// 0x8012CA88 (8 bytes): fn_8012CA88 — lwz r3, 0x4(r4): reads offset 4 of the second argument
int fn_8012CA88(void* first, void* second) {
    return *(int*)((char*)second + 4);
}
}

extern "C" {
// 0x8012CA90 (180 bytes): fn_8012CA90
void fn_8012CA90() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

// 0x8012CB44 (228 bytes): CDefraggingMemoryManager::FindBestFit
void CDefraggingMemoryManager::FindBestFit() {
    // Fog, debug fonts and spatial tree routine
}

extern "C" {
// 0x8012CC28 (12 bytes): fn_8012CC28 — lwz r9, 0(r4); lwz r3, 0x8(r9)
void* fn_8012CC28(void* first, void* second) {
    void* node = *(void**)second;
    return *(void**)((char*)node + 8);
}
}

extern "C" {
// 0x8012CC34 (244 bytes): fn_8012CC34
void fn_8012CC34() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012CD28 (364 bytes): fn_8012CD28
void fn_8012CD28() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012CE94 (168 bytes): fn_8012CE94
void fn_8012CE94() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012CF3C (372 bytes): fn_8012CF3C
void fn_8012CF3C() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012D0B0 (500 bytes): fn_8012D0B0
void fn_8012D0B0() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012D2A4 (148 bytes): fn_8012D2A4
void fn_8012D2A4() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012D338 (192 bytes): fn_8012D338
void fn_8012D338() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012D3F8 (260 bytes): fn_8012D3F8
void fn_8012D3F8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012D4FC (212 bytes): fn_8012D4FC
void fn_8012D4FC() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012D5D0 (192 bytes): fn_8012D5D0
void fn_8012D5D0() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012D690 (8 bytes): fn_8012D690 — mr r3, r4: returns the second argument
void* fn_8012D690(void* first, void* second) {
    return second;
}
}

extern "C" {
// 0x8012D698 (8 bytes): fn_8012D698 — lwz r3, 0x4(r4): reads offset 4 of the second argument
int fn_8012D698(void* first, void* second) {
    return *(int*)((char*)second + 4);
}
}

extern "C" {
// 0x8012D6A0 (180 bytes): fn_8012D6A0
void fn_8012D6A0() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012D754 (228 bytes): fn_8012D754
void fn_8012D754() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012D838 (12 bytes): fn_8012D838 — lwz r9, 0(r4); lwz r3, 0x8(r9)
void* fn_8012D838(void* first, void* second) {
    void* node = *(void**)second;
    return *(void**)((char*)node + 8);
}
}

extern "C" {
// 0x8012D844 (8 bytes): fn_8012D844 — li r3, 0: returns null/zero
void* fn_8012D844(void) {
    return 0;
}
}

extern "C" {
// 0x8012D84C (156 bytes): fn_8012D84C
void fn_8012D84C() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012D8E8 (148 bytes): fn_8012D8E8
void fn_8012D8E8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012D97C (40 bytes): fn_8012D97C
void fn_8012D97C() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012D9A4 (632 bytes): Open__17CCompiledTextPartFPCv
void Open__17CCompiledTextPartFPCv() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012DC1C (268 bytes): fn_8012DC1C — (void*, void*) -> int signature for
// the fn_8012E640 call site; body still a stub.
int fn_8012DC1C(void*, void*) {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012DD28 (268 bytes): fn_8012DD28
void fn_8012DD28() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012DE34 (248 bytes): fn_8012DE34
void fn_8012DE34() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012DF2C (268 bytes): fn_8012DF2C
void fn_8012DF2C() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012E038 (248 bytes): fn_8012E038
void fn_8012E038() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012E130 (324 bytes): fn_8012E130
void fn_8012E130() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012E274 (52 bytes): Initialize__23CCompiledTextFileParserFv — zero ten
// words. Self-return keeps the destination pseudo live (mr r9,r3 base copy);
// ascending stores let ProDG's scheduler emit retail's 0x24-first order
// (initializer-return lever, as fn_8012ECAC).
void* Initialize__23CCompiledTextFileParserFv(void* self) {
    int* p = (int*)self;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    return self;
}
}

extern "C" {
// 0x8012E2A8 (32 bytes): Next__17CCompiledTextPartCFv — cursor + stride at
// 0x18, or 0 when the cursor is null. The ternary shape reproduces retail's
// beq-to-tail layout and r9/r0 register allocation (probe v6, 8/8).
void* Next__17CCompiledTextPartCFv(void* self) {
    char* cursor = *(char**)(char*)self;
    return cursor ? cursor + *(int*)(char*)((char*)self + 0x18) : 0;
}
}

extern "C" {
// 0x8012E2C8 (72 bytes): fn_8012E2C8 — compiled-text part accessor (int
// variant, suggested name Get__17CCompiledTextPartCFRdi): for format 10, copy
// the 4 bytes at self[0x14] + index*4 to out and return 1; else 0.
int fn_8012E2C8(void* self, void* out, int index) {
    int result = 0;
    if (((int*)self)[1] == 10) {
        unsigned int base = *(unsigned int*)((char*)self + 0x14);
        unsigned char* dst = (unsigned char*)out;
        dst[0] = *(unsigned char*)(char*)((int)index * 4 + (int)base);
        dst[1] = *(unsigned char*)(char*)((int)index * 4 + 1 + (int)base);
        dst[2] = *(unsigned char*)(char*)((int)index * 4 + 2 + (int)base);
        dst[3] = *(unsigned char*)(char*)((int)index * 4 + 3 + (int)base);
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8012E310 (72 bytes): fn_8012E310 — compiled-text part accessor (float
// variant, suggested name Get__17CCompiledTextPartCFRfi): identical body to
// fn_8012E2C8 (raw 4-byte copy).
int fn_8012E310(void* self, void* out, int index) {
    int result = 0;
    if (((int*)self)[1] == 10) {
        unsigned int base = *(unsigned int*)((char*)self + 0x14);
        unsigned char* dst = (unsigned char*)out;
        dst[0] = *(unsigned char*)(char*)((int)index * 4 + (int)base);
        dst[1] = *(unsigned char*)(char*)((int)index * 4 + 1 + (int)base);
        dst[2] = *(unsigned char*)(char*)((int)index * 4 + 2 + (int)base);
        dst[3] = *(unsigned char*)(char*)((int)index * 4 + 3 + (int)base);
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8012E358 (92 bytes): fn_8012E358 — for type 10 / subtype 8, memcpy
// 8 bytes from self[0x14] + index*8 to out and return 1; else 0.
int fn_8012E358(void* self, void* out, int index) {
    int result = 0;
    if (((int*)self)[1] == 10 && ((int*)self)[2] == 8) {
        x_memcpy__FPvPCvi(out, (char*)*(int*)((char*)self + 0x14) + index * 8, 8);
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8012E3B4 (92 bytes): fn_8012E3B4 — for type 10 / subtype 12, memcpy
// 12 bytes from self[0x14] + index*12 to out and return 1; else 0.
int fn_8012E3B4(void* self, void* out, int index) {
    int result = 0;
    if (((int*)self)[1] == 10 && ((int*)self)[2] == 12) {
        x_memcpy__FPvPCvi(out, (char*)*(int*)((char*)self + 0x14) + index * 12, 12);
        result = 1;
    }
    return result;
}
}

extern "C" {
extern int x_memcpy__FPvPCvi(void*, const void*, int);

// 0x8012E410 (92 bytes): CCompiledTextPart::Get — when the part type at
// self[4] is 10 and self[8] is 16, copy the 16-byte entry at self[0x14] +
// index * 16 to out and return 1; else 0. Retail :: name via safe-name
// wrapper + sym_fixups rename.
int safe_compiled_text_part_get(void* self, void* out, int index) {
    int result = 0;
    if (((int*)self)[1] == 10 && ((int*)self)[2] == 16) {
        x_memcpy__FPvPCvi(out,
            (char*)*(unsigned int*)((char*)self + 0x14) + index * 16, 16);
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8012E46C (92 bytes): fn_8012E46C — for type 10 / subtype 16, memcpy
// 16 bytes from self[0x14] + index*16 to out and return 1; else 0.
int fn_8012E46C(void* self, void* out, int index) {
    int result = 0;
    if (((int*)self)[1] == 10 && ((int*)self)[2] == 16) {
        x_memcpy__FPvPCvi(out, (char*)*(int*)((char*)self + 0x14) + index * 16, 16);
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8012E4C8 (140 bytes): fn_8012E4C8
void fn_8012E4C8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012E554 (236 bytes): fn_8012E554
void fn_8012E554() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern int fn_8012DC1C(void*, void*);

// 0x8012E640 (76 bytes): fn_8012E640 — parse via fn_8012DC1C(self, &slot);
// when it returns non-zero, *out = slot and the result is 1, else 0.
int fn_8012E640(void* self, void* out) {
    int result = 0;
    void* slot;
    if (fn_8012DC1C(self, &slot) != 0) {
        result = 1;
        *(void**)out = slot;
    }
    return result;
}
}

extern "C" {
extern void fn_8012E77C(void*);
extern void* lbl_802A6608;

// 0x8012E68C (88 bytes): fn_8012E68C — save the current head of the
// lbl_802A6608 list into self+20, clear the fields, link self as the
// new head, then call fn_8012E77C; return self.
void* fn_8012E68C(void* self, void* a, void* b) {
    void* old = lbl_802A6608;
    *(volatile void**)((char*)self + 4) = a;
    *(volatile void**)((char*)self + 8) = b;
    *(volatile int*)self = 0;
    *(volatile void**)((char*)self + 20) = old;
    *(volatile int*)((char*)self + 12) = 0;
    *(volatile int*)((char*)self + 16) = 0;
    lbl_802A6608 = self;
    fn_8012E77C(self);
    return self;
}
}

extern "C" {
extern void fn_8012E724(void*);

// 0x8012E6E4 (64 bytes): fn_8012E6E4 — call fn_8012E724(self), then delete
// self if the low bit of flags is set. Same shape as fn_80125990 (Render vs
// fn_8012E724 callee); args preserved in callee-saved r31/r30 across the call.
void fn_8012E6E4(void* self, unsigned int flags) {
    fn_8012E724(self);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}

extern "C" {
// 0x8012E724 (88 bytes): fn_8012E724 — unlink self from the
// lbl_802A6608 singly-linked list (next pointer at +20).
void fn_8012E724(void* self) {
    void* head = lbl_802A6608;
    if (head == 0) {
        return;
    }
    if (head == self) {
        lbl_802A6608 = *(void**)((char*)self + 20);
        return;
    }
    void* cur = head;
    while (cur != 0) {
        void* next = *(void**)((char*)cur + 20);
        if (next == self) {
            *(void**)((char*)cur + 20) = *(void**)((char*)self + 20);
            cur = 0;
        } else {
            cur = next;
        }
    }
}
}

extern "C" {
// 0x8012E77C (28 bytes): fn_8012E77C — field-order int stores (f[6]=0,
// f[7]=0, f[8]=-1, f[9]=0). ProDG's non-volatile store scheduler emits
// retail's 0x24,0x20,0x18,0x1c sequence, and inlining -1 (no named temp)
// keeps retail's constant registers (0->r0, -1->r9).
void fn_8012E77C(void* self) {
    int* f = (int*)self;
    f[6] = 0;
    f[7] = 0;
    f[8] = -1;
    f[9] = 0;
}
}

extern "C" {
extern int x_stricmp__FPCcT0(const char*, const char*);

// 0x8012E798 (116 bytes): FindEnumeration__9CPropertyFPCcPCQ29CProperty12CEnumeration
// — scan 8-byte (name, ...) entries until a null name, returning the
// first entry whose name matches case-insensitively.
void* FindEnumeration__9CPropertyFPCcPCQ29CProperty12CEnumeration(const char* name, void** array) {
    void* result = 0;
    if (name != 0 && array != 0) {
        void** entry = array;
        while (*(const char**)entry != 0) {
            if (x_stricmp__FPCcT0(name, (const char*)entry[0]) == 0) {
                result = entry;
            }
            entry += 2;
            if (result != 0) {
                return result;
            }
        }
    }
    return result;
}
}

extern "C" {
// 0x8012E80C (112 bytes): FindProperty__15CTextFileParserCFPC9CProperty
// — same scan as FindEnumeration but over 16-byte entries, first arg is
// the entry array, second is the name.
void* FindProperty__15CTextFileParserCFPC9CProperty(void** array, const char* name) {
    void* result = 0;
    if (array != 0) {
        void** entry = array;
        while (*(const char**)entry != 0) {
            if (x_stricmp__FPCcT0(name, (const char*)entry[0]) == 0) {
                result = entry;
            }
            entry += 4;
            if (result != 0) {
                return result;
            }
        }
    }
    return result;
}
}

extern "C" {
// 0x8012E87C (368 bytes): thunk_FUN_8012e88c
void thunk_FUN_8012e88c() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012E9EC (704 bytes): fn_8012E9EC
void fn_8012E9EC() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012ECAC (32 bytes): fn_8012ECAC — zero five ints. The self-return keeps
// the destination pseudo live, reproducing retail's mr r9,r3 base copy
// (initializer-return lever, 2026-11-19).
void* fn_8012ECAC(void* self) {
    int* p = (int*)self;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    return self;
}
}

extern "C" {
// 0x8012ECCC (16 bytes): retail symbol CRenderCounter::operatorplusequal —
// lwz r0,8(r3); add r0,r0,r4; stw r0,8(r3). Renamed by tools/symfix.py.
void platform_render_counter_plus_equal(void* self, int value) {
    int current = *(int*)((char*)self + 8);
    *(int*)((char*)self + 8) = current + value;
}
}

extern "C" {
// 0x8012ECDC (28 bytes): Zero__6sphereFv — zero four floats loaded once from
// the rodata label (retail store order descending); volatile pins the order.
extern float lbl_8027018C;

void Zero__6sphereFv(void* self) {
    float zero = lbl_8027018C;
    volatile float* s = (volatile float*)self;
    s[3] = zero;
    s[2] = zero;
    s[1] = zero;
    s[0] = zero;
}
}

extern "C" {
// 0x8012ECF8 (364 bytes): Insert__Q220CNamedItemSearchTree5CNodeFPCcPFPvPCv_PCcPCv
void Insert__Q220CNamedItemSearchTree5CNodeFPCcPFPvPCv_PCcPCv() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012EE64 (604 bytes): Remove__Q220CNamedItemSearchTree5CNodeFi
void Remove__Q220CNamedItemSearchTree5CNodeFi() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012F0C0 (420 bytes): Locate__Q220CNamedItemSearchTree5CNodeFPCcRPPvRPQ220CNamedItemSearchTree5CNodePFPvPCv_PCcPCv
void Locate__Q220CNamedItemSearchTree5CNodeFPCcRPPvRPQ220CNamedItemSearchTree5CNodePFPvPCv_PCcPCv() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012F264 (292 bytes): Remove__20CNamedItemSearchTreeFPCc
void Remove__20CNamedItemSearchTreeFPCc() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012F388 (164 bytes): RemoveLargest__Q220CNamedItemSearchTree5CNodeFv
void RemoveLargest__Q220CNamedItemSearchTree5CNodeFv() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012F42C (164 bytes): fn_8012F42C
void fn_8012F42C() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012F4D0 (192 bytes): FindIndex__Q220CNamedItemSearchTree5CNodeCFRbPCcPFPvPCv_PCcPCv
void FindIndex__Q220CNamedItemSearchTree5CNodeCFRbPCcPFPvPCv_PCcPCv() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void* __nw__19CGameClassAllocatorUi(unsigned int);

// 0x8012F590 (96 bytes): fn_8012F590 — allocate a 136-byte object,
// initialise +132/+124/+128, store it at self[0], and record a and b
// at self+4 / self+8.
void fn_8012F590(void* self, void* a, void* b) {
    void* obj = __nw__19CGameClassAllocatorUi(136);
    *(volatile int*)((char*)obj + 132) = 0;
    *(volatile int*)((char*)obj + 124) = -1;
    *(volatile int*)((char*)obj + 128) = 0;
    ((int*)self)[0] = (int)obj;
    ((int*)self)[1] = (int)a;
    ((int*)self)[2] = (int)b;
}
}

extern "C" {
extern void __dt__Q220CNamedItemSearchTree5CNodeFv(void*, int);
extern void __dl__19CGameClassAllocatorPv(void*);

// 0x8012F5F0 (128 bytes): fn_8012F5F0 — tear down the children at
// node+128 / node+132 (if present), free the node, zero self[0], and
// delete self when flag & 1.
void fn_8012F5F0(void* self, unsigned int flag) {
    void* node = *(void**)self;
    if (node != 0) {
        void* child = *(void**)((char*)node + 128);
        if (child != 0) {
            __dt__Q220CNamedItemSearchTree5CNodeFv(child, 3);
        }
        child = *(void**)((char*)node + 132);
        if (child != 0) {
            __dt__Q220CNamedItemSearchTree5CNodeFv(child, 3);
        }
        __dl__19CGameClassAllocatorPv(node);
    }
    *(int*)self = 0;
    if (flag & 1) {
        __builtin_delete(self);
    }
}
}

extern "C" {
// 0x8012F670 (132 bytes): Add__20CNamedItemSearchTreeFPCcRb
void Add__20CNamedItemSearchTreeFPCcRb() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void LocateNode__20CNamedItemSearchTreeCFPCcRPPvRPQ220CNamedItemSearchTree5CNode(
    void*, const char*, void**, void**);

// 0x8012F6F4 (52 bytes): Find — stack-slot output params to LocateNode
// (slot 1 zeroed, slot 2 uninitialized), returns slot 1 (lwz r3,8(r1)).
void* Find__20CNamedItemSearchTreeFPCc(void* self, const char* name) {
    void* result = 0;
    void* node;
    LocateNode__20CNamedItemSearchTreeCFPCcRPPvRPQ220CNamedItemSearchTree5CNode(
        self, name, &result, &node);
    return result;
}
}

extern "C" {
extern void Locate__Q220CNamedItemSearchTree5CNodeFPCcRPPvRPQ220CNamedItemSearchTree5CNodePFPvPCv_PCcPCv(
    void*, void*, void*, void*, void*, void*, void*);

// 0x8012F728 (48 bytes): LocateNode — loads ctx[0], ctx[1], ctx[2] and
// forwards to Locate with self as the seventh argument. NEAR-MISS (52/48):
// ProDG allocates the load base to r11 and copies it to r9 for the seventh
// arg (mr r11,r3; mr r9,r11); retail instead saves self straight into r9
// (mr r9,r3) and loads from it. Seven source formulations (direct deref,
// ctx local, reordered locals, void** param) all reproduce the r11+copy
// form — register-allocation wall, left stubbed for re-probe.
void LocateNode__20CNamedItemSearchTreeCFPCcRPPvRPQ220CNamedItemSearchTree5CNode(
        void* self, const char* name, void** out1, void** out2) {
    Locate__Q220CNamedItemSearchTree5CNodeFPCcRPPvRPQ220CNamedItemSearchTree5CNodePFPvPCv_PCcPCv(
        ((void**)self)[0], (void*)name, out1, out2,
        ((void**)self)[1], ((void**)self)[2], self);
}
}

extern "C" {
// 0x8012F758 (300 bytes): fn_8012F758
void fn_8012F758() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8012F884 (1760 bytes): fn_8012F884 — 9-arg signature for the fn_8013011C
// call site; body still a stub.
void fn_8012F884(void*, int, int, float, float, float, float, float, int) {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern char lbl_802B16E8[];
extern void fn_801300AC(void*);
extern void fn_8024B4D8(void*, void*, void*);
extern void fn_8024B450(void*, void*, void*);

// 0x8012FF64 (116 bytes): fn_8012FF64 — install lbl_802B16E8 at +76,
// run fn_8024B4D8 on the second scratch buffer, drain a count of 1,
// reset via fn_801300AC, then call fn_8024B450 with the first buffer.
void fn_8012FF64(void* self, void* arg, void* third) {
    *(void**)((char*)self + 76) = lbl_802B16E8;
    char b[16];
    char a[16];
    fn_8024B4D8(self, a, third);
    int i = 1;
    while (i != 0) {
        i--;
    }
    fn_801300AC(self);
    *(int*)b = i;
    fn_8024B450(self, arg, b);
}
}

extern "C" {
// 0x8012FFD8 (212 bytes): fn_8012FFD8
void fn_8012FFD8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern float lbl_802702F0;
extern float lbl_802702F4;

// 0x801300AC (108 bytes): fn_801300AC — initialise the float/int
// fields from the two globals lbl_802702F0 / lbl_802702F4 and -1 bytes.
void fn_801300AC(void* self) {
    char* s = (char*)self;
    float a = lbl_802702F0;
    float b = lbl_802702F4;
    *(int*)(s + 20) = 0;
    *(int*)(s + 16) = -1;
    *(float*)(s + 60) = b;
    *(float*)(s + 44) = a;
    *(float*)(s + 28) = a;
    *(float*)(s + 24) = a;
    *(float*)(s + 32) = b;
    *(float*)(s + 36) = b;
    *(int*)(s + 40) = 1;
    *(float*)(s + 48) = a;
    *(float*)(s + 52) = b;
    *(float*)(s + 56) = b;
    *(int*)(s + 64) = 1;
    *(volatile signed char*)(s + 71) = -1;
    *(volatile signed char*)(s + 68) = -1;
    *(volatile signed char*)(s + 70) = -1;
    *(volatile signed char*)(s + 69) = -1;
    *(int*)(s + 72) = 1;
}
}

extern "C" {
// 0x80130118 (4 bytes): fn_80130118
void fn_80130118() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void fn_8012F884(void*, int, int, float, float, float, float, float, int);

// 0x8013011C (76 bytes): fn_8013011C — when self[0x28] is non-zero, forward
// the sprite fields to fn_8012F884. Register mapping (retail): r4 = self[0x14],
// r5 = self[0x10], r6 = 0, f1 = self[0x18], f2 = self[0x1c], f3 = self[0x3c],
// f4 = self[0x20], f5 = self[0x24].
void fn_8013011C(void* self) {
    if (*(int*)((char*)self + 0x28) != 0) {
        float f1 = *(float*)((char*)self + 0x18);
        float f2 = *(float*)((char*)self + 0x1c);
        int a1 = *(int*)((char*)self + 0x14);
        int a2 = *(int*)((char*)self + 0x10);
        float f3 = *(float*)((char*)self + 0x3c);
        float f4 = *(float*)((char*)self + 0x20);
        float f5 = *(float*)((char*)self + 0x24);
        fn_8012F884(self, a1, a2, f1, f2, f3, f4, f5, 0);
    }
}
}

extern "C" {
// 0x80130168 (188 bytes): fn_80130168
void fn_80130168() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80130224 (64 bytes): fn_80130224
void fn_80130224() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80130264 (12 bytes): fn_80130264 — stfs f2, 0x1c(r3); stfs f1, 0x18(r3)
// volatile keeps retail's store order.
void fn_80130264(void* self, float a, float b) {
    *(volatile float*)((char*)self + 0x1c) = b;
    *(volatile float*)((char*)self + 0x18) = a;
}
}

extern "C" {
// 0x80130270 (12 bytes): fn_80130270 — stfs f2, 0x24(r3); stfs f1, 0x20(r3)
// volatile keeps retail's store order.
void fn_80130270(void* self, float a, float b) {
    *(volatile float*)((char*)self + 0x24) = b;
    *(volatile float*)((char*)self + 0x20) = a;
}
}

extern "C" {
// 0x8013027C (120 bytes): fn_8013027C — two indirect calls through
// the object at self+76: fn at +44/+52 with first arg self plus the
// halfword offsets at +40/+48, float args preserved across the first.
void fn_8013027C(void* self, void* second, float p1, float p2, float a, float b) {
    char buf[16];
    void* p = buf;
    (void)p;
    void* vt = *(void**)((char*)self + 76);
    typedef void (*Fn1)(void*, void*, float, float, float, float);
    Fn1 fn1 = (Fn1)*(void**)((char*)vt + 44);
    fn1((char*)self + *(short*)((char*)vt + 40), second, p1, p2, a, b);
    vt = *(void**)((char*)self + 76);
    typedef void (*Fn2)(void*, float, float);
    Fn2 fn2 = (Fn2)*(void**)((char*)vt + 52);
    fn2((char*)self + *(short*)((char*)vt + 48), a, b);
}
}

extern "C" {
// 0x801302F4 (20 bytes): fn_801302F4 — stfs f4,0x38; f1,0x2c; f2,0x30; f3,0x34
// volatile keeps retail's store order.
void fn_801302F4(void* self, float a, float b, float c, float d) {
    *(volatile float*)((char*)self + 0x38) = d;
    *(volatile float*)((char*)self + 0x2c) = a;
    *(volatile float*)((char*)self + 0x30) = b;
    *(volatile float*)((char*)self + 0x34) = c;
}
}

extern "C" {
// 0x80130308 (8 bytes): fn_80130308 — stfs f1, 0x3c(r3)
void fn_80130308(void* self, float value) {
    *(float*)((char*)self + 0x3c) = value;
}
}

extern "C" {
// 0x80130310 (12 bytes): fn_80130310 — lwz r0, 0(r4); stw r0, 0x44(r3)
void fn_80130310(void* self, const void* source) {
    *(int*)((char*)self + 0x44) = *(const int*)source;
}
}

extern "C" {
// 0x8013031C (336 bytes): fn_8013031C
void fn_8013031C() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8013046C (28 bytes): fn_8013046C — self-return keeps the destination
// pseudo live so ProDG emits retail's mr r11,r3 base copy; stores go through
// r11 in retail order [4] (lbl_802B1730) then [0].
extern const char lbl_802B1730[];

void* fn_8013046C(void* self) {
    char* base = (char*)self;
    *(void**)(base + 4) = (void*)lbl_802B1730;
    *(int*)base = 0;
    return self;
}
}

extern "C" {
extern void fn_801305D4(void*, int);

// 0x80130488 (92 bytes): fn_80130488 — install lbl_802B1730 at +4,
// release the link at +0 via fn_801305D4(link, 3), then delete self
// when flag & 1.
void fn_80130488(void* self, unsigned int flag) {
    *(void**)((char*)self + 4) = (void*)lbl_802B1730;
    void* link = *(void**)self;
    if (link != 0) {
        fn_801305D4(link, 3);
    }
    if (flag & 1) {
        __builtin_delete(self);
    }
}
}

extern "C" {
// 0x801304E4 (12 bytes): fn_801304E4 — li r0, 0; stw r0, 0(r3)
void fn_801304E4(void* self) {
    *(int*)self = 0;
}
}

extern "C" {
extern void* fn_8013058C(void*);
extern int fn_801306B4(void*, void*, int);

// 0x801304F0 (88 bytes): fn_801304F0 — lazily allocate/construct the
// object at self[0] (28 bytes, fn_8013058C), then fn_801306B4(obj,
// arg, 100).
void fn_801304F0(void* self, void* arg) {
    if (*(void**)self == 0) {
        *(void**)self = fn_8013058C(__nw__FUi(28));
    }
    fn_801306B4(*(void**)self, arg, 100);
}
}

extern "C" {
extern void fn_801305D4(void*, int);

// 0x80130548 (68 bytes): fn_80130548 — when the link at self[0] is non-null,
// release it via fn_801305D4(link, 3) (which deletes it), then zero self[0].
// The loaded link doubles as the compare value and the call's first argument
// (retail: lwz r3,0(r31); cmpwi r3,0; bl with r3 still holding the link).
void fn_80130548(void* self) {
    void* link = *(void**)self;
    if (link != 0) {
        fn_801305D4(link, 3);
    }
    *(void**)self = 0;
}
}

extern "C" {
extern void fn_8024B72C(void*, void*);

// 0x8013058C (72 bytes): fn_8013058C — CAnimLink ctor (suggested name): zero
// self[0], self[4] and self[8], then init the container at self+12 via
// fn_8024B72C(self+12, &slot); returns self.
void* fn_8013058C(void* self) {
    volatile int* p = (volatile int*)self;
    char a;
    char* pa = &a;
    p[2] = 0;
    char* container = (char*)self + 12;
    p[0] = 0;
    p[1] = 0;
    fn_8024B72C(container, pa);
    return self;
}
}

extern "C" {
extern void fn_8024B56C(void*, int);
extern void fn_80130620(void*);

// 0x801305D4 (76 bytes): fn_801305D4 — CAnimLink dtor (suggested name):
// fn_80130620(self), release the container at self+12 via fn_8024B56C(self+12,
// 2), then delete self when the low bit of the flag argument is set.
void fn_801305D4(void* self, int flags) {
    fn_80130620(self);
    fn_8024B56C((char*)self + 12, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}

extern "C" {
// 0x80130620 (148 bytes): fn_80130620 — (void*) signature for the fn_801305D4
// call site; body still a stub.
void fn_80130620(void*) {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void fn_80130710(void*);
extern void fn_8024B764(void*, void*);

// 0x801306B4 (92 bytes): fn_801306B4 — when arg is non-null, insert it
// into the vector at self+12 via fn_8024B764, then fn_80130710 and
// return (end - start) >> 2.
int fn_801306B4(void* self, void* arg, int count) {
    void* tmp = arg;
    if (arg != 0) {
        fn_8024B764((char*)self + 12, &tmp);
    }
    fn_80130710(self);
    char* base = (char*)self + 12;
    return (*(int*)(base + 8) - *(int*)(base + 4)) >> 2;
}
}

extern "C" {
extern int fn_80130810(void*, void*);


// 0x80130710 (128 bytes): fn_80130710 — clear bit 1 at +8, scan the
// word vector at +12; set bit 1 and stop at the first entry whose
// field 0 is self or for which fn_80130810 returns non-zero.
struct VecHdr { int dummy; int* start; int* end; };
void fn_80130710(void* self) {
    *(int*)((char*)self + 8) &= ~0x1FFFFFFF;
    VecHdr* vec = (VecHdr*)((char*)self + 12);
    int* p = vec->start;
    while (p != vec->end) {
        void* entry = *(void**)p;
        if (*(void**)entry == self) {
            *(int*)((char*)self + 8) |= 2;
            break;
        }
        if (fn_80130810(entry, self) != 0) {
            *(int*)((char*)self + 8) |= 2;
            break;
        }
        p++;
    }
}
}

extern "C" {
extern void fn_801308C0(void*, void*);

// 0x80130790 (128 bytes): fn_80130790 — walk the word vector at +12,
// zeroing entries whose field 0 is self and calling fn_801308C0 on
// the rest, then clear bit 1 at +8.
void fn_80130790(void* self) {
    int* p = (int*)*(int*)((char*)self + 16);
    char* base = (char*)self + 12;
    while (p != (int*)*(int*)(base + 8)) {
        void* entry = *(void**)p;
        if (*(void**)entry == self) {
            *(void**)entry = 0;
        } else {
            fn_801308C0(entry, self);
        }
        p++;
    }
    *(int*)((char*)self + 8) &= ~2;
}
}

extern "C" {
// 0x80130810 (176 bytes): fn_80130810
int fn_80130810(void*, void*) {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801308C0 (152 bytes): fn_801308C0
void fn_801308C0(void*, void*) {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80130958 (764 bytes): fn_80130958
void fn_80130958() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80130C54 (1148 bytes): fn_80130C54
void fn_80130C54() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801310D0 (468 bytes): fn_801310D0
void fn_801310D0() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801312A4 (252 bytes): fn_801312A4
void fn_801312A4() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void* __ct__14CCollisionPartFQ214CCollisionPart8KindType(void*, int);
extern char lbl_802B1758[];
extern float lbl_802703CC;

// 0x801313A0 (88 bytes): __ct__17CBoxCollisionPartFv — base ctor with
// kind 2, install lbl_802B1758 at +52, set the three floats at +56..64
// from lbl_802703CC; return self.
void* __ct__17CBoxCollisionPartFv(void* self) {
    __ct__14CCollisionPartFQ214CCollisionPart8KindType(self, 2);
    *(void**)((char*)self + 52) = lbl_802B1758;
    float v = lbl_802703CC;
    volatile float* p = (volatile float*)((char*)self + 56);
    p[1] = v;
    p[2] = v;
    *(volatile float*)((char*)self + 56) = v;
    return self;
}
}

extern "C" {
extern float x_sqrt__Ff(float);


// 0x801313F8 (80 bytes): fn_801313F8 — store 2 * length of the vector
// at +56/+60/+64 into +44.
void fn_801313F8(void* self) {
    float y = *(float*)((char*)self + 56);
    char* base = (char*)self + 56;
    float x = *(float*)(base + 4);
    float z = *(float*)(base + 8);
    float len = y * y + x * x + z * z;
    *(float*)((char*)self + 44) = x_sqrt__Ff(len) * 2.0f;
}
}

extern "C" {
// 0x80131448 (172 bytes): fn_80131448
void fn_80131448() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern float lbl_802703D0;
extern void fn_80130958(void*, void*, void*);

// 0x801314F4 (120 bytes): fn_801314F4 — build three stack buffers
// (global-filled, doubled vector, arg field) and call fn_80130958.
void fn_801314F4(void* self, void* arg) {
    float a[3];
    float b[3];
    int c;
    a[0] = lbl_802703D0;
    a[1] = lbl_802703D0;
    a[2] = lbl_802703D0;
    b[0] = *(float*)((char*)self + 56) * 2.0f;
    b[1] = *(float*)((char*)self + 60) * 2.0f;
    b[2] = *(float*)((char*)self + 64) * 2.0f;
    c = *(int*)arg;
    fn_80130958(a, b, &c);
}
}

extern "C" {
// 0x8013156C (164 bytes): fn_8013156C
void fn_8013156C() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80131610 (968 bytes): fn_80131610
void fn_80131610() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801319D8 (808 bytes): fn_801319D8
void fn_801319D8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80131D00 (1412 bytes): fn_80131D00
void fn_80131D00() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80132284 (1660 bytes): fn_80132284
void fn_80132284() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80132900 (472 bytes): fn_80132900
void fn_80132900() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80132AD8 (500 bytes): fn_80132AD8
void fn_80132AD8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80132CCC (424 bytes): fn_80132CCC
void fn_80132CCC() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80132E74 (716 bytes): fn_80132E74
void fn_80132E74() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80133140 (3448 bytes): fn_80133140
void fn_80133140() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80133EB8 (460 bytes): fn_80133EB8
void fn_80133EB8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void __dt__8CPosTypeFv(void*);
extern void Reset__8x_bitmapFv(void*);
// 0x80134084 (120 bytes): fn_80134084
void fn_80134084(void* self, int flag) {
    if ((*(unsigned short*)((char*)self + 26) & 1) != 0) {
        __dt__8CPosTypeFv(*(void**)((char*)self + 4));
    }
    if ((*(unsigned short*)((char*)self + 26) & 2) != 0
        && *(int*)((char*)self + 12) > 0) {
        __dt__8CPosTypeFv(*(void**)self);
    }
    Reset__8x_bitmapFv(self);
    if ((flag & 1) != 0) {
        __builtin_delete(self);
    }
}
}

// 0x801340FC (236 bytes): x_bitmap::SetupBitmap
void x_bitmap::SetupBitmap() {
    // Fog, debug fonts and spatial tree routine
}

extern "C" {
// 0x801341E8 (76 bytes): SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii
// — x_bitmap::SetupRenderTargetBitmap(format, width, height): format byte at
// 0x1d, width/height halfwords at 0x10/0x14 and 0x12/0x16, flags |= 0x10 at
// 0x1a, byte 0x1e = 1, bytes 0x1c/0x1f = 0, and the four word fields cleared.
void SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii(
        void* self, int format, int width, int height) {
    char* p = (char*)self;
    unsigned short flags = *(unsigned short*)(p + 0x1a);
    flags |= 0x10;
    p[0x1f] = 0;
    p[0x1d] = format;
    p[0x1c] = 0;
    *(unsigned short*)(p + 0x14) = width;
    *(unsigned short*)(p + 0x16) = height;
    p[0x1e] = 1;
    *(unsigned short*)(p + 0x1a) = flags;
    *(unsigned short*)(p + 0x10) = width;
    *(unsigned short*)(p + 0x12) = height;
    int* w = (int*)p;
    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
    w[3] = 0;
}
}

extern "C" {
extern int lbl_8030AC34;
extern int lbl_8030AC38;
extern int lbl_8030AC3C;
extern int lbl_8030AC4C;
extern int lbl_8030AC54;
extern int lbl_8030AC58;
extern int lbl_8030AC5C;
extern unsigned char lbl_8030AC63;

// 0x80134234 (32 bytes): fn_80134234
void fn_80134234() {
    unsigned int base = lbl_8030AC38;
    lbl_8030AC3C = *(unsigned char*)(base + lbl_8030AC34);
}
}

extern "C" {
// 0x80134254 (36 bytes): fn_80134254
void fn_80134254() {
    unsigned int base = lbl_8030AC38;
    lbl_8030AC3C = *(unsigned short*)(base + lbl_8030AC34 * 2);
}
}

extern "C" {
// 0x80134278 (36 bytes): fn_80134278
void fn_80134278() {
    unsigned int base = lbl_8030AC38;
    lbl_8030AC3C = *(int*)(base + lbl_8030AC34 * 4);
}
}

extern "C" {
// 0x8013429C (68 bytes): fn_8013429C — pack the three bytes at
// lbl_8030AC38 + 3 * lbl_8030AC34 into the word lbl_8030AC3C (big-endian byte
// order: b0 << 16 | b1 << 8 | b2). lbl_8030AC34/38/3C are declared int in the
// fn_80134234 block above. The offset-plus-base address form makes ProDG emit
// retail's add r10,r9,r8 (off+base) and the lbzx/lbz pair.
void fn_8013429C() {
    unsigned int idx = (unsigned int)lbl_8030AC34;
    unsigned int off = idx * 3u;
    unsigned char* base = (unsigned char*)lbl_8030AC38;
    unsigned char* p = (unsigned char*)((int)off + (int)base);
    lbl_8030AC3C = (int)(((unsigned int)p[0] << 16)
        | ((unsigned int)p[1] << 8)
        | (unsigned int)p[2]);
}
}

extern "C" {
// 0x801342E0 (92 bytes): fn_801342E0
void fn_801342E0() {
    int state = lbl_8030AC34;
    int v;
    if ((state & 1) != 0) {
        unsigned int base = *(volatile int*)&lbl_8030AC38;
        v = *(unsigned char*)(base + (state >> 1)) & 0x0F;
    } else {
        unsigned int base = *(volatile int*)&lbl_8030AC38;
        v = *(unsigned char*)(base + (state >> 1)) >> 4;
    }
    v <<= 4;
    lbl_8030AC3C = (v << 16) | (v << 8) | v;
}
}

extern "C" {
// 0x8013433C (48 bytes): fn_8013433C — read byte b at [lbl_8030AC38 +
// lbl_8030AC34], store (b<<16)|(b<<8)|b to lbl_8030AC3C (byte-replicate).
// lbl_8030AC34/38/3C are declared int in the fn_80134234 block above.
void fn_8013433C() {
    unsigned int base = lbl_8030AC38;
    unsigned char b = *(unsigned char*)(base + lbl_8030AC34);
    lbl_8030AC3C = (b << 16) | (b << 8) | b;
}
}

extern "C" {
extern int lbl_8030AC40;
extern int lbl_8030AC44;
extern unsigned short lbl_8030AC4A;

// 0x8013436C (36 bytes): fn_8013436C — array[lbl_8030AC40] = lbl_8030AC4A
// (halfword store at base+index*2; retail add r9,r9,r9; sthx).
void fn_8013436C() {
    unsigned int base = lbl_8030AC44;
    *(unsigned short*)(base + lbl_8030AC40 * 2) = lbl_8030AC4A;
}
}

extern "C" {
extern int lbl_8030AC48;

// 0x80134390 (36 bytes): fn_80134390 — array[lbl_8030AC40] = lbl_8030AC48
// (word store at base+index*4; retail slwi r9,r9,2; stwx).
void fn_80134390() {
    unsigned int base = lbl_8030AC44;
    *(int*)(base + lbl_8030AC40 * 4) = lbl_8030AC48;
}
}

extern "C" {
// 0x801343B4 (108 bytes): fn_801343B4
void fn_801343B4() {
    unsigned int base = *(volatile int*)&lbl_8030AC44;
    unsigned int off = 3u * (unsigned int)*(volatile int*)&lbl_8030AC40;
    *(unsigned char*)(base + off) = (unsigned char)
        (((*(volatile int*)&lbl_8030AC48 & 0xFF00) >> 8) << 24);
    base = *(volatile int*)&lbl_8030AC44;
    off = 3u * (unsigned int)*(volatile int*)&lbl_8030AC40;
    char* dst = (char*)base + off;
    dst[1] = (unsigned char)(*(volatile int*)&lbl_8030AC48 & 0xFF);
    base = *(volatile int*)&lbl_8030AC44;
    off = 3u * (unsigned int)*(volatile int*)&lbl_8030AC40;
    dst = (char*)base + off;
    dst[2] = *(volatile unsigned char*)((char*)&lbl_8030AC48 + 3);
}
}

extern "C" {
extern int lbl_8030AC50;

// 0x80134420 (40 bytes): fn_80134420 — read byte b at [lbl_8030AC50 +
// lbl_8030AC4C], store to lbl_8030AC54 then lbl_8030AC34. Referencing AC54
// first makes GCC materialize AC54->r7 / AC34->r11 (retail's assignment); the
// store scheduler then emits retail's AC34-first order. lbl_8030AC34/4C/54
// are declared int in the fn_80134234 block.
void fn_80134420() {
    unsigned int base = lbl_8030AC50;
    unsigned char b = *(unsigned char*)(base + lbl_8030AC4C);
    lbl_8030AC54 = b;
    lbl_8030AC34 = b;
}
}

extern "C" {
// 0x80134448 (92 bytes): fn_80134448
void fn_80134448() {
    int state = lbl_8030AC4C;
    int* out = &lbl_8030AC54;
    int v;
    if ((state & 1) != 0) {
        unsigned int base = *(volatile int*)&lbl_8030AC50;
        v = *(unsigned char*)(base + (state >> 1)) & 0x0F;
    } else {
        unsigned int base = *(volatile int*)&lbl_8030AC50;
        v = *(unsigned char*)(base + (state >> 1)) >> 4;
    }
    *out = v;
    lbl_8030AC34 = lbl_8030AC54;
}
}

extern "C" {
// 0x801344A4 (28 bytes): fn_801344A4
void fn_801344A4() {
    lbl_8030AC54 = lbl_8030AC4C;
    lbl_8030AC34 = lbl_8030AC4C;
}
}

extern "C" {
// 0x801344C0 (28 bytes): fn_801344C0
void fn_801344C0() {
    lbl_8030AC54 = lbl_8030AC4C;
    lbl_8030AC34 = lbl_8030AC4C;
}
}

extern "C" {
// 0x801344DC (28 bytes): fn_801344DC
void fn_801344DC() {
    lbl_8030AC54 = lbl_8030AC4C;
    lbl_8030AC34 = lbl_8030AC4C;
}
}

extern "C" {
// 0x801344F8 (32 bytes): fn_801344F8
void fn_801344F8() {
    const char* base = (const char*)(unsigned int)lbl_8030AC5C;
    *(unsigned char*)(base + lbl_8030AC58) = lbl_8030AC63;
}
}

extern "C" {
// 0x80134518 (96 bytes): fn_80134518
void fn_80134518() {
    int state = lbl_8030AC58;
    if ((state & 1) != 0) {
        unsigned int base = *(volatile int*)&lbl_8030AC5C;
        unsigned char g = *(volatile unsigned char*)&lbl_8030AC63;
        unsigned char a = *(unsigned char*)(base + (state >> 1));
        unsigned char r = (unsigned char)(a & 0x0F);
        r |= (unsigned char)(g & 0x0F);
        *(unsigned char*)(base + (state >> 1)) = r;
    } else {
        unsigned int base = *(volatile int*)&lbl_8030AC5C;
        unsigned char g = *(volatile unsigned char*)&lbl_8030AC63;
        unsigned char a = *(unsigned char*)(base + (state >> 1));
        unsigned char r = (unsigned char)(a & 0x0F);
        r |= (unsigned char)((g & 0x0F) << 4);
        *(unsigned char*)(base + (state >> 1)) = r;
    }
}
}

extern "C" {
// 0x80134578 (32 bytes): fn_80134578
void fn_80134578(void* self, int value) {
    int field8 = *(int*)((char*)self + 8);
    int fieldC = *(int*)((char*)self + 0xc);
    *(int*)((char*)self + 4) = value;
    value = value + field8;
    if (fieldC <= 0) {
        return;
    }
    *(int*)self = value;
}
}

extern "C" {
// 0x80134598 (72 bytes): Reset__8x_bitmapFv — x_bitmap::Reset: clear the four
// word fields (0x00-0x0c), the halfword fields 0x10-0x16 and 0x1a, the flag
// halfword 0x18 = -1, byte 0x1c = 0, 0x1d = -1, 0x1e = 0 and 0x1f = 0.
void Reset__8x_bitmapFv(void* self) {
    char* p = (char*)self;
    int neg = -1;
    p[0x1d] = (char)neg;
    p[0x1f] = 0;
    *(unsigned short*)(p + 0x1a) = 0;
    int* w = (int*)p;
    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
    w[3] = 0;
    *(unsigned short*)(p + 0x10) = 0;
    *(unsigned short*)(p + 0x12) = 0;
    *(unsigned short*)(p + 0x14) = 0;
    *(unsigned short*)(p + 0x16) = 0;
    *(unsigned short*)(p + 0x18) = (unsigned short)neg;
    p[0x1c] = 0;
    p[0x1e] = 0;
}
}

extern "C" {
// 0x801345E0 (172 bytes): fn_801345E0
void fn_801345E0() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void x_memcpy_pointer(void*, void*, int);
// 0x8013468C (108 bytes): fn_8013468C
void fn_8013468C(void* self, void* arg) {
    if (self != arg) {
        x_memcpy_pointer(self, arg, 32);
    }
    char* next = (char*)arg;
    next += 32;
    if (*(int*)((char*)self + 12) > 0) {
        *(void**)self = next + *(int*)((char*)self + 8);
    }
    *(int*)((char*)self + 4) = (int)next;
    unsigned int v = *(unsigned short*)((char*)self + 26);
    v = (v >> 29) << 29;
    *(unsigned short*)((char*)self + 26) = (unsigned short)v;
}
}

extern "C" {
// 0x801346F8 (184 bytes): fn_801346F8
void fn_801346F8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void x_InitSTDIO();
extern void x_InitTime();

// 0x801347B0 (40 bytes): x_Init — x_MemoryInit, x_InitSTDIO, x_InitTime.
extern void x_MemoryInit();

void x_Init() {
    x_MemoryInit();
    x_InitSTDIO();
    x_InitTime();
}
}

extern "C" {
extern void x_KillSTDIO();
extern void fn_8013ACB4();
extern void x_MemoryKill__Fv();

// 0x801347D8 (40 bytes): x_Kill — x_KillSTDIO, x_MemoryKill, fn_8013ACB4.
void x_Kill() {
    x_KillSTDIO();
    x_MemoryKill__Fv();
    fn_8013ACB4();
}
}

extern "C" {
// 0x80134800 (220 bytes): x_floor__Ff
void x_floor__Ff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801348DC (268 bytes): x_fmod__Fff
void x_fmod__Fff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801349E8 (360 bytes): x_log__Ff
void x_log__Ff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80134B50 (212 bytes): x_ldexp__Ffi
void x_ldexp__Ffi() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80134C24 (2052 bytes): x_pow__Fff
void x_pow__Fff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80135428 (284 bytes): fn_80135428
void fn_80135428() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80135544 (304 bytes): fn_80135544
void fn_80135544() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80135674 (324 bytes): fn_80135674
void fn_80135674() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801357B8 (304 bytes): fn_801357B8
void fn_801357B8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801358E8 (328 bytes): fn_801358E8
void fn_801358E8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80135A30 (272 bytes): x_sin__Ff
void x_sin__Ff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80135B40 (236 bytes): x_asin__Ff
void x_asin__Ff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80135C2C (464 bytes): x_atan2__Fff
void x_atan2__Fff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80135DFC (328 bytes): x_sincos__FfRfRf
void x_sincos__FfRfRf() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80135F44 (308 bytes): x_round__Fff
void x_round__Fff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80136078 (468 bytes): fn_80136078
void fn_80136078() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8013624C (60 bytes): fn_8013624C — (int, int) signature for the wrapper
// call sites below; body still a stub.
void fn_8013624C(int, int) {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80136288 (100 bytes): x_sqrt__Ff
float x_sqrt__Ff(float) {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801362EC (192 bytes): x_ceil__Ff
void x_ceil__Ff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801363AC (44 bytes): x_log10__Ff
void x_log10__Ff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801363D8 (152 bytes): fn_801363D8
void fn_801363D8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80136470 (92 bytes): fn_80136470
void fn_80136470() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801364CC (76 bytes): x_1oversqrt__Ff
void x_1oversqrt__Ff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80136518 (44 bytes): x_cos__Ff
void x_cos__Ff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80136544 (52 bytes): x_tan__Ff
void x_tan__Ff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80136578 (44 bytes): x_acos__Ff
void x_acos__Ff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801365A4 (176 bytes): x_atan__Ff
void x_atan__Ff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80136654 (184 bytes): x_ModAngle__Ff
void x_ModAngle__Ff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8013670C (216 bytes): x_ModAngle2__Ff
void x_ModAngle2__Ff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801367E4 (220 bytes): x_MinAngleDiff__Fff
void x_MinAngleDiff__Fff() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801368C0 (44 bytes): fn_801368C0 — wrapper: fn_8013624C(1, 0xFFFF).
void fn_801368C0() {
    fn_8013624C(1, 0xFFFF);
}
}

extern "C" {
// 0x801368EC (404 bytes): x_MemoryInit
void x_MemoryInit() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80136A80 (332 bytes): fn_80136A80
void fn_80136A80() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80136BCC (260 bytes): x_SmallBlockKill
void x_SmallBlockKill() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80136CD0 (2312 bytes): fn_80136CD0
void fn_80136CD0(const char*, int) {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801375D8 (748 bytes): fn_801375D8
void fn_801375D8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801378C4 (812 bytes): fn_801378C4
void fn_801378C4() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80137BF0 (412 bytes): FindAlignedMemory__FPP11s_mem_blockPPUcii
void FindAlignedMemory__FPP11s_mem_blockPPUcii() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80137D8C (812 bytes): x_fn_hmalloc__FiPCci
void x_fn_hmalloc__FiPCci() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x801380B8 (484 bytes): fn_801380B8
void fn_801380B8() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8013829C (192 bytes): __dt__8CPosTypeFv
void __dt__8CPosTypeFv() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x8013835C (48 bytes): DefaultAllocateFunction(unsigned int) —
// x_fn_hmalloc(size, 5, "", 0); lbl_80271610 is a four-byte zero word.
extern const char lbl_80271610[];
extern void* x_fn_hmalloc_tail_ref(void*, int, const char*, int)
    __asm__("x_fn_hmalloc__FiPCci");

void* DefaultAllocateFunction__FUi(unsigned int size) {
    return x_fn_hmalloc_tail_ref((void*)size, 5, lbl_80271610, 0);
}
}

extern "C" {
// 0x8013838C (44 bytes): fn_8013838C — x_fn_hmalloc(arg1, 5, arg2, arg3);
// retail shuffles b to r5 and c to r6 around the constant 5 in r4.
void* fn_8013838C(void* a, void* b, void* c) {
    return x_fn_hmalloc_tail_ref(a, 5, (const char*)b, (int)c);
}
}

extern "C" {
// 0x801383B8 (144 bytes): x_MemoryKill__Fv
void x_MemoryKill__Fv() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
// 0x80138448 (240 bytes): fn_80138448
void fn_80138448() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void* _GlobalHead;

// 0x80138538 (56 bytes): x_TotalMemoryFree — sum the sizes (0x14) of the
// _GlobalHead list blocks whose type halfword (0x1C) equals 1; leaf loop,
// retail fuses the null-list exit into beqlr.
unsigned int x_TotalMemoryFree__Fv() {
    char* block = (char*)_GlobalHead;
    unsigned int total = 0;
    while (block) {
        if (*(unsigned short*)(block + 0x1C) == 1) {
            total += *(unsigned int*)(block + 0x14);
        }
        block = *(char**)(block + 0x8);
    }
    return total;
}
}

extern "C" {
// 0x80138570 (12 bytes): x_TotalAllocatedBlocks__Fv — reads the .bss counter
extern int _NumAllocs;
int x_TotalAllocatedBlocks__Fv() {
    return _NumAllocs;
}
}

extern "C" {
extern void* lbl_802A6714;
extern void x_printf__FPCce(const char*, ...);
extern void x_fprintf__FPUiPCce(void*, const char*, ...);

// 0x8013857C (72 bytes): PrintDumpInfo__FPCc — when the dump FILE* at
// lbl_802A6714 is null, x_printf to stdout; otherwise x_fprintf to it. The
// null case is the fall-through path (retail: cmpwi; bne- over the x_printf
// call into the x_fprintf block).
void PrintDumpInfo__FPCc(const char* text) {
    if (lbl_802A6714 == 0) {
        x_printf__FPCce(text);
    } else {
        x_fprintf__FPUiPCce(lbl_802A6714, text);
    }
}
}

extern "C" {
// 0x801385C4 (44 bytes): x_DumpHeapInfo2 — fn_80136CD0("HeapDump.txt", 0).
extern const char lbl_80271AB0[];

void x_DumpHeapInfo2() {
    fn_80136CD0(lbl_80271AB0, 0);
}
}

extern "C" {
// 0x801385F0 (244 bytes): fn_801385F0
void fn_801385F0() {
    // Rendering fog effects, debug fonts, buffered lines, and named item trees
}
}

extern "C" {
extern void* __ct__8CPosTypeFUi(void*, int, const char*, int);

// 0x801386E4 (44 bytes): fn_801386E4 — __ct__8CPosTypeFUi(arg1, 5, arg2,
// arg3); retail shuffles b to r5 and c to r6 around the constant 5.
void* fn_801386E4(void* a, void* b, void* c) {
    return __ct__8CPosTypeFUi(a, 5, (const char*)b, (int)c);
}
}

extern "C" {
extern void* fn_8013875C_ref(void*, int, const char*, int) __asm__("fn_8013875C");

// 0x80138710 (44 bytes): fn_80138710 — fn_8013875C(arg1, 5, arg2, arg3);
// retail shuffles b to r5 and c to r6 around the constant 5.
void* fn_80138710(void* a, void* b, void* c) {
    return fn_8013875C_ref(a, 5, (const char*)b, (int)c);
}
}

extern "C" {
// 0x8013873C (32 bytes): __ct__8CPosTypeFUi — tail call to x_fn_hmalloc with
// pass-through argument registers (retail sets no arguments before the bl).
void* __ct__8CPosTypeFUi(void* self, int type, const char* file, int line) {
    return x_fn_hmalloc_tail_ref(self, type, file, line);
}
}

extern "C" {
// 0x8013875C (32 bytes): fn_8013875C
extern "C" void fn_801380B8();

void fn_8013875C() {
    fn_801380B8();
}
}

extern "C" {
extern void* _GlobalHead;

// 0x8013877C (68 bytes): fn_8013877C — walk the _GlobalHead list to its last
// node (node->next == 0), then store the head at out1 and tail + tail[0x14]
// (the tail's size field) at out2.
void fn_8013877C(void** out1, void** out2) {
    void* node = _GlobalHead;
    while (node != 0) {
        void* next = *(void**)((char*)node + 8);
        if (next == 0) {
            break;
        }
        node = next;
    }
    *out1 = _GlobalHead;
    *out2 = (char*)node + ((int*)node)[5];
}
}

extern "C" {
// 0x801387C0 (8 bytes): fn_801387C0 — li r3, 0: returns null/zero
void* fn_801387C0(void) {
    return 0;
}
}

extern "C" {
// 0x801387C8 (100 bytes): fn_801387C8 — walk the _GlobalHead list for a node
// whose short at +28 is 0; on success store node+32, node[5], and -1.
int fn_801387C8(int* out1, int* out2, int* out3) {
    void* node = _GlobalHead;
    while (node != 0) {
        if (*(unsigned short*)((char*)node + 28) == 0) {
            *out1 = (int)((char*)node + 32);
            *out2 = ((int*)node)[5];
            *out3 = -1;
            return 1;
        }
        node = ((void**)node)[2];
    }
    *out1 = 0;
    *out2 = 0;
    *out3 = 0;
    return 0;
}
}

extern "C" {
// 0x8013882C (92 bytes): fn_8013882C — walk the list whose head is at
// self-24 for a node whose short at +28 is 0; on success store node+32,
// node[5], and -1.
int fn_8013882C(void* self, int* out1, int* out2, int* out3) {
    void* node = *(void**)((char*)self - 24);
    while (node != 0) {
        if (*(unsigned short*)((char*)node + 28) == 0) {
            *out1 = (int)((char*)node + 32);
            *out2 = ((int*)node)[5];
            *out3 = -1;
            return 1;
        }
        node = ((void**)node)[2];
    }
    *out1 = 0;
    *out2 = 0;
    *out3 = 0;
    return 0;
}
}

extern "C" {
// A non-variadic declaration is required: a variadic function-pointer call
// makes ProDG emit a retail-absent crclr before blrl (probe 2026-12-19).
extern void* (*MemoryHandlers)(unsigned int);

// 0x80138888 (44 bytes): __nw__FUi — operator new(unsigned int): tail call
// through the MemoryHandlers function pointer (.data word).
void* __nw__FUi(unsigned int size) {
    return MemoryHandlers(size);
}
}

extern "C" {
// 0x801388B4 (44 bytes): __nwa__FUiPCci — operator new[](unsigned int, const
// char*, int): same MemoryHandlers tail call with three arguments; the
// cast keeps the declaration non-variadic (no crclr).
void* __nwa__FUiPCci(unsigned int size, const char* file, int line) {
    return ((void* (*)(unsigned int, const char*, int))MemoryHandlers)(size, file, line);
}
}

extern "C" {
extern void (*PTR_x_free_00384f48)(void*);

// 0x801388E0 (44 bytes): __builtin_delete — operator delete(void*): tail
// call through the x_free handler pointer (.data word).
void __builtin_delete(void* p) {
    PTR_x_free_00384f48(p);
}
}

