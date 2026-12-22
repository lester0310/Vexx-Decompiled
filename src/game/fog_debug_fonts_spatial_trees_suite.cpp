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
extern void* fn_8012E68C(void*, void*, void*);
extern void fn_8012E6E4(void*, unsigned int);
extern char lbl_8030A468[], lbl_8030A490[], lbl_8030A4B8[], lbl_8030A4E0[];
extern char lbl_8030A508[], lbl_8030A530[], lbl_8030A558[], lbl_8030A580[];
extern char lbl_8030A5A8[], lbl_8030A5D0[], lbl_8030A5F8[], lbl_8030A620[];
extern char lbl_8030A648[], lbl_8030A670[], lbl_8030A698[], lbl_8030A6C0[];
extern char lbl_8030A6E8[], lbl_8030A710[], lbl_8030A738[], lbl_8030A760[];
extern char lbl_8030A788[], lbl_8030A7B0[], lbl_8030A7D8[], lbl_8030A800[];
extern char lbl_8026E48C[], lbl_8026E498[], lbl_8026E4A4[], lbl_8026E4B8[];
extern char lbl_8026E4C8[], lbl_8026E4E0[], lbl_8026E4F0[], lbl_8026E4FC[];
extern char lbl_8026E510[], lbl_8026E518[], lbl_8026E530[], lbl_8026E544[];
extern char lbl_8026E554[], lbl_8026E568[], lbl_8026E578[], lbl_8026E590[];
extern char lbl_8026E5A4[], lbl_8026E5B4[], lbl_8026E5C0[], lbl_8026E5D4[];
extern char lbl_8026E5E4[], lbl_8026E5F4[], lbl_8026E604[], lbl_8026E614[];

// 0x801236B8 (1024 bytes): fn_801236B8 — static init/dtor for 24 debug menu nodes.
void fn_801236B8(int init, int prio) {
    if ((unsigned int)prio != 0xFFFFu) {
        return;
    }
    if (init != 0) {
        fn_8012E68C(lbl_8030A468, lbl_8026E48C, 0);
        fn_8012E68C(lbl_8030A490, lbl_8026E498, lbl_8030A468);
        fn_8012E68C(lbl_8030A4B8, lbl_8026E4A4, lbl_8030A490);
        fn_8012E68C(lbl_8030A4E0, lbl_8026E4B8, lbl_8030A490);
        fn_8012E68C(lbl_8030A508, lbl_8026E4C8, lbl_8030A490);
        fn_8012E68C(lbl_8030A530, lbl_8026E4E0, lbl_8030A490);
        fn_8012E68C(lbl_8030A558, lbl_8026E4F0, lbl_8030A490);
        fn_8012E68C(lbl_8030A580, lbl_8026E4FC, lbl_8030A490);
        fn_8012E68C(lbl_8030A5A8, lbl_8026E510, lbl_8030A468);
        fn_8012E68C(lbl_8030A5D0, lbl_8026E518, lbl_8030A490);
        fn_8012E68C(lbl_8030A5F8, lbl_8026E530, lbl_8030A5A8);
        fn_8012E68C(lbl_8030A620, lbl_8026E544, lbl_8030A5A8);
        fn_8012E68C(lbl_8030A648, lbl_8026E554, lbl_8030A5A8);
        fn_8012E68C(lbl_8030A670, lbl_8026E568, lbl_8030A5A8);
        fn_8012E68C(lbl_8030A698, lbl_8026E578, lbl_8030A5A8);
        fn_8012E68C(lbl_8030A6C0, lbl_8026E590, lbl_8030A5A8);
        fn_8012E68C(lbl_8030A6E8, lbl_8026E5A4, lbl_8030A5A8);
        fn_8012E68C(lbl_8030A710, lbl_8026E5B4, lbl_8030A468);
        fn_8012E68C(lbl_8030A738, lbl_8026E5C0, lbl_8030A710);
        fn_8012E68C(lbl_8030A760, lbl_8026E5D4, lbl_8030A710);
        fn_8012E68C(lbl_8030A788, lbl_8026E5E4, lbl_8030A710);
        fn_8012E68C(lbl_8030A7B0, lbl_8026E5F4, lbl_8030A710);
        fn_8012E68C(lbl_8030A7D8, lbl_8026E604, lbl_8030A710);
        fn_8012E68C(lbl_8030A800, lbl_8026E614, lbl_8030A710);
    } else {
        fn_8012E6E4(lbl_8030A800, 2);
        fn_8012E6E4(lbl_8030A7D8, 2);
        fn_8012E6E4(lbl_8030A7B0, 2);
        fn_8012E6E4(lbl_8030A788, 2);
        fn_8012E6E4(lbl_8030A760, 2);
        fn_8012E6E4(lbl_8030A738, 2);
        fn_8012E6E4(lbl_8030A710, 2);
        fn_8012E6E4(lbl_8030A6E8, 2);
        fn_8012E6E4(lbl_8030A6C0, 2);
        fn_8012E6E4(lbl_8030A698, 2);
        fn_8012E6E4(lbl_8030A670, 2);
        fn_8012E6E4(lbl_8030A648, 2);
        fn_8012E6E4(lbl_8030A620, 2);
        fn_8012E6E4(lbl_8030A5F8, 2);
        fn_8012E6E4(lbl_8030A5D0, 2);
        fn_8012E6E4(lbl_8030A5A8, 2);
        fn_8012E6E4(lbl_8030A580, 2);
        fn_8012E6E4(lbl_8030A558, 2);
        fn_8012E6E4(lbl_8030A530, 2);
        fn_8012E6E4(lbl_8030A508, 2);
        fn_8012E6E4(lbl_8030A4E0, 2);
        fn_8012E6E4(lbl_8030A4B8, 2);
        fn_8012E6E4(lbl_8030A490, 2);
        fn_8012E6E4(lbl_8030A468, 2);
    }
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
extern void fn_80231544(void*);
extern const float lbl_8026E67C;
extern const float lbl_8026E680;
extern const float lbl_8026E684;
extern const float lbl_8026E688;
extern const float lbl_8026E68C;
extern const float lbl_8026E690;
extern const float lbl_8026E694;
extern const float lbl_8026E698;

// 0x80123B10 (256 bytes): fn_80123B10 — initialize default fields and call
// fn_80231544 on subobject at self+0x44.
void* fn_80123B10(void* self) {
    float one = lbl_8026E67C;
    float k1000 = lbl_8026E680;
    int* ip = (int*)self;
    float* fp = (float*)self;
    fp[15] = k1000;
    ip[0] = 1;
    ip[1] = 1;
    ip[2] = 1;
    ip[3] = 1;
    ip[4] = 1;
    ip[5] = 1;
    ip[6] = 1;
    ip[7] = 1;
    ip[8] = 1;
    ip[9] = 0;
    ip[10] = 0;
    ip[11] = 0;
    ip[12] = 0;
    ip[13] = 0;
    fp[14] = one;
    fp[16] = one;
    float* sub = fp + 17;
    sub[0] = one;
    sub[1] = one;
    sub[2] = one;
    fn_80231544(sub);
    ip[20] = 0;
    fp[21] = lbl_8026E684;
    fp[22] = lbl_8026E688;
    fp[23] = lbl_8026E68C;
    fp[24] = lbl_8026E690;
    fp[25] = lbl_8026E694;
    fp[26] = lbl_8026E690;
    fp[27] = lbl_8026E694;
    fp[28] = lbl_8026E698;
    fp[29] = one;
    return self;
}
}

extern "C" {
extern const float lbl_8026E6E4;
extern const float lbl_8026E6E8;
extern const float lbl_8026E6EC;
extern const float lbl_8026E6F0;
extern const float lbl_8026E6F4;
extern const float lbl_8026E6F8;
extern const float lbl_8026E6FC;
extern const float lbl_8026E700;
extern char lbl_8030A828[];
extern char lbl_8030A850[];
extern char lbl_8030A884[];
extern char lbl_8030A8A0[];
extern char lbl_8030A8B0[];
extern char lbl_8030A8BC[];
extern char lbl_8030A908[];
extern char lbl_8030A930[];
extern char lbl_8030A938[];
extern char lbl_8030A96C[];
extern char lbl_8030A974[];
extern int lbl_8030A980;
extern char lbl_8030A984[];
extern char lbl_8030A998[];
extern char lbl_8030A9B4[];
extern char lbl_8030A9D4[];
extern char lbl_8030A9E8[];
extern int lbl_8030AA00;
extern char lbl_8030AA04[];
extern char lbl_8030AA38[];
extern char lbl_8030AAB0[];
extern void fn_80123F84(void*);
extern void fn_80123FA0(void*);
extern int fn_80123FC0(void*);

// 0x80123C10 (884 bytes): fn_80123C10 — static initializer for global config/debug objects.
void fn_80123C10(int init_p, int prio) {
    if (prio != 0xFFFF || init_p == 0) {
        return;
    }
    *(int*)(lbl_8030A828 + 0x00) = 0;
    *(int*)(lbl_8030A828 + 0x04) = 0;
    *(int*)(lbl_8030A828 + 0x08) = 1;
    *(int*)(lbl_8030A828 + 0x0c) = 1;
    *(int*)(lbl_8030A828 + 0x10) = 1;
    *(int*)(lbl_8030A828 + 0x14) = 0;
    *(int*)(lbl_8030A828 + 0x18) = 0;
    *(int*)(lbl_8030A828 + 0x1c) = 0;
    *(int*)(lbl_8030A828 + 0x20) = 0;
    *(float*)(lbl_8030A828 + 0x24) = lbl_8026E6E4;

    *(int*)(lbl_8030A850 + 0x00) = 0;
    *(int*)(lbl_8030A850 + 0x04) = 0;
    *(int*)(lbl_8030A850 + 0x08) = 1;
    *(int*)(lbl_8030A850 + 0x0c) = 1;
    *(int*)(lbl_8030A850 + 0x18) = 0;
    *(int*)(lbl_8030A850 + 0x1c) = 0;
    *(int*)(lbl_8030A850 + 0x20) = 0;
    *(int*)(lbl_8030A850 + 0x10) = 1;
    *(int*)(lbl_8030A850 + 0x24) = 0;
    *(int*)(lbl_8030A850 + 0x28) = 0;
    *(int*)(lbl_8030A850 + 0x14) = 0;
    *(float*)(lbl_8030A850 + 0x2c) = lbl_8026E6E8;
    *(float*)(lbl_8030A850 + 0x30) = lbl_8026E6E4;

    *(int*)(lbl_8030A884 + 0x00) = 0;
    *(int*)(lbl_8030A884 + 0x04) = 0;
    *(int*)(lbl_8030A884 + 0x08) = 0;
    *(int*)(lbl_8030A884 + 0x0c) = 0;
    *(int*)(lbl_8030A884 + 0x10) = 0;
    *(int*)(lbl_8030A884 + 0x14) = 10;
    *(float*)(lbl_8030A884 + 0x18) = lbl_8026E6EC;

    *(float*)(lbl_8030A8A0 + 0x00) = lbl_8026E6F0;
    *(float*)(lbl_8030A8A0 + 0x04) = lbl_8026E6F0;
    *(float*)(lbl_8030A8A0 + 0x08) = lbl_8026E6F0;

    *(int*)(lbl_8030A8B0 + 0x00) = 0;
    *(float*)(lbl_8030A8B0 + 0x04) = lbl_8026E6F0;
    *(int*)(lbl_8030A8B0 + 0x08) = 0;

    *(int*)(lbl_8030A8BC + 0x00) = 1;
    *(int*)(lbl_8030A8BC + 0x04) = 1;
    *(int*)(lbl_8030A8BC + 0x08) = 1;
    *(int*)(lbl_8030A8BC + 0x0c) = 1;
    *(int*)(lbl_8030A8BC + 0x10) = 1;
    *(int*)(lbl_8030A8BC + 0x14) = 1;
    *(int*)(lbl_8030A8BC + 0x18) = 0;
    *(int*)(lbl_8030A8BC + 0x1c) = 0;
    *(int*)(lbl_8030A8BC + 0x20) = 1;
    *(int*)(lbl_8030A8BC + 0x24) = 1;
    *(int*)(lbl_8030A8BC + 0x28) = 1;
    *(int*)(lbl_8030A8BC + 0x2c) = 0;
    *(float*)(lbl_8030A8BC + 0x30) = lbl_8026E6F0;
    *(float*)(lbl_8030A8BC + 0x34) = lbl_8026E6F4;
    *(int*)(lbl_8030A8BC + 0x38) = 0;
    *(float*)(lbl_8030A8BC + 0x3c) = lbl_8026E6F8;
    *(int*)(lbl_8030A8BC + 0x40) = 1;
    *(int*)(lbl_8030A8BC + 0x44) = 0;
    *(int*)(lbl_8030A8BC + 0x48) = 0;

    *(int*)(lbl_8030A908 + 0x00) = 0;
    *(int*)(lbl_8030A908 + 0x14) = 0;
    *(int*)(lbl_8030A908 + 0x18) = 0;
    *(int*)(lbl_8030A908 + 0x04) = 0;
    *(int*)(lbl_8030A908 + 0x08) = 0;
    *(int*)(lbl_8030A908 + 0x0c) = 0;
    *(float*)(lbl_8030A908 + 0x1c) = lbl_8026E6E8;
    *(int*)(lbl_8030A908 + 0x10) = 1;
    *(int*)(lbl_8030A908 + 0x24) = 0;
    *(int*)(lbl_8030A908 + 0x20) = 0;

    *(int*)(lbl_8030A930 + 0x00) = 0;
    *(int*)(lbl_8030A930 + 0x04) = 0;

    *(int*)(lbl_8030A938 + 0x00) = 0;
    *(int*)(lbl_8030A938 + 0x04) = 0;
    *(int*)(lbl_8030A938 + 0x08) = 0;
    *(int*)(lbl_8030A938 + 0x0c) = 0;
    *(int*)(lbl_8030A938 + 0x10) = 0;
    *(int*)(lbl_8030A938 + 0x14) = 0;
    *(int*)(lbl_8030A938 + 0x18) = 0;
    *(int*)(lbl_8030A938 + 0x1c) = 0;
    *(int*)(lbl_8030A938 + 0x20) = 0;
    *(float*)(lbl_8030A938 + 0x24) = lbl_8026E6FC;
    *(float*)(lbl_8030A938 + 0x28) = lbl_8026E6FC;
    *(int*)(lbl_8030A938 + 0x2c) = 0;
    *(int*)(lbl_8030A938 + 0x30) = 0;

    *(int*)(lbl_8030A96C + 0x00) = 0;
    *(int*)(lbl_8030A96C + 0x04) = 0;

    *(int*)(lbl_8030A974 + 0x00) = 0;
    *(int*)(lbl_8030A974 + 0x04) = 1;
    *(float*)(lbl_8030A974 + 0x08) = lbl_8026E700;

    lbl_8030A980 = 0;

    *(int*)(lbl_8030A984 + 0x00) = 0;
    *(int*)(lbl_8030A984 + 0x04) = 4;
    *(int*)(lbl_8030A984 + 0x08) = 32;
    *(int*)(lbl_8030A984 + 0x0c) = 1;
    *(int*)(lbl_8030A984 + 0x10) = 0;

    *(int*)(lbl_8030A998 + 0x00) = 0;
    *(int*)(lbl_8030A998 + 0x04) = 0;
    *(float*)(lbl_8030A998 + 0x08) = lbl_8026E6EC;
    *(int*)(lbl_8030A998 + 0x0c) = 0;
    *(int*)(lbl_8030A998 + 0x10) = 0;
    *(int*)(lbl_8030A998 + 0x14) = 0;
    *(int*)(lbl_8030A998 + 0x18) = 0;

    *(int*)(lbl_8030A9B4 + 0x00) = 0;
    *(int*)(lbl_8030A9B4 + 0x04) = 0;
    *(int*)(lbl_8030A9B4 + 0x08) = 0;
    {
        char* col = lbl_8030A9B4 + 0x0c;
        col[2] = (char)-0x56;
        col[3] = (char)-1;
        col[0] = (char)-0x6a;
        col[1] = (char)-0x24;
    }
    *(int*)(lbl_8030A9B4 + 0x10) = 0;
    *(int*)(lbl_8030A9B4 + 0x14) = 0;
    *(int*)(lbl_8030A9B4 + 0x18) = 0;
    *(int*)(lbl_8030A9B4 + 0x1c) = 0;

    fn_80123F84(lbl_8030A9D4);
    fn_80123FA0(lbl_8030A9E8);

    lbl_8030AA00 = 0;

    *(int*)(lbl_8030AA04 + 0x00) = 0;
    *(int*)(lbl_8030AA04 + 0x04) = 0;
    *(int*)(lbl_8030AA04 + 0x08) = 0;
    *(int*)(lbl_8030AA04 + 0x0c) = 0;
    *(int*)(lbl_8030AA04 + 0x10) = -1;
    *(int*)(lbl_8030AA04 + 0x14) = -1;
    *(int*)(lbl_8030AA04 + 0x18) = 0;
    *(float*)(lbl_8030AA04 + 0x1c) = lbl_8026E6F0;
    *(float*)(lbl_8030AA04 + 0x20) = lbl_8026E6E8;
    *(float*)(lbl_8030AA04 + 0x24) = lbl_8026E6E8;
    *(int*)(lbl_8030AA04 + 0x28) = -1;
    *(int*)(lbl_8030AA04 + 0x2c) = -1;
    *(int*)(lbl_8030AA04 + 0x30) = 1;

    fn_80123B10(lbl_8030AA38);

    *(int*)(lbl_8030AAB0 + 0x00) = 0;
    *(int*)(lbl_8030AAB0 + 0x04) = 1;
    *(int*)(lbl_8030AAB0 + 0x08) = 0;
    fn_80123FC0(lbl_8030AAB0);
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
extern void fn_800F054C(void*);
extern void* lbl_802A64E0;
extern const float lbl_8026E8A8;
extern const float lbl_8026E8AC;
extern const float lbl_8026E8B0;
extern const float lbl_8026E8B4;

// Retail re-evaluates size() in the loop condition.
struct FogPtrVector {
    void* alloc;
    char** first;
    char** last;

    unsigned int size() const { return (unsigned int)(last - first); }
    char*& operator[](unsigned int i) { return first[i]; }
};

// 0x801240EC (284 bytes): fn_801240EC — advance timer at +0x2e0/+0x2e4,
// accumulate heights of matching entries in lbl_802A64E0 vector into +0x2a0/+0x2a4,
// and call fn_800F054C(self).
void fn_801240EC(void* self, float dt) {
    char* s = (char*)self;
    float limit = 1.0f;
    if (*(float*)(s + 0x2e0) < limit) {
        float next = *(float*)(s + 0x2e0) + (dt + dt);
        float v = next <= limit ? next : limit;
        *(float*)(s + 0x2e0) = v;
        *(float*)(s + 0x2e4) = v;
    }
    char* mgr = (char*)lbl_802A64E0;
    if (mgr != 0) {
        FogPtrVector* items = (FogPtrVector*)mgr;
        float before = 0.0f;
        float total = before;
        int found = 0;
        for (unsigned int i = 0; i < items->size(); i++) {
            char* elem = (*items)[i];
            if (*(int*)(elem + 0x58) == *(int*)(s + 0x58)) {
                float h = *(float*)(elem + 0x98) * 0.05f;
                total += h;
                found = (found || elem == s);
                if (!found) {
                    before += h;
                }
            }
        }
        float* pos = (float*)(s + 0x2a0);
        pos[0] = (0.9f - total) + before;
        pos[1] = 0.0f;
    }
    fn_800F054C(self);
}
}

extern "C" {
extern void fn_800EF9AC(void*, int, void*);
extern void fn_800D3F98(void*, float);
extern int lbl_802B11A0[];
extern const float lbl_8026E8E0;
extern const float lbl_8026E8E4;
extern const float lbl_8026E8E8;
extern const float lbl_8026E8EC;
extern const float lbl_8026E8F0;

// 0x80124208 (156 bytes): fn_80124208 — ctor calling base fn_800EF9AC +
// fn_800D3F98, installing vtable lbl_802B11A0 at +608, initializing 6 floats.
void* fn_80124208(void* self, void* a2, float f) {
    fn_800EF9AC(self, 0x400000, a2);
    *(void**)((char*)self + 608) = lbl_802B11A0;
    fn_800D3F98(self, f);
    *(float*)((char*)self + 664) = lbl_8026E8E0;
    *(float*)((char*)self + 668) = lbl_8026E8E4;
    *(float*)((char*)self + 672) = lbl_8026E8E8;
    *(float*)((char*)self + 676) = lbl_8026E8EC;
    *(float*)((char*)self + 736) = lbl_8026E8F0;
    *(float*)((char*)self + 740) = lbl_8026E8F0;
    return self;
}
}

extern "C" {
extern void* lbl_802A64E0;
extern void* fn_80247A4C(void*, void*, void*);
extern void fn_80245294(void*, void*);
extern void fn_802451C4(void*, int);
extern void fn_800F31B4(void*, int);

// 0x801242A4 (172 bytes): fn_801242A4 — dtor: restore vtable lbl_802B11A0,
// remove self from lbl_802A64E0 vector (deleting vector if empty), chain base
// dtor fn_800F31B4.
void fn_801242A4(void* self, int flags) {
    char* vec = (char*)lbl_802A64E0;
    *(void**)((char*)self + 608) = lbl_802B11A0;
    if (vec != 0) {
        void* begin = *(void**)(vec + 4);
        void* end = *(void**)(vec + 8);
        void* selfCopy = self;
        void* it = fn_80247A4C(begin, end, &selfCopy);
        if (it != *(void**)((char*)lbl_802A64E0 + 8)) {
            fn_80245294(lbl_802A64E0, it);
        }
        char* vec2 = (char*)lbl_802A64E0;
        if (*(unsigned int*)(vec2 + 8) <= *(unsigned int*)(vec2 + 4)) {
            if (vec2 != 0) {
                fn_802451C4(vec2, 3);
            }
            lbl_802A64E0 = 0;
        }
    }
    fn_800F31B4(self, flags);
}
}

extern "C" {
// 0x80124350 (52 bytes): fn_80124350 — virtual-call thunk through vtable at +0x260
void fn_80124350(void* self) {
    char* vt = *(char**)((char*)self + 608);
    short delta = *(short*)(vt + 440);
    void (*fn)(void*) = *(void (**)(void*))(vt + 444);
    fn((char*)self + delta);
}
}

extern "C" {
extern void* _g_Game;
extern void __ct__Q25x_std6stringFPCc(void*, const char*);
extern void NormalizePath__5CGameFRQ25x_std6string(void*);
extern void* __nw__FUi(unsigned int);
extern int fn_80124654(void*, const char*);
extern void* safe_cfont_ctor(void*, void*);
extern void fn_80247C40(void*, void*);
extern void Print__7CDebugIFiPCce(void*, int, const char*, ...);
extern int m_EmptyData__Q25x_std6string;
extern void Delete__Q25x_std6stringFv(void*);
extern const char lbl_8026E954[];
extern char lbl_80309C00[];

// 0x80124384 (256 bytes): fn_80124384 — look up or load a CFont by normalized
// path into the font vector at self+4/+8, returning its index (or 0 on empty name).
int fn_80124384(void* self, const char* name) {
    int idx = 0;
    if (name != 0 && name[0] != 0) {
        char buf[0x108];
        char* game = (char*)_g_Game;
        char* vt = *(char**)(game + 0x104);
        const char* fullPath = ((const char* (*)(void*, const char*, char*))(*(void**)(vt + 0x13c)))(
            game + *(short*)(vt + 0x138), name, buf);
        int str[2];
        __ct__Q25x_std6stringFPCc(str, fullPath);
        NormalizePath__5CGameFRQ25x_std6string(str);
        idx = fn_80124654(self, (const char*)str[0]);
        if (idx == 0) {
            idx = (*(void***)((char*)self + 8) - *(void***)((char*)self + 4));
            void* font = safe_cfont_ctor(__nw__FUi(0x20), (void*)str[0]);
            void* pFont = font;
            fn_80247C40(self, &pFont);
            Print__7CDebugIFiPCce(lbl_80309C00, 0, lbl_8026E954, (void*)str[0]);
        }
        if (str[0] != m_EmptyData__Q25x_std6string) {
            Delete__Q25x_std6stringFv(str);
        }
    }
    return idx;
}
}

extern "C" {
extern void* _g_Game;
extern const char* DataFileName__5CGameCFPCc(void*, const char*);
extern void __ct__20CPlainTextFileParserFPCc(void*, const char*);
extern void __dt__20CPlainTextFileParserFv(void*, int);
extern void ReportSeriousError__5CGameFPCce(void*, const char*, ...);
extern int fn_800B9518(void*, void*);
extern void Print__7CDebugIFiPCce(void*, int, const char*, ...);
extern int m_EmptyData__Q25x_std6string;
extern void Delete__Q25x_std6stringFv(void*);
extern const char lbl_8026E968[];
extern const char lbl_8026E98C[];
extern char lbl_80309C00[];

static inline bool parser_is_open(void* p) {
    return *(void**)((char*)p + 0x894) != 0;
}

// 0x80124484 (248 bytes): fn_80124484 — open text file via CPlainTextFileParser,
// report error if file handle at +0x894 is null, else load each font line via fn_80124384.
void fn_80124484(void* self, const char* filename) {
    char parser[0x14c0];
    const char* path = DataFileName__5CGameCFPCc(_g_Game, filename);
    __ct__20CPlainTextFileParserFPCc(parser, path);
    if (!parser_is_open(parser)) {
        ReportSeriousError__5CGameFPCce(_g_Game, lbl_8026E968, filename);
    } else {
        int str = m_EmptyData__Q25x_std6string;
        while (fn_800B9518(parser, &str) != 0) {
            fn_80124384(self, (const char*)str);
            Print__7CDebugIFiPCce(lbl_80309C00, 0, lbl_8026E98C, (void*)str);
        }
        if (str != m_EmptyData__Q25x_std6string) {
            Delete__Q25x_std6stringFv(&str);
        }
    }
    __dt__20CPlainTextFileParserFv(parser, 2);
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
extern void fn_80247CD8(void*);
extern void fn_80247A80(void*, int);
extern void __builtin_delete(void*);

// 0x801245C4 (144 bytes): fn_801245C4 — CFonts dtor: delete each element via
// virtual dtor at +28 (vtable +8/+12, arg 3), pop via fn_80247CD8, destroy
// vector via fn_80247A80(self, 2), and conditionally __builtin_delete(self).
void fn_801245C4(void* self, int flags) {
    while (*(unsigned int*)((char*)self + 8) > *(unsigned int*)((char*)self + 4)) {
        void** end = *(void** volatile*)((char*)self + 8);
        void* item = end[-1];
        if (item != 0) {
            char* vt = *(char**)((char*)item + 28);
            short delta = *(short*)(vt + 8);
            void (*fn)(void*, int) = *(void (**)(void*, int))(vt + 12);
            fn((char*)item + delta, 3);
        }
        fn_80247CD8(self);
    }
    fn_80247A80(self, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}

extern "C" {
extern int x_stricmp__FPCcT0(const char*, const char*);

struct PointerEntries {
    int pad;
    char** first;
    char** last;

    int Count() const { return last - first; }
    char*& At(int i) { return first[i]; }
};

// 0x80124654 (176 bytes): fn_80124654 — CFonts::FindFont: search entries
// 1..N-1 for x_stricmp(entry->name, name) == 0; returns index or 0.
int fn_80124654(void* self, const char* name) {
    int result = 0;
    if (name != 0 && name[0] != 0) {
        int i = 1;
        while (result == 0 && i < ((PointerEntries*)self)->Count()) {
            char* entry = ((PointerEntries*)self)->At(i);
            if (x_stricmp__FPCcT0(*(const char**)entry, name) == 0) {
                result = i;
            }
            i++;
        }
    }
    return result;
}
}

extern "C" { extern int fn_80125ACC(int, void*, void*, int); }

struct LineVec {
    float x, y, z;
    LineVec() {}
};

struct LineColor {
    int value;
    LineColor() {}
};

// Inline view of Rendering::CBufferedLineSegmentVertexes: up to 50 vertices,
// flushed through fn_80125ACC when full and when the buffer is destroyed.
struct LineBuffer {
    int count;
    LineVec verts[50];
    LineColor colors[50];
    int mode;

    LineBuffer() {
        count = 0;
        mode = 1;
    }
    ~LineBuffer() { ((Rendering::CBufferedLineSegmentVertexes*)this)->Render(); }

    void Flush() {
        if (count > 0) {
            fn_80125ACC(count, verts, colors, mode);
            count = 0;
        }
    }

    void Add(float x, float y, float z, int color) {
        if (count > 49) {
            Flush();
        }
        float* v = (float*)(count * 12 + (int)this + 4);
        v[0] = x;
        v[1] = y;
        v[2] = z;
        *(int*)((char*)this + count * 4 + 604) = color;
        count = count + 1;
    }
};

extern "C" {
extern float x_sin__Ff(float);
extern float x_cos__Ff(float);
extern float x_sqrt__Ff(float);
}

extern "C" {
// 0x80124704 (1904 bytes): fn_80124704 — draw a wire sphere as three axis circles.
void fn_80124704(const float* center, const int* color, float radius, float segments) {
    float step = 6.2831855f / segments;
    int c = *color;
    LineBuffer lines;
    float x, y, z;
    float count = segments * 2.0f;
    {
        float angle = 0.0f;
        x = center[0];
        y = center[1] + radius;
        z = center[2];
        lines.Add(x, y, z, c);
        angle += step;
        for (int i = 1; (float)i < (segments - 1) * 2.0f; i += 2) {
            x = radius * x_sin__Ff(angle) + center[0];
            y = radius * x_cos__Ff(angle) + center[1];
            z = center[2];
            lines.Add(x, y, z, c);
            lines.Add(x, y, z, c);
            angle += step;
        }
        x = center[0];
        y = center[1] + radius;
        z = center[2];
        lines.Add(x, y, z, c);
    }
    {
        float angle = 0.0f;
        x = center[0];
        y = center[1];
        z = center[2] + radius;
        lines.Add(x, y, z, c);
        angle += step;
        for (int i = 1; (float)i < count; i += 2) {
            x = center[0];
            y = radius * x_sin__Ff(angle) + center[1];
            z = radius * x_cos__Ff(angle) + center[2];
            lines.Add(x, y, z, c);
            lines.Add(x, y, z, c);
            angle += step;
        }
        x = center[0];
        y = center[1];
        z = center[2] + radius;
        lines.Add(x, y, z, c);
    }
    {
        float angle = 0.0f;
        x = center[0];
        y = center[1];
        z = center[2] + radius;
        lines.Add(x, y, z, c);
        angle += step;
        for (int i = 1; (float)i < count; i += 2) {
            x = radius * x_sin__Ff(angle) + center[0];
            y = center[1];
            z = radius * x_cos__Ff(angle) + center[2];
            lines.Add(x, y, z, c);
            lines.Add(x, y, z, c);
            angle += step;
        }
        x = center[0];
        y = center[1];
        z = center[2] + radius;
        lines.Add(x, y, z, c);
    }
    lines.Flush();
}
}

struct RingPoint {
    float x, y, z;
    RingPoint() {}
    void Set(float px, float py, float pz) {
        x = px;
        y = py;
        z = pz;
    }
};

static inline float RingMax(float a, float b) { return a >= b ? a : b; }

extern "C" {
// 0x80124E74 (1828 bytes): fn_80124E74 — draw a wire ellipsoid as three axis rings.
void fn_80124E74(const float* center, const float* size, const int* color, float segments) {
    float step = 6.2831855f / segments;
    int c = *color;
    LineBuffer lines;
    RingPoint first;
    float angle = 0.0f;
    float rx = size[0];
    float ry = size[1];
    float rz = size[2];
    first.Set(0.0f, 0.0f, 0.0f);
    for (int i = 0; (float)i < segments; i++) {
        float x = rx * x_cos__Ff(angle);
        float y = ry * x_sqrt__Ff(RingMax(1.0f - (x / rx) * (x / rx), 0.0f));
        float z = 0.0f;
        if (angle >= 3.1415927f) y = -y;
        x += center[0];
        y += center[1];
        z += center[2];
        lines.Add(x, y, z, c);
        if (i == 0) {
            first.x = x;
            first.y = y;
            first.z = z;
        } else {
            lines.Add(x, y, z, c);
        }
        angle += step;
    }
    lines.Add(first.x, first.y, first.z, c);
    angle = 0.0f;
    first.Set(0.0f, 0.0f, 0.0f);
    for (int i = 0; (float)i < segments; i++) {
        float x = 0.0f;
        float y = ry * x_cos__Ff(angle);
        float z = rz * x_sqrt__Ff(RingMax(0.0f, 1.0f - (y / ry) * (y / ry)));
        if (angle >= 3.1415927f) z = -z;
        x += center[0];
        y += center[1];
        z += center[2];
        lines.Add(x, y, z, c);
        if (i == 0) {
            first.x = x;
            first.y = y;
            first.z = z;
        } else {
            lines.Add(x, y, z, c);
        }
        angle += step;
    }
    lines.Add(first.x, first.y, first.z, c);
    angle = 0.0f;
    first.Set(0.0f, 0.0f, 0.0f);
    for (int i = 0; (float)i < segments; i++) {
        float x = rx * x_cos__Ff(angle);
        float y = 0.0f;
        float z = rz * x_sqrt__Ff(RingMax(0.0f, 1.0f - (x / rx) * (x / rx)));
        if (angle >= 3.1415927f) z = -z;
        x += center[0];
        y += center[1];
        z += center[2];
        lines.Add(x, y, z, c);
        if (i == 0) {
            first.x = x;
            first.y = y;
            first.z = z;
        } else {
            lines.Add(x, y, z, c);
        }
        angle += step;
    }
    lines.Add(first.x, first.y, first.z, c);
    lines.Flush();
}
}

extern "C" {
}

extern "C" {
// 0x80125598 (964 bytes): fn_80125598
void fn_80125598(const float* center, const float* size, const int* color, float segments) {
    float step = 6.2831855f / segments;
    int c = *color;
    LineBuffer lines;
    float angle = step;
    float halfY = size[1] * 0.5f;
    float halfX = size[0] * 0.5f;
    float halfZ = size[2] * 0.5f;
    float prevX = halfX;
    float prevZ = 0.0f;
    float bottom = -halfY;
    for (int i = 0; (float)i < segments; i++) {
        float s = x_sin__Ff(angle);
        float r = halfX * halfZ / x_sqrt__Ff((halfX * halfX - halfZ * halfZ) * s * s + halfZ * halfZ);
        float x = r * x_cos__Ff(angle) + center[0];
        float z = r * s + center[2];
        lines.Add(prevX, halfY, prevZ, c);
        lines.Add(x, halfY, z, c);
        lines.Add(x, halfY, z, c);
        lines.Add(x, bottom, z, c);
        lines.Add(x, bottom, z, c);
        lines.Add(prevX, bottom, prevZ, c);
        prevX = x;
        prevZ = z;
        angle += step;
    }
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
// 0x80125A1C (176 bytes): fn_80125A1C — CBufferedLineSegmentVertexes::Add:
// flush batch if count > 49, append (x, y, z) and *color, increment count.
void fn_80125A1C(void* self, float x, float y, float z, const int* color) {
    int col = *color;
    int count = *(int*)self;
    if (count > 49) {
        if (count > 0) {
            fn_80125ACC(count, (char*)self + 4, (char*)self + 604, ((int*)self)[201]);
            *(int*)self = 0;
        }
    }
    int idx = *(int*)self;
    float* v = (float*)(idx * 12 + (int)self + 4);
    v[0] = x;
    v[1] = y;
    v[2] = z;
    *(int*)((char*)self + (*(int*)self) * 4 + 604) = col;
    *(int*)self = *(int*)self + 1;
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
extern const float lbl_8026EABC;

struct FogRGBA {
    unsigned char r, g, b, a;

    FogRGBA(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        r = red;
        a = alpha;
        g = green;
        b = blue;
    }
};

// 0x80125B3C (220 bytes): convert normalized fog channels to an opaque color.
FogRGBA fn_80125B3C(const void* self) {
    const float* channels = (const float*)self;
    int r = (int)(channels[5] * lbl_8026EABC);
    int g = (int)(channels[6] * lbl_8026EABC);
    int b = (int)(channels[7] * lbl_8026EABC);
    return FogRGBA(r < 0 ? 0 : r > 255 ? 255 : r,
                   g < 0 ? 0 : g > 255 ? 255 : g,
                   b < 0 ? 0 : b > 255 ? 255 : b, 255);
}
}

extern "C" {
extern int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);
extern char lbl_8026EAD8[];
extern char lbl_8026EB28[];

struct FogColorVec {
    float r, g, b;
};

struct FogColorProps {
    int f00;
    float f04, f08, f0c;
    int color;
    FogColorVec colorVec;
    float rate;
    float f24, f28, f2c;
    int activeColor;
};

struct FogParserVtable {
    char pad[368];
    short thisOffset;
    short index;
    int (*getColor)(void*, void*, int*);
};

struct FogParser {
    FogParserVtable* vtable;
};

// Packed colour, stored low byte first.
struct FogPackedColor {
    unsigned char a, b, g, r;

    FogPackedColor(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
};

static inline void unpack_fog_color(FogColorVec* out, unsigned int color) {
    out->r = (color >> 24) / 255.0f;
    out->g = ((color >> 16) & 0xff) / 255.0f;
    out->b = ((color >> 8) & 0xff) / 255.0f;
}

// 0x80125C18 (340 bytes): fn_80125C18
int fn_80125C18(void* self, void* parserArg) {
    FogColorProps* props = (FogColorProps*)self;
    FogParser* parser = (FogParser*)parserArg;
    int handled = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, props, lbl_8026EAD8) != 0) {
        props->f24 = props->f08;
        props->f28 = props->f0c;
        props->f2c = props->f04;
        handled = 1;
    } else {
        int value;
        if (parser->vtable->getColor((char*)parser + parser->vtable->thisOffset, lbl_8026EB28, &value) != 0) {
            unsigned int bits = value;
            FogPackedColor packed(bits >> 24, bits >> 16, bits >> 8, bits);
            props->color = *(int*)&packed;
            unpack_fog_color(&props->colorVec, props->color);
            props->activeColor = props->color;
            handled = 1;
        }
    }
    return handled;
}
}

extern "C" {
extern void* _g_pFogManager;
extern float lbl_8026EB3C;
extern float lbl_8026EB40;
extern float lbl_8026EB44;

struct FogManagerView {
    int pad[17];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void SetFog(float nearDist, float farDist, float density);
};

struct FogSettings {
    float f0;
    float density;
    float nearDist;
    float farDist;
};

static inline float clamp_fog_density(float value, float low, float high) {
    return value <= low ? low : (value >= high ? high : value);
}

static inline float fog_far_distance(float nearDist, float farDist, float density) {
    if (density > 0.01f) {
        farDist = nearDist + (farDist - nearDist) / density;
    }
    return farDist;
}

// 0x80125D6C (232 bytes): ApplyDistanceFogSettings__4CFogCFv — clamp density
// to [lbl_8026EB3C, lbl_8026EB40] and dispatch virtual fog-range call on
// _g_pFogManager->vtable[+64/+68].
void ApplyDistanceFogSettings__4CFogCFv(void* self) {
    const FogSettings* fog = (const FogSettings*)self;
    FogManagerView* manager = (FogManagerView*)_g_pFogManager;
    if (manager != 0) {
        float clamped = clamp_fog_density(fog->density, 0.0f, 1.0f);
        float density = fog->density;
        if (clamped == 1.0f || clamped < 0.01f) {
            manager->SetFog(fog->nearDist, fog->farDist, clamped);
        } else {
            manager->SetFog(fog->nearDist,
                            fog_far_distance(fog->nearDist, fog->farDist, density), density);
        }
    }
}
}

extern "C" {
}

struct FogColorArg {
    int value;
    FogColorArg(int v) : value(v) {}
    FogColorArg(const FogColorArg& other) : value(other.value) {}
};

// Same channels as FogRGBA, but alpha is stored first.
struct FogOpaqueColor {
    unsigned char r, g, b, a;

    FogOpaqueColor(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        a = alpha;
        r = red;
        g = green;
        b = blue;
    }
};

extern "C" FogColorVec fog_color_to_vec(const FogColorArg&) __asm__("fn_8022B8E0");

static inline float fog_abs(float value) {
    if (value < 0.0f) {
        value = -value;
    }
    return value;
}

static inline FogOpaqueColor pack_fog_color(const FogColorVec& v) {
    return FogOpaqueColor((unsigned char)(int)(v.r * 255.99f), (unsigned char)(int)(v.g * 255.99f),
                          (unsigned char)(int)(v.b * 255.99f), 255);
}

extern "C" {
// 0x80125E54 (796 bytes): fn_80125E54
void fn_80125E54(void* self) {
    FogColorProps* fog = (FogColorProps*)self;
    if (fog->f08 != fog->f24) {
        fog->f08 += (fog->f24 - fog->f08) * fog->rate;
        if (fog_abs(fog->f08 - fog->f24) <= 0.1f) {
            fog->f08 = fog->f24;
        }
    }
    if (fog->f0c != fog->f28) {
        fog->f0c += (fog->f28 - fog->f0c) * fog->rate;
        if (fog_abs(fog->f0c - fog->f28) <= 0.1f) {
            fog->f0c = fog->f28;
        }
    }
    if (fog->f04 != fog->f2c) {
        fog->f04 += (fog->f2c - fog->f04) * fog->rate;
        if (fog_abs(fog->f04 - fog->f2c) <= 0.1f) {
            fog->f04 = fog->f2c;
        }
    }
    if ((fog->color & ~255) != (fog->activeColor & ~255)) {
        FogColorVec target = fog_color_to_vec(FogColorArg(fog->activeColor));
        FogColorVec current = fog->colorVec;
        current.r += (target.r - current.r) * fog->rate;
        current.g += (target.g - current.g) * fog->rate;
        current.b += (target.b - current.b) * fog->rate;
        // Retail tests the red channel three times.
        if (fog_abs(current.r - target.r) <= 0.001f && fog_abs(current.r - target.r) <= 0.001f &&
            fog_abs(current.r - target.r) <= 0.001f) {
            fog->color = fog->activeColor;
            unpack_fog_color(&fog->colorVec, fog->color);
        } else {
            fog->colorVec = current;
            *(FogOpaqueColor*)&fog->color = pack_fog_color(current);
        }
    }
}
}

extern "C" {
extern const float lbl_8026EB74;
extern const float lbl_8026EB78;
extern const float lbl_8026EB7C;
extern const float lbl_8026EB80;
extern void fn_80231544(void*);

// 0x80126170 (164 bytes): fn_80126170 — ctor initializing float defaults,
// normalizing vec3 at +0x14 via fn_80231544, and storing fn_80125B3C result to +0x30/+0x10.
void* fn_80126170(void* self) {
    float* fp = (float*)self;
    int* ip = (int*)self;
    ip[0] = 0;
    fp[1] = lbl_8026EB74;
    fp[2] = lbl_8026EB78;
    fp[3] = lbl_8026EB7C;
    fp[9] = lbl_8026EB78;
    fp[10] = lbl_8026EB78;
    fp[11] = lbl_8026EB78;
    fp[8] = lbl_8026EB80;
    float* sub = fp + 5;
    sub[0] = lbl_8026EB74;
    sub[1] = lbl_8026EB74;
    sub[2] = lbl_8026EB74;
    fn_80231544(sub);
    FogRGBA color = fn_80125B3C(self);
    int v = *(int*)&color;
    ip[4] = v;
    ip[12] = v;
    return self;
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

extern "C" { extern void fn_80231544(void*);

// 0x80126278 (92 bytes): fn_80126278 — set all three floats at self+20/24/28,
// normalize via fn_80231544, then fn_80125B3C writes a word stored to +48 and +16.
void fn_80126278(void* self, float a, float b, float c) {
    char* s = (char*)self;
    char* base = s + 20;
    *(float*)base = a;
    *(float*)(base + 4) = b;
    *(float*)(base + 8) = c;
    fn_80231544(base);
    FogRGBA color = fn_80125B3C(self);
    int v = *(int*)&color;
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
    FogRGBA color = fn_80125B3C(self);
    int v = *(int*)&color;
    *(volatile int*)(s + 48) = v;
    *(volatile int*)(s + 16) = v;
}
}

extern "C" {
// 0x80126344 (92 bytes): fn_80126344 — set float at self+24, preserving +28.
void fn_80126344(void* self, float a) {
    char* s = (char*)self;
    char* base = s + 20;
    float* ptr = (float*)base;
    float x = *(float*)(s + 20);
    float y = a;
    float z = *(float*)(s + 28);
    ptr[0] = x;
    ptr[1] = y;
    ptr[2] = z;
    fn_80231544(base);
    FogRGBA color = fn_80125B3C(self);
    int v = *(int*)&color;
    *(volatile int*)(s + 48) = v;
    *(volatile int*)(s + 16) = v;
}
}

extern "C" {
// 0x801263A0 (92 bytes): fn_801263A0 — set float at self+28, preserving +24.
void fn_801263A0(void* self, float a) {
    char* s = (char*)self;
    char* base = s + 20;
    float* ptr = (float*)base;
    float x = *(float*)(s + 20);
    float y = *(float*)(s + 24);
    float z = a;
    ptr[0] = x;
    ptr[1] = y;
    ptr[2] = z;
    fn_80231544(base);
    FogRGBA color = fn_80125B3C(self);
    int v = *(int*)&color;
    *(volatile int*)(s + 48) = v;
    *(volatile int*)(s + 16) = v;
}
}

extern "C" {
extern void* _g_pFogManager;

// 0x801263FC (140 bytes): Apply__4CFogCFv — unpack 3 flag bits to _g_pFogManager
// (+0x20/+0x24/+0x28), call ApplyDistanceFogSettings, then virtual-call
// _g_pFogManager->vtable[+0x48/+0x4c] with &color.
void Apply__4CFogCFv(void* self) {
    int* fm = (int*)_g_pFogManager;
    if (fm != 0) {
        unsigned int flags = *(unsigned int*)self;
        fm[8] = flags & 1;
        fm[9] = (flags >> 1) & 1;
        fm[10] = (flags >> 2) & 1;
    }
    ApplyDistanceFogSettings__4CFogCFv(self);
    char* fm2 = (char*)_g_pFogManager;
    if (fm2 != 0) {
        int col = *(int*)((char*)self + 16);
        char* vt = *(char**)(fm2 + 68);
        short delta = *(short*)(vt + 72);
        void (*fn)(void*, int*) = *(void (**)(void*, int*))(vt + 76);
        fn(fm2 + delta, &col);
    }
}
}

extern "C" {
extern float lbl_8026EBB0;
extern int lbl_802B1528[];

struct ParticleColor {
    signed char r, g, b, a;

    void Set(int red, int green, int blue, int alpha) volatile {
        a = alpha;
        r = red;
        b = blue;
        g = green;
    }
};

struct ParticleVars {
    float f00, f04, f08, f0c;
    int i10, i14, i18;
    ParticleColor startColor;
    int i20, i24, i28, i2c;
    float f30, f34, f38, f3c;
    ParticleColor endColor;
    void* vtable;
};

// 0x80126488 (136 bytes): fn_80126488 — ctor: install the lbl_802B1528
// singleton at self[0x44], then zero eight floats (lbl_8026EBB0), seven
// int words and six bytes, and set the two flag bytes self[0x1f]/self[0x43]
// to -1. A volatile char base pins the retail store/addi interleave; the
// float is loaded once into an FPR and reused (retail f0). Returns self.
void* fn_80126488(void* self) {
    float zero = lbl_8026EBB0;
    volatile ParticleVars* vars = (volatile ParticleVars*)self;
    vars->vtable = lbl_802B1528;
    vars->f00 = zero;
    vars->f04 = zero;
    vars->f08 = zero;
    vars->f0c = zero;
    vars->startColor.Set(0, 0, 0, -1);
    vars->f3c = zero;
    vars->i20 = 0;
    vars->i24 = 0;
    vars->i28 = 0;
    vars->i2c = 0;
    vars->f30 = zero;
    vars->f34 = zero;
    vars->f38 = zero;
    vars->endColor.Set(0, 0, 0, -1);
    vars->i18 = 0;
    vars->i10 = 0;
    vars->i14 = 0;
    return self;
}
}

extern "C" {
extern float lbl_8026EBB4;
extern float lbl_8026EBB8;

// 0x80126510 (56 bytes): fn_80126510 — store (a, b, c) and 1/(b-a) or 0.
void fn_80126510(void* self, float a, float b, float c) {
    float* p = (float*)self;
    p[2] = c;
    p[0] = a;
    p[1] = b;
    float v;
    if (a != b) {
        v = lbl_8026EBB4 / (b - a);
    } else {
        v = lbl_8026EBB8;
    }
    *(volatile float*)(p + 3) = v;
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
extern void* _g_Game;
extern const char lbl_8026EC34[];
extern const char lbl_8026EC9C[];
extern void LogWarning__5CGameFPCce(void*, const char*, ...);
extern void* fn_8003C3E8(void*, int, int, ...);
extern void fn_802483BC(void*, void*);
extern int fn_800524D4(void*);
extern void fn_80248324(void*, unsigned int, int);

// 0x8012658C (292 bytes): fn_8012658C — append actor definition entry to
// CActorInstanceValues and resize byte value buffer.
void* fn_8012658C(void* self, void* def) {
    char* s = (char*)self;
    struct ValueEntry { int id, begin, end; };
    int size = (*(ValueEntry**)(s + 8) - *(ValueEntry**)(s + 4));
    int cap = (*(ValueEntry**)(s + 12) - *(ValueEntry**)(s + 4));
    if (size == cap) {
        LogWarning__5CGameFPCce(_g_Game, lbl_8026EC34, size + 1);
    }
    ValueEntry entry;
    ValueEntry* p = &entry;
    fn_8003C3E8(p, 0, sizeof(entry));
    char* bufVec = s + 16;
    fn_802483BC(self, p);
    ValueEntry* item = *(ValueEntry**)(s + 8) - 1;
    item->begin = *(char**)(bufVec + 8) - *(char**)(bufVec + 4);
    int n = fn_800524D4(def);
    item->end = item->begin + n + 1;
    item->id = *(int*)((char*)def + 48);
    unsigned int needed = item->end;
    if ((unsigned int)(*(char**)(bufVec + 12) - *(char**)(bufVec + 4)) < needed) {
        LogWarning__5CGameFPCce(_g_Game, lbl_8026EC9C, needed);
    }
    fn_80248324(bufVec, needed, 0);
    return item;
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
extern void* fn_80248534(void*, void*, int*);

// 0x80126780 (144 bytes): fn_80126780 — lookup actor instance byte value.
unsigned char fn_80126780(void* self, void* actor) {
    unsigned char result = 0;
    void* def = *(void**)((char*)actor + 88);
    if (def != 0 && *(int*)((char*)actor + 468) != 0) {
        void* end = *(void**)((char*)self + 8);
        int key = *(int*)((char*)def + 48);
        void* it = fn_80248534(*(void**)((char*)self + 4), end, &key);
        if (it != end) {
            int idx = *(int*)((char*)it + 4) + *(int*)((char*)actor + 468);
            if (idx < *(int*)((char*)it + 8)) {
                result = (*(unsigned char**)((char*)self + 20))[idx];
            }
        }
    }
    return result;
}
}

extern "C" {
extern void* fn_80248568(void*, void*, int*);

// 0x80126810 (152 bytes): CActorInstanceValues::SetValue — lookup/create
// entry for actor->def and write byte value at base + actor->offset. Retail ::
// name via safe-name wrapper + sym_fixups rename.
void safe_actor_instance_values_set_value(void* self, void* actor, unsigned char val) {
    void* def = *(void**)((char*)actor + 88);
    if (def != 0 && *(int*)((char*)actor + 468) != 0) {
        void* end = *(void**)((char*)self + 8);
        int key = *(int*)((char*)def + 48);
        void* it = fn_80248568(*(void**)((char*)self + 4), end, &key);
        if (it == end) {
            it = fn_8012658C(self, def);
        }
        int idx = *(int*)((char*)it + 4) + *(int*)((char*)actor + 468);
        if (idx < *(int*)((char*)it + 8)) {
            (*(unsigned char**)((char*)self + 20))[idx] = val;
        }
    }
}
}

extern "C" {
extern void* fn_80248568(void*, void*, int*);

// 0x801268A8 (132 bytes): fn_801268A8 — set actor instance byte value.
void fn_801268A8(void* self, int offset, void* def, unsigned char val) {
    if (offset != 0) {
        void* end = *(void**)((char*)self + 8);
        int key = *(int*)((char*)def + 48);
        void* it = fn_80248568(*(void**)((char*)self + 4), end, &key);
        if (it == end) {
            it = fn_8012658C(self, def);
        }
        int idx = *(int*)((char*)it + 4) + offset;
        if (idx < *(int*)((char*)it + 8)) {
            (*(unsigned char**)((char*)self + 20))[idx] = val;
        }
    }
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
extern void* (*_STDIO_Open)(const char*, const char*);
extern int (*lbl_802A6738)(void*, void*, int);
extern void (*_STDIO_Close)(void*);
extern const char lbl_8026ED68[];
extern void UNREF__FRCi(const int*);
extern void __ct__Q25x_std6stringFPCc(void*, const char*);
extern void fn_80248A38(void*, void*);
extern void fn_802489BC(void*, unsigned int, void*);

struct TreeFileEntry {
    int field0;
    int field4;
    unsigned int crc;
    int fieldC;
};

// Divide through an inlined item size to get retail's srawi/addze.
static inline int file_read_items(void* file, void* buffer, int size, int count) {
    return lbl_802A6738(file, buffer, size * count) / size;
}

// 0x80126960 (300 bytes): fn_80126960 — CTreeFile(const char* filename) ctor.
void* fn_80126960(void* self, const char* filename) {
    __ct__Q25x_std6stringFPCc(self, filename);
    char* vec = (char*)self + 4;
    TreeFileEntry entry;
    char alloc;
    fn_80248A38(vec, &alloc);
    typedef void* (*OpenFn)(const char*, const char*);
    OpenFn open = (OpenFn)_STDIO_Open;
    *(void**)((char*)self + 20) = 0;
    void* fp = open(filename, lbl_8026ED68);
    int count = 0;
    int r1 = file_read_items(fp, &count, 4, 1);
    UNREF__FRCi(&r1);
    TreeFileEntry* p = &entry;
    p->field0 = 0;
    p->field4 = 0;
    p->crc = 0;
    p->fieldC = 0;
    fn_802489BC(vec, count, p);
    int r2 = file_read_items(fp, *(void**)(vec + 4), 16, count);
    UNREF__FRCi(&r2);
    _STDIO_Close(fp);
    unsigned int n = (*(char**)(vec + 8) - *(char**)(vec + 4)) >> 4;
    unsigned int i;
    for (i = 1; i < n; i++) {
    }
    return self;
}
}

extern "C" {
extern const char lbl_8026ED6C[];
extern void __ct__Q25x_std6stringFPCc(void*, const char*);
extern void fn_80248A38(void*, void*);
extern void fn_802489BC(void*, unsigned int, void*);
extern void* x_memcpy_pointer(void*, void*, int);


// 0x80126A8C (180 bytes): __ct__9CTreeFileFPCv — init string "", init vector
// at +4, resize to header count, copy 16-byte entries, empty loop 1..N-1.
void* __ct__9CTreeFileFPCv(void* self, const void* data) {
    char* vec = (char*)self + 4;
    __ct__Q25x_std6stringFPCc(self, lbl_8026ED6C);
    TreeFileEntry entry;
    char alloc;
    fn_80248A38(vec, &alloc);
    *(const void**)((char*)self + 20) = data;
    unsigned int count = *(const unsigned int*)data;
    TreeFileEntry* p = &entry;
    p->field0 = 0;
    p->field4 = 0;
    p->crc = 0;
    p->fieldC = 0;
    fn_802489BC(vec, count, p);
    x_memcpy_pointer(*(void**)(vec + 4), (char*)data + 4, count << 4);
    unsigned int n = (*(char**)(vec + 8) - *(char**)(vec + 4)) >> 4;
    unsigned int i;
    for (i = 1; i < n; i++) {
    }
    return self;
}
}

extern "C" {
extern unsigned int x_strlen__FPCc(const char*);
extern unsigned int x_crc32__FPCUcUiUi(const char*, unsigned int, unsigned int);
extern char* fn_80248A60(void*, void*, void*, void*);

// 0x80126B40 (172 bytes): FindFileByName__9CTreeFileCFPCc — lower_bound on
// crc32(name) in 16-byte entry vector at +4; return index or -1.
int FindFileByName__9CTreeFileCFPCc(void* self, const char* name) {
    char* vec = (char*)self + 4;
    unsigned int len = x_strlen__FPCc(name);
    unsigned int crc = x_crc32__FPCUcUiUi(name, len, 0);
    char pred[3];
    pred[0] = 0;
    TreeFileEntry key;
    TreeFileEntry* p = &key;
    void* begin = *(void**)(vec + 4);
    void* end = *(void**)(vec + 8);
    p->field0 = 0;
    p->field4 = 0;
    key.crc = crc;
    p->fieldC = 0;
    char* it = fn_80248A60(begin, end, p, pred);
    if (it != *(char**)(vec + 8) && *(unsigned int*)(it + 8) == crc) {
        return (it - *(char**)(vec + 4)) >> 4;
    }
    return -1;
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
extern void* fn_80248AA8(void*, void*);
extern void fn_80248AC8(void*, const char*);
extern const char* ClassName__6CActorCFv(const char*);

// 0x80126C00 (312 bytes): RemoveActorNames__10CActorTreeFP6CActor — unlink
// actor from both name tree (+12, chain +456) and class tree (+16, chain +460).
void RemoveActorNames__10CActorTreeFP6CActor(void* self, void* actor) {
    void* nameTree = *(void**)((char*)self + 12);
    if (actor != 0) {
        void** slot = (void**)fn_80248AA8(nameTree, *(void**)((char*)actor + 116));
        if (*slot == actor) {
            void* next = *(void**)((char*)actor + 456);
            if (next == 0) {
                fn_80248AC8(nameTree, *(const char**)((char*)actor + 116));
            } else {
                *slot = next;
            }
        } else {
            char* cur = (char*)*slot;
            for (; *(void**)(cur + 456) != 0 && *(void**)(cur + 456) != actor;
                 cur = *(char**)(cur + 456)) {
            }
            if (cur != 0) {
                *(void**)(cur + 456) = *(void**)((char*)actor + 456);
            }
        }
        *(void**)((char*)actor + 456) = 0;
    }
    void* classTree = *(void**)((char*)self + 16);
    if (actor != 0) {
        const char* cname = ClassName__6CActorCFv((const char*)actor);
        void** slot = (void**)fn_80248AA8(classTree, (void*)cname);
        if (*slot == actor) {
            void* next = *(void**)((char*)actor + 460);
            if (next == 0) {
                fn_80248AC8(classTree, ClassName__6CActorCFv((const char*)actor));
            } else {
                *slot = next;
            }
        } else {
            char* cur = (char*)*slot;
            for (; *(void**)(cur + 460) != 0 && *(void**)(cur + 460) != actor;
                 cur = *(char**)(cur + 460)) {
            }
            if (cur != 0) {
                *(void**)(cur + 460) = *(void**)((char*)actor + 460);
            }
        }
        *(void**)((char*)actor + 460) = 0;
    }
}
}

struct ActorTreeIter {
    void* node;
    void* tree;
};

extern "C" {
extern void fn_80248AE8(void*, void*, const ActorTreeIter*, int, ...);

// 0x80126D38 (220 bytes): RemoveActor__10CActorTreeFP6CActor — walk sibling
// list starting at *(void**)self; remove matching actor via fn_80248AE8.
void RemoveActor__10CActorTreeFP6CActor(void* self, void* actor) {
    int found = 0;
    // Keep the by-value erase argument separate from the current iterator.
    struct Iterators {
        ActorTreeIter arg, init, next, end, it;
    } walk;
    walk.init.node = *(void**)self;
    walk.init.tree = self;
    walk.it = walk.init;
    while (!found) {
        ActorTreeIter* end = &walk.end;
        end->tree = self;
        end->node = 0;
        int neq = 1;
        if (walk.it.node == end->node) {
            neq = 0;
        }
        if (!neq) {
            break;
        }
        if (walk.it.node == actor) {
            found = 1;
            walk.arg = walk.it;
            fn_80248AE8(&walk.next, self, &walk.arg, 0);
            walk.it = walk.next;
        } else {
            void* nextPtr = walk.it.node ? (char*)walk.it.node + 0x20 : 0;
            walk.it.node = *(void**)nextPtr;
        }
    }
}
}

extern "C" {
// 0x80126E14 (152 bytes): __pp__Q210CActorTree18CConstDeepIteratorFv — advance
// deep iterator: first child if non-empty, else next sibling, else climb parent
// chain until a node with a next sibling is found.
void __pp__Q210CActorTree18CConstDeepIteratorFv(void* self) {
    char* cur = *(char**)self;
    char* child = 0;
    if (*(int*)(cur + 140) != 0) {
        child = *(char**)(cur + 132);
    }
    if (child != 0) {
        *(char**)self = child;
        return;
    }
    char* sib = *(char**)(cur + 32);
    if (sib != 0) {
        *(char**)self = sib;
        return;
    }
    char* parent = *(char**)(cur + 124);
    if (parent == 0) {
        parent = *(char**)(cur + 128);
    }
    *(char**)self = sib;
    while (*(char**)self == 0 && parent != 0) {
        char* psib = *(char**)(parent + 32);
        if (psib != 0) {
            *(char**)self = psib;
        } else {
            char* pp = *(char**)(parent + 124);
            if (pp == 0) {
                pp = *(char**)(parent + 128);
            }
            parent = pp;
        }
    }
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
extern void* fn_80248C18(void*);
extern void fn_80248BD8(void*, int);

// 0x80126F20 (160 bytes): fn_80126F20 — CActorTree dtor: pop and virtual-delete
// actors while self[8] != 0, delete child trees at +12 and +16, then
// conditionally __builtin_delete(self).
void fn_80126F20(void* self, int flags) {
    while (*(int*)((char*)self + 8) != 0) {
        char* actor = (char*)fn_80248C18(self);
        if (actor != 0) {
            char* vt = *(char**)(actor + 608);
            short delta = *(short*)(vt + 728);
            void (*fn)(void*, int) = *(void (**)(void*, int))(vt + 732);
            fn(actor + delta, 3);
        }
    }
    void* c1 = *(void**)((char*)self + 12);
    if (c1 != 0) {
        fn_80248BD8(c1, 3);
    }
    void* c2 = *(void**)((char*)self + 16);
    if (c2 != 0) {
        fn_80248BD8(c2, 3);
    }
    if (flags & 1) {
        __builtin_delete(self);
    }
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
extern void** Add_pointer__20CNamedItemSearchTreeFPCcRb(void*, const char*, int*);
extern const char* ClassName__6CActorCFv(const char*);

// 0x80126FE0 (188 bytes): AddActorNames__10CActorTreeFP6CActor — insert actor
// into name tree (+12) and class tree (+16), linking collisions at +456/+460.
void AddActorNames__10CActorTreeFP6CActor(void* self, void* actor) {
    void* nameTree = *(void**)((char*)self + 12);
    if (actor != 0) {
        const char* name = *(const char**)((char*)actor + 116);
        int existed = 0;
        void** slot = Add_pointer__20CNamedItemSearchTreeFPCcRb(
            nameTree, name, &existed);
        if (existed != 0) {
            *(void**)((char*)actor + 456) = *slot;
            *slot = actor;
        } else {
            *slot = actor;
            *(void**)((char*)actor + 456) = 0;
        }
    }
    void* classTree = *(void**)((char*)self + 16);
    if (actor != 0) {
        int existed = 0;
        const char* cname = ClassName__6CActorCFv((const char*)actor);
        void** slot = Add_pointer__20CNamedItemSearchTreeFPCcRb(classTree, cname, &existed);
        if (existed != 0) {
            *(void**)((char*)actor + 460) = *slot;
            *slot = actor;
        } else {
            *slot = actor;
            *(void**)((char*)actor + 460) = 0;
        }
    }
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
extern void* __nw__19CGameClassAllocatorUi(unsigned int);
extern void __as__Q25x_std6stringFPCc(void*, const char*);
extern int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);
extern char lbl_8026EFC8[];
extern const char lbl_8026EFF8[];
extern const char lbl_8026F014[];
extern const float lbl_8026F028;
extern char lbl_80309C16[];

struct CHotPointInit {
    int pad;
    int name;
    int id;
    float position[3];
    CHotPointInit() {
        int* str = &name;
        *str = m_EmptyData__Q25x_std6string;
        float* v = position;
        float z0 = lbl_8026F028;
        v[2] = z0;
        v[1] = z0;
        v[0] = z0;
    }
    static inline void* operator new(unsigned int sz) {
        return __nw__19CGameClassAllocatorUi(sz);
    }
};

// 0x80127114 (384 bytes): CreateByParsing__9CHotPointFR15CTextFileParser
void* CreateByParsing__9CHotPointFR15CTextFileParser(void* parser) {
    char* p = (char*)parser;
    CHotPointInit* hpObj = new CHotPointInit();
    char* hp = (char*)hpObj;
    char* vt = *(char**)p;
    const char* name = ((const char* (*)(void*))(*(void**)(vt + 0x54)))(p + *(short*)(vt + 0x50));
    __as__Q25x_std6stringFPCc(&hpObj->name, name);
    Print__7CDebugIFiPCce(lbl_80309C16, 0, lbl_8026EFF8, *(void**)(hp + 4));
    vt = *(char**)p;
    int depth = ((int (*)(void*))(*(void**)(vt + 0x34)))(p + *(short*)(vt + 0x30)) + 1;
    vt = *(char**)p;
    ((void (*)(void*))(*(void**)(vt + 0x2c)))(p + *(short*)(vt + 0x28));
    while (1) {
        vt = *(char**)p;
        if (((int (*)(void*))(*(void**)(vt + 0x24)))(p + *(short*)(vt + 0x20)) != 0) {
            break;
        }
        vt = *(char**)p;
        if (((int (*)(void*))(*(void**)(vt + 0x34)))(p + *(short*)(vt + 0x30)) < depth) {
            break;
        }
        int handled = 0;
        if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, hp, lbl_8026EFC8) != 0) {
            handled = 1;
        }
        if (!handled) {
            vt = *(char**)p;
            ((void (*)(void*, const char*))(*(void**)(vt + 0x1d4)))(p + *(short*)(vt + 0x1d0), lbl_8026F014);
        }
        vt = *(char**)p;
        ((void (*)(void*))(*(void**)(vt + 0x2c)))(p + *(short*)(vt + 0x28));
    }
    return hp;
}
}

extern "C" {
extern int m_EmptyData__Q25x_std6string;

// 0x80127294 (52 bytes): fn_80127294 — CHotPoint ctor: init string to empty,
// store arg2 at +8, copy 3-word vector from arg3 to +12..+20; return self.
void* fn_80127294(void* self, int arg2, int* vec) {
    int* p = (int*)self;
    int* dst = p + 3;
    p[2] = arg2;
    p[1] = m_EmptyData__Q25x_std6string;

    int x = vec[0];
    int y = vec[1];
    int z = vec[2];
    p[3] = x;
    dst[1] = y;
    dst[2] = z;
    return self;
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
extern void Delete__Q25x_std6stringFv(void*);
extern void __dl__19CGameClassAllocatorPv(void*);
extern void fn_80248E74(void*);

// 0x80127348 (132 bytes): fn_80127348 — clear vector of CHotPoint*: delete
// each item's string at +4 if != m_EmptyData, free item via CGameClassAllocator,
// and pop via fn_80248E74.
void fn_80127348(void* self) {
    while (*(volatile unsigned int*)((char*)self + 8) > *(unsigned int*)((char*)self + 4)) {
        void** end = (void**)*(unsigned int*)((char*)self + 8);
        void* item = end[-1];
        if (item != 0) {
            int* str = (int*)((char*)item + 4);
            if (*str != m_EmptyData__Q25x_std6string) {
                Delete__Q25x_std6stringFv(str);
            }
            __dl__19CGameClassAllocatorPv(item);
        }
        fn_80248E74(self);
    }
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
extern int x_stricmp__FPCcT0(const char*, const char*);

// 0x80127414 (168 bytes): FindIndex__10CHotPointsCFPCc — linear scan of
// hot-point vector using x_stricmp; returns index or -1.
int FindIndex__10CHotPointsCFPCc(void* self, const char* name) {
    // The early return leaves the loop guard clear. ProDG keeps its test in cr4.
    int found = 0;
    int i;
    for (i = 0; !found && i < ((PointerEntries*)self)->Count(); i++) {
        char* item = ((PointerEntries*)self)->At(i);
        if (x_stricmp__FPCcT0(*(const char**)(item + 4), name) == 0) {
            return i;
        }
    }
    return -1;
}
}

extern "C" {
extern void* CreateByParsing__9CHotPointFR15CTextFileParser(void*);
extern void fn_80248E84(void*, void*);
extern const char lbl_8026F02C[];

// 0x801274BC (192 bytes): AddByParsing__10CHotPointsFR15CTextFileParser —
// loop reading hot points at the same parser depth via virtual parser calls.
int AddByParsing__10CHotPointsFR15CTextFileParser(void* self, void* parser) {
    int count = 0;
    char* vt = *(char**)parser;
    int (*getDepth)(void*) = *(int (**)(void*))(vt + 52);
    int depth = getDepth((char*)parser + *(short*)(vt + 48));
    for (;;) {
        char* vt1 = *(char**)parser;
        int (*next)(void*, const char*) = *(int (**)(void*, const char*))(vt1 + 92);
        if (next((char*)parser + *(short*)(vt1 + 88), lbl_8026F02C) == 0) {
            break;
        }
        char* vt2 = *(char**)parser;
        int (*getDepth2)(void*) = *(int (**)(void*))(vt2 + 52);
        if (getDepth2((char*)parser + *(short*)(vt2 + 48)) != depth) {
            break;
        }
        void* hp = CreateByParsing__9CHotPointFR15CTextFileParser(parser);
        if (hp != 0) {
            void* slot = hp;
            fn_80248E84(self, &slot);
            count++;
        }
    }
    return count;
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
extern const char lbl_8026F0F8[];
extern float lbl_8026F100;
extern int fn_8013B008(void*, const char*, int);
extern void push_back__Q25x_std7stringsFPQ25x_std6string(void*, void*);
extern void fn_80249068(void*, void*);

struct MaterialSlot {
    float value;
    int id;
    int unused;
    int next;
};

struct MaterialSlots {
    int pad;
    MaterialSlot* first;
    MaterialSlot* last;
    MaterialSlot* limit;

    int Count() const { return last - first; }
    MaterialSlot& operator[](int i) { return first[i]; }
};

struct MaterialNameTable {
    char names[16];
    MaterialSlots slots;
};

extern void* construct_string(void*, const char*) __asm__("__ct__Q25x_std6stringFPCc");

// 0x801275B8 (284 bytes): fn_801275B8 — CMaterialList::Add: default empty
// name to lbl_8026F0F8, link duplicate chain via +12, push name and entry,
// return new index.
int fn_801275B8(void* self, const char* name, int arg3) {
    MaterialNameTable* table = (MaterialNameTable*)self;
    const char* str;
    if (name != 0 && name[0] != 0) {
        str = name;
    } else {
        str = lbl_8026F0F8;
    }
    MaterialSlot entry;
    entry.value = lbl_8026F100;
    entry.id = arg3;
    entry.unused = 0;
    entry.next = -1;
    int idx = fn_8013B008(self, str, 0);
    if (idx != -1) {
        while (table->slots[idx].next != -1) {
            idx = table->slots[idx].next;
        }
        table->slots[idx].next = table->slots.Count();
    }
    push_back__Q25x_std7stringsFPQ25x_std6string(self, construct_string(__nw__FUi(4), str));
    fn_80249068(&table->slots, &entry);
    return table->slots.Count() - 1;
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
extern void* _g_pMaterialManager;
extern void safe_delete_material(void*, void*);
extern void clear__Q25x_std7stringsFv(void*);
extern void fn_80248EF4(void*);

struct MaterialEntries {
    int pad;
    char* first;
    char* last;

    int Count() const { return (last - first) >> 4; }
    char* Begin() const { return first; }
};

// 0x801277A4 (164 bytes): fn_801277A4 — delete all materials in vector at +16
// if _g_pMaterialManager != 0, then clear strings and vector.
void fn_801277A4(void* self) {
    if (_g_pMaterialManager != 0) {
        unsigned int i;
        for (i = 0; i < (unsigned int)((MaterialEntries*)((char*)self + 16))->Count(); i++) {
            char* entry = ((MaterialEntries*)((char*)self + 16))->Begin() + i * 16;
            safe_delete_material(_g_pMaterialManager, *(void**)(entry + 4));
        }
    }
    clear__Q25x_std7stringsFv(self);
    fn_80248EF4((char*)self + 16);
}
}

extern "C" {
extern int x_memcpy__FPvPCvi(void*, const void*, int);
extern int fn_801299F0(void*);
}

// Performance stream: recorded snapshot bytes plus the current read offset.
struct PerfStream {
    char* data;
    int pos;

    signed char ReadByte() {
        int offset = pos;
        signed char value;
        x_memcpy__FPvPCvi(&value, data + offset, 1);
        pos += 1;
        return value;
    }
    float ReadFloat() {
        int offset = pos;
        float value;
        x_memcpy__FPvPCvi(&value, data + offset, 4);
        pos += 4;
        return value;
    }
};

extern "C" {
// 0x80127848 (1216 bytes): fn_80127848 — read one snapshot from the stream:
// scaled byte deltas (mode 0) or absolute floats (mode 0x40), position in
// snap[0..2], angles in snap[3..5] and one byte at +24. Restores the offset
// and returns 0 for an unknown mode. Suggested PS2 name:
// CPerformanceStream::GetSnapShot.
int fn_80127848(PerfStream* self, float* snap, float posScale, float rotScale) {
    int start = self->pos;
    int ok = 0;
    unsigned char flags[3];
    flags[0] = 0;
    flags[1] = 0;
    int header = fn_801299F0(self);
    flags[0] = header & 0x3F;
    int mode = header & 0xC0;
    if ((header & 1) == 0) {
        flags[1] = 0;
    } else {
        flags[1] = fn_801299F0(self);
    }
    if (mode == 0) {
        if (flags[0] & 32) {
            snap[0] += (float)self->ReadByte() * posScale;
        }
        if (flags[0] & 16) {
            snap[1] += (float)self->ReadByte() * posScale;
        }
        if (flags[0] & 8) {
            snap[2] += (float)self->ReadByte() * posScale;
        }
        if (flags[0] & 4) {
            snap[3] += (float)self->ReadByte() * rotScale * 0.017453292f;
        }
        if (flags[0] & 2) {
            snap[4] += (float)self->ReadByte() * rotScale * 0.017453292f;
        }
        if (flags[1] & 128) {
            snap[5] += (float)self->ReadByte() * rotScale * 0.017453292f;
        }
    } else if (mode == 0x40) {
        if (flags[0] & 32) {
            snap[0] = self->ReadFloat();
        }
        if (flags[0] & 16) {
            snap[1] = self->ReadFloat();
        }
        if (flags[0] & 8) {
            snap[2] = self->ReadFloat();
        }
        if (flags[0] & 4) {
            snap[3] = self->ReadFloat();
        }
        if (flags[0] & 2) {
            snap[4] = self->ReadFloat();
        }
        if (flags[1] & 128) {
            snap[5] = self->ReadFloat();
        }
    } else {
        goto fail;
    }
    if (flags[1] & 64) {
        ((unsigned char*)snap)[24] = self->ReadByte();
    }
    ok = 1;
    goto end;
fail:
    self->pos = start;
    ok = 0;
end:
    return ok;
}
}

extern "C" {
extern void __t8safe_ptr1Z6CActor(void*);
extern void link__t8safe_ptr1Z6CActorP6CActor(void*, int);
extern void safe_safe_ptr_actor_dtor(void*, int);
extern const float lbl_8026F21C;
extern const float lbl_8026F220;
extern const float lbl_8026F224;
extern const float lbl_8026F228;
extern const float lbl_8026F22C;

struct XStrMember {
    int data;
    XStrMember() : data(m_EmptyData__Q25x_std6string) {}
    ~XStrMember() {
        if (data != m_EmptyData__Q25x_std6string) {
            Delete__Q25x_std6stringFv(this);
        }
    }
};

struct Fn80127D08Sub24 {
    XStrMember name;
    int field4;
    int pad[7];
    Fn80127D08Sub24() : field4(0) {}
    static inline void* operator new(unsigned int sz) {
        return __nw__FUi(sz);
    }
};

// 0x80127D08 (272 bytes): fn_80127D08 — ctor initializing strings, safe_ptr,
// float defaults, and three heap allocations (+4, +0x54, +0x5c).
void* fn_80127D08(void* self) {
    int* ip = (int*)self;
    float* fp = (float*)self;
    ip[0] = m_EmptyData__Q25x_std6string;
    __t8safe_ptr1Z6CActor((char*)self + 0x1c);
    float z = lbl_8026F21C;
    ip[34] = m_EmptyData__Q25x_std6string;
    fp[5] = z;
    ip[24] = m_EmptyData__Q25x_std6string;
    ip[32] = m_EmptyData__Q25x_std6string;
    ip[33] = m_EmptyData__Q25x_std6string;
    fp[2] = z;
    fp[4] = z;
    fp[6] = z;
    link__t8safe_ptr1Z6CActorP6CActor((char*)self + 0x1c, 0);
    ip[10] = 0;
    ip[11] = 0;
    ip[12] = 0;
    ip[1] = (int)(new Fn80127D08Sub24());
    fp[14] = lbl_8026F220;
    fp[16] = lbl_8026F224;
    ip[30] = 0;
    ip[27] = 0;
    ip[28] = 0;
    ip[29] = 0;
    fp[15] = lbl_8026F228;
    fp[18] = lbl_8026F22C;
    fp[20] = lbl_8026F224;
    ip[31] = 1;
    fp[17] = lbl_8026F224;
    ip[21] = (int)__nw__FUi(0x1c);
    ip[23] = (int)__nw__FUi(0x1c);
    return self;
}
}

extern "C" {
struct Fn80127E18Obj {
    XStrMember s0;
    XStrMember* p4;
    char pad8[0x14];
    char safePtr[0xc];
    char pad28[0x2c];
    void* p54;
    int pad58;
    void* p5c;
    XStrMember s60;
    char pad64[0x1c];
    XStrMember s80;
    XStrMember s84;
    XStrMember s88;
};

// 0x80127E18 (276 bytes): fn_80127E18 — dtor freeing owned string/heap objects
// (+4, +0x54, +0x5c), destroying string members (+0x88, +0x84, +0x80, +0x60, +0),
// and safe_ptr at +0x1c.
void fn_80127E18(void* self, int flags) {
    Fn80127E18Obj* o = (Fn80127E18Obj*)self;
    XStrMember* p = o->p4;
    if (p != 0) {
        p->~XStrMember();
        __builtin_delete(p);
    }
    o->p4 = 0;
    __builtin_delete(o->p54);
    o->p54 = 0;
    __builtin_delete(o->p5c);
    o->p5c = 0;
    o->s88.~XStrMember();
    o->s84.~XStrMember();
    o->s80.~XStrMember();
    o->s60.~XStrMember();
    safe_safe_ptr_actor_dtor(o->safePtr, 2);
    o->s0.~XStrMember();
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}

extern "C" {
extern int fn_80129B0C(void*, void*);
extern void* lbl_802A6504;
extern void resize__Q25x_std6stringFUic(void*, unsigned int, char);
extern void append__Q25x_std6stringFPCcUi(void*, const char*, unsigned int);
extern const char lbl_8026F230[];
extern const char lbl_8026F250[];

// 0x80127F2C (464 bytes): CPerformance::CreateByParsing — retail :: name via
// safe-name wrapper + sym_fixups rename.
void* safe_cperformance_create_by_parsing(void* parser) {
    char* p = (char*)parser;
    char* perf = (char*)fn_80127D08(__nw__FUi(0xb4));
    {
        char* vt = *(char**)p;
        const char* name = ((const char* (*)(void*))(*(void**)(vt + 0x54)))(p + *(short*)(vt + 0x50));
        __as__Q25x_std6stringFPCc(perf, name);
    }
    Print__7CDebugIFiPCce(lbl_80309C16, 0, lbl_8026F230, *(void**)perf);
    int depth;
    {
        char* vt = *(char**)p;
        depth = ((int (*)(void*))(*(void**)(vt + 0x34)))(p + *(short*)(vt + 0x30));
    }
    {
        char* vt = *(char**)p;
        ((void (*)(void*))(*(void**)(vt + 0x2c)))(p + *(short*)(vt + 0x28));
    }
    while (1) {
        {
            char* vt = *(char**)p;
            if (((int (*)(void*))(*(void**)(vt + 0x24)))(p + *(short*)(vt + 0x20)) != 0) {
                break;
            }
        }
        {
            char* vt = *(char**)p;
            if (((int (*)(void*))(*(void**)(vt + 0x34)))(p + *(short*)(vt + 0x30)) < depth + 1) {
                break;
            }
        }
        if (fn_80129B0C(perf, parser) != 0) {
            char* vt = *(char**)p;
            ((void (*)(void*))(*(void**)(vt + 0x2c)))(p + *(short*)(vt + 0x28));
        } else {
            int isScript;
            {
                char* vt = *(char**)p;
                isScript = ((int (*)(void*, void*))(*(void**)(vt + 0x5c)))(p + *(short*)(vt + 0x58), lbl_802A6504);
            }
            if (isScript != 0) {
                void* scriptStr = *(void**)(perf + 4);
                resize__Q25x_std6stringFUic(scriptStr, 0, 0);
                const char* data;
                {
                    char* vt = *(char**)p;
                    data = ((const char* (*)(void*))(*(void**)(vt + 0x74)))(p + *(short*)(vt + 0x70));
                }
                unsigned int len;
                {
                    char* vt = *(char**)p;
                    len = ((unsigned int (*)(void*))(*(void**)(vt + 0x7c)))(p + *(short*)(vt + 0x78));
                }
                append__Q25x_std6stringFPCcUi(scriptStr, data, len);
                {
                    char* vt = *(char**)p;
                    ((void (*)(void*))(*(void**)(vt + 0x2c)))(p + *(short*)(vt + 0x28));
                }
            } else {
                {
                    char* vt = *(char**)p;
                    ((void (*)(void*, const char*))(*(void**)(vt + 0x1d4)))(p + *(short*)(vt + 0x1d0), lbl_8026F250);
                }
                {
                    char* vt = *(char**)p;
                    ((void (*)(void*))(*(void**)(vt + 0x2c)))(p + *(short*)(vt + 0x28));
                }
            }
        }
    }
    return perf;
}
}

extern "C" {
extern void* __rf__17safe_ptrCFv(void*);
extern int fn_800D2358(void*, int);
extern int fn_800D239C(void*);
extern const float lbl_8026F298;

static inline bool is_ptr_nonzero_801280fc(void* p) {
    return p != 0;
}

static inline char* get_20c_field8(void* a) {
    char* p = *(char**)((char*)a + 0x20C);
    return p ? *(char**)(p + 8) : 0;
}

// 0x801280FC (488 bytes): fn_801280FC — snapshot actor state into debug struct.
void fn_801280FC(void* self) {
    char* s = (char*)self;
    if (!is_ptr_nonzero_801280fc(*(void**)(s + 0x24))) {
        return;
    }
    char* a0 = (char*)__rf__17safe_ptrCFv(s + 0x1C);
    char* p0 = *(char**)(a0 + 0x144);
    int v94 = 0;
    if (p0 != 0) {
        v94 = *(int*)p0;
    }
    *(int*)(s + 0x94) = v94;

    char* a1 = (char*)__rf__17safe_ptrCFv(s + 0x1C);
    int v98 = 0;
    if (fn_800D2358(a1, 0x4000) == 0 && *(unsigned char*)(a1 + 0x2E) != 0) {
        v98 = 1;
    }
    *(int*)(s + 0x98) = v98;

    int v9c = 0;
    char* a2 = (char*)__rf__17safe_ptrCFv(s + 0x1C);
    char* p2 = *(char**)(a2 + 0x144);
    if (is_ptr_nonzero_801280fc(p2) && *(int*)(p2 + 0x1C) != 0 && fn_800D239C(a2) != 0) {
        v9c = 1;
    }
    *(int*)(s + 0x9C) = v9c;

    int va0 = 0;
    char* a3 = (char*)__rf__17safe_ptrCFv(s + 0x1C);
    char* p3 = *(char**)(a3 + 0x144);
    if (is_ptr_nonzero_801280fc(p3) && *(int*)(p3 + 0x20) != 0 && fn_800D239C(a3) != 0) {
        va0 = 1;
    }
    *(int*)(s + 0xA0) = va0;

    char* a4 = (char*)__rf__17safe_ptrCFv(s + 0x1C);
    char* p4 = *(char**)(a4 + 0x114);
    *(float*)(s + 0xA4) = p4 ? *(float*)(p4 + 0xC) : lbl_8026F298;

    *(int*)(s + 0xA8) = *(int*)((char*)__rf__17safe_ptrCFv(s + 0x1C) + 0x21C);

    char* a5 = (char*)__rf__17safe_ptrCFv(s + 0x1C);
    char* p5 = *(char**)(a5 + 0x204);
    *(float*)(s + 0xAC) = p5 ? *(float*)(p5 + 4) : lbl_8026F298;

    int vb0 = 0;
    if (get_20c_field8(__rf__17safe_ptrCFv(s + 0x1C)) != 0 && *(int*)(get_20c_field8(__rf__17safe_ptrCFv(s + 0x1C)) + 4) != 0) {
        vb0 = 1;
    }
    *(int*)(s + 0xB0) = vb0;
}
}

extern "C" {
extern void link_safe_ptr_actor_801282e4(void*, void*) __asm__("link__t8safe_ptr1Z6CActorP6CActor");
extern void fn_800C2D8C(void*, int);
extern void SetPosition__6CActorFRC7vector3(void*, void*);
extern void SetRotations__6CActorFRC7radian3(void*, void*);
extern void fn_800D4588(void*, int);
extern void SetNeverUpdates__6CActorFi(void*, int);
extern void SetGravityEffect__6CActorf(void*, float);
extern const float lbl_8026F29C;

static inline bool is_flag1_set_801282e4(char* p) {
    return (*(unsigned int*)(p + 4) & 1u) != 0;
}

static inline int perf_flags_bit0(char* p) {
    int set = 1;
    if ((*(unsigned int*)(p + 4) & 1u) == 0) {
        set = 0;
    }
    return set;
}

static inline void perf_actor_set_state(char* actor, unsigned char state) {
    char* vt = *(char**)(actor + 0x260);
    ((void (*)(void*, unsigned char))*(void**)(vt + 0x264))(actor + *(short*)(vt + 0x260), state);
}

static inline void perf_actor_set_mode(char* actor, int mode) {
    char* vt = *(char**)(actor + 0x260);
    ((void (*)(void*, int))*(void**)(vt + 0x26C))(actor + *(short*)(vt + 0x268), mode);
}

static inline float perf_actor_config_speed(char* sp) {
    return *(float*)(*(char**)((char*)__rf__17safe_ptrCFv(sp) + 0x1F4) + 0x24);
}

static inline void perf_actor_reset_speeds(char* sp) {
    fn_800C2D8C(__rf__17safe_ptrCFv(sp), 1);
    *(float*)(get_20c_field8(__rf__17safe_ptrCFv(sp)) + 8) = perf_actor_config_speed(sp);
    *(float*)(get_20c_field8(__rf__17safe_ptrCFv(sp)) + 12) = perf_actor_config_speed(sp);
}

// 0x801282E4 (724 bytes): fn_801282E4 — attach actor to track/spline controller.
void fn_801282E4(void* self, void* actor) {
    char* s = (char*)self;
    link_safe_ptr_actor_801282e4(s + 0x1C, actor);
    *(int*)(*(char**)(s + 4) + 4) = 0;
    *(float*)(s + 0x14) = lbl_8026F29C;
    *(float*)(s + 0x4C) = lbl_8026F29C;
    *(int*)(s + 0x58) = 0;
    *(float*)(s + 0x0C) = *(float*)(s + 0x08);
    *(int*)(s + 0x30) = 1;
    int disablePhysics = 1;
    char* a = (char*)__rf__17safe_ptrCFv(s + 0x1C);
    *(unsigned int*)(a + 0x44) |= 0x00040000u;
    fn_801280FC(self);
    *(float*)(s + 0x18) = lbl_8026F29C;
    *(int*)(s + 0x8C) = 0;
    *(int*)(s + 0x90) = 0;
    if (fn_80127848(*(PerfStream**)(s + 4), *(float**)(s + 0x54), *(float*)(s + 0x48), *(float*)(s + 0x44)) != 0) {
        switch (*(int*)(s + 0x74)) {
        case 1:
        case 2: {
            *(int*)(s + 0x8C) = 0;
            *(int*)(s + 0x90) = 0;
            if (*(int*)(s + 0x74) == 2) {
                perf_actor_set_mode((char*)actor, *(int*)(s + 0x80));
            }
            if (*(void**)((char*)__rf__17safe_ptrCFv(s + 0x1C) + 0x1F4) != 0 &&
                perf_flags_bit0(*(char**)((char*)__rf__17safe_ptrCFv(s + 0x1C) + 0x1F4))) {
                disablePhysics = 0;
                if (get_20c_field8(__rf__17safe_ptrCFv(s + 0x1C)) == 0) {
                    perf_actor_reset_speeds(s + 0x1C);
                } else if (*(int*)(get_20c_field8(__rf__17safe_ptrCFv(s + 0x1C)) + 4) == 0) {
                    fn_800C2D8C(__rf__17safe_ptrCFv(s + 0x1C), 1);
                }
            }
            break;
        }
        case 0: {
            char* pt = *(char**)(s + 0x54);
            *(int*)(s + 0x8C) = 1;
            *(int*)(s + 0x90) = 1;
            SetPosition__6CActorFRC7vector3(actor, pt);
            SetRotations__6CActorFRC7radian3(actor, pt + 0xC);
            perf_actor_set_state((char*)actor, *(unsigned char*)(pt + 0x18));
            break;
        }
        }
    }
    char* sp = s + 0x1C;
    if (is_ptr_nonzero_801280fc(*(void**)(sp + 8))) {
        fn_800D4588(__rf__17safe_ptrCFv(sp), 0);
        SetNeverUpdates__6CActorFi(__rf__17safe_ptrCFv(sp), 1);
        if (disablePhysics != 0) {
            fn_800C2D8C(__rf__17safe_ptrCFv(sp), 0);
            SetGravityEffect__6CActorf(__rf__17safe_ptrCFv(sp), lbl_8026F29C);
            *(unsigned int*)((char*)__rf__17safe_ptrCFv(sp) + 0x21C) &= ~2u;
        }
    }
}
}

extern "C" {
extern void* __rf__17safe_ptrCFv(void*);
extern void fn_800D4588(void*, int);
extern void fn_800D45D4(void*, int);
extern void SetNeverUpdates__6CActorFi(void*, int);
extern void SetGravityEffect__6CActorf(void*, float);
extern void fn_800CBBA0(void*, float);
extern void fn_800C2D8C(void*, int);
extern void* __ml__17safe_ptrCFv(void*);

static inline bool safe_ptr_valid(void* sp) {
    return *(void**)((char*)sp + 8) != 0;
}

// 0x801285B8 (260 bytes): fn_801285B8 — restore actor state saved in self and
// unlink safe_ptr at self+0x1c if self+0x30 is nonzero.
void fn_801285B8(void* self) {
    char* s = (char*)self;
    if (*(int*)(s + 0x30) != 0) {
        if (safe_ptr_valid(s + 0x1c)) {
            char* sp = s + 0x1c;
            fn_800D4588(__rf__17safe_ptrCFv(sp), *(int*)(s + 0x9c));
            fn_800D45D4(__rf__17safe_ptrCFv(sp), *(int*)(s + 0xa0));
            SetNeverUpdates__6CActorFi(__rf__17safe_ptrCFv(sp), *(int*)(s + 0x98) == 0);
            SetGravityEffect__6CActorf(__rf__17safe_ptrCFv(sp), *(float*)(s + 0xa4));
            *(int*)((char*)__rf__17safe_ptrCFv(sp) + 0x21c) = *(int*)(s + 0xa8);
            fn_800CBBA0(__rf__17safe_ptrCFv(sp), *(float*)(s + 0xac));
            if (*(int*)(s + 0xb0) != 0) {
                fn_800C2D8C(__rf__17safe_ptrCFv(sp), *(int*)(s + 0xb0));
            }
            *(unsigned int*)((char*)__rf__17safe_ptrCFv(sp) + 0x44) &= ~0x00040000u;
        }
        link__t8safe_ptr1Z6CActorP6CActor(s + 0x1c, 0);
        *(int*)(s + 0x30) = 0;
    }
}
}

extern "C" {
// 0x801286BC (304 bytes): fn_801286BC — detach actor and dispatch post-detach
// behavior based on mode at self+0x78 (0..3).
void fn_801286BC(void* self) {
    char* s = (char*)self;
    if (safe_ptr_valid(s + 0x1c)) {
        char* actor = (char*)__ml__17safe_ptrCFv(s + 0x1c);
        fn_801285B8(self);
        switch (*(int*)(s + 0x78)) {
        case 0: {
            void* statePtr = *(void**)(actor + 0x144);
            void* val = statePtr ? *(void**)statePtr : 0;
            char* vt = *(char**)(actor + 0x260);
            ((void (*)(void*, void*))(*(void**)(vt + 0x264)))(actor + *(short*)(vt + 0x260), 0);
            vt = *(char**)(actor + 0x260);
            ((void (*)(void*, void*))(*(void**)(vt + 0x264)))(actor + *(short*)(vt + 0x260), val);
            break;
        }
        case 1:
            fn_801282E4(self, actor);
            break;
        case 2: {
            char* vt = *(char**)(actor + 0x260);
            ((void (*)(void*, void*))(*(void**)(vt + 0x264)))(actor + *(short*)(vt + 0x260), 0);
            vt = *(char**)(actor + 0x260);
            ((void (*)(void*, void*))(*(void**)(vt + 0x26c)))(actor + *(short*)(vt + 0x268), *(void**)(s + 0x84));
            break;
        }
        case 3: {
            char* vt = *(char**)(actor + 0x260);
            ((void (*)(void*))(*(void**)(vt + 0x1bc)))(actor + *(short*)(vt + 0x1b8));
            break;
        }
        }
    }
}
}

extern "C" {
extern void* __ml__17safe_ptrCFv(void*);

// 0x801287EC (240 bytes): fn_801287EC — if safe_ptr at +28 is valid, dispatch
// switch on state at +124 (cases 2, 3, 4).
void fn_801287EC(void* self) {
    char* sp = (char*)self + 28;
    int valid = (*(int*)(sp + 8) != 0);
    if (valid) {
        char* actor = (char*)__ml__17safe_ptrCFv(sp);
        switch (*(int*)((char*)self + 124)) {
        case 1:
            break;
        case 2:
            fn_801285B8(self);
            fn_801282E4(self, actor);
            break;
        case 3: {
            fn_801285B8(self);
            char* vt1 = *(char**)(actor + 608);
            short d1 = *(short*)(vt1 + 608);
            void (*f1)(void*, int) = *(void (**)(void*, int))(vt1 + 612);
            f1(actor + d1, 0);
            char* vt2 = *(char**)(actor + 608);
            short d2 = *(short*)(vt2 + 616);
            void (*f2)(void*, int) = *(void (**)(void*, int))(vt2 + 620);
            f2(actor + d2, *(int*)((char*)self + 136));
            break;
        }
        case 4: {
            fn_801285B8(self);
            char* vt = *(char**)(actor + 608);
            short d = *(short*)(vt + 440);
            void (*f)(void*) = *(void (**)(void*))(vt + 444);
            f(actor + d);
            break;
        }
        }
    }
}
}

extern "C" {
extern const float lbl_8026F2A0;
extern const float lbl_8026F2A4;
extern const float lbl_8026F2A8;
extern void BuildAngles__15CSchizoRotationFRC10quaternion(void*, void*);
extern float x_MinAngleDiff__Fff(float, float);
extern int Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace(void*, void*, void*, void*, void*);
extern void fn_8011A9FC(void*, void*);
extern int SpeedUsedToDetermineWalkingMode__13CPlayerObjectFv(void*);
extern const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float*, const float*);

struct Vec3_801288DC {
    float x, y, z;
};
struct ColResp_801288DC {
    int f0;
    int f4;
    int f8;
    int pad[3];
    int f18;
    int pad2;
};

// 0x801288DC (1048 bytes): fn_801288DC — interpolate actor toward target state with collision sweep.
int fn_801288DC(void* self, void* actor, float* pRem, float* pRetry, void* targetState, float dt) {
    int done = 0;
    if (dt <= lbl_8026F2A0 || *pRem >= dt - lbl_8026F2A0) {
        done = 1;
    }
    Vec3_801288DC destPos;
    destPos.x = lbl_8026F2A4;
    destPos.y = lbl_8026F2A4;
    destPos.z = lbl_8026F2A4;
    Vec3_801288DC origPos = *(Vec3_801288DC*)((char*)actor + 0x48);
    if (done) {
        destPos = *(Vec3_801288DC*)targetState;
        SetRotations__6CActorFRC7radian3(actor, (char*)targetState + 12);
    } else {
        destPos = origPos;
        float t = *pRem / dt;
        Vec3_801288DC rot;
        if (*(int*)((char*)actor + 0xf4) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, (char*)actor + 0xf8);
        } else {
            rot = *(Vec3_801288DC*)((char*)actor + 0x108);
        }
        float d = (*(float**)((char*)self + 0x54))[0] - destPos.x;
        if (d != lbl_8026F2A4) {
            destPos.x += d * t;
        }
        d = (*(float**)((char*)self + 0x54))[1] - destPos.y;
        if (d != lbl_8026F2A4) {
            destPos.y += d * t;
        }
        d = (*(float**)((char*)self + 0x54))[2] - destPos.z;
        if (d != lbl_8026F2A4) {
            destPos.z += d * t;
        }
        float da = x_MinAngleDiff__Fff((*(float**)((char*)self + 0x54))[3], rot.x);
        if (da != lbl_8026F2A4) {
            rot.x += da * t;
        }
        da = x_MinAngleDiff__Fff((*(float**)((char*)self + 0x54))[4], rot.y);
        if (da != lbl_8026F2A4) {
            rot.y += da * t;
        }
        da = x_MinAngleDiff__Fff((*(float**)((char*)self + 0x54))[5], rot.z);
        if (da != lbl_8026F2A4) {
            rot.z += da * t;
        }
        SetRotations__6CActorFRC7radian3(actor, &rot);
    }
    float usedTime = done ? dt : *pRem;
    volatile int doMove = 1;
    if (doMove) {
        ColResp_801288DC resp;
        resp.f0 = 1;
        resp.f4 = 0;
        resp.f8 = 1;
        resp.f18 = 0;
        Vec3_801288DC delta;
        delta.x = destPos.x - origPos.x;
        delta.y = destPos.y - origPos.y;
        delta.z = destPos.z - origPos.z;
        while (resp.f0 != 0 && resp.f8 > 0) {
            char col[0x68];
            if (Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace(actor, &delta, col, &resp, 0) != 0) {
                resp.f0 = 0;
            } else {
                Vec3_801288DC tmp;
                fn_8011A9FC(&tmp, col);
                delta = tmp;
            }
            resp.f8--;
        }
        Vec3_801288DC diff;
        diff.x = *(float*)((char*)actor + 0x48) - destPos.x;
        diff.y = *(float*)((char*)actor + 0x4c) - destPos.y;
        diff.z = *(float*)((char*)actor + 0x50) - destPos.z;
        float eps = lbl_8026F2A8;
        if (diff.x * diff.x + diff.y * diff.y + diff.z * diff.z <= eps * eps ||
            SpeedUsedToDetermineWalkingMode__13CPlayerObjectFv(self) == 1) {
            SetPosition__6CActorFRC7vector3(actor, &destPos);
            if (done) {
                char* vt = *(char**)((char*)actor + 0x260);
                short d1 = *(short*)(vt + 0x260);
                void (*f1)(void*, unsigned char) = *(void (**)(void*, unsigned char))(vt + 0x264);
                f1((char*)actor + d1, *(unsigned char*)((char*)targetState + 0x18));
            }
        } else {
            *pRetry += usedTime;
            done = 0;
            SetPosition__6CActorFRC7vector3(actor, &origPos);
        }
    }
    float rem = *pRem - dt;
    float zero = lbl_8026F2A4;
    *pRem = *max__H1Zf_5x_stdRCX01T1_RCX01(&rem, &zero);
    return done;
}
}

extern "C" {
extern const float lbl_8026F2AC;
extern int fn_80129114(void*, float);
extern int fn_801299D4(void*);
extern void* platform_portal_get_attached_actor(void*);
extern void AddPhysics__6CActorFv(void*);
}

struct PerfVec3 {
    float x, y, z;
};

static inline int perf_stream_at_end(char* s) {
    int end = 0;
    if (*(int*)(s + 0x30) == 0 || (int)platform_portal_get_attached_actor(s) >= fn_801299D4(s)) {
        end = 1;
    }
    return end;
}

static inline void perf_actor_advance(char* actor, float dt) {
    char* vt = *(char**)(actor + 0x260);
    ((void (*)(void*, float))*(void**)(vt + 0x304))(actor + *(short*)(vt + 0x300), dt);
}

static inline PerfVec3* perf_actor_velocity(char* actor) {
    if (*(void**)(actor + 0x114) == 0) {
        AddPhysics__6CActorFv(actor);
    }
    return (PerfVec3*)(*(char**)(actor + 0x114) + 0x1c);
}

extern "C" {
// 0x80128CF4 (1056 bytes): fn_80128CF4 — advance a playing performance by dt:
// approach the first snapshot, then step the actor through the stream until the
// time is used up. Suggested PS2 name: CPerformance::AdvancePlaying.
int fn_80128CF4(void* self, float dt) {
    char* s = (char*)self;
    int result = 0;
    char* sp = s + 0x1c;
    char* actor = (char*)__ml__17safe_ptrCFv(sp);
    if (*(int*)(s + 0x8c) == 0 || *(int*)(s + 0x90) == 0) {
        if (fn_80129114(s, dt) != 0) {
            char* snap = *(char**)(s + 0x54);
            SetPosition__6CActorFRC7vector3(actor, snap);
            SetRotations__6CActorFRC7radian3(actor, snap + 12);
            perf_actor_set_state(actor, *(unsigned char*)(snap + 0x18));
            if (is_ptr_nonzero_801280fc(*(void**)(sp + 8))) {
                fn_800D4588(__rf__17safe_ptrCFv(sp), 0);
                SetNeverUpdates__6CActorFi(__rf__17safe_ptrCFv(sp), 1);
                fn_800C2D8C(__rf__17safe_ptrCFv(sp), 0);
                SetGravityEffect__6CActorf(__rf__17safe_ptrCFv(sp), lbl_8026F2AC);
                *(unsigned int*)((char*)__rf__17safe_ptrCFv(sp) + 0x21C) &= ~2u;
            }
        } else {
            perf_actor_advance(actor, dt);
        }
        result = 0;
    } else if (perf_stream_at_end(s) && *(int*)(s + 0x58) != 0) {
        fn_801286BC(s);
        result = *(int*)(s + 0x30) == 0;
    } else {
        dt *= *(float*)(s + 0x50);
        float wait = *(float*)(s + 0xc);
        if (wait > lbl_8026F2AC) {
            wait -= dt;
            *(float*)(s + 0xc) = wait;
            if (*(float*)(s + 8) <= lbl_8026F2AC) {
                dt = -wait;
                *(float*)(s + 0xc) = lbl_8026F2AC;
            }
        }
        if (*(float*)(s + 0xc) <= lbl_8026F2AC) {
            float rem = dt;
            float retry = lbl_8026F2AC;
            *(float*)(s + 0x14) += dt;
            *(int*)(s + 0x58) = fn_801288DC(s, actor, &rem, &retry, *(void**)(s + 0x54), *(float*)(s + 0x18));
            float used = dt - rem;
            if (*(int*)(s + 0x58) == 0 && retry > lbl_8026F2AC) {
                retry += rem;
                rem = lbl_8026F2AC;
            }
            float left;
            float zero;
            *(float*)(s + 0x18) = *(int*)(s + 0x58) == 0
                ? (left = *(float*)(s + 0x18) - used + retry, zero = lbl_8026F2AC,
                   *max__H1Zf_5x_stdRCX01T1_RCX01(&left, &zero))
                : lbl_8026F2AC;
            if (*(float*)(s + 0x18) <= lbl_8026F2AC) {
                *(float*)(s + 0x18) = *(float*)(s + 0x38);
            }
            while (*(int*)(s + 0x58) != 0 && !perf_stream_at_end(s)) {
                *(int*)(s + 0x58) = 0;
                *(float*)(s + 0x18) = *(float*)(s + 0x38);
                if (fn_80127848(*(PerfStream**)(s + 4), *(float**)(s + 0x54), *(float*)(s + 0x48), *(float*)(s + 0x44)) != 0 && rem > lbl_8026F2AC) {
                    float before = rem;
                    *(int*)(s + 0x58) = fn_801288DC(s, actor, &rem, &retry, *(void**)(s + 0x54), *(float*)(s + 0x18));
                    float left2 = *(float*)(s + 0x18) - (before - retry - rem);
                    float zero2 = lbl_8026F2AC;
                    *(float*)(s + 0x18) = *max__H1Zf_5x_stdRCX01T1_RCX01(&left2, &zero2);
                }
            }
            *(float*)(s + 0x4c) += retry;
            PerfVec3* v = perf_actor_velocity(actor);
            v->x = v->y = v->z = lbl_8026F2AC;
            perf_actor_advance(actor, dt);
            float length = *(float*)(s + 0x40);
            if (*(float*)(s + 0x4c) >= length) {
                if (*(int*)(s + 0x7c) != 0) {
                    if (*(int*)(s + 0x7c) != 1) {
                        fn_801287EC(s);
                    }
                }
            }
        }
    }
    return result;
}
}

extern "C" {
extern const float lbl_8026F2B0;
extern const float lbl_8026F2B4;
extern const float lbl_8026F2B8;
extern const float lbl_8026F2BC;
extern const float lbl_8026F2C0;
extern const float lbl_8026F2C4;
extern const float lbl_8026F2C8;
extern float x_sqrt__Ff(float);
extern const float* fn_0x8022DBB4(const float*, const float*);
extern void AddPhysics__6CActorFv(void*);
extern float fn_800D5678(void*, void*);

struct Vec3_80129114 {
    float x, y, z;
};

static inline void sync_actor_rot_80129114(char* actor) {
    *(unsigned char*)(actor + 0x32) |= 2;
    if (*(int*)(actor + 0xf4) != 0) {
        *(int*)(actor + 0xf4) = 0;
        Vec3_80129114 tmp;
        BuildAngles__15CSchizoRotationFRC10quaternion(&tmp, actor + 0xf8);
        *(Vec3_80129114*)(actor + 0x108) = tmp;
    }
}

// 0x80129114 (1148 bytes): fn_80129114 — step actor position & yaw toward target snapshot.
int fn_80129114(void* self, float dt) {
    char* s = (char*)self;
    char* actor = (char*)__ml__17safe_ptrCFv(s + 0x1c);
    if (*(int*)(s + 0x8c) == 0) {
        Vec3_80129114* target = *(Vec3_80129114**)(s + 0x54);
        Vec3_80129114* pos = (Vec3_80129114*)(actor + 0x48);
        Vec3_80129114 delta;
        delta.x = target->x - pos->x;
        delta.y = target->y - pos->y;
        delta.z = target->z - pos->z;
        float dist = x_sqrt__Ff(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
        if (dist <= lbl_8026F2B8) {
            *(int*)(s + 0x8c) = 1;
        } else {
            float speed;
            char* p1f4 = *(char**)(actor + 0x1f4);
            if (p1f4 != 0 && *(float*)(p1f4 + 8) != lbl_8026F2C0) {
                speed = *(float*)(p1f4 + 8);
            } else {
                speed = lbl_8026F2B0;
            }
            float step = speed * dt;
            float invDist = lbl_8026F2C4 / dist;
            delta.x *= invDist;
            delta.y *= invDist;
            delta.z *= invDist;
            float moveDist = *fn_0x8022DBB4(&dist, &step);
            delta.x *= moveDist;
            delta.y *= moveDist;
            delta.z *= moveDist;
            if (*(void**)((char*)__rf__17safe_ptrCFv(s + 0x1c) + 0x1f4) != 0 &&
                is_flag1_set_801282e4(*(char**)((char*)__rf__17safe_ptrCFv(s + 0x1c) + 0x1f4))) {
                char* a = (char*)__rf__17safe_ptrCFv(s + 0x1c);
                if (*(void**)(a + 0x114) == 0) {
                    AddPhysics__6CActorFv(a);
                }
                Vec3_80129114* vel = (Vec3_80129114*)(*(char**)(a + 0x114) + 0x1c);
                vel->x *= lbl_8026F2C8;
                vel->y *= lbl_8026F2C8;
                vel->z *= lbl_8026F2C8;
                Vec3_80129114* accum = (Vec3_80129114*)((char*)__rf__17safe_ptrCFv(s + 0x1c) + 0x11c);
                accum->x += delta.x;
                accum->y += delta.y;
                accum->z += delta.z;
            } else {
                Vec3_80129114 newPos;
                newPos.x = pos->x + delta.x;
                newPos.y = pos->y + delta.y;
                newPos.z = pos->z + delta.z;
                SetPosition__6CActorFRC7vector3(actor, &newPos);
            }
        }
    }
    if (*(int*)(s + 0x8c) != 0) {
        SetPosition__6CActorFRC7vector3(actor, *(void**)(s + 0x54));
    }
    if (*(int*)(s + 0x90) == 0) {
        float targetYaw;
        if (*(int*)(s + 0x8c) != 0) {
            targetYaw = *(float*)(*(char**)(s + 0x54) + 0x10);
        } else {
            targetYaw = fn_800D5678(actor, *(void**)(s + 0x54));
        }
        Vec3_80129114 rot;
        if (*(int*)(actor + 0xf4) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, actor + 0xf8);
        } else {
            rot = *(Vec3_80129114*)(actor + 0x108);
        }
        float diff = x_MinAngleDiff__Fff(targetYaw, rot.y);
        if (*(int*)(s + 0x8c) != 0 && (diff < lbl_8026F2C0 ? -diff : diff) <= lbl_8026F2BC) {
            *(int*)(s + 0x90) = 1;
        } else {
            float turnSpeed;
            char* p1f4 = *(char**)(actor + 0x1f4);
            if (p1f4 != 0 && *(float*)(p1f4 + 0x1c) != lbl_8026F2C0) {
                turnSpeed = *(float*)(p1f4 + 0x1c);
            } else {
                turnSpeed = lbl_8026F2B4;
            }
            float maxTurn = turnSpeed * dt;
            float stepYaw;
            if (diff < -maxTurn) {
                stepYaw = -maxTurn;
            } else if (diff > maxTurn) {
                stepYaw = maxTurn;
            } else {
                stepYaw = diff;
            }
            sync_actor_rot_80129114(actor);
            ((Vec3_80129114*)(actor + 0x108))->y += stepYaw;
        }
    }
    if (*(int*)(s + 0x90) != 0) {
        sync_actor_rot_80129114(actor);
        ((Vec3_80129114*)(actor + 0x108))->y = *(float*)(*(char**)(s + 0x54) + 0x10);
    }
    return *(int*)(s + 0x8c) != 0 && *(int*)(s + 0x90) != 0;
}
}

extern "C" {
extern void* fn_8003C3E8(void*, int, int, ...);
struct PropInitEntry {
    int name;
    int type;
    int offset;
    int extra;
};
extern int lbl_8030AB48[];
extern int lbl_802A64F4, lbl_802A64F8, lbl_802A64FC, lbl_802A6524;
extern int lbl_802A6520, lbl_802A6500, lbl_802A6508, lbl_802A6514;
extern int lbl_802A650C, lbl_802A6518, lbl_802A6510, lbl_802A651C, lbl_802A6528;

// 0x80129590 (1092 bytes): fn_80129590 — static init of 14-entry property table.
void fn_80129590(int init, int prio) {
    if ((unsigned int)prio != 0xFFFFu || init == 0) {
        return;
    }
    PropInitEntry* p = (PropInitEntry*)lbl_8030AB48;
    PropInitEntry tmp;
    fn_8003C3E8(&tmp, 0, 16); tmp.name = lbl_802A64F4; tmp.type = 13; tmp.offset = 0x08; *p = tmp; p++;
    fn_8003C3E8(&tmp, 0, 16); tmp.name = lbl_802A64F8; tmp.type = 13; tmp.offset = 0x10; *p = tmp; p++;
    fn_8003C3E8(&tmp, 0, 16); tmp.name = lbl_802A64FC; tmp.type = 13; tmp.offset = 0x38; *p = tmp; p++;
    fn_8003C3E8(&tmp, 0, 16); tmp.name = lbl_802A6524; tmp.type = 13; tmp.offset = 0x48; *p = tmp; p++;
    fn_8003C3E8(&tmp, 0, 16); tmp.name = lbl_802A6520; tmp.type = 13; tmp.offset = 0x44; *p = tmp; p++;
    fn_8003C3E8(&tmp, 0, 16); tmp.name = lbl_802A6500; tmp.type = 13; tmp.offset = 0x50; *p = tmp; p++;
    fn_8003C3E8(&tmp, 0, 16); tmp.name = lbl_802A6508; tmp.type = 14; tmp.offset = 0x74; *p = tmp; p++;
    fn_8003C3E8(&tmp, 0, 16); tmp.name = lbl_802A6514; tmp.type = 15; tmp.offset = 0x80; *p = tmp; p++;
    fn_8003C3E8(&tmp, 0, 16); tmp.name = lbl_802A650C; tmp.type = 14; tmp.offset = 0x78; *p = tmp; p++;
    fn_8003C3E8(&tmp, 0, 16); tmp.name = lbl_802A6518; tmp.type = 15; tmp.offset = 0x84; *p = tmp; p++;
    fn_8003C3E8(&tmp, 0, 16); tmp.name = lbl_802A6510; tmp.type = 14; tmp.offset = 0x7C; *p = tmp; p++;
    fn_8003C3E8(&tmp, 0, 16); tmp.name = lbl_802A651C; tmp.type = 15; tmp.offset = 0x88; *p = tmp; p++;
    fn_8003C3E8(&tmp, 0, 16); tmp.name = lbl_802A6528; tmp.type = 13; tmp.offset = 0x40; *p = tmp; p++;
    fn_8003C3E8(p, 0, 16);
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
extern void* _g_Game;
extern const char lbl_8026F268[];
extern void LogWarning__5CGameFPCce(void*, const char*, ...);
extern void* first_actor_by_name_var(void*, void*, void*, ...)
    __asm__("FirstActorByName__10CActorTreeCFPCc");

// 0x80129A44 (124 bytes): fn_80129A44 — lookup actor by name; if null log
// warning and return 0, else attach via fn_801282E4 and return 1.
int fn_80129A44(void* self, void* arg2) {
    void* actor;
    int result = 1;
    first_actor_by_name_var(&actor, *(void**)((char*)arg2 + 172), *(void**)self);
    if (actor == 0) {
        result = 0;
        LogWarning__5CGameFPCce(_g_Game, lbl_8026F268, *(void**)self);
    } else {
        fn_801282E4(self, actor);
    }
    return result;
}
}

extern "C" {
// 0x80129AC0 (76 bytes): fn_80129AC0 — returns 1 when self[0x24] == 0, else 0
// when self[0x30] == 0, else fn_80128CF4(self, dt). Single-exit shape: the result
// pseudo is initialised to 0 before the first test (retail: li r9,0 after the
// first load) and set to 1 only on the self[0x24] == 0 path.
int fn_80129AC0(void* self, float dt) {
    int result = 0;
    if (((int*)self)[9] == 0) {
        result = 1;
    } else if (((int*)self)[12] != 0) {
        result = fn_80128CF4(self, dt);
    }
    return result;
}
}

extern "C" {
extern int lbl_8030AB48[];
extern void* lbl_802A64F0;
extern int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);
extern void reserve__Q25x_std6stringFUi(void*, unsigned int);

// 0x80129B0C (152 bytes): fn_80129B0C — try GetProperty(parser, self,
// lbl_8030AB48); else virtual call parser->vt[368/372](lbl_802A64F0, &cap) and
// reserve string at self[4].
int fn_80129B0C(void* self, void* parser) {
    int result = 0;
    unsigned int cap = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8030AB48) != 0) {
        result = 1;
    } else {
        char* vt = *(char**)parser;
        short delta = *(short*)(vt + 368);
        int (*fn)(void*, void*, unsigned int*) =
            *(int (**)(void*, void*, unsigned int*))(vt + 372);
        if (fn((char*)parser + delta, lbl_802A64F0, &cap) != 0) {
            result = 1;
            reserve__Q25x_std6stringFUi(*(void**)((char*)self + 4), cap);
        }
    }
    return result;
}
}

extern "C" {
// 0x80129BA4 (44 bytes): fn_80129BA4 — wrapper: fn_80129590(1, 0xFFFF).
void fn_80129BA4() {
    fn_80129590(1, 0xFFFF);
}
}

extern "C" {
extern const float lbl_8026F344;

struct Vec3Init {
    float x, y, z;
    Vec3Init() : x(lbl_8026F344), y(lbl_8026F344), z(lbl_8026F344) {}
};

// 0x80129BD0 (192 bytes): fn_80129BD0 — initialize 10 vec3 members at
// self+0x4..0x70 to lbl_8026F344 and return self.
void* fn_80129BD0(void* self) {
    float z = lbl_8026F344;
    char* p = (char*)self;
    float* v0 = (float*)(p + 0x04); v0[2] = z; v0[1] = z; v0[0] = z;
    float* v1 = (float*)(p + 0x10); v1[2] = z; v1[1] = z; v1[0] = z;
    float* v2 = (float*)(p + 0x1c); v2[2] = z; v2[1] = z; v2[0] = z;
    float* v3 = (float*)(p + 0x28); v3[2] = z; v3[1] = z; v3[0] = z;
    float* v4 = (float*)(p + 0x34); v4[2] = z; v4[1] = z; v4[0] = z;
    float* v5 = (float*)(p + 0x40); v5[2] = z; v5[1] = z; v5[0] = z;
    float* v6 = (float*)(p + 0x4c); v6[2] = z; v6[1] = z; v6[0] = z;
    float* v7 = (float*)(p + 0x58); v7[2] = z; v7[1] = z; v7[0] = z;
    float* v8 = (float*)(p + 0x64); v8[2] = z; v8[1] = z; v8[0] = z;
    float* v9 = (float*)(p + 0x70); v9[2] = z; v9[1] = z; v9[0] = z;
    return self;
}
}

extern "C" {
extern float x_ModAngle2__Ff(float);
extern void fn_8012A390(void*);
}

struct AngularVec {
    float x, y, z;
};

struct AngularPhysics {
    float field0;
    AngularVec inertia, maxVelocity, friction, spring, field34;
    AngularVec velocity, force, minAngle, maxAngle, bounce;
};

static inline int IsMovable(float inertia) { return inertia > 0.0f && inertia < 1e+30f; }
static inline float AngleMin(float a, float b) { return a <= b ? a : b; }
static inline float AngleMax(float a, float b) { return a >= b ? a : b; }

extern "C" {
// 0x80129C90 (1792 bytes): fn_80129C90 — CAngularPhysics::Update: apply spring force,
// friction and angle limits to each axis, then clear the forces and clamp.
void fn_80129C90(AngularPhysics* self, const AngularVec* angles, float dt) {
    if (IsMovable(self->inertia.x)) {
        float angle = angles->x;
        while (angle >= 3.1415927f) angle -= 6.2831855f;
        if (self->spring.x > 0.0f && angle != 0.0f) {
            self->force.x += -self->spring.x * angle * dt;
        } else if (self->force.x == 0.0f && self->spring.x < 0.0f && angle != 0.0f) {
            float push = self->spring.x * angle;
            self->force.x += push * dt;
            if (push * self->velocity.x <= 0.0f) {
                self->force.x *= 0.8f;
                self->velocity.x *= 0.98f;
            }
        }
        float inverse = 1.0f / self->inertia.x;
        self->velocity.x += self->force.x * inverse;
        if (self->friction.x > 0.0f) {
            float drag = self->friction.x * dt * inverse;
            if (self->velocity.x < 0.0f) self->velocity.x = AngleMin(self->velocity.x + drag, 0.0f);
            else self->velocity.x = AngleMax(self->velocity.x - drag, 0.0f);
        }
        float zero = 0.0f;
        if (self->minAngle.x != zero || self->maxAngle.x != zero) {
            float past, inside;
            if (self->velocity.x < zero) {
                past = x_ModAngle2__Ff(angle - x_ModAngle2__Ff(-self->minAngle.x));
                inside = angle - x_ModAngle2__Ff(self->maxAngle.x);
            } else if (self->velocity.x > zero) {
                past = x_ModAngle2__Ff(x_ModAngle2__Ff(self->maxAngle.x) - angle);
                inside = x_ModAngle2__Ff(-self->minAngle.x) - angle;
            } else {
                goto next_x;
            }
            inside = x_ModAngle2__Ff(inside);
            if (!(past >= zero)) {
                float depth = -past;
                if (inside < zero) inside = -inside;
                if (!(depth >= inside)) self->velocity.x = -self->velocity.x * self->bounce.x;
            }
next_x:;
        }
    }
    if (IsMovable(self->inertia.y)) {
        float angle = angles->y;
        while (angle >= 3.1415927f) angle -= 6.2831855f;
        if (self->spring.y > 0.0f && angle != 0.0f) {
            self->force.y += -self->spring.y * angle * dt;
        } else if (self->force.y == 0.0f && self->spring.y < 0.0f && angle != 0.0f) {
            float push = self->spring.y * angle;
            self->force.y += push * dt;
            if (push * self->velocity.y <= 0.0f) {
                self->force.y *= 0.8f;
                self->velocity.y *= 0.98f;
            }
        }
        float inverse = 1.0f / self->inertia.y;
        self->velocity.y += self->force.y * inverse;
        if (self->friction.y > 0.0f) {
            float drag = self->friction.y * dt * inverse;
            if (self->velocity.y < 0.0f) self->velocity.y = AngleMin(self->velocity.y + drag, 0.0f);
            else self->velocity.y = AngleMax(self->velocity.y - drag, 0.0f);
        }
        float zero = 0.0f;
        if (self->minAngle.y != zero || self->maxAngle.y != zero) {
            float past, inside;
            if (self->velocity.y < zero) {
                past = x_ModAngle2__Ff(angle - x_ModAngle2__Ff(-self->minAngle.y));
                inside = angle - x_ModAngle2__Ff(self->maxAngle.y);
            } else if (self->velocity.y > zero) {
                past = x_ModAngle2__Ff(x_ModAngle2__Ff(self->maxAngle.y) - angle);
                inside = x_ModAngle2__Ff(-self->minAngle.y) - angle;
            } else {
                goto next_y;
            }
            inside = x_ModAngle2__Ff(inside);
            if (!(past >= zero)) {
                float depth = -past;
                if (inside < zero) inside = -inside;
                if (!(depth >= inside)) self->velocity.y = -self->velocity.y * self->bounce.y;
            }
next_y:;
        }
    }
    if (IsMovable(self->inertia.z)) {
        float angle = angles->z;
        while (angle >= 3.1415927f) angle -= 6.2831855f;
        if (self->spring.z > 0.0f && angle != 0.0f) {
            self->force.z += -self->spring.z * angle * dt;
        } else if (self->force.z == 0.0f && self->spring.z < 0.0f && angle != 0.0f) {
            float push = self->spring.z * angle;
            self->force.z += push * dt;
            if (push * self->velocity.z <= 0.0f) {
                self->force.z *= 0.8f;
                self->velocity.z *= 0.98f;
            }
        }
        float inverse = 1.0f / self->inertia.z;
        self->velocity.z += self->force.z * inverse;
        if (self->friction.z > 0.0f) {
            float drag = self->friction.z * dt * inverse;
            if (self->velocity.z < 0.0f) self->velocity.z = AngleMin(self->velocity.z + drag, 0.0f);
            else self->velocity.z = AngleMax(self->velocity.z - drag, 0.0f);
        }
        float zero = 0.0f;
        if (self->minAngle.z != zero || self->maxAngle.z != zero) {
            float past, inside;
            if (self->velocity.z < zero) {
                past = x_ModAngle2__Ff(angle - x_ModAngle2__Ff(-self->minAngle.z));
                inside = angle - x_ModAngle2__Ff(self->maxAngle.z);
            } else if (self->velocity.z > zero) {
                past = x_ModAngle2__Ff(x_ModAngle2__Ff(self->maxAngle.z) - angle);
                inside = x_ModAngle2__Ff(-self->minAngle.z) - angle;
            } else {
                goto next_z;
            }
            inside = x_ModAngle2__Ff(inside);
            if (!(past >= zero)) {
                float depth = -past;
                if (inside < zero) inside = -inside;
                if (!(depth >= inside)) self->velocity.z = -self->velocity.z * self->bounce.z;
            }
next_z:;
        }
    }
    AngularVec& force = self->force;
    force.x = force.y = force.z = 0.0f;
    fn_8012A390(self);
}
}

extern "C" {
extern float lbl_8026F590;

// 0x8012A390 (184 bytes): fn_8012A390 — clamp self->f[16..18] to [-lim, +lim]
// Skip an axis when its limit at self->f[4..6] compares <= lbl_8026F590.
void fn_8012A390(void* self) {
    float* f = (float*)self;
    if (!(f[4] <= *(volatile float*)&lbl_8026F590)) {
        if (f[16] > f[4]) {
            f[16] = f[4];
        } else if (f[16] < -f[4]) {
            f[16] = -f[4];
        }
    }
    if (!(f[5] <= *(volatile float*)&lbl_8026F590)) {
        if (f[17] > f[5]) {
            f[17] = f[5];
        } else if (f[17] < -f[5]) {
            f[17] = -f[5];
        }
    }
    if (!(f[6] <= *(volatile float*)&lbl_8026F590)) {
        if (f[18] > f[6]) {
            f[18] = f[6];
        } else if (f[18] < -f[6]) {
            f[18] = -f[6];
        }
    }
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
extern float lbl_8026F594;
extern float lbl_8026F598;
extern float lbl_8026F59C;
extern float lbl_8026F5A0;

static inline bool angular_in_range(float v) {
    return v > lbl_8026F594 && v < lbl_8026F598;
}

// 0x8012A480 (172 bytes): fn_8012A480 — return 1 if none of self->f[1..3] are
// strictly inside (lbl_8026F594, lbl_8026F598).
int fn_8012A480(void* self) {
    float* f = (float*)self;
    int any = 0;
    if (angular_in_range(f[1]) || angular_in_range(f[2]) || angular_in_range(f[3])) {
        any = 1;
    }
    return any ^ 1;
}
}

extern "C" {
extern int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);

// 0x8012A52C (172 bytes): fn_8012A52C — parse AngularPhysics property; if
// matched, clamp self->f[4..6] <= lbl_8026F59C to lbl_8026F5A0.
int fn_8012A52C(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8026F430) != 0) {
        float thresh = lbl_8026F59C;
        result = 1;
        if (*(float*)((char*)self + 16) <= thresh) {
            *(float*)((char*)self + 16) = lbl_8026F5A0;
        }
        if (*(float*)((char*)self + 20) <= thresh) {
            *(float*)((char*)self + 20) = lbl_8026F5A0;
        }
        if (*(float*)((char*)self + 24) <= thresh) {
            *(float*)((char*)self + 24) = lbl_8026F5A0;
        }
    }
    return result;
}
}

extern "C" {
extern const float lbl_8026F5A4;
extern const float lbl_8026F5A8;

// 0x8012A5D8 (40 bytes): __ct__16CTumblingPhysicsFv
void* __ct__16CTumblingPhysicsFv(void* self) {
    float* f = (float*)self;
    f[0] = lbl_8026F5A4;
    f[1] = lbl_8026F5A8;
    f[2] = lbl_8026F5A8;
    f[3] = lbl_8026F5A8;
    return self;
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
extern int lbl_8026F62C[];
extern int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);
extern float lbl_8026F690;
extern float lbl_8026F694;

// 0x8012A628 (136 bytes): fn_8012A628 — parse FloatingPhysics property; if
// matched, replace sentinel lbl_8026F690 at +8/+12 with lbl_8026F694.
int fn_8012A628(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8026F62C) != 0) {
        float sentinel = lbl_8026F690;
        result = 1;
        if (*(float*)((char*)self + 8) == sentinel) {
            *(float*)((char*)self + 8) = lbl_8026F694;
        }
        if (*(float*)((char*)self + 12) == sentinel) {
            *(float*)((char*)self + 12) = lbl_8026F694;
        }
    }
    return result;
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

typedef float PairedFloat __attribute__((mode(PS)));
extern "C" {
    extern void __t8safe_ptr1Z6CActor(void*);
    extern void safe_safe_ptr_actor_dtor(void*, int);
    extern void __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(void*, const void*);
    extern void link__t8safe_ptr1Z6CActorP6CActor(void*, int);
    extern void spawn_vars_init(void*) __asm__("fn_80226AA8");
    extern void Clear__14CSpawnParticleFf(void*, float);
}

struct SpawnActorPtr {
    int words[3];
    SpawnActorPtr() {
        __t8safe_ptr1Z6CActor(this);
    }
    ~SpawnActorPtr() {
        safe_safe_ptr_actor_dtor(this, 2);
    }
    void operator=(const SpawnActorPtr& other) {
        __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(this, &other);
    }
    void Clear() {
        link__t8safe_ptr1Z6CActorP6CActor(this, 0);
    }
};

struct SpawnVars {
    int field0;
    int field4;
    SpawnActorPtr actor;
    int field14;
    int field18;
    int field1C;
    SpawnVars() {
        spawn_vars_init(this);
    }
    void Clear() {
        field0 = 0;
        field4 = 0;
        actor.Clear();
        field1C = 0;
        field18 = 0;
    }
};

struct SpawnMatrix {
    union {
        float m[4][4];
        PairedFloat ps[8];
    };
    SpawnMatrix() {}
    SpawnMatrix(PairedFloat p0, PairedFloat p1, PairedFloat p2, PairedFloat p3, PairedFloat p4, PairedFloat p5, PairedFloat p6, PairedFloat p7) {
        ps[0] = p0;
        ps[1] = p1;
        ps[2] = p2;
        ps[3] = p3;
        ps[4] = p4;
        ps[5] = p5;
        ps[6] = p6;
        ps[7] = p7;
    }
};

static inline SpawnMatrix MulAffine(const SpawnMatrix& a, const SpawnMatrix& b) {
    return SpawnMatrix(
    __builtin_ps_madds0(a.ps[4], b.ps[1], __builtin_ps_madds1(a.ps[2], b.ps[0], __builtin_ps_muls0(a.ps[0], b.ps[0]))),
    __builtin_ps_madds0(a.ps[5], b.ps[1], __builtin_ps_madds1(a.ps[3], b.ps[0], __builtin_ps_muls0(a.ps[1], b.ps[0]))),
    __builtin_ps_madds0(a.ps[4], b.ps[3], __builtin_ps_madds1(a.ps[2], b.ps[2], __builtin_ps_muls0(a.ps[0], b.ps[2]))),
    __builtin_ps_madds0(a.ps[5], b.ps[3], __builtin_ps_madds1(a.ps[3], b.ps[2], __builtin_ps_muls0(a.ps[1], b.ps[2]))),
    __builtin_ps_madds0(a.ps[4], b.ps[5], __builtin_ps_madds1(a.ps[2], b.ps[4], __builtin_ps_muls0(a.ps[0], b.ps[4]))),
    __builtin_ps_madds0(a.ps[5], b.ps[5], __builtin_ps_madds1(a.ps[3], b.ps[4], __builtin_ps_muls0(a.ps[1], b.ps[4]))),
    __builtin_ps_madds0(a.ps[4], b.ps[7], __builtin_ps_madds1(a.ps[2], b.ps[6], __builtin_ps_madds0(a.ps[0], b.ps[6], a.ps[6]))),
    __builtin_ps_madds0(a.ps[5], b.ps[7], __builtin_ps_madds1(a.ps[3], b.ps[6], __builtin_ps_madds0(a.ps[1], b.ps[6], a.ps[7]))));
}

struct SpawnName {
    int value;
};

struct SpawnEmitDef {
    char pad0[28];
    float field1C;
    char pad20[20];
    SpawnName effectName;
    SpawnName altEffectName;
    void* effect;
    void SetEffect(void* e) {
        effect = e;
    }
};

struct SpawnedParticle {
    char pad0[8];
    unsigned int flags;
    char padC[176];
    int fieldBC;
    char padC0[260];
    char* vtable;
    char pad1C8[56];
    float field200;
    int HasFlag(unsigned int mask) const {
        return (flags & mask) ? 1 : 0;
    }
};

struct SpawnSystem {
    void* effects;
    float time;
};

struct SpawnParams {
    int hash;
    SpawnEmitDef* def;
    SpawnedParticle* parent;
    SpawnSystem* system;
    float time;
    float field14;
    unsigned int count;
    int hasMatrix;
    SpawnMatrix matrix;
    int field60;
    int field64;
    int field68;
    SpawnVars vars;
    int field8C;
    SpawnParams() {
        Clear__14CSpawnParticleFf(this, 0.0f);
    }
    float Time() const {
        return time;
    }
    void SetHasMatrix(int v) {
        hasMatrix = v;
    }
    void SetField60(int v) {
        field60 = v;
    }
    void SetField8C(int v) {
        field8C = v;
    }
    void SetField14(float v) {
        field14 = v;
    }
};

struct SpawnItem {
    int hash;
    SpawnEmitDef* def;
    int hasMatrix;
    int padC;
    SpawnMatrix matrix;
};

struct SpawnNode {
    SpawnNode* next;
    SpawnNode* prev;
    SpawnItem item;
};

struct SpawnIter {
    SpawnNode* node;
    SpawnIter() {} SpawnIter(const SpawnIter& o) : node(o.node) {} int operator==(const SpawnIter& o) const {
        return node == o.node;
    } int operator!=(const SpawnIter& o) const {
        return !(*this == o);
    } SpawnIter& operator++() {
        node = node->next;
        return *this;
    } SpawnItem& operator*() const {
        return node->item;
    }
};

struct SpawnEffect {
    int field0;
    unsigned int itemCount;
    char items[20];
    float field1C;
};

struct SpawnPlayCall {
    short delta;
    short pad;
    void (*fn)(void*, float);
};

extern "C" {
    extern SpawnIter spawn_items_begin(void*, ...) __asm__("safe_list_effect_item_begin");
    extern SpawnIter spawn_items_end(void*, ...) __asm__("fn_8024918C");
    extern int fn_802269FC(void*, int);
    extern int fn_80234880(void*, unsigned int);
    extern void* find_effect(void*, SpawnName) __asm__("FindEffect__10CEffectSysF11CStringHash");
    extern SpawnedParticle* spawn_particle(SpawnSystem*, const SpawnParams&) __asm__("Spawn__15CParticleSystemFRC14CSpawnParticle");

// 0x8012A6E8 (1784 bytes): CEffect::Spawn — spawn one particle per effect item.
// The first one becomes the root (it takes the caller's parent, matrix and vars);
// the others are parented to it. Returns the root, or 0.
SpawnedParticle* Spawn__7CEffectFP15CParticleSystemfiRC7matrix4P9CParticleUiPC18CSpawnParticleVars(SpawnEffect* self, SpawnSystem* system, float time, int hasMatrix, const SpawnMatrix& matrix, SpawnedParticle* parent, unsigned int count, const SpawnVars* vars) {
    SpawnParams root;
    int index = 0;
    int isFirst = 1;
    SpawnedParticle* result = 0;
    for (SpawnIter it = spawn_items_begin(self->items); it.node != spawn_items_end(self->items).node; it.node = it.node->next) {
        SpawnParams spawn;
        SpawnItem& item = it.node->item;
        if (isFirst) {
            spawn.parent = parent;
            spawn.count = count;
            if (vars != 0) {
                spawn.vars = *vars;
            } else {
                spawn.vars.Clear();
            }
            spawn.SetHasMatrix(1);
            if (hasMatrix) {
                if (item.hasMatrix) {
                    spawn.matrix = MulAffine(matrix, item.matrix);
                } else {
                    spawn.matrix = matrix;
                }
            } else if (item.hasMatrix) {
                spawn.matrix = item.matrix;
            } else {
                spawn.SetHasMatrix(0);
            }
            if (self->itemCount > 1) spawn.SetField60(1);
        } else {
            spawn.parent = result;
            spawn.count = index;
            spawn.vars.field1C = result->fieldBC;
            if (item.hasMatrix) {
                spawn.SetHasMatrix(1);
                spawn.matrix = item.matrix;
            } else {
                spawn.SetHasMatrix(0);
            }
        }
        if (time < 0.0f) {
            spawn.time = system->time;
        } else {
            spawn.time = time;
        }
        spawn.hash = item.hash;
        spawn.def = item.def;
        spawn.system = system;
        spawn.field68 = fn_802269FC((void*)item.hash, 1);
        spawn.SetField8C(0);
        if (spawn.def != 0) {
            spawn.field14 = spawn.def->field1C;
            if (spawn.def->effect == 0) {
                SpawnName name = spawn.def->effectName;
                SpawnName altName = spawn.def->altEffectName;
                if (fn_80234880(spawn.def, 2)) {
                    SpawnEmitDef* def = spawn.def;
                    def->effect = find_effect(system->effects, altName);
                } else {
                    SpawnEmitDef* def = spawn.def;
                    def->effect = find_effect(system->effects, name);
                }
            }
        } else {
            spawn.SetField14(0.0f);
        }
        SpawnedParticle* particle = spawn_particle(system, spawn);
        if (particle == 0) break;
        if (isFirst) {
            result = particle;
            isFirst = 0;
            root = spawn;
        } else {
            index++;
        }
    }
    if (result != 0) {
        SpawnPlayCall* call = (SpawnPlayCall*)(result->vtable + 80);
        call->fn((char*)result + call->delta, root.Time());
        if (result->HasFlag(1)) result->field200 = self->field1C;
    }
    return result;
}
}

extern "C" {
extern void* fn_80249198(void*, void*);
extern void Clear__7CEffectFv(void*);

// 0x8012ADE0 (72 bytes): __ct__7CEffectFv — CEffect ctor: zero self[0], init
// the list at self+8 via fn_80249198 (stack slot at r1+8 passed as the
// allocator ref), then Clear__7CEffectFv(self); returns self.
void* __ct__7CEffectFv(void* self) {
    ((int*)self)[0] = 0;
    char a;
    fn_80249198((char*)self + 8, &a);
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
extern void fn_80236174(void*, int, int);
extern const float lbl_8026F890;
extern const float lbl_8026F894;
extern const float lbl_8026F898;

// 0x8012AEDC (244 bytes): fn_8012AEDC — reset string hash, float fields, and
// four flag bits via fn_80236174.
void fn_8012AEDC(void* self) {
    int* ip = (int*)self;
    float* fp = (float*)self;
    ip[2] = 0;
    {
        XStrMember tmp;
        __as__11CStringHashFRCQ25x_std6string(self, &tmp);
    }
    float f31 = lbl_8026F890;
    float f0 = lbl_8026F894;
    ip[3] = 0;
    ip[4] = 0;
    fp[5] = f31;
    ip[1] = 0;
    fp[7] = f31;
    fp[8] = f31;
    fp[6] = f0;
    ip[46] = 1;
    fn_80236174(self, 1, 0);
    fn_80236174(self, 2, 0);
    ip[15] = 0;
    fp[11] = f31;
    fp[12] = lbl_8026F898;
    fn_80236174(self, 4, 1);
    fp[47] = f31;
    fn_80236174(self, 8, 1);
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
extern float lbl_8026F8C4;
extern float lbl_8026F8C8;

// 0x8012B010 (64 bytes): fn_8012B010 — if self->f[6] <= lbl_8026F8C4, compute
// (g_Game->p9c->f28 * lbl_8026F8C8)^2 and store to self->f[6].
void fn_8012B010(void* self) {
    if (*(float*)((char*)self + 24) <= lbl_8026F8C4) {
        char* p = *(char**)((char*)_g_Game + 156);
        float v = *(float*)(p + 40) * lbl_8026F8C8;
        *(float*)((char*)self + 24) = v * v;
    }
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
        if (x_strcmp__FPCcT0(name, entry[0]) != 0) {
            entry += 2;
        } else {
            return (int)entry[1];
        }
    } while ((const char*)entry <= end);
    return lbl_802A6534[0];
}
}

extern "C" {
extern char _11CEmitSimple_virtual_table[];
extern char _5CEmit_virtual_table[];
extern void safe_list_effect_item_begin(void*, void*, ...);
extern void KillSimpleParticle(void*, void*, void*, void*);
extern void fn_8012BC1C(void*, void*);
extern int fn_8008D96C(int*);
extern void safe_safe_ptr_actor_dtor(void*, int);
extern void fn_8009DC18(void*, int);

struct SimpleParticleHeader {
    unsigned int pad[2];
    unsigned int flags;

    int IsActive() const {
        int active = 1;
        if ((flags & 0x40000000u) == 0) {
            active = 0;
        }
        return active;
    }
};

// 0x8012B0B4 (284 bytes): fn_8012B0B4 — CEmitSimple dtor: kill active
// particles in all chunks, free chunks via fn_8012BC1C, teardown CEmit base.
void fn_8012B0B4(void* self, int flags) {
    char* s = (char*)self;
    *(void**)(s + 452) = _11CEmitSimple_virtual_table;
    char* eff = *(char**)(s + 488);
    if (eff != 0) {
        char* it;
        safe_list_effect_item_begin(&it, *(char**)(eff + 60) + 8);
        void* item = *(void**)(it + 8);
        while (*(char**)(s + 540) != 0) {
            char* chunk = *(char**)(s + 540);
            char* end = chunk + 416;
            char* cur = chunk + 8;
            while (cur != end) {
                if (((SimpleParticleHeader*)cur)->IsActive()) {
                    KillSimpleParticle(self, cur, item, *(void**)(s + 540));
                }
                cur += 68;
            }
            char* head = *(char**)(s + 540);
            *(void**)(s + 540) = *(void**)head;
            fn_8012BC1C(self, head);
            *(int*)(s + 536) = *(int*)(s + 536) - 1;
        }
    }
    *(void**)(s + 452) = _5CEmit_virtual_table;
    void* allocation = (void*)fn_8008D96C((int*)self);
    __dl__19CGameClassAllocatorPv(allocation);
    safe_safe_ptr_actor_dtor(s + 464, 2);
    fn_8009DC18(self, flags);
}
}

extern "C" {
extern void fn_80095534(void*, void*, float);
extern void safe_list_effect_item_begin(void*, void*, ...);

// 0x8012B1D0 (292 bytes): fn_8012B1D0 — update counters, count active
// particles across 6-slot chunks at self+0x21c, and invoke virtual +0x28 on
// child emitters linked via +0x208/+0x1a8.
void fn_8012B1D0(void* self) {
    char* s = (char*)self;
    void* it;
    char* eff = *(char**)(s + 0x1e8);
    safe_list_effect_item_begin(&it, *(char**)(eff + 0x3c) + 8);
    char* item = *(char**)((char*)it + 8);
    fn_80095534(*(void**)(s + 0x44), self, *(float*)(*(char**)(s + 0x48) + 4) - *(float*)(s + 0xc));
    (*(int*)(*(char**)(s + 0x44) + 0xe8))++;
    (*(int*)(*(char**)(s + 0x48) + 0xae0))++;
    (*(int*)(*(char**)(s + 0x1e8) + 0x28))++;
    for (char* chunk = *(char**)(s + 0x21c); chunk != 0; chunk = *(char**)chunk) {
        char* p = chunk + 8;
        char* end = chunk + 0x1a0;
        while (p != end) {
            if (((SimpleParticleHeader*)p)->IsActive()) {
                (*(int*)(item + 0xe8))++;
            }
            p += 0x44;
        }
    }
    for (char* child = *(char**)(s + 0x208); child != 0; child = *(char**)(child + 0x1a8)) {
        char* vt = *(char**)(child + 0x1c4);
        ((void (*)(void*))(*(void**)(vt + 0x2c)))(child + *(short*)(vt + 0x28));
    }
}
}

extern "C" {
extern void Spawn__5CEmitFRC14CSpawnParticle(void*, void*);
extern void safe_list_effect_item_begin(void*, void*, ...);
extern int fn_802269FC(void*, int);
extern float Evaluate__23CParticleFormulaHandlerFPCcPi(const char*, int*);
extern const float lbl_8026F940;
extern const float lbl_8026F944;
extern const float lbl_8026F948;
extern const float lbl_8026F94C;

// 0x8012B2F4 (280 bytes): Spawn__11CEmitSimpleFRC14CSpawnParticle
void Spawn__11CEmitSimpleFRC14CSpawnParticle(void* self, void* spawn) {
    char* s = (char*)self;
    Spawn__5CEmitFRC14CSpawnParticle(self, spawn);
    void* it;
    char* eff = *(char**)(s + 0x1e8);
    safe_list_effect_item_begin(&it, *(char**)(eff + 0x3c) + 8);
    char* item = *(char**)((char*)it + 8);
    fn_80236174(*(void**)(s + 0x1e8), 0x40, 1);
    *(int*)(s + 0x218) = 0;
    *(int*)(s + 0x21c) = 0;
    if (fn_802269FC(item, 0x40) != 0) {
        *(float*)(s + 0x224) = *(float*)(*(char**)(s + 0x48) + 0x40);
    } else {
        *(float*)(s + 0x224) = lbl_8026F940;
    }
    *(float*)(s + 0x224) *= *(float*)(item + 0x110);
    *(float*)(s + 0x224) *= *(float*)(item + 0x104);
    const char* formula = *(const char**)(item + 0x1fc);
    if (formula[0] == 0) {
        *(float*)(s + 0x228) = lbl_8026F944;
    } else {
        int dummy;
        float val = Evaluate__23CParticleFormulaHandlerFPCcPi(formula, &dummy);
        *(float*)(s + 0x228) = val;
        if (val < lbl_8026F948) {
            *(float*)(s + 0x228) = lbl_8026F948;
        } else if (val > lbl_8026F944) {
            *(float*)(s + 0x228) = lbl_8026F944;
        }
    }
    float f = *(float*)(s + 0x228) * lbl_8026F94C;
    *(volatile float*)(s + 0x220) = *(float*)(s + 0xc);
    *(volatile float*)(s + 0x228) = f;
}
}

extern "C" {
extern int x_rand__Fv();
extern void* fn_800A3898(void*);
extern int fn_800A2130(void*, int, int, int);
extern void* __nw__FUiP23x_std_PlacementNewDummy(unsigned int, void*);
extern void __ct__15CSimpleParticleFv(void*);

// 0x8012B40C (340 bytes): fn_8012B40C — CEmitSimple::FreeRandom: either unlink
// and free a random chunk (when flag != 0) or kill a random active particle.
int fn_8012B40C(void* self, int freeChunk) {
    char* s = (char*)self;
    char* it;
    char* eff = *(char**)(s + 488);
    safe_list_effect_item_begin(&it, *(char**)(eff + 60) + 8);
    void* item = *(void**)(it + 8);
    if (*(void**)(s + 540) != 0) {
        char* cur;
        if (freeChunk != 0) {
            int r = x_rand__Fv() % *(int*)(s + 536);
            char* chunk;
            if (r == 0) {
                chunk = *(char**)(s + 540);
                *(void**)(s + 540) = *(void**)chunk;
            } else {
                cur = *(char**)(s + 540);
                char* prev = 0;
                while (r > 0) {
                    prev = cur;
                    cur = *(char**)cur;
                    r--;
                }
                chunk = cur;
                *(void**)prev = *(void**)chunk;
            }
            fn_8012BC1C(self, chunk);
            *(int*)(s + 536) = *(int*)(s + 536) - 1;
        } else {
            int target = x_rand__Fv() % *(int*)(s + 508);
            cur = *(char**)(s + 540);
            while (cur != 0) {
                char* particle = cur + 8;
                char* end = cur + 416;
                while (particle != end) {
                    if (((SimpleParticleHeader*)particle)->IsActive()) {
                        if (target == 0) {
                            KillSimpleParticle(self, particle, item, cur);
                            return 1;
                        }
                        target--;
                    }
                    particle += 68;
                }
                cur = *(char**)cur;
            }
        }
    }
    return 0;
}
}

extern "C" {
// 0x8012B560 (328 bytes): fn_8012B560 — CEmitSimple::AllocParticle: allocate a
// new 6-slot chunk if full, then return first inactive slot and increment count.
void* fn_8012B560(void* self, int priority) {
    char* s = (char*)self;
    if (*(int*)(s + 508) == *(int*)(s + 536) * 6) {
        char* result;
        char* pool = *(char**)(*(char**)(s + 72) + 17472);
        char* chunk = (char*)fn_800A3898(pool);
        if (chunk == 0) {
            if (priority != 4 && fn_800A2130(*(void**)(s + 72), priority, 1, 1) != 0) {
                fn_800A3898(*(void**)(*(char**)(s + 72) + 17472));
            }
            result = 0;
        } else {
            *(int*)(chunk + 4) = 0;
            char* cur = chunk + 8;
            char* end = chunk + 416;
            while (cur < end) {
                void* p = __nw__FUiP23x_std_PlacementNewDummy(68, cur);
                __ct__15CSimpleParticleFv(p);
                cur += 68;
            }
            result = chunk;
        }
        if (result == 0) {
            return 0;
        }
        *(void**)result = *(void**)(s + 540);
        *(void**)(s + 540) = result;
        *(int*)(s + 536) = *(int*)(s + 536) + 1;
    }
    char* chunk = *(char**)(s + 540);
    int cnt;
    for (; chunk != 0; chunk = *(char**)chunk) {
        cnt = *(int*)(chunk + 4);
        if (cnt != 6) {
            break;
        }
    }
    if (chunk == 0) {
        return 0;
    }
    char* slot = chunk + 8;
    while (((SimpleParticleHeader*)slot)->IsActive()) {
        slot += 68;
    }
    *(int*)(chunk + 4) = *(int*)(chunk + 4) + 1;
    return slot;
}
}

extern "C" {
extern float x_frand__Fff(float, float);
extern int fn_800A3148(void*, int, int);
extern int fn_800A2130(void*, int, int, int);
extern void fn_80249334(void*, void*, void*, float, void*, void*);
extern const float lbl_8026F950;
extern const float lbl_8026F954;

// 0x8012B6A8 (288 bytes): fn_8012B6A8 — probabilistic particle emit check,
// priority budget check, allocate particle via fn_8012B560, and initialize via fn_80249334.
int fn_8012B6A8(void* self, void* a2, void* a3, float dt) {
    char* s = (char*)self;
    void* it[1];
    char* eff = *(char**)(s + 0x1e8);
    safe_list_effect_item_begin(it, *(char**)(eff + 0x3c) + 8);
    char* item = *(char**)((char*)it[0] + 8);
    if (*(float*)(*(char**)(s + 0x1e8) + 0x30) > lbl_8026F950) {
        if (x_frand__Fff(lbl_8026F950, lbl_8026F954) > *(float*)(*(char**)(s + 0x1e8) + 0x30)) {
            return 1;
        }
    }
    if (fn_800A3148(*(void**)(s + 0x48), *(int*)(item + 8), 1) != 0) {
        return 1;
    }
    char* mgr = *(char**)(s + 0x48);
    if (*(int*)(mgr + 0x20) + *(int*)(mgr + 0x28) >= *(int*)(mgr + 0x14)) {
        int prio = *(int*)(item + 8);
        if (prio != 4) {
            if (fn_800A2130(mgr, prio, 0, 1) == 0) {
                return 1;
            }
        }
    }
    void* p = fn_8012B560(self, *(int*)(item + 8));
    if (p == 0) {
        return 0;
    }
    fn_80249334(self, p, item, dt, a2, a3);
    return 1;
}
}

extern "C" {
extern void fn_80087348(void*, float);
extern int fn_802269FC(void*, int);
extern void KillSimpleParticle(void*, void*, void*, void*);
extern void fn_80249F18(void*, void*, void*, float, void*);
extern void fn_800A5874(void*, int);
extern void fn_800A4184(void*, void*);

// 0x8012B7C8 (404 bytes): fn_8012B7C8 — CEmitSimple::Update(float time).
void fn_8012B7C8(void* self, float time) {
    char* s = (char*)self;
    char* it[1];
    char* eff = *(char**)(s + 0x1E8);
    safe_list_effect_item_begin(it, *(char**)(eff + 0x3C) + 8);
    char* item = *(char**)(it[0] + 8);
    fn_80087348(self, time);
    char* first = *(char**)(s + 0x21C);
    if (first != 0) {
        char* chunk = first;
        char* prev = 0;
        char* toFree = 0;
        do {
            char* cur = chunk + 8;
            char* end = chunk + 0x1A0;
            while (cur != end) {
                if (((SimpleParticleHeader*)cur)->IsActive()) {
                    if (fn_802269FC(item, 4) != 0 && (time - *(float*)(cur + 0xC)) > *(float*)(item + 0x7C)) {
                        KillSimpleParticle(self, cur, item, chunk);
                    } else {
                        fn_80249F18(self, cur, item, time, chunk);
                    }
                }
                cur += 0x44;
            }
            if (*(int*)(chunk + 4) == 0) {
                toFree = chunk;
            } else {
                prev = chunk;
            }
            chunk = *(char**)chunk;
            if (toFree != 0) {
                if (prev != 0) {
                    *(char**)prev = chunk;
                } else {
                    *(char**)(s + 0x21C) = chunk;
                }
                char* p = toFree + 8;
                char* pend = toFree + 0x1A0;
                while (p < pend) {
                    fn_800A5874(p, 2);
                    p += 0x44;
                }
                fn_800A4184(*(void**)(*(char**)(s + 0x48) + 0x4440), toFree);
                toFree = 0;
                *(int*)(s + 0x218) = *(int*)(s + 0x218) - 1;
            }
        } while (chunk != 0);
        *(float*)(s + 0x220) = time;
    }
}
}

extern "C" {
extern void fn_8009D4D0(void*);
extern void safe_attach_entry(void*, int, int);

struct SimpleRenderEntry {
    char pad[108];
    void* emitter;
    unsigned int flags;
    int value;
};

struct SimpleRenderEntries {
    int pad;
    SimpleRenderEntry* begin;
    SimpleRenderEntry* end;
    SimpleRenderEntry& At(int i) { return begin[i]; }
};

struct SimpleRenderIndices {
    int pad[36];
    int* data;
    int& At(int i) { return data[i]; }
};

// 0x8012B95C (328 bytes): CEmitSimple::Render — attach emitter entry to
// CRenderParticleTable if visible and non-empty. Retail :: name via safe-name
// wrapper + sym_fixups rename.
void safe_cemit_simple_render(void* self) {
    char* s = (char*)self;
    char* it;
    char* eff = *(char**)(s + 488);
    safe_list_effect_item_begin(&it, *(char**)(eff + 60) + 8);
    char* item = *(char**)(it + 8);
    char* table = *(char**)(*(char**)(s + 72) + 112);
    fn_8009D4D0(self);
    int hidden = 1;
    if ((*(unsigned int*)(s + 8) & 0x00010000u) == 0) {
        hidden = 0;
    }
    if (!hidden && *(void**)(s + 540) != 0 && *(int*)(s + 508) != 0) {
        SimpleRenderEntries* vec = (SimpleRenderEntries*)(table + 4);
        unsigned int cap = vec->end - vec->begin;
        if ((unsigned int)(*(int*)table + 2) < cap) {
            vec->At(*(int*)table).flags = 8;
            int idx = (*(int*)table)++;
            SimpleRenderEntry& entry = vec->At(idx);
            entry.flags |= *(unsigned int*)(item + 368);
            char* it2;
            char* eff2 = *(char**)(s + 488);
            safe_list_effect_item_begin(&it2, *(char**)(eff2 + 60) + 8);
            char* item2 = *(char**)(it2 + 8);
            char* mgr = *(char**)(*(char**)(s + 72) + 108);
            *(int*)(item2 + 444) = ((SimpleRenderIndices*)mgr)->At(*(int*)(item2 + 592));
            safe_attach_entry(table, idx, *(int*)(item + 592));
            entry.emitter = self;
        }
    }
}
}

extern "C" {
extern void __ct__5CEmitFv(void*);
extern char _11CEmitSimple_virtual_table[];

// 0x8012BAA4 (84 bytes): __ct__11CEmitSimpleFv — base ctor, install the
// vtable at +452, zero +536/+540, set bit 1 at +8; return self.
void* __ct__11CEmitSimpleFv(void* self) {
    __ct__5CEmitFv(self);
    *(void**)((char*)self + 452) = _11CEmitSimple_virtual_table;
    *(int*)((char*)self + 540) = 0;
    *(int*)((char*)self + 536) = 0;
    *(int*)((char*)self + 8) |= 2;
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
// 0x8012BB34 (232 bytes): fn_8012BB34 — count active particles (bit 0x40000000
// in 68-byte slots of 416-byte chunks at +540), add to *outCount, recurse over
// child emitters at +520 via virtual call (+452 -> +64/+68).
void fn_8012BB34(void* self, int* outCount, void* a3, void* a4, int* outEmitters) {
    (*outEmitters)++;
    int count = 0;
    char* chunk = *(char**)((char*)self + 540);
    while (chunk != 0) {
        char* cur = chunk + 8;
        char* end = cur + 6 * 68;
        while (cur != end) {
            if (((SimpleParticleHeader*)cur)->IsActive()) {
                count++;
            }
            cur += 68;
        }
        chunk = *(char**)chunk;
    }
    *outCount += count;
    char* child = *(char**)((char*)self + 520);
    while (child != 0) {
        char* vt = *(char**)(child + 452);
        short d = *(short*)(vt + 64);
        void (*fn)(void*, int*, void*, void*, int*) =
            *(void (**)(void*, int*, void*, void*, int*))(vt + 68);
        fn(child + d, outCount, a3, a4, outEmitters);
        child = *(char**)(child + 424);
    }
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
extern void safe_list_effect_item_begin(void*, void*, ...);
extern void fn_801F84D4(void*, void*);
extern void fn_8024A4C4(void*, void*, void*);
extern void fn_801F84D8();

// 0x8012BC80 (168 bytes): fn_8012BC80 — render particle chunks at self[540]:
// begin effect item list, call fn_801F84D4, iterate 68-byte items in each
// 416-byte chunk via fn_8024A4C4, finish with fn_801F84D8.
void fn_8012BC80(void* self) {
    char* it;
    char* p = *(char**)((char*)self + 488);
    safe_list_effect_item_begin(&it, *(char**)(p + 60) + 8);
    char* item = *(char**)(it + 8);
    if (*(void**)((char*)self + 540) != 0) {
        fn_801F84D4(*(void**)(item + 368), *(void**)(item + 444));
        char* chunk = *(char**)((char*)self + 540);
        while (chunk != 0) {
            char* cur = chunk + 8;
            char* end = chunk + 416;
            while (cur != end) {
                fn_8024A4C4(self, cur, item);
                cur += 68;
            }
            chunk = *(char**)chunk;
        }
        fn_801F84D8();
    }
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
extern const float lbl_8026FCA8;
extern void link__t8safe_ptr1Z6CActorP6CActor(void*, int);

// 0x8012BD70 (124 bytes): Clear__14CSpawnParticleFf — zero the word fields
// in retail store order, set the two floats, set two flag words to 1,
// link the safe_ptr at +116, then zero +136/+132.
void Clear__14CSpawnParticleFf(void* self, float a) {
    char* s = (char*)self;
    *(int*)s = 0;
    *(int*)(s + 4) = 0;
    *(int*)(s + 8) = 0;
    *(int*)(s + 12) = 0;
    *(int*)(s + 24) = 0;
    *(int*)(s + 28) = 0;
    *(int*)(s + 96) = 0;
    *(int*)(s + 100) = 0;
    *(float*)(s + 16) = a;
    *(float*)(s + 20) = lbl_8026FCA8;
    *(int*)(s + 104) = 1;
    *(int*)(s + 140) = 1;
    link__t8safe_ptr1Z6CActorP6CActor(s + 116, 0);
    *(int*)(s + 132) = 0;
    *(int*)(s + 136) = 0;
}
}

extern "C" {
static inline int list_iter_neq(void* a, void* b) {
    return a != b;
}

extern char lbl_802B1648[];
extern void fn_8012C2C8(void*);
extern void __builtin_vec_delete(void*);
extern void fn_8024AD00(void*, int);
extern void fn_8023B580(void*, int);
extern void fn_8024ADA8(void*, void*, ...);
extern void fn_8024ADB8(void*, void*, ...);
extern void fn_8023B660(void*);
extern int lbl_802AA8E0[];

// 0x8012BDEC (244 bytes): fn_8012BDEC — CDefraggingMemoryManager dtor.
void fn_8012BDEC(void* self, int flags) {
    *(void**)((char*)self + 20) = lbl_802B1648;
    fn_8012C2C8(self);
    void* it;
    void* end;
    fn_8024ADA8(&it, (char*)self + 24);
    while (fn_8024ADB8(&end, (char*)self + 24), list_iter_neq(it, end)) {
        __builtin_delete(*(void**)((char*)it + 8));
        it = *(void**)it;
    }
    if (*(void**)((char*)self + 44) != 0) {
        __builtin_vec_delete(*(void**)((char*)self + 44));
    }
    *(int*)((char*)self + 52) = 0;
    *(int*)((char*)self + 56) = 0;
    *(void**)((char*)self + 44) = 0;
    fn_8024AD00((char*)self + 24, 2);
    *(void**)((char*)self + 20) = lbl_802AA8E0;
    fn_8023B660(self);
    fn_8023B580(self, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}

extern "C" {
struct DefragIter;
extern void safe_find_best_fit_var(void*, void*, unsigned int, ...) __asm__("safe_find_best_fit");
extern void fn_8012C0B4_val(void*, void*, DefragIter, unsigned int, void*, void*, ...) __asm__("fn_8012C0B4");
extern void* fn_8012CC28_val(void*, DefragIter) __asm__("fn_8012CC28");
extern void ignore_arena_count__FRCUi(const unsigned int*);
extern void fn_8024ADB8(void*, void*, ...);

// 0x8012BEE0 (468 bytes): fn_8012BEE0 — CDefraggingMemoryManager::Allocate:
// free/defrag until FindBestFit succeeds, split block via fn_8012C0B4, add to +60.
void* fn_8012BEE0(void* self, unsigned int size, void* a3, void* a4) {
    char* s = (char*)self;
    void* it;
    unsigned int used1;
    void* found1;
    void* end1;
    int defragRes;
    void* found2;
    void* end2;
    unsigned int used2;
    void* split;
    typedef void (*DefragCb)(void*, void*, unsigned int);
    fn_8024ADB8(&it, s + 24);
    if (*(int*)(s + 0x40) != 0) {
        for (;;) {
            unsigned int total = *(unsigned int*)(s + 0x30);
            unsigned int used = *(unsigned int*)(s + 0x3c);
            if (total - used >= size) {
                break;
            }
            used1 = used;
            (*(DefragCb*)(s + 0x34))(self, *(void**)(s + 0x38),
                                     size - (*(unsigned int*)(s + 0x30) - *(unsigned int*)(s + 0x3c)));
            ignore_arena_count__FRCUi(&used1);
        }
        for (;;) {
            safe_find_best_fit_var(&found1, self, size);
            it = found1;
            fn_8024ADB8(&end1, s + 24);
            if (it == end1) {
                char* vt = *(char**)(s + 0x14);
                defragRes = ((int (*)(void*))(*(void**)(vt + 0x24)))(s + *(short*)(vt + 0x20));
                UNREF__FRCi(&defragRes);
                continue;
            }
            break;
        }
    } else {
        for (;;) {
            safe_find_best_fit_var(&found2, self, size);
            it = found2;
            fn_8024ADB8(&end2, s + 24);
            if (it == end2) {
                used2 = *(unsigned int*)(s + 0x3c);
                ignore_arena_count__FRCUi(&used2);
                DefragCb cb = *(DefragCb*)(s + 0x34);
                cb(self, *(void**)(s + 0x38), size);
                continue;
            }
            break;
        }
    }
    struct DefragIterLocal {
        void* node;
    };
    DefragIterLocal itCopy;
    itCopy.node = *(void* volatile*)&it;
    ((void (*)(void*, void*, DefragIterLocal, unsigned int, void*, void*, ...))fn_8012C0B4_val)(
        &split, self, itCopy, size, a3, a4);
    *(unsigned int*)(s + 0x3c) += size;
    DefragIterLocal spCopy;
    spCopy.node = split;
    return ((void* (*)(void*, DefragIterLocal))fn_8012CC28_val)(self, spCopy);
}
}

extern "C" {
struct DefragIter {
    void* node;
};

struct DefragBlockInfo {
    unsigned int size;
    void* ptr;
    void* fn;
    void* user1;
    void* user2;
    int inUse;
    DefragBlockInfo(unsigned int sz, void* p, void* f = 0, void* u1 = 0, void* u2 = 0, int iu = 0)
        : size(sz), ptr(p), fn(f), user1(u1), user2(u2), inUse(iu) {}
    DefragBlockInfo(void* p, void* f, void* u1, void* u2, int iu)
        : ptr(p), fn(f), user1(u1), user2(u2), inUse(iu) {}
    static inline void* operator new(unsigned int sz) {
        return __nw__FUi(sz);
    }
};

extern int x_memcpy__FPvPCvi(void*, const void*, int);
extern DefragIter fn_8024ADC4_sret(void*, DefragIter, void*, ...) __asm__("fn_8024ADC4");
extern void fn_8024ACFC(void*);

static inline DefragIter defrag_list_insert(void* list, DefragIter pos, DefragBlockInfo* const& val) {
    return fn_8024ADC4_sret(list, pos, (void*)&val);
}

// 0x8012C0B4 (364 bytes): fn_8012C0B4 — allocate/split free block in defragging
// memory manager list at self+24.
void* fn_8012C0B4(void* out, void* self, void** iterPtr, unsigned int size, void* user1, void* user2) {
    void* node = *iterPtr;
    DefragBlockInfo* blk = *(DefragBlockInfo**)((char*)node + 8);
    if (size == blk->size) {
        *blk = DefragBlockInfo(size, blk->ptr, (void*)x_memcpy__FPvPCvi, user1, user2, 1);
        *(void**)out = node;
    } else {
        void* nextNode = *(void**)node;
        DefragBlockInfo* newBlk = new DefragBlockInfo((char*)blk->ptr + (blk->size - size), (void*)x_memcpy__FPvPCvi, user1, user2, 1);
        DefragIter insertPos;
        insertPos.node = nextNode;
        DefragIter inserted = fn_8024ADC4_sret((char*)self + 24, insertPos, (newBlk->size = size, &newBlk));
        *blk = DefragBlockInfo(blk->size - size, blk->ptr, 0, 0, 0, 0);
        fn_8024ACFC(blk);
        *(void**)out = inserted.node;
    }
    return out;
}
}

extern "C" {
extern void fn_8024AEEC(void*, void*, ...);
extern void fn_8024AEFC(void*, void*, ...);
extern void fn_8024ACFC(void*);

// 0x8012C220 (168 bytes): fn_8012C220 — iterate list at self+24; for each
// item whose +20 word is 0, call fn_8024ACFC(item).
void fn_8012C220(void* self) {
    char* list = (char*)self + 24;
    void* tmp;
    void* it;
    void* end;
    fn_8024AEEC(&tmp, list);
    fn_8024AEEC(&it, list);
    while (fn_8024AEFC(&end, (char*)self + 24), list_iter_neq(it, end)) {
        char* item = *(char**)((char*)it + 8);
        if (*(int*)(item + 20) == 0) {
            fn_8024ACFC(item);
        }
        it = *(void**)it;
    }
}
}

extern "C" {
extern void x_printf__FPCce(const char*, ...);
extern const char lbl_8026FCF8[];
extern const char lbl_8026FD14[];
extern const char lbl_8026FD38[];
extern const char lbl_8026FD70[];
extern const char lbl_8026FD78[];
extern const char lbl_8026FD80[];
extern const char lbl_8026FD88[];

struct DefragUsage {
    char pad[48];
    unsigned int total;
    void* callback;
    void* userData;
    unsigned int used;
};

// printf returns int. A void declaration changes the argument schedule.
extern int print_defrag_usage(const char*, ...) __asm__("x_printf__FPCce");

// 0x8012C2C8 (372 bytes): fn_8012C2C8 — dump defragging memory manager stats
// and block list via x_printf.
void fn_8012C2C8(void* self) {
    fn_8012C220(self);
    x_printf__FPCce(lbl_8026FCF8);
    DefragUsage* usage = (DefragUsage*)self;
    print_defrag_usage(lbl_8026FD14, usage->total - usage->used, usage->total,
                       (1.0f - (float)(usage->total - usage->used) / (float)usage->total) * 100.0f);
    void* it;
    void* end;
    fn_8024AEEC(&it, (char*)self + 24);
    while (fn_8024AEFC(&end, (char*)self + 24), list_iter_neq(it, end)) {
        DefragBlockInfo* blk = *(DefragBlockInfo**)((char*)it + 8);
        const char* status = blk->inUse ? lbl_8026FD70 : lbl_8026FD78;
        DefragBlockInfo* blk2 = *(DefragBlockInfo**)((char*)it + 8);
        x_printf__FPCce(lbl_8026FD38, status, blk2->ptr, blk2->size, blk2->fn, blk2->user2,
                        blk2->user1 ? (const char*)blk2->user1 : lbl_8026FD80);
        it = *(void**)it;
    }
    x_printf__FPCce(lbl_8026FD88);
}
}

extern "C" {
extern void fn_8024ADB8(void*, void*, ...);
extern void fn_8024ADA8(void*, void*, ...);
extern void fn_8024AE60(void*, void*, void*, ...);
extern void fn_8012C6D0_var(void*, void*, void*, ...) __asm__("fn_8012C6D0");
extern void __builtin_delete(void*);

struct DefragBlock8012C43C {
    unsigned int size;
    unsigned int addr;
    void (*moveCb)(unsigned int, unsigned int, unsigned int);
    int f0C;
    int f10;
    int used;
    inline DefragBlock8012C43C(unsigned int s, unsigned int a)
        : size(s), addr(a), moveCb(0), f0C(0), f10(0), used(0) {}
};

// 0x8012C43C (660 bytes): fn_8012C43C — compact/defragment two free blocks.
int fn_8012C43C(void* self) {
    char* list = (char*)self + 0x18;
    void* itFirst;
    void* itSecond;
    void* itCur;
    fn_8024ADB8(&itFirst, list);
    fn_8024ADB8(&itSecond, list);
    fn_8024ADB8(&itCur, list);

    for (;;) {
        void* itBeg;
        fn_8024ADA8(&itBeg, list);
        if (!list_iter_neq(itCur, itBeg)) {
            break;
        }
        itCur = *(void**)((char*)itCur + 4);
        DefragBlock8012C43C* blk = *(DefragBlock8012C43C**)((char*)itCur + 8);
        if (blk->used == 0) {
            itFirst = itCur;
            break;
        }
    }

    void* itCur2 = itFirst;
    for (;;) {
        void* itBeg2;
        fn_8024ADA8(&itBeg2, list);
        if (!list_iter_neq(itCur2, itBeg2)) {
            break;
        }
        itCur2 = *(void**)((char*)itCur2 + 4);
        DefragBlock8012C43C* blk = *(DefragBlock8012C43C**)((char*)itCur2 + 8);
        if (blk->used == 0) {
            itSecond = itCur2;
            break;
        }
    }

    int done = 0;
    void* itCheckBeg;
    fn_8024ADA8(&itCheckBeg, list);
    if (itFirst == itCheckBeg) {
        done = 1;
    } else {
        void* itCheckEnd1;
        fn_8024ADB8(&itCheckEnd1, list);
        if (itFirst == itCheckEnd1) {
            done = 1;
        } else {
            void* itCheckEnd2;
            fn_8024ADB8(&itCheckEnd2, list);
            if (itSecond == itCheckEnd2) {
                done = 1;
            }
        }
    }
    if (done) {
        return 0;
    }

    DefragBlock8012C43C* bFirst = *(DefragBlock8012C43C**)((char*)itFirst + 8);
    DefragBlock8012C43C* bSecond = *(DefragBlock8012C43C**)((char*)itSecond + 8);
    unsigned int delta = bFirst->size;
    *bSecond = DefragBlock8012C43C(delta + bSecond->size, bSecond->addr);

    void* walk = *(void**)((char*)itFirst + 4);
    while (walk != itSecond) {
        DefragBlock8012C43C* ub = *(DefragBlock8012C43C**)((char*)walk + 8);
        unsigned int newAddr = ub->addr + delta;
        ub->moveCb(newAddr, ub->addr, ub->size);
        (*(DefragBlock8012C43C**)((char*)walk + 8))->addr = newAddr;
        walk = *(void**)((char*)walk + 4);
    }

    __builtin_delete(*(void**)((char*)itFirst + 8));
    void* tmpErase;
    void* eraseArg = itFirst;
    fn_8024AE60(&tmpErase, list, &eraseArg);
    void* tmpMerge;
    eraseArg = itSecond;
    fn_8012C6D0_var(&tmpMerge, self, &eraseArg);
    return 1;
}
}

// Pointer member with its own constructor: retail stores it directly to the
// temporary's stack slot instead of through the constructor's this pointer.
struct DefragPtr {
    void* p;
    DefragPtr(void* ptr) : p(ptr) {}
};

struct DefragFreeBlock {
    unsigned int size;
    DefragPtr ptr;
    void* fn;
    void* user1;
    void* user2;
    int inUse;

    DefragFreeBlock(unsigned int sz, void* p) : size(sz), ptr(p), fn(0), user1(0), user2(0), inUse(0) {}
    // By value: retail builds the block on the stack, then copies it in.
    void Set(DefragFreeBlock other) { *this = other; }
};

extern "C" {
extern void fn_8024AE60_val(void*, void*, DefragIter, ...) __asm__("fn_8024AE60");

// 0x8012C6D0 (500 bytes): fn_8012C6D0 — coalesce free block at *iterPtr with
// adjacent free prev/next blocks in list at self+24.
void* fn_8012C6D0(void* out, void* self, void** iterPtr) {
    void* cur = *iterPtr;
    char* list = (char*)self + 24;
    fn_8024ACFC(*(void**)((char*)cur + 8));
    void* begin;
    fn_8024ADA8(&begin, list);
    if (list_iter_neq(cur, begin)) {
        void* prev = *(void**)((char*)cur + 4);
        DefragBlockInfo* prevBlk = *(DefragBlockInfo**)((char*)prev + 8);
        if (prevBlk->inUse == 0) {
            DefragBlockInfo* curBlk = *(DefragBlockInfo**)((char*)cur + 8);
            ((DefragFreeBlock*)prevBlk)->Set(DefragFreeBlock(prevBlk->size + curBlk->size, prevBlk->ptr));
            __builtin_delete(*(void**)((char*)cur + 8));
            DefragIter eraseIt;
            eraseIt.node = cur;
            void* eraseOut;
            fn_8024AE60_val(&eraseOut, list, eraseIt);
            cur = prev;
            fn_8024ACFC(*(void**)((char*)cur + 8));
        }
    }
    void* next = *(void**)cur;
    int canMergeNext = 0;
    void* end;
    fn_8024ADB8(&end, (char*)self + 24);
    if (list_iter_neq(next, end) && (*(DefragBlockInfo**)((char*)next + 8))->inUse == 0) {
        canMergeNext = 1;
    }
    if (canMergeNext) {
        DefragBlockInfo* curBlk = *(DefragBlockInfo**)((char*)cur + 8);
        DefragBlockInfo* nextBlk = *(DefragBlockInfo**)((char*)next + 8);
        ((DefragFreeBlock*)curBlk)->Set(DefragFreeBlock(curBlk->size + nextBlk->size, curBlk->ptr));
        __builtin_delete(*(void**)((char*)next + 8));
        DefragIter eraseIt;
        eraseIt.node = next;
        void* eraseOut2;
        fn_8024AE60_val(&eraseOut2, (char*)self + 24, eraseIt);
        fn_8024ACFC(*(void**)((char*)cur + 8));
    }
    *(void**)out = cur;
    return out;
}
}

extern "C" {
extern int lbl_802AA8E0[];
extern void fn_8023B628(void*, void*);
extern void fn_8023B660(void*);
extern void fn_8024AF08(void*, void*);
extern void fn_8024AF40(void*, void*);
extern void* __nwa_1arg(unsigned int) __asm__("__nwa__FUiPCci");
extern DefragIter fn_8024ADA8_sret(void*, ...) __asm__("fn_8024ADA8");
extern DefragIter fn_8012C6D0_sret(void*, DefragIter, ...) __asm__("fn_8012C6D0");
extern void fn_8012C6D0_var(void*, void*, void*, ...) __asm__("fn_8012C6D0");

// 0x8012C8C4 (252 bytes): __ct__24CDefraggingMemoryManagerFUiPFR14CMemoryManagerPvUi_vPvb
void* __ct__24CDefraggingMemoryManagerFUiPFR14CMemoryManagerPvUi_vPvb(
    void* self, unsigned int size, void* cb, void* userData, int flag) {
    void* it;
    char s1;
    char s2;
    void* pnode;
    void* out;
    *(void**)((char*)self + 20) = lbl_802AA8E0;
    fn_8023B628(self, &s1);
    char* list = (char*)self + 24;
    fn_8023B660(self);
    *(void**)((char*)self + 20) = lbl_802B1648;
    fn_8024AF08(list, &s2);
    void* pool = __nwa_1arg(size);
    *(void**)((char*)self + 44) = pool;
    *(unsigned int*)((char*)self + 48) = size;
    *(void**)((char*)self + 52) = cb;
    *(void**)((char*)self + 56) = userData;
    *(int*)((char*)self + 64) = flag;
    *(int*)((char*)self + 60) = 0;
    DefragBlockInfo* node = new DefragBlockInfo(*(unsigned int*)((char*)self + 48), *(void**)((char*)self + 44), 0, 0, 0, 0);
    pnode = node;
    fn_8024AF40(list, &pnode);
    fn_8024ADA8(&it, list);
    fn_8012C6D0_var(&out, self, &it);
    return self;
}
}

extern "C" {
extern void* fn_8012CA80(void*, void*);
extern DefragIter fn_8012CA90_sret(void*, void*, ...) __asm__("fn_8012CA90");
extern DefragIter fn_8012C6D0_sret(void*, DefragIter, ...) __asm__("fn_8012C6D0");
extern void fn_8012C6D0_var(void*, void*, void*, ...) __asm__("fn_8012C6D0");

// 0x8012C9C0 (192 bytes): fn_8012C9C0 — free a block in defragging memory
// manager, subtract its size from self+60, zero its fields, and coalesce.
void fn_8012C9C0(void* self, void* handle) {
    DefragBlockInfo* blk = (DefragBlockInfo*)fn_8012CA80(self, handle);
    *(unsigned int*)((char*)self + 60) -= blk->size;
    *blk = DefragBlockInfo(blk->size, blk->ptr, 0, 0, 0, 0);
    fn_8012C6D0_sret(self, fn_8012CA90_sret(self, handle));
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
extern void fn_8024ADA8(void*, void*, ...);
extern void fn_8024ADB8(void*, void*, ...);

// 0x8012CA90 (180 bytes): fn_8012CA90 — find node in list at arg2+24 whose +8
// word equals key; store found iterator (or end) into *out and return out.
void* fn_8012CA90(void* out, void* self, void* key) {
    void* it;
    void* end;
    void* end2;
    fn_8024ADA8(&it, (char*)self + 24);
    while (fn_8024ADB8(&end, (char*)self + 24), list_iter_neq(it, end)) {
        if (*(void**)((char*)it + 8) == key) {
            *(void**)out = it;
            goto done;
        }
        it = *(void**)it;
    }
    fn_8024ADB8(&end2, (char*)self + 24);
    *(void**)out = end2;
done:
    return out;
}
}

extern "C" {
// 0x8012CB44 (228 bytes): CDefraggingMemoryManager::FindBestFit — scan free
// list at self+24 for smallest free block with size >= reqSize. Retail :: name
// via safe-name wrapper + sym_fixups rename.
void* safe_find_best_fit(void* out, void* self, unsigned int reqSize) {
    char* list = (char*)self + 24;
    void* best;
    void* it;
    void* end;
    fn_8024ADB8(&best, list);
    unsigned int bestSize = 1000000000u;
    fn_8024ADA8(&it, list);
    while (fn_8024ADB8(&end, (char*)self + 24), list_iter_neq(it, end)) {
        char* blk = *(char**)((char*)it + 8);
        if (*(int*)(blk + 20) == 0) {
            fn_8024ACFC(blk);
            unsigned int sz = **(unsigned int**)((char*)it + 8);
            if (sz >= reqSize && bestSize > sz) {
                best = it;
                bestSize = sz;
            }
        }
        it = *(void**)it;
    }
    *(void**)out = best;
    return out;
}
}

extern "C" {
// 0x8012CC28 (12 bytes): fn_8012CC28 — lwz r9, 0(r4); lwz r3, 0x8(r9)
void* fn_8012CC28(void* first, void* second) {
    void* node = *(void**)second;
    return *(void**)((char*)node + 8);
}
}

extern "C" {
extern void fn_8012CF3C(void*);
extern int lbl_802B1688[];

// 0x8012CC34 (244 bytes): fn_8012CC34 — identical to fn_8012BDEC with
// vtable lbl_802B1688 and fn_8012CF3C.
void fn_8012CC34(void* self, int flags) {
    *(void**)((char*)self + 20) = lbl_802B1688;
    fn_8012CF3C(self);
    void* it;
    void* end;
    fn_8024ADA8(&it, (char*)self + 24);
    while (fn_8024ADB8(&end, (char*)self + 24), list_iter_neq(it, end)) {
        __builtin_delete(*(void**)((char*)it + 8));
        it = *(void**)it;
    }
    if (*(void**)((char*)self + 44) != 0) {
        __builtin_vec_delete(*(void**)((char*)self + 44));
    }
    *(int*)((char*)self + 52) = 0;
    *(int*)((char*)self + 56) = 0;
    *(void**)((char*)self + 44) = 0;
    fn_8024AD00((char*)self + 24, 2);
    *(void**)((char*)self + 20) = lbl_802AA8E0;
    fn_8023B660(self);
    fn_8023B580(self, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}

extern "C" {
// 0x8012CD28 (364 bytes): fn_8012CD28 — identical to fn_8012C0B4.
void* fn_8012CD28(void* out, void* self, void** iterPtr, unsigned int size, void* user1, void* user2) {
    void* node = *iterPtr;
    DefragBlockInfo* blk = *(DefragBlockInfo**)((char*)node + 8);
    if (size == blk->size) {
        *blk = DefragBlockInfo(size, blk->ptr, (void*)x_memcpy__FPvPCvi, user1, user2, 1);
        *(void**)out = node;
    } else {
        void* nextNode = *(void**)node;
        DefragBlockInfo* newBlk = new DefragBlockInfo((char*)blk->ptr + (blk->size - size), (void*)x_memcpy__FPvPCvi, user1, user2, 1);
        DefragIter insertPos;
        insertPos.node = nextNode;
        DefragIter inserted = fn_8024ADC4_sret((char*)self + 24, insertPos, (newBlk->size = size, &newBlk));
        *blk = DefragBlockInfo(blk->size - size, blk->ptr, 0, 0, 0, 0);
        fn_8024ACFC(blk);
        *(void**)out = inserted.node;
    }
    return out;
}
}

extern "C" {
// 0x8012CE94 (168 bytes): fn_8012CE94 — identical to fn_8012C220.
void fn_8012CE94(void* self) {
    char* list = (char*)self + 24;
    void* tmp;
    void* it;
    void* end;
    fn_8024AEEC(&tmp, list);
    fn_8024AEEC(&it, list);
    while (fn_8024AEFC(&end, (char*)self + 24), list_iter_neq(it, end)) {
        char* item = *(char**)((char*)it + 8);
        if (*(int*)(item + 20) == 0) {
            fn_8024ACFC(item);
        }
        it = *(void**)it;
    }
}
}

extern "C" {
extern const char lbl_8026FE5C[];
extern const char lbl_8026FE78[];
extern const char lbl_8026FE9C[];
extern const char lbl_8026FED4[];
extern const char lbl_8026FEDC[];
extern const char lbl_8026FEE4[];
extern const char lbl_8026FEEC[];

// 0x8012CF3C (372 bytes): fn_8012CF3C — identical to fn_8012C2C8.
void fn_8012CF3C(void* self) {
    fn_8012CE94(self);
    x_printf__FPCce(lbl_8026FE5C);
    DefragUsage* usage = (DefragUsage*)self;
    print_defrag_usage(lbl_8026FE78, usage->total - usage->used, usage->total,
                       (1.0f - (float)(usage->total - usage->used) / (float)usage->total) * 100.0f);
    void* it;
    void* end;
    fn_8024AEEC(&it, (char*)self + 24);
    while (fn_8024AEFC(&end, (char*)self + 24), list_iter_neq(it, end)) {
        DefragBlockInfo* blk = *(DefragBlockInfo**)((char*)it + 8);
        const char* status = blk->inUse ? lbl_8026FED4 : lbl_8026FEDC;
        DefragBlockInfo* blk2 = *(DefragBlockInfo**)((char*)it + 8);
        x_printf__FPCce(lbl_8026FE9C, status, blk2->ptr, blk2->size, blk2->fn, blk2->user2,
                        blk2->user1 ? (const char*)blk2->user1 : lbl_8026FEE4);
        it = *(void**)it;
    }
    x_printf__FPCce(lbl_8026FEEC);
}
}

extern "C" {
// 0x8012D0B0 (500 bytes): fn_8012D0B0 — identical to fn_8012C6D0.
void* fn_8012D0B0(void* out, void* self, void** iterPtr) {
    void* cur = *iterPtr;
    char* list = (char*)self + 24;
    fn_8024ACFC(*(void**)((char*)cur + 8));
    void* begin;
    fn_8024ADA8(&begin, list);
    if (list_iter_neq(cur, begin)) {
        void* prev = *(void**)((char*)cur + 4);
        DefragBlockInfo* prevBlk = *(DefragBlockInfo**)((char*)prev + 8);
        if (prevBlk->inUse == 0) {
            DefragBlockInfo* curBlk = *(DefragBlockInfo**)((char*)cur + 8);
            ((DefragFreeBlock*)prevBlk)->Set(DefragFreeBlock(prevBlk->size + curBlk->size, prevBlk->ptr));
            __builtin_delete(*(void**)((char*)cur + 8));
            DefragIter eraseIt;
            eraseIt.node = cur;
            void* eraseOut;
            fn_8024AE60_val(&eraseOut, list, eraseIt);
            cur = prev;
            fn_8024ACFC(*(void**)((char*)cur + 8));
        }
    }
    void* next = *(void**)cur;
    int canMergeNext = 0;
    void* end;
    fn_8024ADB8(&end, (char*)self + 24);
    if (list_iter_neq(next, end) && (*(DefragBlockInfo**)((char*)next + 8))->inUse == 0) {
        canMergeNext = 1;
    }
    if (canMergeNext) {
        DefragBlockInfo* curBlk = *(DefragBlockInfo**)((char*)cur + 8);
        DefragBlockInfo* nextBlk = *(DefragBlockInfo**)((char*)next + 8);
        ((DefragFreeBlock*)curBlk)->Set(DefragFreeBlock(curBlk->size + nextBlk->size, curBlk->ptr));
        __builtin_delete(*(void**)((char*)next + 8));
        DefragIter eraseIt;
        eraseIt.node = next;
        void* eraseOut2;
        fn_8024AE60_val(&eraseOut2, (char*)self + 24, eraseIt);
        fn_8024ACFC(*(void**)((char*)cur + 8));
    }
    *(void**)out = cur;
    return out;
}
}

extern "C" {
extern int lbl_802AA8E0[];
extern int lbl_802B1688[];
extern void fn_8023B628(void*, void*);
extern void fn_8023B660(void*);
extern void fn_8024AF08(void*, void*);

// 0x8012D2A4 (148 bytes): fn_8012D2A4 — ctor initializing base/list members
// and aligning arg2 up to 32 bytes.
void* fn_8012D2A4(void* self, int a2, int a3, int a4, int a5) {
    char s1;
    char s2;
    *(void**)((char*)self + 20) = lbl_802AA8E0;
    fn_8023B628(self, &s1);
    fn_8023B660(self);
    *(void**)((char*)self + 20) = lbl_802B1688;
    fn_8024AF08((char*)self + 24, &s2);
    int aligned = (a2 + 31) & ~31;
    int* p = (int*)self;
    p[12] = aligned;
    p[13] = a3;
    p[14] = a4;
    p[11] = 0;
    p[15] = 0;
    p[16] = a5;
    return self;
}
}

extern "C" {
extern const char lbl_8026FE58[];
extern void* fn_80143708(int, int, const char*, int);
extern void fn_8012D0B0_var(void*, void*, void*, ...) __asm__("fn_8012D0B0");
extern void fn_8024AF40(void*, void*);

// 0x8012D338 (192 bytes): fn_8012D338 — allocate aligned pool via fn_80143708,
// create 24-byte free-block descriptor, push to list at +24, and call fn_8012D0B0.
void fn_8012D338(void* self) {
    char* list = (char*)self + 24;
    void* pool = fn_80143708((*(int*)((char*)self + 48) + 31) & ~31, 0, lbl_8026FE58, 0);
    *(void**)((char*)self + 44) = pool;
    int* node = (int*)__nw__FUi(24);
    int aligned = (*(int*)((char*)self + 48) + 31) & ~31;
    node[1] = (int)pool;
    node[5] = 0;
    node[0] = aligned;
    node[2] = 0;
    node[3] = 0;
    node[4] = 0;
    void* pnode = node;
    fn_8024AF40(list, &pnode);
    void* it;
    void* out;
    fn_8024ADA8(&it, list);
    fn_8012D0B0_var(&out, self, &it);
}
}

extern "C" {
extern void fn_8012D754_var(void*, void*, int, ...) __asm__("fn_8012D754");
extern void fn_8012CD28_val(void*, void*, DefragIter, int, void*, void*, ...) __asm__("fn_8012CD28");
extern void* fn_8012D838_val(void*, DefragIter) __asm__("fn_8012D838");
extern void ignore_arena_count__FRCUi(const unsigned int*);

// 0x8012D3F8 (260 bytes): fn_8012D3F8 — allocate aligned size from free list,
// looping with callback at self+52 until a fit is found, then split and return.
void* fn_8012D3F8(void* self, int size, void* a3, void* a4) {
    int aligned = (size + 31) & ~31;
    DefragIter it;
    DefragIter found;
    DefragIter end;
    unsigned int used;
    DefragIter split;
    fn_8024ADB8(&it, (char*)self + 24);
retry:
    fn_8012D754_var(&found, self, aligned);
    it = found;
    fn_8024ADB8(&end, (char*)self + 24);
    if (it.node == end.node) {
        used = *(unsigned int*)((char*)self + 60);
        ignore_arena_count__FRCUi(&used);
        typedef void (*DefragCb)(void*, void*, int);
        DefragCb cb = *(DefragCb*)((char*)self + 52);
        cb(self, *(void**)((char*)self + 56), aligned);
        goto retry;
    }
    DefragIter itCopy;
    itCopy.node = *(void* volatile*)&it.node;
    fn_8012CD28_val(&split, self, itCopy, aligned, a3, a4);
    *(int*)((char*)self + 60) += aligned;
    return fn_8012D838_val(self, split);
}
}

extern "C" {
extern void* fn_8012D838(void*, void*);

// 0x8012D4FC (212 bytes): fn_8012D4FC — allocate aligned size from free list:
// find fit via fn_8012D754, split via fn_8012CD28, add to used bytes at +60,
// return block pointer via fn_8012D838 (or 0 if not found).
void* fn_8012D4FC(void* self, int size, void* a3, void* a4) {
    int aligned = (size + 31) & ~31;
    char* list = (char*)self + 24;
    DefragIter it;
    DefragIter found;
    DefragIter end;
    DefragIter split;
    fn_8024ADB8(&it, list);
    fn_8012D754_var(&found, self, aligned);
    it = found;
    fn_8024ADB8(&end, list);
    if (it.node == end.node) {
        return 0;
    }
    fn_8012CD28_val(&split, self, it, aligned, a3, a4);
    *(int*)((char*)self + 60) += aligned;
    return fn_8012D838_val(self, split);
}
}

extern "C" {
extern void* fn_8012D690(void*, void*);
extern DefragIter fn_8012D6A0_sret(void*, void*, ...) __asm__("fn_8012D6A0");
extern DefragIter fn_8012D0B0_sret(void*, DefragIter, ...) __asm__("fn_8012D0B0");

// 0x8012D5D0 (192 bytes): fn_8012D5D0 — identical to fn_8012C9C0.
void fn_8012D5D0(void* self, void* handle) {
    DefragBlockInfo* blk = (DefragBlockInfo*)fn_8012D690(self, handle);
    *(unsigned int*)((char*)self + 60) -= blk->size;
    *blk = DefragBlockInfo(blk->size, blk->ptr, 0, 0, 0, 0);
    fn_8012D0B0_sret(self, fn_8012D6A0_sret(self, handle));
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
// 0x8012D6A0 (180 bytes): fn_8012D6A0 — identical to fn_8012CA90.
void* fn_8012D6A0(void* out, void* self, void* key) {
    void* it;
    void* end;
    void* end2;
    fn_8024ADA8(&it, (char*)self + 24);
    while (fn_8024ADB8(&end, (char*)self + 24), list_iter_neq(it, end)) {
        if (*(void**)((char*)it + 8) == key) {
            *(void**)out = it;
            goto done;
        }
        it = *(void**)it;
    }
    fn_8024ADB8(&end2, (char*)self + 24);
    *(void**)out = end2;
done:
    return out;
}
}

extern "C" {
// 0x8012D754 (228 bytes): fn_8012D754 — identical to CDefraggingMemoryManager::FindBestFit.
void* fn_8012D754(void* out, void* self, unsigned int reqSize) {
    char* list = (char*)self + 24;
    void* best;
    void* it;
    void* end;
    fn_8024ADB8(&best, list);
    unsigned int bestSize = 1000000000u;
    fn_8024ADA8(&it, list);
    while (fn_8024ADB8(&end, (char*)self + 24), list_iter_neq(it, end)) {
        char* blk = *(char**)((char*)it + 8);
        if (*(int*)(blk + 20) == 0) {
            fn_8024ACFC(blk);
            unsigned int sz = **(unsigned int**)((char*)it + 8);
            if (sz >= reqSize && bestSize > sz) {
                best = it;
                bestSize = sz;
            }
        }
        it = *(void**)it;
    }
    *(void**)out = best;
    return out;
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
extern void SMEM_StackPushMarker__Fv();
extern void* SMEM_StackAlloc__Fi(int);
extern void* x_memcpy_pointer(void*, void*, int);
extern void SMEM_StackPopToMarker__Fv();
extern void fn_801439DC(void*, void*, int, int);

// 0x8012D84C (156 bytes): fn_8012D84C — aligned write helper: if src or size
// is not 32-byte aligned, copy into aligned SMEM buffer and write via
// fn_801439DC; else write directly.
void fn_8012D84C(void* self, void* dst, void* src, int size) {
    if (((unsigned int)src & 31) != 0 || (size & 31) != 0) {
        SMEM_StackPushMarker__Fv();
        unsigned int raw = (unsigned int)SMEM_StackAlloc__Fi((size + 63) & ~31);
        void* aligned = (void*)((raw + 31) & ~31);
        x_memcpy_pointer(aligned, src, size);
        fn_801439DC(aligned, dst, (size + 31) & ~31, 0);
        SMEM_StackPopToMarker__Fv();
    } else {
        fn_801439DC(src, dst, size, 0);
    }
}
}

extern "C" {
extern void SMEM_StackPushMarker__Fv();
extern void* SMEM_StackAlloc__Fi(int);
extern void fn_80143AA4(void*, void*, int);
extern void* x_memcpy_pointer(void*, void*, int);
extern void SMEM_StackPopToMarker__Fv();

// 0x8012D8E8 (148 bytes): fn_8012D8E8 — if dst or size is not 32-byte aligned,
// read into aligned SMEM temp buffer and memcpy; else read directly.
void fn_8012D8E8(void* self, void* dst, void* src, int size) {
    if (((unsigned int)dst & 31) != 0 || (size & 31) != 0) {
        SMEM_StackPushMarker__Fv();
        int allocSize = (size + 63) & ~31;
        void* aligned = (void*)(((unsigned int)SMEM_StackAlloc__Fi(allocSize) + 31) & ~31);
        fn_80143AA4(aligned, src, (size + 31) & ~31);
        x_memcpy_pointer(dst, aligned, size);
        SMEM_StackPopToMarker__Fv();
    } else {
        fn_80143AA4(dst, src, size);
    }
}
}

extern "C" {
// 0x8012D97C (40 bytes): fn_8012D97C
void* fn_8012D97C(void* self, void* buf, int bits) {
    int* p = (int*)self;
    p[0] = 0;
    p[1] = bits;
    p[2] = (bits + 7) >> 3;
    ((void**)self)[3] = buf;
    ((void**)self)[4] = buf;
    return self;
}
}

extern "C" {
struct CompiledTextPart {
    const void* m_Raw;
    int m_Type;
    unsigned int m_Size;
    const unsigned char* m_Name;
    const unsigned char* m_Str;
    const unsigned char* m_Data;
    unsigned int m_TotalSize;
    unsigned int m_Flags;
    unsigned int m_Count;
    int m_Pad;
    inline CompiledTextPart()
        : m_Raw(0), m_Pad(0), m_Type(0), m_Size(0), m_Name(0), m_Str(0),
          m_Data(0), m_TotalSize(0), m_Flags(0), m_Count(0) {}
};

// 0x8012D9A4 (632 bytes): Open__17CCompiledTextPartFPCv
void Open__17CCompiledTextPartFPCv(CompiledTextPart* self, const void* data) {
    *self = CompiledTextPart();
    if (data == 0) {
        return;
    }
    self->m_Raw = data;
    const unsigned char* p = (const unsigned char*)data;
    unsigned char hdr = *p;
    int h = (signed char)hdr;
    int sizeType = (h >> 6) & 3;
    self->m_Type = h & 0x1F;
    p++;
    self->m_Flags = *p;
    p++;
    switch (sizeType) {
    case 0:
        self->m_Size = 0;
        break;
    case 1:
        self->m_Size = *p++;
        break;
    case 2: {
        unsigned short v;
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        p += 2;
        self->m_Size = v;
        break;
    }
    case 3: {
        unsigned char* dst = (unsigned char*)&self->m_Size;
        dst[0] = p[0];
        dst[1] = p[1];
        dst[2] = p[2];
        dst[3] = p[3];
        p += 4;
        break;
    }
    }
    self->m_Count = 0;
    if ((hdr & 0x20) != 0) {
        unsigned short v;
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        p += 2;
        self->m_Count = v;
    }
    unsigned int nameLen = *p++;
    self->m_Name = p;
    p += nameLen;
    p++;
    self->m_Data = p;
    self->m_TotalSize = (unsigned int)(p - (const unsigned char*)data) + self->m_Size;
    if (self->m_Type == 2) {
        unsigned int vlen = *p++;
        self->m_Str = p;
        p += vlen;
        p++;
        self->m_Data = p;
    } else if (self->m_Type == 11) {
        self->m_Str = p;
    }
    switch (self->m_Type) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        self->m_Count = self->m_Size;
        break;
    case 5:
        self->m_Count = self->m_Size;
        break;
    case 6:
        self->m_Count = self->m_Size >> 1;
        break;
    case 7:
        self->m_Count = self->m_Size >> 2;
        break;
    case 8:
        self->m_Count = self->m_Size;
        break;
    case 9:
        self->m_Count = self->m_Size >> 1;
        break;
    case 10:
        self->m_Count = self->m_Size >> 2;
        break;
    case 11:
    case 12:
        break;
    }
}
}

extern "C" {
// 0x8012DC1C (268 bytes): fn_8012DC1C — CCompiledTextPart::Get(int&, int).
int fn_8012DC1C(void* self, int* out, int index) {
    int ok = 1;
    switch (((int*)self)[1]) {
    case 5: {
        signed char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = v;
        break;
    }
    case 6: {
        short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = v;
        break;
    }
    case 7: {
        int v;
        unsigned char* p = (unsigned char*)(index * 4 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        ((unsigned char*)&v)[2] = p[2];
        ((unsigned char*)&v)[3] = p[3];
        *out = v;
        break;
    }
    case 8: {
        unsigned char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = v;
        break;
    }
    case 9: {
        unsigned short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = v;
        break;
    }
    default:
        ok = 0;
        break;
    }
    return ok;
}
}

extern "C" {
// 0x8012DD28 (268 bytes): fn_8012DD28 — CCompiledTextPart::Get(short&, int).
int fn_8012DD28(void* self, short* out, int index) {
    int ok = 1;
    switch (((int*)self)[1]) {
    case 5: {
        signed char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = v;
        break;
    }
    case 6: {
        short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = v;
        break;
    }
    case 7: {
        int v;
        unsigned char* p = (unsigned char*)(index * 4 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        ((unsigned char*)&v)[2] = p[2];
        ((unsigned char*)&v)[3] = p[3];
        *out = (short)v;
        break;
    }
    case 8: {
        unsigned char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = v;
        break;
    }
    case 9: {
        unsigned short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = (short)v;
        break;
    }
    default:
        ok = 0;
        break;
    }
    return ok;
}
}

extern "C" {
// 0x8012DE34 (248 bytes): fn_8012DE34 — CCompiledTextPart::Get(signed char&, int).
int fn_8012DE34(void* self, signed char* out, int index) {
    int ok = 1;
    switch (((int*)self)[1]) {
    case 5: {
        signed char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = v;
        break;
    }
    case 6: {
        short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = (signed char)v;
        break;
    }
    case 7: {
        int v;
        unsigned char* p = (unsigned char*)(index * 4 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        ((unsigned char*)&v)[2] = p[2];
        ((unsigned char*)&v)[3] = p[3];
        *out = (signed char)v;
        break;
    }
    case 8: {
        unsigned char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = (signed char)v;
        break;
    }
    case 9: {
        unsigned short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = (signed char)v;
        break;
    }
    default:
        ok = 0;
        break;
    }
    return ok;
}
}

extern "C" {
// 0x8012DF2C (268 bytes): fn_8012DF2C — CCompiledTextPart::Get(unsigned short&, int).
int fn_8012DF2C(void* self, unsigned short* out, int index) {
    int ok = 1;
    switch (((int*)self)[1]) {
    case 5: {
        signed char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = (unsigned short)v;
        break;
    }
    case 6: {
        short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = (unsigned short)v;
        break;
    }
    case 7: {
        int v;
        unsigned char* p = (unsigned char*)(index * 4 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        ((unsigned char*)&v)[2] = p[2];
        ((unsigned char*)&v)[3] = p[3];
        *out = (unsigned short)v;
        break;
    }
    case 8: {
        unsigned char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = v;
        break;
    }
    case 9: {
        unsigned short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = v;
        break;
    }
    default:
        ok = 0;
        break;
    }
    return ok;
}
}

extern "C" {
// 0x8012E038 (248 bytes): fn_8012E038 — CCompiledTextPart::Get(unsigned char&, int).
int fn_8012E038(void* self, unsigned char* out, int index) {
    int ok = 1;
    switch (((int*)self)[1]) {
    case 5: {
        signed char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = (unsigned char)v;
        break;
    }
    case 6: {
        short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = (unsigned char)v;
        break;
    }
    case 7: {
        int v;
        unsigned char* p = (unsigned char*)(index * 4 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        ((unsigned char*)&v)[2] = p[2];
        ((unsigned char*)&v)[3] = p[3];
        *out = (unsigned char)v;
        break;
    }
    case 8: {
        unsigned char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = v;
        break;
    }
    case 9: {
        unsigned short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = (unsigned char)v;
        break;
    }
    default:
        ok = 0;
        break;
    }
    return ok;
}
}

extern "C" {
extern void __as__Q25x_std6stringFPCc(void*, const char*);
extern void fn_80015884(void*, const char*, ...);
extern const char lbl_80270028[];

// 0x8012E130 (324 bytes): fn_8012E130 — CCompiledTextPart::Get(x_std::string&).
int fn_8012E130(void* self, void* out) {
    int ok = 0;
    switch (((int*)self)[1]) {
    case 11:
        __as__Q25x_std6stringFPCc(out, *(const char**)((char*)self + 20));
        ok = 1;
        break;
    case 5: {
        signed char v;
        ((unsigned char*)&v)[0] = (**(unsigned char**)((char*)self + 20));
        fn_80015884(out, lbl_80270028, v);
        ok = 1;
        break;
    }
    case 6: {
        short v;
        unsigned char* p = *(unsigned char**)((char*)self + 20);
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        fn_80015884(out, lbl_80270028, v);
        ok = 1;
        break;
    }
    case 7: {
        int v;
        unsigned char* p = *(unsigned char**)((char*)self + 20);
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        ((unsigned char*)&v)[2] = p[2];
        ((unsigned char*)&v)[3] = p[3];
        fn_80015884(out, lbl_80270028, v);
        ok = 1;
        break;
    }
    case 8: {
        unsigned char v;
        ((unsigned char*)&v)[0] = (**(unsigned char**)((char*)self + 20));
        fn_80015884(out, lbl_80270028, v);
        ok = 1;
        break;
    }
    case 9: {
        unsigned short v;
        unsigned char* p = *(unsigned char**)((char*)self + 20);
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        fn_80015884(out, lbl_80270028, v);
        ok = 1;
        break;
    }
    }
    return ok;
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
extern void fn_80015E00(void*, const void*, unsigned int);

// 0x8012E4C8 (140 bytes): fn_8012E4C8 — for format 12 and *offset < self[8],
// read 2-byte length from data + *offset, copy string via fn_80015E00, and
// advance *offset by length + 3.
int fn_8012E4C8(void* self, void* out, int* offset) {
    int result = 0;
    if (((int*)self)[1] == 12) {
        int off = *offset;
        if (off < ((int*)self)[2]) {
            unsigned char* data = *(unsigned char**)((char*)self + 20);
            unsigned short len;
            ((unsigned char*)&len)[0] = data[off];
            unsigned char* p = data + off;
            ((unsigned char*)&len)[1] = p[1];
            fn_80015E00(out, p + 2, len);
            *offset += len + 3;
            result = 1;
        }
    }
    return result;
}
}

extern "C" {
extern const char lbl_8027002C[];
extern const char lbl_80270034[];

// 0x8012E554 (236 bytes): fn_8012E554 — CCompiledTextPart::Get(bool&):
// handle tag 4 (raw bool byte), numeric via fn_8012DC1C, or tag 11 ("true"/"false").
int fn_8012E554(void* self, int* out) {
    char* s = (char*)self;
    int ok = 0;
    if (*(int*)(s + 4) == 4) {
        *out = (**(unsigned char**)(s + 0x14) != 0) ? 1 : 0;
        ok = 1;
    } else {
        int tmp;
        if (fn_8012DC1C(self, &tmp, 0) != 0) {
            *out = (tmp != 0) ? 1 : 0;
            ok = 1;
        } else if (*(int*)(s + 4) == 11) {
            const char* str = *(const char**)(s + 0x10);
            if (str != 0) {
                if (x_stricmp__FPCcT0(str, lbl_8027002C) == 0) {
                    ok = 1;
                    *out = 1;
                } else {
                    int cmp = x_stricmp__FPCcT0(*(const char**)(s + 0x10), lbl_80270034);
                    if (cmp == 0) {
                        ok = 1;
                        *out = cmp;
                    }
                }
            }
        }
    }
    return ok;
}
}

extern "C" {
extern int fn_8012DC1C_2arg(void*, void*) __asm__("fn_8012DC1C");

// 0x8012E640 (76 bytes): fn_8012E640 — parse via fn_8012DC1C(self, &slot);
// when it returns non-zero, *out = slot and the result is 1, else 0.
int fn_8012E640(void* self, void* out) {
    int result = 0;
    void* slot;
    if (fn_8012DC1C_2arg(self, &slot) != 0) {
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
    *(void**)((char*)self + 4) = a;
    *(void**)((char*)self + 8) = b;
    *(int*)((char*)self + 12) = 0;
    *(int*)((char*)self + 16) = 0;
    *(int*)self = 0;
    *(void**)((char*)self + 20) = old;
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
static inline bool is_parse_ws(char c) {
    return (c == '\t' || c == '\n' || c == '\r' || c == ' ');
}

static inline bool is_parse_digit(int c) {
    return (c >= '0' && c <= '9');
}

// 0x8012E87C (368 bytes): thunk_FUN_8012e88c_8012E87C
int thunk_FUN_8012e88c_8012E87C(char** pstr, int* out) {
    while (is_parse_ws(**pstr)) {
        (*pstr)++;
    }
    char* p = *pstr;
    int sign = 1;
    int val = 0;
    int digits = 0;
    if (*p == '+') {
        p++;
    } else if (*p == '-') {
        sign = -1;
        p++;
    }
    while (is_parse_digit(*p)) {
        val = val * 10 + (*p - '0');
        p++;
        digits++;
    }
    int ok = 0;
    if (digits > 0 && (is_parse_ws(*p) || *p == '\0')) {
        ok = 1;
    }
    if (ok) {
        *out = sign * val;
        *pstr = p;
        while (is_parse_ws(**pstr)) {
            (*pstr)++;
        }
    }
    return ok;
}
}

extern "C" {
extern double x_atof__FPCc(const char*);

static inline void skip_parse_ws(char** pp) {
    while (is_parse_ws(**pp)) {
        (*pp)++;
    }
}

static inline int skip_parse_digits(char** pp) {
    int count = 0;
    while (is_parse_digit(**pp)) {
        count++;
        (*pp)++;
    }
    return count;
}

static inline bool is_parse_sign_mp(char c) {
    return (c == '-' || c == '+');
}

static inline bool is_parse_sign_pm(char c) {
    return (c == '+' || c == '-');
}

static inline bool is_parse_exp(char c) {
    return (c == 'e' || c == 'E');
}

static inline bool skip_parse_sign_mp(char** pp) {
    if (is_parse_sign_mp(**pp)) {
        (*pp)++;
        return true;
    }
    return false;
}

static inline bool skip_parse_sign_pm(char** pp) {
    if (is_parse_sign_pm(**pp)) {
        (*pp)++;
        return true;
    }
    return false;
}

static inline bool skip_parse_exp(char** pp) {
    bool r = is_parse_exp(**pp);
    if (r) {
        (*pp)++;
    }
    return r;
}

// 0x8012E9EC (704 bytes): fn_8012E9EC — parse float from string stream.
int fn_8012E9EC(char** pstr, float* out) {
    skip_parse_ws(pstr);
    char* p = *pstr;
    skip_parse_sign_mp(&p);
    int intDigits = skip_parse_digits(&p);
    if (*p == '.') {
        p++;
        skip_parse_ws(&p);
    }
    int fracDigits = skip_parse_digits(&p);
    int totalDigits = intDigits + fracDigits;
    bool hasExp = skip_parse_exp(&p);
    int expDigits = 0;
    if (hasExp) {
        skip_parse_sign_pm(&p);
        expDigits = skip_parse_digits(&p);
    }
    int ok = 0;
    if (totalDigits > 0 && (!hasExp || expDigits > 0)) {
        ok = 1;
    }
    if (ok) {
        *out = (float)x_atof__FPCc(*pstr);
        skip_parse_ws(&p);
        *pstr = p;
    }
    return ok;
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
extern int FindIndex__Q220CNamedItemSearchTree5CNodeCFRbPCcPFPvPCv_PCcPCv(
    void*, int*, const char*, const char* (*)(void*, const void*), const void*);

// 0x8012ECF8 (364 bytes): Insert__Q220CNamedItemSearchTree5CNodeFPCcPFPvPCv_PCcPCv
void* Insert__Q220CNamedItemSearchTree5CNodeFPCcPFPvPCv_PCcPCv(
        void* selfPtr, const char* key, void* getName, void* userData) {
    int found;
    int idx = FindIndex__Q220CNamedItemSearchTree5CNodeCFRbPCcPFPvPCv_PCcPCv(
        selfPtr, &found, key, (const char* (*)(void*, const void*))getName, userData);
    char* self = (char*)selfPtr;
    void* slot = 0;
    int needInsert = 0;
    if (found != 0) {
        slot = self + (idx * 4 + 4);
    } else {
        if (*(int*)(self + 0x7c) > 0x1c) {
            char* left = (char*)__nw__19CGameClassAllocatorUi(0x88);
            *(int*)(left + 0x7c) = -1;
            *(void**)(left + 0x80) = 0;
            *(void**)(left + 0x84) = 0;
            char* right = (char*)__nw__19CGameClassAllocatorUi(0x88);
            *(int*)(right + 0x7c) = -1;
            *(void**)(right + 0x80) = 0;
            *(void**)(right + 0x84) = 0;
            *(void**)(left + 0x80) = *(void**)(self + 0x80);
            *(void**)(right + 0x84) = *(void**)(self + 0x84);
            *(void**)(self + 0x80) = left;
            *(void**)(self + 0x84) = right;
            x_memcpy_pointer(left + 4, self + 4, 0x28);
            x_memcpy_pointer(right + 4, self + 0x54, 0x28);
            x_memcpy__FPvPCvi(self + 4, self + 0x2c, 0x28);
            *(int*)(left + 0x7c) = 9;
            *(int*)(self + 0x7c) = 9;
            *(int*)(right + 0x7c) = 9;
            idx -= 10;
            if (idx <= 0) {
                self = left;
                idx += 10;
            } else if (idx > 10) {
                self = right;
                idx -= 10;
            }
        }
        needInsert = 1;
    }
    if (needInsert != 0) {
        int newMax = *(int*)(self + 0x7c) + 1;
        slot = self + (idx * 4 + 4);
        int moveCount = newMax - idx;
        *(int*)(self + 0x7c) = newMax;
        if (moveCount != 0) {
            x_memcpy__FPvPCvi((char*)slot + 4, slot, moveCount * 4);
        }
    }
    return slot;
}
}

extern "C" {
extern int x_memcpy__FPvPCvi(void*, const void*, int);
extern void* RemoveLargest__Q220CNamedItemSearchTree5CNodeFv(void*);
extern void* fn_8012F42C(void*);
extern void __dt__Q220CNamedItemSearchTree5CNodeFv(void*, int);
extern void __dl__19CGameClassAllocatorPv(void*);

struct NamedTreeNodeRem {
    int pad;
    void* items[30];
    int lastIdx;
    NamedTreeNodeRem* left;
    NamedTreeNodeRem* right;
};

static inline void delete_named_tree_node(NamedTreeNodeRem* n) {
    if (n != 0) {
        if (n->left != 0) {
            __dt__Q220CNamedItemSearchTree5CNodeFv(n->left, 3);
        }
        if (n->right != 0) {
            __dt__Q220CNamedItemSearchTree5CNodeFv(n->right, 3);
        }
        __dl__19CGameClassAllocatorPv(n);
    }
}

// 0x8012EE64 (604 bytes): Remove__Q220CNamedItemSearchTree5CNodeFi
void* Remove__Q220CNamedItemSearchTree5CNodeFi(void* selfVoid, int idx) {
    NamedTreeNodeRem* self = (NamedTreeNodeRem*)selfVoid;
    void* removed = self->items[idx];
    int rem = self->lastIdx - idx;
    if (rem > 0) {
        x_memcpy__FPvPCvi(&self->items[idx], &self->items[idx + 1], rem * 4);
    }
    self->lastIdx--;
    if (self->lastIdx <= 14) {
        NamedTreeNodeRem* l = self->left;
        if (l != 0) {
            void* rep;
            if (l->right == 0) {
                rep = Remove__Q220CNamedItemSearchTree5CNodeFi(l, l->lastIdx);
            } else {
                rep = RemoveLargest__Q220CNamedItemSearchTree5CNodeFv(l->right);
                if (l->right->lastIdx < 0) {
                    delete_named_tree_node(l->right);
                    l->right = 0;
                }
            }
            if (self->left->lastIdx < 0) {
                delete_named_tree_node(self->left);
                self->left = 0;
            }
            void** items = self->items;
            int cnt = ++self->lastIdx;
            if (cnt != 0) {
                x_memcpy__FPvPCvi(items + 1, items, cnt * 4);
            }
            self->items[0] = rep;
        }
        NamedTreeNodeRem* r = self->right;
        if (r != 0) {
            void* rep;
            if (r->left == 0) {
                rep = Remove__Q220CNamedItemSearchTree5CNodeFi(r, 0);
            } else {
                rep = fn_8012F42C(r->left);
                if (r->left->lastIdx < 0) {
                    delete_named_tree_node(r->left);
                    r->left = 0;
                }
            }
            if (self->right->lastIdx < 0) {
                delete_named_tree_node(self->right);
                self->right = 0;
            }
            int newIdx = ++self->lastIdx;
            unsigned int off = newIdx * 4 + 4;
            *(void**)(off + (char*)self) = rep;
        }
    }
    return removed;
}
}

extern "C" {
struct SearchTreeNode {
    int pad;
    void* items[30];
    int maxIdx;
    SearchTreeNode* left;
    SearchTreeNode* right;
};

// 0x8012F0C0 (420 bytes): Locate__Q220CNamedItemSearchTree5CNodeFPCcRPPvRPQ220CNamedItemSearchTree5CNodePFPvPCv_PCcPCv
void* Locate__Q220CNamedItemSearchTree5CNodeFPCcRPPvRPQ220CNamedItemSearchTree5CNodePFPvPCv_PCcPCv(
        void* selfPtr, void* keyPtr, void* outSlotPtr, void* outParentPtr, void* getNamePtr, void* userData) {
    const char* key = (const char*)keyPtr;
    void** outSlot = (void**)outSlotPtr;
    void** outParent = (void**)outParentPtr;
    typedef const char* (*GetNameFn)(void*, const void*);
    int done = 0;
    *outParent = 0;
    *outSlot = 0;
    SearchTreeNode* cur = (SearchTreeNode*)selfPtr;
    while (!done) {
        if (cur->maxIdx < 0) {
            done = 1;
        } else {
            const char* firstName = ((GetNameFn)getNamePtr)(cur->items[0], userData);
            if (x_stricmp__FPCcT0(key, firstName) < 0) {
                if (cur->left == 0) {
                    done = 1;
                } else {
                    *outParent = cur;
                    cur = cur->left;
                }
            } else {
                const char* lastName = ((GetNameFn)getNamePtr)(cur->items[cur->maxIdx], userData);
                if (x_stricmp__FPCcT0(key, lastName) > 0) {
                    if (cur->right == 0) {
                        done = 1;
                    } else {
                        *outParent = cur;
                        cur = cur->right;
                    }
                } else {
                    int found = 0;
                    int lo = 0;
                    int hi = cur->maxIdx;
                    int idx;
                    done = 1;
                    int* pFound = &found;
                    *pFound = 0;
                    while (hi >= lo) {
                        int mid = (hi + lo) / 2;
                        const char* midName = ((GetNameFn)getNamePtr)(cur->items[mid], userData);
                        int cmp = midName ? x_stricmp__FPCcT0(key, midName) : 1;
                        if (cmp > 0) {
                            lo = mid + 1;
                        } else if (cmp < 0) {
                            hi = mid - 1;
                        } else {
                            *pFound = 1;
                            idx = mid;
                            goto got_idx;
                        }
                    }
                    idx = lo;
                got_idx:
                    if (found != 0) {
                        *outSlot = &cur->items[idx];
                    }
                }
            }
        }
    }
    return cur;
}
}

extern "C" {
extern void* LocateNode__20CNamedItemSearchTreeCFPCcRPPvRPQ220CNamedItemSearchTree5CNode(
    void*, const char*, void**, void**);
extern void __dt__Q220CNamedItemSearchTree5CNodeFv(void*, int);

// 0x8012F264 (292 bytes): Remove__20CNamedItemSearchTreeFPCc — locate node,
// remove entry, and prune node from parent if it becomes empty.
void* Remove__20CNamedItemSearchTreeFPCc(void* self, const char* name) {
    void* slot = 0;
    void* removed = 0;
    void* parent = 0;
    char* node = (char*)LocateNode__20CNamedItemSearchTreeCFPCcRPPvRPQ220CNamedItemSearchTree5CNode(
        self, name, &slot, &parent);
    if (slot != 0) {
        removed = *(void**)slot;
        char* base = (char*)slot - 4;
        int idx = (base - node) >> 2;
        Remove__Q220CNamedItemSearchTree5CNodeFi(node, idx);
        if (*(int*)(node + 124) < 0 && parent != 0) {
            if (*(char**)((char*)parent + 128) == node) {
                if (node != 0) {
                    void* l = *(void**)(node + 128);
                    if (l != 0) {
                        __dt__Q220CNamedItemSearchTree5CNodeFv(l, 3);
                    }
                    void* r = *(void**)(node + 132);
                    if (r != 0) {
                        __dt__Q220CNamedItemSearchTree5CNodeFv(r, 3);
                    }
                    __dl__19CGameClassAllocatorPv(node);
                }
                *(void**)((char*)parent + 128) = 0;
            } else if (*(char**)((char*)parent + 132) == node) {
                char* rnode = *(char**)((char*)parent + 132);
                if (rnode != 0) {
                    void* l = *(void**)(rnode + 128);
                    if (l != 0) {
                        __dt__Q220CNamedItemSearchTree5CNodeFv(l, 3);
                    }
                    void* r = *(void**)(rnode + 132);
                    if (r != 0) {
                        __dt__Q220CNamedItemSearchTree5CNodeFv(r, 3);
                    }
                    __dl__19CGameClassAllocatorPv(rnode);
                }
                *(void**)((char*)parent + 132) = 0;
            }
        }
    }
    return removed;
}
}

extern "C" {
extern void __dt__Q220CNamedItemSearchTree5CNodeFv(void*, int);

// 0x8012F388 (164 bytes): RemoveLargest__Q220CNamedItemSearchTree5CNodeFv —
// recurse down right child (+132); if leaf remove last entry, else prune empty
// right child on unwind.
void* RemoveLargest__Q220CNamedItemSearchTree5CNodeFv(void* self) {
    char* right = *(char**)((char*)self + 132);
    void* res;
    if (right == 0) {
        res = Remove__Q220CNamedItemSearchTree5CNodeFi(self, *(int*)((char*)self + 124));
    } else {
        res = RemoveLargest__Q220CNamedItemSearchTree5CNodeFv(right);
        char* r2 = *(char**)((char*)self + 132);
        if (*(int*)(r2 + 124) < 0) {
            if (r2 != 0) {
                void* l = *(void**)(r2 + 128);
                if (l != 0) {
                    __dt__Q220CNamedItemSearchTree5CNodeFv(l, 3);
                }
                void* r = *(void**)(r2 + 132);
                if (r != 0) {
                    __dt__Q220CNamedItemSearchTree5CNodeFv(r, 3);
                }
                __dl__19CGameClassAllocatorPv(r2);
            }
            *(void**)((char*)self + 132) = 0;
        }
    }
    return res;
}
}

extern "C" {
// 0x8012F42C (164 bytes): fn_8012F42C — RemoveSmallest: mirror of RemoveLargest
// on left child (+128) removing index 0.
void* fn_8012F42C(void* self) {
    char* left = *(char**)((char*)self + 128);
    void* res;
    if (left == 0) {
        res = Remove__Q220CNamedItemSearchTree5CNodeFi(self, 0);
    } else {
        res = fn_8012F42C(left);
        char* l2 = *(char**)((char*)self + 128);
        if (*(int*)(l2 + 124) < 0) {
            if (l2 != 0) {
                void* l = *(void**)(l2 + 128);
                if (l != 0) {
                    __dt__Q220CNamedItemSearchTree5CNodeFv(l, 3);
                }
                void* r = *(void**)(l2 + 132);
                if (r != 0) {
                    __dt__Q220CNamedItemSearchTree5CNodeFv(r, 3);
                }
                __dl__19CGameClassAllocatorPv(l2);
            }
            *(void**)((char*)self + 128) = 0;
        }
    }
    return res;
}
}

extern "C" {
// 0x8012F4D0 (192 bytes): FindIndex__Q220CNamedItemSearchTree5CNodeCFRbPCcPFPvPCv_PCcPCv —
// binary search over sorted node entries [0..self[31]] using getName callback + x_stricmp.
int FindIndex__Q220CNamedItemSearchTree5CNodeCFRbPCcPFPvPCv_PCcPCv(
        void* self, int* found, const char* name,
        const char* (*getName)(void*, const void*), const void* ctx) {
    int hi = *(int*)((char*)self + 124);
    int lo = 0;
    *found = 0;
    if (hi >= 0) {
        void** entries = (void**)((char*)self + 4);
        do {
            int mid = (hi + lo) / 2;
            const char* entryName = getName(*(void**)((int)entries + (mid << 2)), ctx);
            int cmp = entryName ? x_stricmp__FPCcT0(name, entryName) : 1;
            if (cmp > 0) {
                lo = mid + 1;
            } else if (cmp < 0) {
                hi = mid - 1;
            } else {
                *found = 1;
                return mid;
            }
        } while (hi >= lo);
    }
    return lo;
}
}

extern "C" {
extern void* __nw__19CGameClassAllocatorUi(unsigned int);

// 0x8012F590 (96 bytes): fn_8012F590 — CNamedItemSearchTree ctor.
void* fn_8012F590(void* self, void* a, void* b) {
    void* obj = __nw__19CGameClassAllocatorUi(136);
    *(int*)((char*)obj + 128) = 0;
    *(int*)((char*)obj + 124) = -1;
    *(int*)((char*)obj + 132) = 0;
    ((void**)self)[0] = obj;
    ((void**)self)[1] = a;
    ((void**)self)[2] = b;
    return self;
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
extern const char lbl_802701E4[];
extern void* LocateNode__20CNamedItemSearchTreeCFPCcRPPvRPQ220CNamedItemSearchTree5CNode(
    void*, const char*, void**, void**);

// 0x8012F670 (132 bytes): Add__20CNamedItemSearchTreeFPCcRb — default null name
// to "", locate node, set *existed = (slot != 0), insert if absent, return slot.
void* Add__20CNamedItemSearchTreeFPCcRb(void* self, const char* name, int* existed) {
    void* slot;
    void* node;
    if (name == 0) {
        name = lbl_802701E4;
    }
    void* ret = LocateNode__20CNamedItemSearchTreeCFPCcRPPvRPQ220CNamedItemSearchTree5CNode(
        self, name, &slot, &node);
    *existed = (slot != 0);
    if (slot == 0) {
        slot = Insert__Q220CNamedItemSearchTree5CNodeFPCcPFPvPCv_PCcPCv(
            ret, name, ((void**)self)[1], ((void**)self)[2]);
    }
    return slot;
}
}

extern "C" {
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
extern void* Locate__Q220CNamedItemSearchTree5CNodeFPCcRPPvRPQ220CNamedItemSearchTree5CNodePFPvPCv_PCcPCv(
    void*, void*, void*, void*, void*, void*);

// 0x8012F728 (48 bytes): LocateNode — loads ctx[0], ctx[1], ctx[2] and
// forwards to Locate with self as the seventh argument. NEAR-MISS (52/48):
// ProDG allocates the load base to r11 and copies it to r9 for the seventh
// arg (mr r11,r3; mr r9,r11); retail instead saves self straight into r9
// (mr r9,r3) and loads from it. Seven source formulations (direct deref,
// ctx local, reordered locals, void** param) all reproduce the r11+copy
// form — register-allocation wall, left stubbed for re-probe.
void* LocateNode__20CNamedItemSearchTreeCFPCcRPPvRPQ220CNamedItemSearchTree5CNode(
        void* self, const char* name, void** out1, void** out2) {
    return Locate__Q220CNamedItemSearchTree5CNodeFPCcRPPvRPQ220CNamedItemSearchTree5CNodePFPvPCv_PCcPCv(
        ((void**)self)[0], (void*)name, out1, out2,
        ((void**)self)[1], ((void**)self)[2]);
}
}

extern "C" {
extern void Fatal__FPCce(const char*, ...);
extern const char lbl_80270270[];
extern const float lbl_802702A8;
extern const float lbl_802702AC;
extern const float lbl_802702B0;

// 0x8012F758 (300 bytes): fn_8012F758 — map alignment enum (0..8) to (x, y)
// anchor floats in out[0..1], or Fatal on invalid value.
void fn_8012F758(void* self, int align, float* out) {
    (void)self;
    switch (align) {
    case 0:
        out[0] = lbl_802702A8;
        out[1] = lbl_802702A8;
        break;
    case 1:
        out[0] = lbl_802702AC;
        out[1] = lbl_802702A8;
        break;
    case 2:
        out[0] = lbl_802702B0;
        out[1] = lbl_802702A8;
        break;
    case 3:
        out[0] = lbl_802702A8;
        out[1] = lbl_802702AC;
        break;
    case 4:
        out[0] = lbl_802702AC;
        out[1] = lbl_802702AC;
        break;
    case 5:
        out[0] = lbl_802702B0;
        out[1] = lbl_802702AC;
        break;
    case 6:
        out[0] = lbl_802702A8;
        out[1] = lbl_802702B0;
        break;
    case 7:
        out[0] = lbl_802702AC;
        out[1] = lbl_802702B0;
        break;
    case 8:
        out[0] = lbl_802702B0;
        out[1] = lbl_802702B0;
        break;
    default:
        Fatal__FPCce(lbl_80270270);
        break;
    }
}
}

extern "C" {
    extern void* __ct__4viewFv(void*);
    extern void fn_8001166C(void*, int);
}

struct SpriteColor {
    unsigned char r, g, b, a;
};
struct SpriteView {
    int words[110];
    SpriteView() {
        __ct__4viewFv(this);
    }
    ~SpriteView() {
        fn_8001166C(this, 2);
    }
    void SetViewport(int left, int top, int width, int height) __asm__("SetViewport__4viewiiii");
    void GetViewport(int& left, int& top, int& right, int& bottom) const __asm__("GetViewport__C4viewRiN31");
    void Post() __asm__("fn_80005388");
};
struct SpriteCameraCall {
    short delta;
    short pad;
    void (*fn)(void*, void*);
};
struct SpriteCamera {
    char pad0[50];
    unsigned char dirty;
    char pad1[73];
    void* actor;
    char pad2[480];
    char* vtable;
    int pad3;
    SpriteView viewData;
};
struct SpriteLevel {
    char pad[364];
    SpriteCamera* camera;
};
struct SpriteGame {
    SpriteLevel* level;
    char pad[136];
    float time;
    int ScreenWidth() __asm__("safe_cgame_screen_width");
    int ScreenHeight() __asm__("safe_cgame_screen_height");
};
struct SpriteEntry {
    int handle;
    int width;
    int height;
};
struct SpriteMaterialCall {
    short delta;
    short pad;
    void (*fn)(void*, int, float, int, int);
};
struct SpriteManager {
    char pad[12620];
    char* vtable;
};
struct SpriteAnchor {
    float x, y;
    SpriteAnchor() {} };
struct Sprite {
    int f0;
    SpriteEntry* entries;
    char pad8[36];
    float u0, v0, u1, v1;
    int f60;
    int inCamera;
    SpriteColor color;
    int opaque;
};
extern "C" {
    extern const SpriteView* active_view() __asm__("ENG_GetActiveView__Fv");
    extern SpriteGame* sprite_game __asm__("_g_Game");
    extern SpriteManager* sprite_materials __asm__("_g_pMaterialManager");
    extern void* Refresh__6CActorCFv(void*);
    extern int CameraCount(void*) __asm__("fn_80050A00");
    extern SpriteCamera* LevelCamera(void*, int) __asm__("Camera__6CLevelCFi");
    extern void sprite_anchor(void*, int, SpriteAnchor&) __asm__("fn_8012F758");
    extern void count_render(void*, int) __asm__("platform_render_counter_plus_equal");
    extern char sprite_render_counter[] __asm__("lbl_8030AB0C");
    extern void fn_8000D2D0(int, int);
    extern void draw_sprite_quad(SpriteColor, float, float, float, float, float, float, float, float, float) __asm__("fn_80012AD8");
    static inline void CameraRefresh(SpriteCamera* cam) {
        if (cam->dirty) {
            SpriteCameraCall* call = (SpriteCameraCall*)(cam->vtable + 776);
            call->fn((char*)cam + call->delta, cam->actor != 0 ? Refresh__6CActorCFv(cam->actor) : 0);
            cam->dirty = 0;
        }
    }
}

extern "C" {
// 0x8012F884 (1760 bytes): fn_8012F884 — CMaterialList::Draw: draw one material as a
// screen-space sprite at (x, y) in the active, camera or full-screen viewport.
void fn_8012F884(void* selfPtr, int align, float x, float y, int index, float alpha, float scaleX, float scaleY, int useActive) {
    Sprite* self = (Sprite*)selfPtr;
    if (index == -1) return;
    int top = 0, left = 0, right = 0, bottom = 0;
    SpriteCamera* camera = 0;
    int width, height;
    SpriteView screen;
    SpriteView saved;
    SpriteView& current = saved;
    if (sprite_game->level != 0) camera = sprite_game->level->camera;
    current = *active_view();
    if (useActive) {
        current = *active_view();
        current.GetViewport(left, top, right, bottom);
        width = right - left;
        height = bottom - top;
    } else if (camera == 0) {
        current = *active_view();
        width = sprite_game->ScreenWidth();
        height = sprite_game->ScreenHeight();
        screen = current;
        screen.SetViewport(0, 0, width, height);
        screen.Post();
    } else if (self->inCamera) {
        SpriteCamera* active = sprite_game->level->camera;
        CameraRefresh(active);
        current = active->viewData;
        current.GetViewport(left, top, right, bottom);
        width = right - left;
        height = bottom - top;
    } else {
        SpriteLevel* level = sprite_game->level;
        SpriteCamera* last = LevelCamera(level, CameraCount(level) - 1);
        if (sprite_game->level->camera != last) return;
        width = sprite_game->ScreenWidth();
        height = sprite_game->ScreenHeight();
        screen = current;
        screen.SetViewport(0, 0, width, height);
        screen.Post();
    }
    x *= (float)width;
    y *= (float)height;
    x += (float)left;
    y += (float)top;
    float w = (float)self->entries[index].width * scaleX;
    float h = (float)self->entries[index].height * scaleY;
    SpriteAnchor anchor;
    sprite_anchor(self, align, anchor);
    x += anchor.x * w;
    y += anchor.y * h;
    count_render(sprite_render_counter, 2);
    SpriteMaterialCall* call = (SpriteMaterialCall*)(sprite_materials->vtable + 80);
    call->fn((char*)sprite_materials + call->delta, self->entries[index].handle, sprite_game->time, 0, 0);
    fn_80011F2C(useActive ? 0x05353333 : 0x05553333);
    if (self->opaque) {
        fn_8000D2D0(0, 0);
    } else {
        fn_8000D2D0(1, 1);
    }
    self->color.a = (unsigned char)(alpha * 255.0f);
    draw_sprite_quad(self->color, x, y, -1.0f, w, h, self->u0, self->v0, self->u1, self->v1);
    fn_80011F2C(0x05335335);
    fn_8000D2D0(1, 1);
    current.Post();
}
}

extern "C" {
extern char lbl_802B16E8[];
extern void fn_801300AC(void*);
extern void fn_8024B4D8(void*, void*);
extern void fn_8024B450(void*, int, void*);

struct SpriteMaterial {
    int handle, width, height;
};

struct SpriteMaterials {
    int allocator;
    SpriteMaterial* begin;
    SpriteMaterial* end;

    int Count() const { return end - begin; }
    SpriteMaterial& At(int i) { return begin[i]; }
};

// 0x8012FF64 (116 bytes): construct the vector and fill it with invalid handles.
void* fn_8012FF64(void* self, int count) {
    *(void**)((char*)self + 76) = lbl_802B16E8;
    SpriteMaterial empty;
    char allocator;
    fn_8024B4D8(self, &allocator);
    int i = 1;
    do {
    } while (i-- != 0);
    SpriteMaterial* initial = &empty;
    fn_801300AC(self);
    empty.handle = i;
    fn_8024B450(self, count, initial);
    return self;
}
}

extern "C" {
extern char lbl_802B16E8[];
extern void fn_8024B034(void*);
extern void fn_8024B500(void*, int);

// 0x8012FFD8 (212 bytes): fn_8012FFD8 — dtor: restore vtable lbl_802B16E8 at
// +76, delete valid materials in 12-byte vector, clear/reset/destroy vector,
// conditionally __builtin_delete(self).
void fn_8012FFD8(void* self, int flags) {
    SpriteMaterials* entries = (SpriteMaterials*)self;
    *(void**)((char*)self + 76) = lbl_802B16E8;
    unsigned int i;
    for (i = 0; i < (unsigned int)entries->Count(); i++) {
        int mat = entries->At(i).handle;
        if (mat != -1) {
            safe_delete_material(_g_pMaterialManager, (void*)mat);
        }
    }
    fn_8024B034(self);
    fn_801300AC(self);
    fn_8024B500(self, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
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
extern void fn_8012F884(void*, int, float, float, int, float, float, float, int);

// 0x8013011C (76 bytes): fn_8013011C — when self[0x28] is non-zero, forward
// the sprite fields to fn_8012F884. Register mapping (retail): r4 = self[0x14],
// r5 = self[0x10], r6 = 0, f1 = self[0x18], f2 = self[0x1c], f3 = self[0x3c],
// f4 = self[0x20], f5 = self[0x24].
void fn_8013011C(void* self) {
    if (*(int*)((char*)self + 0x28) != 0) {
        fn_8012F884(self,
            *(int*)((char*)self + 0x14),
            *(float*)((char*)self + 0x18),
            *(float*)((char*)self + 0x1c),
            *(int*)((char*)self + 0x10),
            *(float*)((char*)self + 0x3c),
            *(float*)((char*)self + 0x20),
            *(float*)((char*)self + 0x24),
            0);
    }
}
}

extern "C" {
extern void GetDataFileName__5CGameCFPCcPc(void*, const char*, char*);
extern int fn_80074E94(void*, char*, void*, void*);

// 0x80130168 (188 bytes): fn_80130168 — load/replace material at 12-byte
// vector slot index; returns 1 if loaded != -1.
int fn_80130168(void* self, int index, const char* path) {
    SpriteMaterials* entries = (SpriteMaterials*)self;
    int result = 0;
    if (index >= 0 && (unsigned int)index < (unsigned int)entries->Count()) {
        char buf[260];
        GetDataFileName__5CGameCFPCcPc(_g_Game, path, buf);
        SpriteMaterial& entry = entries->At(index);
        int newMat = fn_80074E94(_g_pMaterialManager, buf, &entry.width, &entry.height);
        if (entry.handle != -1) {
            safe_delete_material(_g_pMaterialManager, (void*)entry.handle);
        }
        entry.handle = newMat;
        result = newMat != -1;
    }
    return result;
}
}

extern "C" {
// 0x80130224 (64 bytes): fn_80130224 — forward sprite fields + incoming float
// (as f3) to fn_8012F884.
void fn_80130224(void* self, float a) {
    fn_8012F884(self,
        *(int*)((char*)self + 20),
        *(float*)((char*)self + 24),
        *(float*)((char*)self + 28),
        *(int*)((char*)self + 16),
        a,
        *(float*)((char*)self + 32),
        *(float*)((char*)self + 36),
        0);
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
extern const float lbl_80270340;

struct PickVector {
    void* alloc;
    void** first;
    void** last;

    unsigned int size() const { return (unsigned int)(last - first); }
    void*& operator[](unsigned int i) { return first[i]; }
};

struct RandomPick {
    int mode; // 0: fixed index, 1: random, 2: cycle
    unsigned int index;
    int field8;
    PickVector items;
};

// 0x8013031C (336 bytes): fn_8013031C — select element from vector at self+0xc
// according to mode at self+0 (0=fixed, 1=random, 2=sequential wrap).
void* fn_8013031C(void* self) {
    RandomPick* s = (RandomPick*)self;
    void* result = 0;
    if (s->mode == 0) {
        result = s->items[s->index];
    } else if (s->mode == 1) {
        PickVector& v = s->items;
        if (v.last > v.first) {
            s->index = (int)((float)x_rand__Fv() * lbl_80270340 * (float)v.size()) % v.size();
            result = v[s->index];
        }
    } else if (s->mode == 2) {
        PickVector& v = s->items;
        result = v[s->index];
        if (v.last > v.first) {
            s->index = (s->index + 1) % v.size();
        } else {
            s->index = 0;
        }
    }
    return result;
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
extern void fn_80130790(void*);
extern void fn_8024B754(void*);

struct VecHdr {
    int dummy;
    void*** start;
    void*** end;

    void*** Begin() const { return start; }
    void*** End() const { return end; }
};

struct GraphNodeHeader {
    int pad[3];
    VecHdr edges;
};

// 0x80130620 (148 bytes): fn_80130620 — if bit 1 of self[8] is set call
// fn_80130790, then virtual-delete and pop every item in vector at self+12.
void fn_80130620(void* self) {
    if (*(int*)((char*)self + 8) & 2) {
        fn_80130790(self);
    }
    while (((GraphNodeHeader*)self)->edges.End() > ((GraphNodeHeader*)self)->edges.Begin()) {
        void*** end = ((GraphNodeHeader*)self)->edges.End();
        char* item = (char*)end[-1];
        if (item != 0) {
            char* vt = *(char**)(item + 4);
            short delta = *(short*)(vt + 8);
            void (*fn)(void*, int) = *(void (**)(void*, int))(vt + 12);
            fn(item + delta, 3);
        }
        fn_8024B754(&((GraphNodeHeader*)self)->edges);
    }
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
void fn_80130710(void* self) {
    *(int*)((char*)self + 8) &= ~2;
    VecHdr* vec = &((GraphNodeHeader*)self)->edges;
    void*** p = vec->Begin();
    while (p != ((GraphNodeHeader*)self)->edges.End()) {
        void** entry = *p;
        void* node = *entry;
        if (node == self || fn_80130810(node, self) != 0) {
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
    VecHdr* vec = &((GraphNodeHeader*)self)->edges;
    void*** p = vec->Begin();
    while (p != ((GraphNodeHeader*)self)->edges.End()) {
        void** entry = *p;
        void* node = *entry;
        if (node == self) {
            *entry = 0;
        } else {
            fn_801308C0(node, self);
        }
        p++;
    }
    *(int*)((char*)self + 8) &= ~2;
}
}

extern "C" {
// 0x80130810 (176 bytes): fn_80130810 — recursive reachability test for target
// guarded by visited bit 0 in self[8].
int fn_80130810(void* self, void* target) {
    unsigned int flags = *(unsigned int*)((char*)self + 8);
    int result = 0;
    if (flags & 1) {
        return target == self;
    }
    *(unsigned int*)((char*)self + 8) = flags | 1;
    if (target == self) {
        result = 1;
    } else {
        VecHdr* vec = &((GraphNodeHeader*)self)->edges;
        void*** it = vec->Begin();
        if (it != ((GraphNodeHeader*)self)->edges.End()) {
            do {
                void** entry = *it++;
                result = fn_80130810(*entry, target);
                if (result != 0) {
                    break;
                }
            } while (it != ((GraphNodeHeader*)self)->edges.End());
        }
    }
    *(unsigned int*)((char*)self + 8) &= ~1u;
    return result;
}
}

extern "C" {
// 0x801308C0 (152 bytes): fn_801308C0 — recursive unlink of target from graph
// nodes guarded by visited bit 0 in self[8].
void fn_801308C0(void* self, void* target) {
    unsigned int flags = *(unsigned int*)((char*)self + 8);
    if ((flags & 1) == 0) {
        *(unsigned int*)((char*)self + 8) = flags | 1;
        VecHdr* vec = &((GraphNodeHeader*)target)->edges;
        void*** it = vec->Begin();
        while (it != ((GraphNodeHeader*)target)->edges.End()) {
            void** entry = *it;
            if (*entry == target) {
                *entry = 0;
            } else {
                fn_801308C0(*entry, target);
            }
            it++;
        }
        *(unsigned int*)((char*)self + 8) &= ~1u;
    }
}
}

extern "C" {
// 0x80130958 (764 bytes): fn_80130958
void fn_80130958(void* centerArg, void* sizeArg, void* color) {
    const float* center = (const float*)centerArg;
    const float* size = (const float*)sizeArg;
    int c = *(const int*)color;
    char buffer[808];
    fn_8012595C(buffer);
    float corner[3];
    corner[0] = center[0] - size[0] * 0.5f;
    corner[1] = center[1] - size[1] * 0.5f;
    corner[2] = center[2] - size[2] * 0.5f;
    float x = corner[0], y = corner[1], z = corner[2];
    int tmp;
    for (int i = 0; i < 2; i++) {
        float px = i * size[0] + x;
        tmp = c;
        fn_80125A1C(buffer, px, y, z, &tmp);
        tmp = c;
        fn_80125A1C(buffer, px, y + size[1], z, &tmp);
        tmp = c;
        fn_80125A1C(buffer, px, y + size[1], z, &tmp);
        tmp = c;
        fn_80125A1C(buffer, px, y + size[1], z + size[2], &tmp);
        tmp = c;
        fn_80125A1C(buffer, px, y + size[1], z + size[2], &tmp);
        tmp = c;
        fn_80125A1C(buffer, px, y, z + size[2], &tmp);
        tmp = c;
        fn_80125A1C(buffer, px, y, z + size[2], &tmp);
        tmp = c;
        fn_80125A1C(buffer, px, y, z, &tmp);
    }
    tmp = c;
    fn_80125A1C(buffer, x, y, z, &tmp);
    tmp = c;
    fn_80125A1C(buffer, x + size[0], y, z, &tmp);
    tmp = c;
    fn_80125A1C(buffer, x, y + size[1], z, &tmp);
    tmp = c;
    fn_80125A1C(buffer, x + size[0], y + size[1], z, &tmp);
    tmp = c;
    fn_80125A1C(buffer, x, y + size[1], z + size[2], &tmp);
    tmp = c;
    fn_80125A1C(buffer, x + size[0], y + size[1], z + size[2], &tmp);
    tmp = c;
    fn_80125A1C(buffer, x, y, z + size[2], &tmp);
    tmp = c;
    fn_80125A1C(buffer, x + size[0], y, z + size[2], &tmp);
    fn_80125990(buffer, 2);
}
}

extern "C" {
extern const float lbl_802703B0;
extern const float lbl_802703B4;
extern const float lbl_802703B8;
extern const float lbl_802703BC;
extern int fn_800B5E50(void*, const void*, const void*, const void*, float);
extern int fn_800B59F4(void*, const void*, const void*, const void*, float);
extern int fn_800B5540(void*, const void*, const void*, const void*, float);
extern void fn_8011B008(void*, void*, int);

struct Vec3_80130C54 {
    float x, y, z;
    inline void Set(float a, float b, float c) {
        x = a;
        y = b;
        z = c;
    }
};
struct HitRes_80130C54 {
    float t;
    Vec3_80130C54 pt;
    int pad[4];
};

// 0x80130C54 (1148 bytes): fn_80130C54 — 3-axis AABB sphere sweep collision test.
int fn_80130C54(void* self, void* col, const Vec3_80130C54* pos, const Vec3_80130C54* vel, float radius) {
    if (radius == lbl_802703B0) {
        radius = lbl_802703B4;
    }
    float rPlusEps = radius + lbl_802703B4;
    HitRes_80130C54 res;
    Vec3_80130C54 normal;
    Vec3_80130C54* pNormal = &normal;
    pNormal->x = lbl_802703B0;
    pNormal->y = lbl_802703B0;
    pNormal->z = lbl_802703B0;
    int hit = 0;

    if (vel->x < lbl_802703B0) {
        if (pos->x + vel->x - rPlusEps <= *(float*)((char*)self + 0x38)) {
            if (fn_800B5E50(&res, pos, vel, (char*)self + 0x38, radius) != 0) {
                hit = 1;
                pNormal->Set(lbl_802703B8, lbl_802703B0, lbl_802703B0);
            }
        }
    } else if (vel->x > lbl_802703B0) {
        if (pos->x + vel->x + rPlusEps >= -*(float*)((char*)self + 0x38)) {
            Vec3_80130C54 npos;
            npos.x = -pos->x;
            npos.y = pos->y;
            npos.z = pos->z;
            Vec3_80130C54 nvel;
            nvel.x = -vel->x;
            nvel.y = vel->y;
            nvel.z = vel->z;
            if (fn_800B5E50(&res, &npos, &nvel, (char*)self + 0x38, radius) != 0) {
                hit = 1;
                Vec3_80130C54 pt = res.pt;
                pt.x = -pt.x;
                res.pt = pt;
                pNormal->Set(lbl_802703BC, lbl_802703B0, lbl_802703B0);
            }
        }
    }

    if (!hit) {
        if (vel->y < lbl_802703B0) {
            if (pos->y + vel->y - rPlusEps <= *(float*)((char*)self + 0x3c)) {
                if (fn_800B59F4(&res, pos, vel, (char*)self + 0x38, radius) != 0) {
                    hit = 1;
                    pNormal->Set(lbl_802703B0, lbl_802703B8, lbl_802703B0);
                }
            }
        } else if (vel->y > lbl_802703B0) {
            if (pos->y + vel->y + rPlusEps >= -*(float*)((char*)self + 0x3c)) {
                Vec3_80130C54 npos;
                npos.x = pos->x;
                npos.y = -pos->y;
                npos.z = pos->z;
                Vec3_80130C54 nvel;
                nvel.x = vel->x;
                nvel.y = -vel->y;
                nvel.z = vel->z;
                if (fn_800B59F4(&res, &npos, &nvel, (char*)self + 0x38, radius) != 0) {
                    hit = 1;
                    Vec3_80130C54 pt = res.pt;
                    pt.y = -pt.y;
                    res.pt = pt;
                    pNormal->Set(lbl_802703B0, lbl_802703BC, lbl_802703B0);
                }
            }
        }
    }

    if (!hit) {
        if (vel->z < lbl_802703B0) {
            if (pos->z + vel->z - rPlusEps <= *(float*)((char*)self + 0x40)) {
                if (fn_800B5540(&res, pos, vel, (char*)self + 0x38, radius) != 0) {
                    hit = 1;
                    pNormal->Set(lbl_802703B0, lbl_802703B0, lbl_802703B8);
                }
            }
        } else if (vel->z > lbl_802703B0) {
            if (pos->z + vel->z + rPlusEps >= -*(float*)((char*)self + 0x40)) {
                Vec3_80130C54 npos;
                npos.x = pos->x;
                npos.y = pos->y;
                npos.z = -pos->z;
                Vec3_80130C54 nvel;
                nvel.x = vel->x;
                nvel.y = vel->y;
                nvel.z = -vel->z;
                if (fn_800B5540(&res, &npos, &nvel, (char*)self + 0x38, radius) != 0) {
                    hit = 1;
                    Vec3_80130C54 pt = res.pt;
                    pt.z = -pt.z;
                    res.pt = pt;
                    pNormal->Set(lbl_802703B0, lbl_802703B0, lbl_802703BC);
                }
            }
        }
    }

    if (hit) {
        fn_8011B008(col, &res, 0);
        *(Vec3_80130C54*)((char*)col + 0x24) = *pNormal;
    }
    return hit;
}
}

extern "C" {
extern const float lbl_802703C0;
extern const float* fn_0x8022DBB4(const float*, const float*);
extern const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float*, const float*);
extern float x_sqrt__Ff(float);

// 0x801310D0 (468 bytes): fn_801310D0 — signed distance from point to box.
float fn_801310D0(const void* box, const float* pt) {
    float dx = (pt[0] <= lbl_802703C0) ? (-pt[0] - *(const float*)((const char*)box + 0x38)) : (pt[0] - *(const float*)((const char*)box + 0x38));
    float dy = (pt[1] <= lbl_802703C0) ? (-pt[1] - *(const float*)((const char*)box + 0x3C)) : (pt[1] - *(const float*)((const char*)box + 0x3C));
    float dz = (pt[2] <= lbl_802703C0) ? (-pt[2] - *(const float*)((const char*)box + 0x40)) : (pt[2] - *(const float*)((const char*)box + 0x40));
    float res;
    if (dx <= lbl_802703C0 && dy <= lbl_802703C0 && dz <= lbl_802703C0) {
        res = *max__H1Zf_5x_stdRCX01T1_RCX01(&dx, fn_0x8022DBB4(&dy, &dz));
    } else if (dx <= lbl_802703C0) {
        if (dy <= lbl_802703C0) {
            res = dz;
        } else if (dz <= lbl_802703C0) {
            res = dy;
        } else {
            res = x_sqrt__Ff(dy * dy + dz * dz);
        }
    } else if (dy <= lbl_802703C0) {
        if (dx <= lbl_802703C0) {
            res = dz;
        } else if (dz <= lbl_802703C0) {
            res = dx;
        } else {
            res = x_sqrt__Ff(dx * dx + dz * dz);
        }
    } else if (dz <= lbl_802703C0) {
        if (dx <= lbl_802703C0) {
            res = dy;
        } else if (dy <= lbl_802703C0) {
            res = dx;
        } else {
            res = x_sqrt__Ff(dx * dx + dy * dy);
        }
    } else {
        res = x_sqrt__Ff(dx * dx + dy * dy + dz * dz);
    }
    return res;
}
}

extern "C" {
extern float lbl_802703C4;

// 0x801312A4 (252 bytes): fn_801312A4 — AABB vs sphere intersection with
// closest-point output to *out.
int fn_801312A4(void* self, float* out, const float* pt, float r) {
    float ex = *(float*)((char*)self + 56);
    float px = pt[0];
    int hit = 0;
    float py = pt[1];
    float pz = pt[2];
    float distSq = 0.0f;
    float dx, dy, dz;
    if (px < -ex) {
        dx = px + ex;
        distSq += dx * dx;
    } else if (px > ex) {
        dx = px - ex;
        distSq += dx * dx;
    } else {
        dx = distSq;
    }
    float ey = *(float*)((char*)self + 60);
    if (py < -ey) {
        dy = py + ey;
        distSq += dy * dy;
    } else if (py > ey) {
        dy = py - ey;
        distSq += dy * dy;
    } else {
        dy = 0.0f;
    }
    float ez = *(float*)((char*)self + 64);
    if (pz < -ez) {
        dz = pz + ez;
        distSq += dz * dz;
    } else if (pz > ez) {
        dz = pz - ez;
        distSq += dz * dz;
    } else {
        dz = 0.0f;
    }
    if (distSq <= r * r) {
        hit = 1;
        out[0] = pt[0] - dx;
        out[1] = pt[1] - dy;
        out[2] = pt[2] - dz;
    }
    return hit;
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
static inline bool aabb_axis_in(float v, float e) {
    return v >= -e && v <= e;
}

// 0x80131448 (172 bytes): fn_80131448 — point-in-AABB test on X/Y/Z.
int fn_80131448(void* self, const float* pt) {
    int res = 0;
    if (aabb_axis_in(pt[0], *(float*)((char*)self + 56)) &&
        aabb_axis_in(pt[1], *(float*)((char*)self + 60)) &&
        aabb_axis_in(pt[2], *(float*)((char*)self + 64))) {
        res = 1;
    }
    return res;
}
}

extern "C" {
extern float lbl_802703D0;

// 0x801314F4 (120 bytes): fn_801314F4 — build three stack buffers
// (global-filled, doubled vector, arg field) and call fn_80130958.
void fn_801314F4(void* self, void* arg) {
    struct Vec {
        volatile float x, y, z, w;
    };
    // Keep the color and both vectors together at offsets 0, 8 and 24.
    struct Box {
        int color;
        int pad;
        Vec origin;
        float size[4];
    } box;
    box.color = *(int*)arg;
    Vec* origin = &box.origin;
    origin->x = lbl_802703D0;
    origin->z = lbl_802703D0;
    origin->y = lbl_802703D0;
    struct Extents {
        float x;
        volatile float y;
        float z;
    };
    Extents* ext = (Extents*)((char*)self + 56);
    box.size[0] = ext->x * 2.0f;
    box.size[1] = ext->y * 2.0f;
    box.size[2] = ext->z * 2.0f;
    fn_80130958(origin, &box.size, &box.color);
}
}

extern "C" {
extern float lbl_802703D4;

// 0x8013156C (164 bytes): fn_8013156C — AABB vs sphere intersection test:
// sum squared distance outside [-ext, +ext] on X/Y/Z and compare <= r*r.
int fn_8013156C(void* self, float* pt, float r) {
    // Literal zero: a named extern constant changes the f11/f12 allocation.
    float distSq = 0.0f;
    float ex = *(float*)((char*)self + 56);
    float px = pt[0];
    float py = pt[1];
    float pz = pt[2];
    if (px < -ex) {
        float d = px + ex;
        distSq += d * d;
    } else if (px > ex) {
        float d = px - ex;
        distSq += d * d;
    }
    float ey = *(float*)((char*)self + 60);
    if (py < -ey) {
        float d = py + ey;
        distSq += d * d;
    } else if (py > ey) {
        float d = py - ey;
        distSq += d * d;
    }
    float ez = *(float*)((char*)self + 64);
    if (pz < -ez) {
        float d = pz + ez;
        distSq += d * d;
    } else if (pz > ez) {
        float d = pz - ez;
        distSq += d * d;
    }
    return distSq <= r * r;
}
}

extern "C" {
}

struct TexelVec {
    float x, y, z;
    TexelVec() {}
    TexelVec(float a, float b, float c) : x(a), y(b), z(c) {}
};

static inline TexelVec operator*(const TexelVec& a, float s) {
    return TexelVec(a.x * s, a.y * s, a.z * s);
}
static inline TexelVec operator+(const TexelVec& a, const TexelVec& b) {
    return TexelVec(a.x + b.x, a.y + b.y, a.z + b.z);
}
static inline TexelVec operator/(const TexelVec& a, float s) {
    float inverse = 1.0f / s;
    return TexelVec(a.x * inverse, a.y * inverse, a.z * inverse);
}

extern "C" {
extern int lbl_8030AC2C;
extern int lbl_8030AC30;
extern int lbl_8030AC34;
extern int lbl_8030AC38;
extern int lbl_8030AC3C;
}

extern "C" {
// 0x80131610 (968 bytes): fn_80131610
void fn_80131610() {
    // S3TC colour block (8 bytes): two RGB565 end points, then 2-bit indices.
    unsigned int stride = 0;
    if (lbl_8030AC30 != 0) {
        stride = (lbl_8030AC34 - lbl_8030AC2C) / lbl_8030AC30;
    }
    int offset = (lbl_8030AC30 / 4) * (stride >> 2) * 8 + (lbl_8030AC2C / 4) * 8;
    const unsigned short* block = (const unsigned short*)(lbl_8030AC38 + offset);
    TexelVec q[4];
    int hasTransparent = 0;
    unsigned short c0 = block[0], c1 = block[1];
    q[0].x = (c0 >> 8) & 0xf8;
    q[0].y = (c0 >> 3) & 0xfc;
    q[0].z = (c0 << 3) & 0xf8;
    q[1].x = (c1 >> 8) & 0xf8;
    q[1].y = (c1 >> 3) & 0xfc;
    q[1].z = (c1 << 3) & 0xf8;
    if (c0 <= c1) {
        q[2] = (q[0] + q[1]) / 2.0f;
        q[3] = TexelVec(0.0f, 0.0f, 0.0f);
        hasTransparent = 1;
    } else {
        q[2] = (q[0] * 2.0f + q[1]) / 3.0f;
        q[3] = (q[0] + q[1] * 2.0f) / 3.0f;
    }
    block += 2;
    const unsigned char* rows = (const unsigned char*)block;
    int k = (rows[lbl_8030AC30 & 3] >> ((lbl_8030AC2C & 3) * 2)) & 3;
    lbl_8030AC3C = (((unsigned short)(int)q[k].x << 16) | ((unsigned short)(int)q[k].y << 8) |
                    (unsigned short)(int)q[k].z) &
                   ~0x100;
    if (!hasTransparent || k != 3) {
        lbl_8030AC3C |= 0xff000000;
    }
}
}

extern "C" {
// 0x801319D8 (808 bytes): fn_801319D8
void fn_801319D8() {
    // S3TC block with explicit 4-bit alpha (16 bytes): alpha rows, then colour.
    unsigned int stride = 0;
    if (lbl_8030AC30 != 0) {
        stride = (lbl_8030AC34 - lbl_8030AC2C) / lbl_8030AC30;
    }
    int offset = (lbl_8030AC30 / 4) * (stride >> 2) * 16 + (lbl_8030AC2C / 4) * 16;
    int colorOffset = offset + 8;
    int base = lbl_8030AC38;
    const unsigned short* alphaRows = (const unsigned short*)(base + offset);
    const unsigned short* block = (const unsigned short*)(base + colorOffset);
    TexelVec q[4];
    unsigned short c0 = block[0], c1 = block[1];
    q[0].x = (c0 >> 8) & 0xf8;
    q[0].y = (c0 >> 3) & 0xfc;
    q[0].z = (c0 << 3) & 0xf8;
    q[1].x = (c1 >> 8) & 0xf8;
    q[1].y = (c1 >> 3) & 0xfc;
    q[1].z = (c1 << 3) & 0xf8;
    q[2] = (q[0] * 2.0f + q[1]) / 3.0f;
    q[3] = (q[0] + q[1] * 2.0f) / 3.0f;
    block += 2;
    const unsigned char* rows = (const unsigned char*)block;
    int k = (rows[lbl_8030AC30 & 3] >> ((lbl_8030AC2C & 3) * 2)) & 3;
    int alpha = alphaRows[lbl_8030AC30 & 3] >> ((lbl_8030AC2C & 3) * 4);
    alpha <<= 28;
    alpha |= ((unsigned short)(int)q[k].x << 16) | ((unsigned short)(int)q[k].y << 8) |
             (unsigned short)(int)q[k].z;
    lbl_8030AC3C = alpha;
}
}

extern "C" {
// 0x80131D00 (1412 bytes): fn_80131D00
void fn_80131D00() {
    // S3TC block with interpolated 8-bit alpha (16 bytes): two end points and
    // sixteen 3-bit codes, then the colour block.
    unsigned int stride = 0;
    if (lbl_8030AC30 != 0) {
        stride = (lbl_8030AC34 - lbl_8030AC2C) / lbl_8030AC30;
    }
    int offset = (lbl_8030AC30 / 4) * (stride >> 2) * 16 + (lbl_8030AC2C / 4) * 16;
    int colorOffset = offset + 8;
    int base = lbl_8030AC38;
    const unsigned short* alphaBlock = (const unsigned short*)(base + offset);
    const unsigned short* block = (const unsigned short*)(base + colorOffset);
    TexelVec q[4];
    unsigned char a[8];
    a[0] = ((const unsigned char*)alphaBlock)[0];
    a[1] = ((const unsigned char*)alphaBlock)[1];
    unsigned short c0 = block[0], c1 = block[1];
    q[0].x = (c0 >> 8) & 0xf8;
    q[0].y = (c0 >> 3) & 0xfc;
    q[0].z = (c0 << 3) & 0xf8;
    q[1].x = (c1 >> 8) & 0xf8;
    q[1].y = (c1 >> 3) & 0xfc;
    q[1].z = (c1 << 3) & 0xf8;
    q[2] = (q[0] * 2.0f + q[1]) / 3.0f;
    q[3] = (q[0] + q[1] * 2.0f) / 3.0f;
    if (a[0] > a[1]) {
        a[2] = (6 * a[0] + a[1] + 3) / 7;
        a[3] = (5 * a[0] + 2 * a[1] + 3) / 7;
        a[4] = (4 * a[0] + 3 * a[1] + 3) / 7;
        a[5] = (3 * a[0] + 4 * a[1] + 3) / 7;
        a[6] = (2 * a[0] + 5 * a[1] + 3) / 7;
        a[7] = (a[0] + 6 * a[1] + 3) / 7;
    } else {
        a[2] = (4 * a[0] + a[1] + 2) / 5;
        a[3] = (3 * a[0] + 2 * a[1] + 2) / 5;
        a[4] = (2 * a[0] + 3 * a[1] + 2) / 5;
        a[5] = (a[0] + 4 * a[1] + 2) / 5;
        a[6] = 0;
        a[7] = 255;
    }
    block += 2;
    alphaBlock++;
    const unsigned char* rows = (const unsigned char*)block;
    unsigned int k = (rows[lbl_8030AC30 & 3] >> ((lbl_8030AC2C & 3) * 2)) & 3;
    unsigned int bit = ((lbl_8030AC30 & 3) * 4 + (lbl_8030AC2C & 3)) * 3;
    lbl_8030AC3C = ((unsigned short)(int)q[k].x << 16) | ((unsigned short)(int)q[k].y << 8) |
                   (unsigned short)(int)q[k].z;
    // The 3-bit code can cross a halfword, so read 32 bits around it.
    if (bit <= 15) {
        k = alphaBlock[0] | (alphaBlock[1] << 16);
    } else {
        bit -= 16;
        k = alphaBlock[1] | (alphaBlock[2] << 16);
    }
    k >>= bit;
    k &= 7;
    lbl_8030AC3C |= a[k] << 24;
}
}

struct PixelFormatInfo {
    int id;
    int hasClut;
    int indexBits;
    int entryBits;
    int colorBits;
    unsigned int mask[4];
    int shift[4];
};

struct MipEntry {
    int offset;
    int field4;
};

struct PixelBitmap {
    char* clut;
    char* pixels;
    void* field8;
    int clutSize;
    short width;
    short height;
    short physWidth;
    short physHeight;
    short field18;
    unsigned short flags;
    signed char mipCount;
    signed char format;
    unsigned char field1E;
    unsigned char hasMipTable;
};

static inline char* GetMipPixels(const PixelBitmap* bitmap, int mip) {
    if (bitmap->hasMipTable) {
        MipEntry* table = (MipEntry*)bitmap->pixels;
        return (char*)table + table[mip].offset;
    }
    return bitmap->pixels;
}

extern "C" {
extern const PixelFormatInfo lbl_80270420[];
extern PixelFormatInfo lbl_8030ACB4;
extern PixelFormatInfo lbl_8030ACE8;
extern char* lbl_8030AD1C;
extern char* lbl_8030AD20;
extern int lbl_8030AC34;
extern int lbl_8030AC38;
extern int lbl_8030AC40;
extern int lbl_8030AC44;
extern int lbl_8030AC4C;
extern int lbl_8030AC50;
extern int lbl_8030AC58;
extern int lbl_8030AC5C;
extern int lbl_8030AC84;
extern int lbl_8030AC88;
extern int lbl_8030AC8C;
extern int lbl_8030AC90;
extern int lbl_8030AC94;
extern int lbl_8030AC98;
extern int lbl_8030AC9C;
extern int lbl_8030ACA0;
extern unsigned int lbl_8030AC64;
extern unsigned int lbl_8030AC68;
extern unsigned int lbl_8030AC6C;
extern unsigned int lbl_8030AC70;
extern unsigned int lbl_8030AC74;
extern unsigned int lbl_8030AC78;
extern unsigned int lbl_8030AC7C;
extern unsigned int lbl_8030AC80;
extern void (*lbl_8030ACA4)();
extern void (*lbl_8030ACA8)();
extern void (*lbl_8030ACAC)();
extern void (*lbl_8030ACB0)();
extern void fn_80134234();
extern void fn_80134254();
extern void fn_80134278();
extern void fn_8013429C();
extern void fn_801342E0();
extern void fn_8013433C();
extern void fn_8013436C();
extern void fn_80134390();
extern void fn_801343B4();
extern void fn_80134420();
extern void fn_80134448();
extern void fn_801344A4();
extern void fn_801344C0();
extern void fn_801344DC();
extern void fn_801344F8();
extern void fn_80134518();
// Second name for lbl_8030AC38: the order of the address loads depends on the
// symbol, and this one gives retail's order.
extern int texel_base __asm__("lbl_8030AC38");

// 0x80132284 (1660 bytes): fn_80132284 — select the source and destination
// bitmaps and the pixel access functions for a conversion.
void fn_80132284(PixelBitmap* dst, PixelBitmap* src, int dstPalette, int srcPalette, int mip) {
    *(int*)&lbl_8030ACA4 = *(int*)&lbl_8030ACA8 = *(int*)&lbl_8030ACAC = *(int*)&lbl_8030ACB0 = 0;
    texel_base = lbl_8030AC44 = lbl_8030AC50 = lbl_8030AC5C = 0;
    lbl_8030AC34 = lbl_8030AC40 = lbl_8030AC4C = lbl_8030AC58 = 0;
    *(int*)&lbl_8030AD1C = 0;

    *(PixelBitmap**)&lbl_8030AD20 = dst;
    PixelFormatInfo dstFormat = lbl_80270420[dst->format];
    lbl_8030ACE8 = dstFormat;
    if (dstFormat.hasClut) {
        lbl_8030AC44 = (int)(dst->clut + (dst->clutSize * lbl_80270420[dst->format].entryBits * dstPalette) / 8);
    } else {
        char* pixels = GetMipPixels(dst, mip);
        lbl_8030AC44 = (int)pixels;
    }
    if (dstFormat.hasClut) {
        char* pixels = GetMipPixels(dst, mip);
        lbl_8030AC5C = (int)pixels;
    } else {
        char* pixels = GetMipPixels(dst, mip);
        lbl_8030AC5C = (int)pixels;
    }
    if (dstFormat.entryBits == 16) {
        lbl_8030ACA8 = fn_8013436C;
    } else if (dstFormat.entryBits == 24) {
        lbl_8030ACA8 = fn_801343B4;
    } else if (dstFormat.entryBits == 32) {
        lbl_8030ACA8 = fn_80134390;
    }
    if (dstFormat.indexBits == 4) {
        lbl_8030ACB0 = fn_80134518;
    } else if (dstFormat.indexBits == 8) {
        lbl_8030ACB0 = fn_801344F8;
    }
    lbl_8030AC74 = dstFormat.mask[0];
    lbl_8030AC78 = dstFormat.mask[1];
    lbl_8030AC7C = dstFormat.mask[2];
    lbl_8030AC80 = dstFormat.mask[3];
    lbl_8030AC94 = dstFormat.shift[0];
    lbl_8030AC98 = dstFormat.shift[1];
    lbl_8030AC9C = dstFormat.shift[2];
    lbl_8030ACA0 = dstFormat.shift[3];

    *(PixelBitmap**)&lbl_8030AD1C = src;
    PixelFormatInfo srcFormat = lbl_80270420[src->format];
    lbl_8030ACB4 = srcFormat;
    if (srcFormat.hasClut) {
        lbl_8030AC38 = (int)(src->clut + (src->clutSize * lbl_80270420[src->format].entryBits * srcPalette) / 8);
    } else {
        char* pixels = GetMipPixels(src, mip);
        lbl_8030AC38 = (int)pixels;
    }
    if (srcFormat.hasClut) {
        char* pixels = GetMipPixels(src, mip);
        lbl_8030AC50 = (int)pixels;
    } else {
        lbl_8030AC50 = 0;
    }
    if (srcFormat.entryBits == 8) {
        lbl_8030ACA4 = fn_80134234;
    } else if (srcFormat.entryBits == 16) {
        lbl_8030ACA4 = fn_80134254;
    } else if (srcFormat.entryBits == 24) {
        lbl_8030ACA4 = fn_8013429C;
    } else if (srcFormat.entryBits == 32) {
        lbl_8030ACA4 = fn_80134278;
    }
    if (srcFormat.indexBits == 4) {
        lbl_8030ACAC = fn_80134448;
    } else if (srcFormat.indexBits == 8) {
        lbl_8030ACAC = fn_80134420;
    } else if (srcFormat.indexBits == 16) {
        lbl_8030ACAC = fn_801344A4;
    } else if (srcFormat.indexBits == 24) {
        lbl_8030ACAC = fn_801344C0;
    } else if (srcFormat.indexBits == 32) {
        lbl_8030ACAC = fn_801344DC;
    }
    if (srcFormat.id == 46) {
        lbl_8030ACAC = fn_801344DC;
        lbl_8030ACA4 = fn_801342E0;
    } else if (srcFormat.id == 47) {
        lbl_8030ACAC = fn_801344DC;
        lbl_8030ACA4 = fn_8013433C;
    }
    // Formats 48 to 52 are S3TC: no alpha or 1-bit, 4-bit alpha, 8-bit alpha.
    if (srcFormat.id == 48) {
        lbl_8030ACAC = fn_801344DC;
        lbl_8030ACA4 = fn_80131610;
    } else if (srcFormat.id == 49 || srcFormat.id == 50) {
        lbl_8030ACAC = fn_801344DC;
        lbl_8030ACA4 = fn_801319D8;
    } else if (srcFormat.id == 51 || srcFormat.id == 52) {
        lbl_8030ACAC = fn_801344DC;
        lbl_8030ACA4 = fn_80131D00;
    }
    lbl_8030AC64 = srcFormat.mask[0];
    lbl_8030AC68 = srcFormat.mask[1];
    lbl_8030AC6C = srcFormat.mask[2];
    lbl_8030AC70 = srcFormat.mask[3];
    lbl_8030AC84 = srcFormat.shift[0];
    lbl_8030AC88 = srcFormat.shift[1];
    lbl_8030AC8C = srcFormat.shift[2];
    lbl_8030AC90 = srcFormat.shift[3];
}
}

extern "C" {
struct x_color_ret {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
};
extern char* lbl_8030AD1C;
extern int lbl_8030AC2C;
extern int lbl_8030AC30;
extern int lbl_8030AC34;
extern int lbl_8030AC3C;
extern int lbl_8030AC4C;
extern unsigned int lbl_8030AC64;
extern unsigned int lbl_8030AC68;
extern unsigned int lbl_8030AC6C;
extern unsigned int lbl_8030AC70;
extern int lbl_8030AC84;
extern int lbl_8030AC88;
extern int lbl_8030AC8C;
extern int lbl_8030AC90;
extern void (*lbl_8030ACA4)();
extern void (*lbl_8030ACAC)();

// 0x80132900 (472 bytes): fn_80132900 — read CLUT color at index.
x_color_ret fn_80132900(int index) {
    if ((*(unsigned short*)(lbl_8030AD1C + 0x1A) & 4) != 0) {
        int low = index & 31;
        if (low >= 8 && low <= 15) {
            index += 8;
        } else if (low >= 16 && low <= 23) {
            index -= 8;
        }
    }
    lbl_8030AC34 = index;
    lbl_8030ACA4();
    x_color_ret c;
    (void)&c;  // Keep the channel stores based on the stack color.
    c.r = (unsigned char)((lbl_8030AC84 < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC64) << -lbl_8030AC84) : (((unsigned int)lbl_8030AC3C & lbl_8030AC64) >> lbl_8030AC84));
    c.g = (unsigned char)((lbl_8030AC88 < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC68) << -lbl_8030AC88) : (((unsigned int)lbl_8030AC3C & lbl_8030AC68) >> lbl_8030AC88));
    c.b = (unsigned char)((lbl_8030AC8C < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC6C) << -lbl_8030AC8C) : (((unsigned int)lbl_8030AC3C & lbl_8030AC6C) >> lbl_8030AC8C));
    c.a = (unsigned char)((lbl_8030AC90 < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC70) << -lbl_8030AC90) : (((unsigned int)lbl_8030AC3C & lbl_8030AC70) >> lbl_8030AC90));
    if (lbl_8030AC70 == 0) {
        c.a = 0xFF;
    }
    return c;
}
}

extern "C" {
// 0x80132AD8 (500 bytes): fn_80132AD8 — read pixel color at (x, y, mip).
x_color_ret fn_80132AD8(int x, int y, int mip) {
    lbl_8030AC2C = x;
    lbl_8030AC30 = y;
    char* bmp = lbl_8030AD1C;
    int* dst = &lbl_8030AC4C;
    int stride;
    if (*(unsigned char*)(bmp + 0x1F) != 0) {
        stride = *(short*)(*(char**)(bmp + 4) + mip * 8 + 4);
    } else {
        stride = *(short*)(bmp + 0x14);
    }
    *dst = x + y * stride;
    lbl_8030ACAC();
    lbl_8030ACA4();
    x_color_ret c;
    (void)&c;  // Keep the channel stores based on the stack color.
    c.r = (unsigned char)((lbl_8030AC84 < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC64) << -lbl_8030AC84) : (((unsigned int)lbl_8030AC3C & lbl_8030AC64) >> lbl_8030AC84));
    c.g = (unsigned char)((lbl_8030AC88 < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC68) << -lbl_8030AC88) : (((unsigned int)lbl_8030AC3C & lbl_8030AC68) >> lbl_8030AC88));
    c.b = (unsigned char)((lbl_8030AC8C < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC6C) << -lbl_8030AC8C) : (((unsigned int)lbl_8030AC3C & lbl_8030AC6C) >> lbl_8030AC8C));
    c.a = (unsigned char)((lbl_8030AC90 < 0) ? (((unsigned int)lbl_8030AC3C & lbl_8030AC70) << -lbl_8030AC90) : (((unsigned int)lbl_8030AC3C & lbl_8030AC70) >> lbl_8030AC90));
    if (lbl_8030AC70 == 0) {
        c.a = 0xFF;
    }
    return c;
}
}

extern "C" {
extern int lbl_8030AC40;
extern int lbl_8030AC48;
extern unsigned int lbl_8030AC74;
extern unsigned int lbl_8030AC78;
extern unsigned int lbl_8030AC7C;
extern unsigned int lbl_8030AC80;
extern int lbl_8030AC94;
extern int lbl_8030AC98;
extern int lbl_8030AC9C;
extern int lbl_8030ACA0;
extern void (*lbl_8030ACA8)();
extern char* lbl_8030AD20;

static inline int bitmap_stride(char* bmp, int mip) {
    if (*(unsigned char*)(bmp + 0x1f) != 0) {
        return *(short*)(*(char**)(bmp + 4) + mip * 8 + 4);
    }
    return *(short*)(bmp + 0x14);
}

// 0x80132CCC (424 bytes): fn_80132CCC — pack RGBA color into target pixel
// format using global shift/mask tables and invoke pixel-writer lbl_8030ACA8.
void fn_80132CCC(int x, int y, const unsigned int* col, int mip) {
    unsigned int c = *col;
    unsigned int r = (c >> 24) & 0xff;
    unsigned int g = (c >> 16) & 0xff;
    unsigned int b = (c >> 8) & 0xff;
    unsigned int a = (unsigned char)c;
    r = (lbl_8030AC94 < 0 ? (r >> -lbl_8030AC94) : (r << lbl_8030AC94)) & lbl_8030AC74;
    g = (lbl_8030AC98 < 0 ? (g >> -lbl_8030AC98) : (g << lbl_8030AC98)) & lbl_8030AC78;
    b = (lbl_8030AC9C < 0 ? (b >> -lbl_8030AC9C) : (b << lbl_8030AC9C)) & lbl_8030AC7C;
    a = (lbl_8030ACA0 < 0 ? (a >> -lbl_8030ACA0) : (a << lbl_8030ACA0)) & lbl_8030AC80;
    unsigned int unused = ~(lbl_8030AC74 | lbl_8030AC78 | lbl_8030AC7C | lbl_8030AC80);
    lbl_8030AC40 = x + y * bitmap_stride(lbl_8030AD20, mip);
    lbl_8030AC48 = (int)(r | g | b | a | unused);
    lbl_8030ACA8();
}
}

extern "C" {
struct ClutColor {
    unsigned char r, g, b, a;
};

static inline float clut_max(float a, float b) { return a > b ? a : b; }
static inline float clut_min(float a, float b) { return a < b ? a : b; }

// Hue in radians and saturation. The caller ignores both results.
static inline void rgb_to_hue_sat(float r, float g, float b, float* hue, float* sat) {
    float high = clut_max(clut_max(r, g), b);
    float low = clut_min(clut_min(r, g), b);
    *sat = high != 0.0f ? (high - low) / high : 0.0f;
    if (*sat == 0.0f) {
        *hue = 0.0f;
    } else {
        float scale = 1.0f / (high - low);
        if (r == high) {
            *hue = (g - b) * scale;
        } else if (g == high) {
            *hue = 2.0f + (b - r) * scale;
        } else if (b == high) {
            *hue = 4.0f + (r - g) * scale;
        }
        *hue *= 1.0471976f;
        if (*hue < 0.0f) {
            *hue += 6.2831855f;
        }
    }
}

static inline void color_to_hue_sat(unsigned int c, float* hue, float* sat) {
    rgb_to_hue_sat((c >> 24) / 255.0f, ((c >> 16) & 0xff) / 255.0f, ((c >> 8) & 0xff) / 255.0f, hue, sat);
}

// 0x80132E74 (716 bytes): fn_80132E74
int fn_80132E74(const unsigned int* color, const void* clutArg, void*, int count) {
    const ClutColor* clut = (const ClutColor*)clutArg;
    unsigned int c = *color;
    float hue, sat;
    color_to_hue_sat(c, &hue, &sat);
    int bestDist = 0x4000000;
    int best = 0;
    int i;
    if ((unsigned char)c == 0) {
        for (i = 0; i < count; i++) {
            if (clut[i].a == 0) {
                return i;
            }
        }
    }
    int binaryAlpha = 1;
    for (i = 0; i < count; i++) {
        if (clut[i].a > 0 && clut[i].a < 255) {
            binaryAlpha = 0;
            break;
        }
    }
    for (i = 0; i < count; i++) {
        ClutColor entry;
        *(int*)&entry = *(const int*)&clut[i];
        if (binaryAlpha && entry.a == 0) {
            continue;
        }
        unsigned char r = c >> 24, g = c >> 16, b = c >> 8, a = c;
        int dist = (r - entry.r) * (r - entry.r) + (g - entry.g) * (g - entry.g) +
                   (b - entry.b) * (b - entry.b) + (a - entry.a) * (a - entry.a);
        if (dist <= bestDist) {
            bestDist = dist;
            best = i;
            if (bestDist <= 4) {
                break;
            }
        }
    }
    return best;
}
}

struct MipColor {
    unsigned char r, g, b, a;
    MipColor() {}
};

struct MipHsv {
    float h, s, v;
    MipHsv() {}
};

struct MipLevel {
    int offset;
    short width;
    short height;
};

extern "C" {
extern char mip_source_name[] __asm__("lbl_80270F88");
extern void* mip_alloc(int, const char*, int) __asm__("fn_801386E4");
extern void mip_free(void*) __asm__("__dt__8CPosTypeFv");
extern void x_memset__FPvii(void*, int, int);
extern void* x_memcpy_pointer(void*, void*, int);
extern void fn_8024B818(void*, int, int, int, int, void*, int, int, int);
extern void mip_resample(void*, const void*, int, int, void*, int, int) __asm__("fn_80133EB8");
extern int mip_find_color(const void*, const void*, const void*, int) __asm__("fn_80132E74");
extern MipColor mip_clut_color(int) __asm__("fn_80132900");
extern MipColor mip_get_pixel(int, int, int) __asm__("fn_80132AD8");
extern void mip_put_pixel(int, int, const void*, int) __asm__("fn_80132CCC");
extern void build_mips(PixelBitmap*, int, int, int, unsigned int*) __asm__("fn_80133140");
extern unsigned int lbl_802A6610[];
extern int lbl_8030AC60, lbl_8030AC58;
extern void (*lbl_8030ACB0)();
}

static inline void ResetBitmap(PixelBitmap* bitmap) {
    bitmap->clut = 0;
    bitmap->pixels = 0;
    bitmap->field8 = 0;
    bitmap->clutSize = 0;
    bitmap->width = 0;
    bitmap->height = 0;
    bitmap->physWidth = 0;
    bitmap->physHeight = 0;
    bitmap->field18 = -1;
    bitmap->flags = 0;
    bitmap->mipCount = 0;
    bitmap->format = -1;
    bitmap->field1E = 0;
    bitmap->hasMipTable = 0;
}

static inline void KillBitmap(PixelBitmap* bitmap) {
    if ((bitmap->flags & 1) && bitmap->pixels != 0) mip_free(bitmap->pixels);
    bitmap->pixels = 0;
    if ((bitmap->flags & 2) && bitmap->clut != 0) mip_free(bitmap->clut);
    ResetBitmap(bitmap);
}

static inline PixelBitmap* NewBitmap() {
    PixelBitmap* bitmap = (PixelBitmap*)mip_alloc(32, mip_source_name, 0);
    x_memset__FPvii(bitmap, 0, 32);
    return bitmap;
}

static inline void SetupPalettedBitmap(PixelBitmap* bitmap, int format, int width, int height, int physWidth, int physHeight, char* pixels, int size, char* clut, int clutSize, int clutCount, int mips) {
    bitmap->format = (unsigned char)format;
    if (clut != 0) {
        bitmap->mipCount = clutCount - 1;
    } else {
        bitmap->mipCount = 0;
    }
    bitmap->width = width;
    bitmap->height = height;
    bitmap->physWidth = physWidth;
    bitmap->physHeight = physHeight;
    bitmap->pixels = pixels;
    bitmap->field8 = (void*)size;
    bitmap->clut = clut;
    bitmap->clutSize = clutSize;
    bitmap->field1E = 1;
    bitmap->flags |= 0x10;
    bitmap->hasMipTable = 0;
    if (bitmap->width <= 8 || bitmap->height <= 8) mips = 0;
    if (mips != 0) build_mips(bitmap, 0, 0, 0, 0);
}

static inline float MaxOf(float a, float b) { return a > b ? a : b; }
static inline float MinOf(float a, float b) { return a < b ? a : b; }

static inline void ColorToHsv(float r, float g, float b, float& h, float& s, float& v) {
    float high = MaxOf(MaxOf(r, g), b);
    float low = MinOf(MinOf(r, g), b);
    v = high;
    s = high != 0.0f ? (high - low) / high : 0.0f;
    if (s == 0.0f) {
        h = 0.0f;
    } else {
        float scale = 1.0f / (high - low);
        if (r == high) {
            h = (g - b) * scale;
        } else if (g == high) {
            h = 2.0f + (b - r) * scale;
        } else if (b == high) {
            h = 4.0f + (r - g) * scale;
        }
        h *= 1.0471976f;
        if (h < 0.0f) h += 6.2831855f;
    }
}

static inline void PutColor(int x, int y, const MipColor& color) { mip_put_pixel(x, y, &color, 0); }
static inline int FindColor(const MipColor& color, const void* palette, const void* hsv, int count) {
    return mip_find_color(&color, palette, hsv, count);
}

static inline void PutColorIndex(int x, int y, int index, int mip) {
    PixelBitmap* bitmap = (PixelBitmap*)lbl_8030AD20;
    int* texel = &lbl_8030AC58;
    int stride;
    if (bitmap->hasMipTable) {
        stride = ((MipLevel*)bitmap->pixels)[mip].width;
    } else {
        stride = bitmap->physWidth;
    }
    lbl_8030AC60 = index;
    *texel = x + y * stride;
    lbl_8030ACB0();
}

extern "C" {
// 0x80133140 (3448 bytes): fn_80133140 — x_bitmap::BuildMips: allocate a level table plus
// levels 1..mips, resample each from the RGBA copy, optionally tint it, and write
// it back in the bitmap format (palette search when the format has a CLUT).
void fn_80133140(void* selfPtr, int mips, int align32, int tint, unsigned int* tints) {
    PixelBitmap* self = (PixelBitmap*)selfPtr;
    int w[16];
    int h[16];
    int size[16];
    int offsets[16];
    MipColor palette[256];
    MipHsv hsv[256];
    if (self->width <= 8 || self->height <= 8) return;
    int last;
    int total;
    char* data;
    int hasClut = 1;
    if (self->clut == 0) hasClut = 0;
    int w0 = self->physWidth;
    int h0 = self->physHeight;
    w[0] = w0;
    h[0] = h0;
    if (align32 == 0) {
        size[0] = ((w0 * h0 * lbl_80270420[self->format].indexBits) / 8 + 15) & ~15;
    } else {
        size[0] = ((w0 * h0 * lbl_80270420[self->format].indexBits) / 8 + 31) & ~31;
    }
    last = mips;
    total = size[0];
    int i;
    for (i = 1; i <= mips; i++) {
        w[i] = w[i - 1] >> 1;
        h[i] = h[i - 1] >> 1;
        if (align32 == 0) {
            size[i] = ((w[i] * h[i] * lbl_80270420[self->format].indexBits) / 8 + 15) & ~15;
        } else {
            size[i] = ((w[i] * h[i] * lbl_80270420[self->format].indexBits) / 8 + 31) & ~31;
        }
        total += size[i];
        if (w[i] == 8 || h[i] == 8) { last = i; break; }
    }
    int tableSize = ((last + 1) * 8 + 31) & ~31;
    total += tableSize;
    data = (char*)mip_alloc(total, mip_source_name, 0);
    if (hasClut) {
        fn_80132284(self, self, 0, 0, 0);
        for (i = 0; i <= (unsigned char)self->mipCount; i++) {
            palette[i] = mip_clut_color(i);
            ColorToHsv((float)palette[i].r, (float)palette[i].g, (float)palette[i].b, hsv[i].h, hsv[i].s, hsv[i].v);
        }
    }
    int offset = tableSize;
    char* full = (char*)mip_alloc(h0 * 4 * w0, mip_source_name, 0);
    PixelBitmap* rgba = NewBitmap();
    fn_8024B818(rgba, 42, w0, h0, 0, full, 0, 0, 0);
    fn_80132284(rgba, self, 0, 0, 0);
    int x, y;
    for (y = 0; y < h0; y++) {
        for (x = 0; x < w0; x++) {
            PutColor(x, y, mip_get_pixel(x, y, 0));
        }
    }
    PixelBitmap* from = NewBitmap();
    PixelBitmap* to = NewBitmap();
    for (i = 0; i <= last; i++) {
        offsets[i] = offset;
        if (i == 0) {
            x_memcpy_pointer(data + offset, self->pixels, size[i]);
            offset += size[i];
            continue;
        }
        unsigned int* buf = (unsigned int*)mip_alloc(w[i] * 4 * h[i], mip_source_name, 0);
        mip_resample(self, full, w[0], h[0], buf, w[i], h[i]);
        if (tint) {
            if (tints != 0) x_memcpy_pointer(lbl_802A6610, tints, 32);
            unsigned int tintColor = lbl_802A6610[i];
            int tr = tintColor >> 24, tg = (tintColor >> 16) & 0xff, tb = (tintColor >> 8) & 0xff;
            for (y = 0; y < h[i]; y++) {
                for (x = 0; x < w[i]; x++) {
                    unsigned int texel = buf[y * w[i] + x];
                    int r = texel >> 24, g = (texel >> 16) & 0xff, b = (texel >> 8) & 0xff;
                    unsigned int a = texel & 0xffff;
                    if (tints == 0) {
                        if (i <= 7) {
                            r = (r + tr * 7) / 8;
                            g = (g + tg * 7) / 8;
                            b = (b + tb * 7) / 8;
                            buf[y * w[i] + x] = (r << 24) | (g << 16) | (b << 8) | a;
                        }
                    } else if ((unsigned int)(i - 1) <= 6) {
                        buf[y * w[i] + x] = (tr << 24) | (tg << 16) | (tb << 8) | a;
                    }
                }
            }
        }
        if (hasClut) {
            SetupPalettedBitmap(from, 42, w[i], h[i], w[i], h[i], (char*)buf, w[i] * 4 * h[i], self->clut, self->clutSize, (unsigned char)self->mipCount + 1, 0);
            SetupPalettedBitmap(to, self->format, w[i], h[i], w[i], h[i], data + offsets[i], size[i], self->clut, self->clutSize, (unsigned char)self->mipCount + 1, 0);
            fn_80132284(to, from, 0, 0, 0);
            for (y = 0; y < h[i]; y++) {
                for (x = 0; x < w[i]; x++) {
                    PutColorIndex(x, y, FindColor(mip_get_pixel(x, y, 0), palette, hsv, (unsigned char)self->mipCount + 1), 0);
                }
            }
        } else {
            fn_8024B818(from, 42, w[i], h[i], 0, buf, 0, 0, hasClut);
            fn_8024B818(to, self->format, w[i], h[i], 0, data + offsets[i], 0, 0, hasClut);
            fn_80132284(to, from, 0, 0, 0);
            for (y = 0; y < h[i]; y++) {
                for (x = 0; x < w[i]; x++) {
                    PutColor(x, y, mip_get_pixel(x, y, 0));
                }
            }
        }
        mip_free(buf);
        KillBitmap(from);
        KillBitmap(to);
        offset += size[i];
    }
    KillBitmap(rgba);
    mip_free(rgba);
    mip_free(from);
    mip_free(to);
    mip_free(full);
    if (self->flags & 1) mip_free(self->pixels);
    self->field8 = (void*)total;
    self->pixels = data;
    self->hasMipTable = last;
    for (i = 0; i <= last; i++) {
        ((MipLevel*)data)[i].offset = offsets[i];
        ((MipLevel*)data)[i].width = w[i];
        ((MipLevel*)data)[i].height = h[i];
    }
}
}

extern "C" {
// 0x80133EB8 (460 bytes): fn_80133EB8 — box-filter RGBA mipmap downsampler.
void fn_80133EB8(void* self, const unsigned int* src, int srcW, int srcH, unsigned int* dst, int dstW, int dstH) {
    (void)self;
    int scaleY = srcH / dstH;
    int scaleX = srcW / dstW;
    int blockArea = scaleX * scaleY;
    for (int y = 0; y < dstH; y++) {
        for (int x = 0; x < dstW; x++) {
            const unsigned int* block = src + (y * scaleY) * srcW + x * scaleX;
            int rSum = 0, gSum = 0, bSum = 0, aSum = 0;
            int rZero = 0, gZero = 0, bZero = 0;
            int nOpaque = 0, nZero = 0;
            int punchThrough = 1;
            for (int sy = 0; sy < scaleY; sy++) {
                for (int sx = 0; sx < scaleX; sx++) {
                    unsigned int px = block[sy * srcW + sx];
                    unsigned int a = px >> 24;
                    unsigned int r = (px >> 16) & 0xFF;
                    unsigned int g = (px >> 8) & 0xFF;
                    unsigned int b = px & 0xFF;
                    aSum += a;
                    if (a > 0 && a < 255) {
                        punchThrough = 0;
                    }
                    if (a != 0) {
                        rSum += r;
                        gSum += g;
                        bSum += b;
                        nOpaque++;
                    } else {
                        rZero += r;
                        gZero += g;
                        bZero += b;
                        nZero++;
                    }
                }
            }
            int outA = aSum / blockArea;
            int outR, outG, outB;
            if (punchThrough) {
                if (outA > 127) {
                    outA = 255;
                    outR = rSum / nOpaque;
                    outG = gSum / nOpaque;
                    outB = bSum / nOpaque;
                } else {
                    outA = 0;
                    outR = rZero / nZero;
                    outG = gZero / nZero;
                    outB = bZero / nZero;
                }
            } else {
                outR = rSum / nOpaque;
                outG = gSum / nOpaque;
                outB = bSum / nOpaque;
            }
            dst[y * dstW + x] = (outA << 24) | (outR << 16) | (outG << 8) | outB;
        }
    }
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

extern "C" {
// 0x801340FC (236 bytes): x_bitmap::SetupBitmap — retail :: name via safe-name
// wrapper + sym_fixups rename.
void safe_x_bitmap_setup_bitmap(void* selfPtr, int fmt, int w, int h, int pw, int ph, int flag1, void* dataPtr,
                                int arg9, int flag2, int arg11, int clutSize, int clutCount, int mipCount) {
    char* self = (char*)selfPtr;
    *(unsigned char*)(self + 0x1d) = (unsigned char)fmt;
    if (clutSize != 0) {
        *(unsigned char*)(self + 0x1c) = (unsigned char)(clutCount - 1);
    } else {
        *(unsigned char*)(self + 0x1c) = 0;
    }
    *(short*)(self + 0x10) = (short)w;
    *(short*)(self + 0x12) = (short)h;
    *(short*)(self + 0x14) = (short)pw;
    *(short*)(self + 0x16) = (short)ph;
    *(int*)(self + 0x0) = clutSize;
    *(int*)(self + 0x4) = arg9;
    *(void**)(self + 0x8) = dataPtr;
    *(int*)(self + 0xc) = arg11;
    *(unsigned char*)(self + 0x1e) = 1;
    if (flag1 != 0) {
        *(unsigned short*)(self + 0x1a) |= 1;
    }
    if (flag2 != 0) {
        *(unsigned short*)(self + 0x1a) |= 2;
    }
    *(unsigned char*)(self + 0x1f) = 0;
    *(unsigned short*)(self + 0x1a) |= 0x10;
    if (*(short*)(self + 0x10) <= 8 || *(short*)(self + 0x12) <= 8) {
        mipCount = 0;
    }
    if (mipCount != 0) {
        fn_80133140(selfPtr, mipCount, 0, 0, 0);
    }
}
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
    int* w = (int*)p;
    *(unsigned short*)(p + 0x10) = width;
    *(unsigned short*)(p + 0x12) = height;
    p[0x1d] = format;
    p[0x1c] = 0;
    *(unsigned short*)(p + 0x14) = width;
    *(unsigned short*)(p + 0x16) = height;
    p[0x1e] = 1;
    *(unsigned short*)(p + 0x1a) = flags;
    w[1] = 0;
    w[2] = 0;
    w[0] = 0;
    w[3] = 0;
    p[0x1f] = 0;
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
    ((unsigned char*)(3u * lbl_8030AC40 + lbl_8030AC44))[0] = (lbl_8030AC48 & 0xFF0000) >> 16;
    ((unsigned char*)(3u * lbl_8030AC40 + lbl_8030AC44))[1] = (lbl_8030AC48 & 0xFF00) >> 8;
    ((unsigned char*)(3u * lbl_8030AC40 + lbl_8030AC44))[2] = *(unsigned char*)((char*)&lbl_8030AC48 + 3);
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
        unsigned char* p = (unsigned char*)lbl_8030AC5C + (state >> 1);
        *p = (unsigned char)((*p & 0xF0) | (lbl_8030AC63 & 0x0F));
    } else {
        unsigned char* p = (unsigned char*)lbl_8030AC5C + (state >> 1);
        *p = (unsigned char)((*p & 0x0F) | ((lbl_8030AC63 & 0x0F) << 4));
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
static inline void reset_bitmap_header(void* self) {
    char* s = (char*)self;
    *(int*)(s + 0) = 0;
    *(int*)(s + 4) = 0;
    *(int*)(s + 8) = 0;
    *(int*)(s + 12) = 0;
    *(short*)(s + 16) = 0;
    *(short*)(s + 18) = 0;
    *(short*)(s + 20) = 0;
    *(short*)(s + 22) = 0;
    *(short*)(s + 24) = -1;
    *(short*)(s + 26) = 0;
    *(signed char*)(s + 28) = 0;
    *(signed char*)(s + 29) = -1;
    *(signed char*)(s + 30) = 0;
    *(signed char*)(s + 31) = 0;
}

// 0x80134598 (72 bytes): Reset__8x_bitmapFv — x_bitmap::Reset: clear the four
// word fields (0x00-0x0c), the halfword fields 0x10-0x16 and 0x1a, the flag
// halfword 0x18 = -1, byte 0x1c = 0, 0x1d = -1, 0x1e = 0 and 0x1f = 0.
void Reset__8x_bitmapFv(void* self) {
    reset_bitmap_header(self);
}
}

extern "C" {
// 0x801345E0 (172 bytes): fn_801345E0 — x_bitmap::Kill: free owned pixel/clut
// buffers via __dt__8CPosTypeFv and reset all header fields.
void fn_801345E0(void* self) {
    char* s = (char*)self;
    if ((*(unsigned short*)(s + 26) & 1) && *(void**)(s + 4) != 0) {
        __dt__8CPosTypeFv(*(void**)(s + 4));
    }
    *(void**)(s + 4) = 0;
    if ((*(unsigned short*)(s + 26) & 2) && *(void**)s != 0) {
        __dt__8CPosTypeFv(*(void**)s);
    }
    reset_bitmap_header(self);
}
}

extern "C" {
extern void* x_memcpy_pointer(void*, void*, int);
// 0x8013468C (108 bytes): fn_8013468C — x_bitmap::Load(const void*).
int fn_8013468C(void* self, char* arg) {
    if (self != arg) {
        x_memcpy_pointer(self, arg, 32);
    }
    arg += 32;
    *(void**)((char*)self + 4) = arg;
    arg += *(int*)((char*)self + 8);
    if (*(int*)((char*)self + 12) > 0) {
        *(void**)self = arg;
    }
    *(unsigned short*)((char*)self + 26) &= 0x1FC;
    return 1;
}
}

extern "C" {
extern int (*lbl_802A6738)(void*, void*, int);
extern char lbl_80270F88[];
extern void* fn_801386E4(void*, void*, void*);

struct BitmapFile {
    void* clut;
    void* pixels;
    int pixelSize;
    int clutSize;
};

static inline void* bitmap_alloc(int size) {
    return fn_801386E4((void*)size, (void*)lbl_80270F88, 0);
}

// 0x801346F8 (184 bytes): fn_801346F8 — x_bitmap::Load: read 32-byte header
// via lbl_802A6738, allocate and read pixel buffer (+4/+8) and optional clut
// buffer (+0/+12).
int fn_801346F8(void* self, void* file) {
    BitmapFile* bitmap = (BitmapFile*)self;
    lbl_802A6738(file, bitmap, 32);
    lbl_802A6738(file, bitmap->pixels = bitmap_alloc(bitmap->pixelSize), bitmap->pixelSize);
    if (bitmap->clutSize > 0) {
        lbl_802A6738(file, bitmap->clut = bitmap_alloc(bitmap->clutSize), bitmap->clutSize);
    }
    return 1;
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
extern unsigned short safe_bmask_218[];
extern const float lbl_80271090;
extern const float lbl_80271094;
extern const double lbl_80271098;

// 0x80134800 (220 bytes): x_floor__Ff — IEEE-754 float floor/ceil bit-masking.
float x_floor__Ff(float x) {
    union {
        float f;
        unsigned short h[2];
    } u;
    u.f = x;
    unsigned short* p = &u.h[1];
    int bits = ((u.h[0] >> 7) & 0xff) - 0x7f;
    float r;
    if (bits < 0) {
        r = lbl_80271090;
        if (x < r) {
            r = lbl_80271094;
        }
    } else {
        bits = 23 - bits;
        while (bits > 15) {
            *p-- = 0;
            bits -= 16;
        }
        if (bits > 0) {
            *p &= safe_bmask_218[bits];
        }
        if (x < lbl_80271090 && u.f != x) {
            u.f = (float)((double)u.f - lbl_80271098);
        }
        r = u.f;
    }
    if (r < x) {
        r = (float)((double)r + lbl_80271098);
    }
    return r;
}
}

extern "C" {
extern const float lbl_802710A0;
extern const float lbl_802710A4;
extern const double lbl_802710A8;

static inline float fmod_floor(float q) {
    union {
        float f;
        unsigned short h[2];
    } u;
    u.f = q;
    unsigned short* p = &u.h[1];
    int exp = ((u.h[0] >> 7) & 0xff) - 0x7f;
    if (exp < 0) {
        return (q < lbl_802710A0) ? lbl_802710A4 : lbl_802710A0;
    }
    exp = 23 - exp;
    while (exp > 15) {
        *p-- = 0;
        exp -= 16;
    }
    if (exp > 0) {
        *p &= safe_bmask_218[exp];
    }
    if (q < lbl_802710A0 && u.f != q) {
        u.f = (float)((double)u.f - lbl_802710A8);
    }
    return u.f;
}

// 0x801348DC (268 bytes): x_fmod__Fff
float x_fmod__Fff(float x, float y) {
    float q = x / y;
    float r = x;
    if (q < lbl_802710A0) {
        r -= x_floor__Ff(q) * y;
    } else {
        r -= fmod_floor(q) * y;
    }
    return r;
}
}

extern "C" {
extern const float lbl_802710B0;
extern float lbl_8030AD30;
extern const float lbl_802710B4;
extern const float lbl_802710B8;
extern const float lbl_802710BC;
extern const float lbl_802710C0;
extern const float lbl_802710C4;
extern const float lbl_802710C8;
extern const float lbl_802710CC;
extern const float lbl_802710D0;
extern const float lbl_802710D4;
extern const float lbl_802710D8;
extern const float lbl_802710DC;
extern const float lbl_802710E8;
extern const float lbl_802710EC;
extern const float lbl_802710F0;

// 0x801349E8 (360 bytes): x_log__Ff
float x_log__Ff(float x) {
    if (x <= lbl_802710B0) {
        return -lbl_8030AD30;
    }
    int e;
    if (x != lbl_802710B0) {
        union {
            float f;
            struct {
                unsigned int sign : 1;
                unsigned int exp : 8;
                unsigned int mant : 23;
            } b;
        } u;
        u.f = x;
        e = (int)u.b.exp - 0x7E;
        u.b.exp = 0x7E;
        x = u.f;
    } else {
        e = 0;
        x = lbl_802710B0;
    }
    if (x < lbl_802710B4) {
        e -= 1;
        x = (x + x) - lbl_802710B8;
    } else {
        x = x - lbl_802710B8;
    }
    float p = x * lbl_802710BC - lbl_802710C0;
    p = p * x + lbl_802710C4;
    p = p * x - lbl_802710C8;
    p = p * x + lbl_802710CC;
    p = p * x - lbl_802710D0;
    p = p * x + lbl_802710D4;
    p = p * x - lbl_802710D8;
    p = p * x + lbl_802710DC;
    p = p * x;
    float x2 = x * x;
    float r = p * x2;
    float fe;
    if (e != 0) {
        fe = (float)e;
        r += fe * lbl_802710E8;
    }
    r += x2 * lbl_802710EC;
    x2 = x + r;
    if (e != 0) {
        x2 += fe * lbl_802710F0;
    }
    return x2;
}
}

extern "C" {
extern const float lbl_802710F4;
extern const float lbl_802710F8;
extern float lbl_8030AD30;

// 0x80134B50 (212 bytes): x_ldexp__Ffi — IEEE-754 single-precision ldexp.
float x_ldexp__Ffi(float x, int exp) {
    unsigned short* p = (unsigned short*)&x;
    int e = (p[0] >> 7) & 0xFF;
    if (e == 0) {
        do {
            if (x == lbl_802710F4) {
                return lbl_802710F4;
            }
            if (exp > 0) {
                x += x;
                exp--;
            }
            if (exp < 0) {
                if (exp < -24) {
                    return lbl_802710F4;
                }
                x *= lbl_802710F8;
                exp++;
            }
            if (exp == 0) {
                return x;
            }
            e = (p[0] >> 7) & 0xFF;
        } while (e == 0);
    }
    e += exp;
    if (e > 255) {
        return lbl_8030AD30;
    }
    p[0] &= 0x807F;
    if (e <= 0) {
        return lbl_802710F4;
    }
    p[0] |= (unsigned short)((e & 0xFF) << 7);
    return x;
}
}

extern "C" {
extern const float lbl_80271140[], lbl_80271184[], lbl_802711A8[];
extern float x_ldexp__Ffi(float, int);
}

static inline float PowFloor(float x) {
    union {
        float f;
        unsigned short h[2];
    } u;
    u.f = x;
    unsigned short* p = u.h;
    p++;
    int bits = ((u.h[0] >> 7) & 0xff) - 0x7f;
    if (bits < 0) {
        if (x < 0.0f) return -1.0f;
        return 0.0f;
    }
    bits = 23 - bits;
    while (bits > 15) {
        *p-- = 0;
        bits -= 16;
    }
    if (bits > 0) *p &= safe_bmask_218[bits];
    if (x < 0.0f && u.f != x) u.f = (float)((double)u.f - 1.0);
    return u.f;
}
static inline float PowFrexp(float x, int& e) {
    if (x != 0.0f) {
        union {
            float f;
            struct {
                unsigned int sign : 1;
                unsigned int exp : 8;
                unsigned int mant : 23;
            } b;
        } u;
        u.f = x;
        e = (int)u.b.exp - 0x7E;
        u.b.exp = 0x7E;
        return u.f;
    }
    e = 0;
    return 0.0f;
}
static inline float PowReduce(float x) {
    return PowFloor(x * 16.0f) * 0.0625f;
}

extern "C" {
// 0x80134C24 (2052 bytes): x_pow__Fff — Cephes powf: table-driven log2, then exp2.
float x_pow__Fff(float x, float y) {
    int negative = 0;
    int e;
    float w = PowFloor(y);
    if (x <= 0.0f) {
        if (x == 0.0f) {
            if (y == 0.0f) return 1.0f;
            return 0.0f;
        }
        if (w != y) return 0.0f;
        negative = 1;
        if (x < 0.0f) x = -x;
    }
    x = PowFrexp(x, e);
    int i = 1;
    if (x <= lbl_80271140[9]) i = 9;
    if (x <= lbl_80271140[i + 4]) i += 4;
    if (x <= lbl_80271140[i + 2]) i += 2;
    if (x >= lbl_80271140[1]) i = -1;
    i += 1;
    x -= lbl_80271140[i];
    x -= lbl_80271184[i >> 1];
    x *= lbl_802711A8[i];
    float z = x * x;
    w = (((x * -0.1663883f + 0.20037703f) * x - 0.25000063f) * x + 0.3333331f) * x * z;
    w -= 0.5f * z;
    w = w + w * 0.44269505f;
    z = w + x * 0.44269505f;
    z = z + x;
    w = (float)-i;
    w = (float)(w * 0.0625);
    w += (float)e;
    float ya = PowReduce(y);
    float yb = y - ya;
    float W = z * y + w * yb;
    float Wa = PowReduce(W);
    float Wb = W - Wa;
    W = Wa + w * ya;
    Wa = PowReduce(W);
    float u = W - Wa;
    W = Wb + u;
    Wb = PowReduce(W);
    w = (Wa + Wb) * 16.0f;
    if (w > 2048.0f) return lbl_8030AD30;
    if (w < -2.4e+03f) return -lbl_8030AD30;
    e = (int)w;
    Wb = W - Wb;
    if (Wb > 0.0f) {
        e += 1;
        Wb -= 0.0625f;
    }
    z = (((Wb * 0.009416994f + 0.055493563f) * Wb + 0.24022628f) * Wb + 0.6931472f) * Wb;
    if (e < 0) i = -(-e >> 4);
    else i = (e >> 4) + 1;
    e = (i << 4) - e;
    w = lbl_80271140[e];
    z = w + w * z;
    z = x_ldexp__Ffi(z, i);
    if (negative) {
        w = 2.0f * PowFloor(w * 0.5f);
        if (w != y) z = -z;
    }
    return z;
}
}

extern "C" {
extern double fn_80136470(double, int*);
extern const double lbl_80271250;
extern double lbl_8030AD28;
extern const double lbl_80271258;
extern const double lbl_80271260;
extern const double lbl_80271268;
extern const double lbl_80271270;
extern const double lbl_80271278;
extern const double lbl_80271280;
extern const double lbl_80271288;
extern const double lbl_80271290;
extern const double lbl_80271298;
extern const double lbl_802712A0;
extern const double lbl_802712A8;

// 0x80135428 (284 bytes): fn_80135428 — double-precision natural logarithm.
double fn_80135428(double x) {
    if (x <= 0.0) {
        return lbl_8030AD28;
    }
    int n;
    double m = fn_80136470(x, &n);
    double znum;
    if (m > 0.7071067811865476) {
        znum = m - 0.5;
        znum -= 0.5;
        m = m * 0.5 + 0.5;
    } else {
        n -= 1;
        znum = m - 0.5;
        m = znum * 0.5 + 0.5;
    }
    double z = znum / m;
    double z2 = z * z;
    double num = (z2 * -0.7895611288749126 + 16.383943563021536) * z2 - 64.12494342374558;
    double den = ((z2 - 35.66797773903465) * z2 + 312.03222091924533) * z2 - 769.4993210849487;
    double r = z + z * (z2 * num / den);
    double dn = (double)n;
    return dn * 0.693359375 + (dn * -0.00021219444005469057 + r);
}
}

extern "C" {
extern double fn_801358E8(double, int);
extern const double lbl_802712B0;
extern const double lbl_802712B8;
extern const double lbl_802712C0;
extern const double lbl_802712C8;
extern const double lbl_802712D8;
extern const double lbl_802712E0;
extern const double lbl_802712E8;
extern const double lbl_802712F0;
extern const double lbl_802712F8;
extern const double lbl_80271300;
extern const double lbl_80271308;
extern const double lbl_80271310;

// 0x80135544 (304 bytes): fn_80135544 — double-precision exp(x).
double fn_80135544(double x) {
    if (x > lbl_802712B0 && x < lbl_802712B8) {
        return lbl_802712C0;
    }
    double y = x * lbl_802712C8;
    int n = (int)y;
    if (n < 0) {
        n -= 1;
    }
    if (y - (double)n >= lbl_802712D8) {
        n += 1;
    }
    double dn = (double)n;
    double g = (x - dn * lbl_802712E0) + dn * lbl_802712E8;
    double z = g * g;
    double p = ((z * lbl_802712F0 + lbl_802712F8) * z + lbl_80271300) * g;
    double q = (z * lbl_80271308 + lbl_80271310) * z + lbl_802712D8;
    return fn_801358E8(p / (q - p) + lbl_802712D8, n + 1);
}
}

extern "C" {
extern const double lbl_80271318;
extern const double lbl_80271320;
extern const double lbl_80271330;
extern const double lbl_80271338;

// 0x80135674 (324 bytes): fn_80135674 — double-precision pow(x, y).
double fn_80135674(double x, double y) {
    if (y == lbl_80271318) {
        return lbl_80271320;
    }
    if (x == lbl_80271318) {
        if (y < lbl_80271318) {
            return lbl_8030AD28;
        }
        return lbl_80271318;
    }
    if (x < lbl_80271318) {
        int iy = (int)y;
        if ((double)iy == y) {
            double r = fn_80135428(-x) * y;
            if (iy & 1) {
                return -fn_80135544(r);
            }
            return fn_80135544(r);
        }
        iy = (int)(lbl_80271320 / y);
        double diff = y - (double)iy * y;
        if (diff > lbl_80271330 && diff < lbl_80271338 && (iy & 1)) {
            goto neg_pow;
        }
        return lbl_8030AD28;
    neg_pow:
        return -fn_80135544(fn_80135428(-x) * y);
    }
    return fn_80135544(fn_80135428(x) * y);
}
}

extern "C" {
extern const double lbl_80271358;
extern const double lbl_80271360;
extern const double lbl_80271368;

static inline double modf_floor_pos(double x) {
    if (x != x || x >= lbl_80271360) {
        return x;
    }
    if (x < lbl_80271358) {
        double y = -x;
        if (y != y || y >= lbl_80271360) {
            return x;
        }
        double t = (y + lbl_80271360) - lbl_80271360;
        if (y > t) {
            return -(t + lbl_80271368);
        }
        return -t;
    }
    double t = (x + lbl_80271360) - lbl_80271360;
    if (x < t) {
        return t - lbl_80271368;
    }
    return t;
}

static inline double modf_ceil_neg(double x) {
    if (x != x || x >= lbl_80271360) {
        return x;
    }
    if (x < lbl_80271358) {
        double y = -x;
        if (y != y || y >= lbl_80271360) {
            return x;
        }
        double t = (y + lbl_80271360) - lbl_80271360;
        if (y < t) {
            return -(t - lbl_80271368);
        }
        return -t;
    }
    double t = (x + lbl_80271360) - lbl_80271360;
    if (x > t) {
        return t + lbl_80271368;
    }
    return t;
}

// 0x801357B8 (304 bytes): fn_801357B8 — double modf(x, iptr).
double fn_801357B8(double x, double* iptr) {
    if (x > lbl_80271358) {
        *iptr = modf_floor_pos(x);
    } else {
        *iptr = modf_ceil_neg(x);
    }
    return x - *iptr;
}
}

extern "C" {
extern const double lbl_80271370;
extern const double lbl_80271378;
extern const double lbl_80271380;

struct DoubleBits {
    unsigned int sign : 1;
    unsigned int exp : 11;
    unsigned int mant_hi : 20;
    unsigned int mant_lo;
};

// 0x801358E8 (328 bytes): fn_801358E8 — double-precision ldexp(x, exp).
double fn_801358E8(double x, int exp) {
    DoubleBits* bits = (DoubleBits*)&x;
    int e = bits->exp;
    if (e != 0) {
        if ((unsigned int)e <= 0x7FE) {
            e += exp;
            if (e != 0) {
                if ((unsigned int)e <= 0x7FE) {
                    bits->exp = e;
                    return x;
                }
                if (exp >= 0) {
                overflow:
                    unsigned int sign = bits->sign;
                    x = lbl_80271370;
                    bits->sign = sign;
                    return lbl_8030AD28;
                }
                if ((unsigned int)e <= (unsigned int)-54) {
                    unsigned int sign = bits->sign;
                    x = lbl_80271378;
                    bits->sign = sign;
                    return x;
                }
            }
            bits->exp = 1;
            x *= fn_801358E8(lbl_80271380, e - 1);
            return x;
        }
        if (bits->mant_hi == 0 && bits->mant_lo == 0) {
            if (exp >= 0) {
                goto overflow;
            }
            return x;
        }
        return x;
    }
    if (bits->mant_hi != 0 || bits->mant_lo != 0) {
        return fn_801358E8(x * fn_801358E8(lbl_80271380, 53), exp - 53);
    }
    return x;
}
}

extern "C" {
extern float x_ModAngle__Ff(float);
extern const float lbl_80271388;
extern const float lbl_8027138C;
extern const float lbl_80271390;
extern const float lbl_80271394;
extern const float lbl_80271398;
extern const float lbl_8027139C;
extern const float lbl_802713A0;
extern const float lbl_802713A4;
extern const float lbl_802713A8;
extern const float lbl_802713AC;
extern const float lbl_802713B0;
extern const float lbl_802713B4;

// 0x80135A30 (272 bytes): x_sin__Ff — range-reduced minimax sine approximation.
float x_sin__Ff(float x) {
    float sign = lbl_80271388;
    if (x < lbl_8027138C || x > lbl_80271390) {
        x = x_ModAngle__Ff(x);
    }
    while (x < lbl_80271394) {
        x += lbl_80271398;
    }
    while (x >= lbl_8027139C) {
        x -= lbl_80271398;
    }
    if (x > lbl_802713A0) {
        x -= lbl_802713A4;
        sign = lbl_802713A8;
    }
    float x2 = x * x;
    float r = lbl_80271388 + ((lbl_802713B0 + x2 * lbl_802713B4) * x2 - lbl_802713AC) * x2;
    return sign * (r * x);
}
}

// Reciprocal square root: Gekko estimate plus one Newton step. Retail does this
// (and the square root below) with hand-written paired-single assembly.

static inline PairedFloat PairedInvSqrt(float x) {
    PairedFloat value = (PairedFloat)x;
    PairedFloat estimate = __builtin_ps_rsqrte(value);
    PairedFloat square = __builtin_ps_mul(estimate, estimate);
    PairedFloat half = __builtin_ps_mul(estimate, (PairedFloat)0.5f);
    square = __builtin_ps_mul(value, square);
    square = __builtin_ps_sub((PairedFloat)3.0f, square);
    return __builtin_ps_mul(square, half);
}

static inline float PairedSqrt(float x) {
    if (x <= 0.0f) return 0.0f;
    PairedFloat inverse = PairedInvSqrt(x);
    PairedFloat root = __builtin_ps_res(inverse);
    PairedFloat twice = __builtin_ps_mul(root, (PairedFloat)2.0f);
    root = __builtin_ps_mul(root, root);
    root = __builtin_ps_mul(root, inverse);
    return (float)__builtin_ps_sub(twice, root);
}

extern "C" {
// 0x80135B40 (236 bytes): x_asin__Ff — polynomial arcsine:
// sign * (PI/2 - sqrt(1 - |x|) * p(|x|)), |x| clamped to 1.
float x_asin__Ff(float x) {
    float sign = 1.0f;
    if (x < 0.0f) {
        sign = -1.0f;
        x = -x;
    }
    if (x > 1.0f) x = 1.0f;
    float p = x * -0.011680528f + 0.03089188f;
    p = p * x - 0.050174303f;
    p = p * x + 0.08897899f;
    p = p * x - 0.2145988f;
    p = p * x + 1.5707963f;
    return sign * (1.5707964f - PairedSqrt(1.0f - x) * p);
}
}

extern "C" {
extern const float lbl_802713EC;
extern const float lbl_802713F0;
extern const float lbl_802713F4;
extern const float lbl_802713F8;
extern const float lbl_802713FC;
extern const float lbl_80271400;
extern const float lbl_80271404;
extern const float lbl_80271408;
extern const float lbl_8027140C;
extern const float lbl_80271410;
extern const float lbl_80271414;
extern const float lbl_80271418;
extern const float lbl_8027141C;
extern const float lbl_80271420;
extern const float lbl_80271424;
extern const float lbl_80271428;
extern const float lbl_8027142C;
extern const float lbl_802A663C[];

// 0x80135C2C (464 bytes): x_atan2__Fff
float x_atan2__Fff(float y, float x) {
    if (x > lbl_802713EC && x < lbl_802713F0) {
        x = lbl_802713F4;
    }
    if (y > lbl_802713EC && y < lbl_802713F0) {
        y = lbl_802713F4;
    }
    if (x == lbl_802713F4 && y == lbl_802713F4) {
        return lbl_802713F4;
    }
    if (x == lbl_802713F4) {
        if (y >= lbl_802713F4) {
            return lbl_802713F8;
        }
        return lbl_802713FC;
    }
    if (y == lbl_802713F4) {
        if (x >= lbl_802713F4) {
            return lbl_802713F4;
        }
        return lbl_80271400;
    }
    int quad = 0;
    if (x < lbl_802713F4) {
        quad = 1;
    }
    if (y < lbl_802713F4) {
        quad |= 2;
    }
    float q = y / x;
    float aq = (quad == 0 || quad == 3) ? q : -q;
    if (aq < lbl_802713F0) {
        return lbl_802A663C[quad];
    }
    float s;
    if (q < lbl_802713F4) {
        s = lbl_80271404;
    } else {
        s = lbl_80271408;
    }
    float t = q * s;
    float z = (t - lbl_80271408) / (t + lbl_80271408);
    float z2 = z * z;
    float r = z2 * lbl_8027140C + lbl_80271410;
    r = r * z2 - lbl_80271414;
    r = r * z2 + lbl_80271418;
    r = r * z2 - lbl_8027141C;
    r = r * z2 + lbl_80271420;
    r = r * z2 - lbl_80271424;
    r = r * z2 + lbl_80271428;
    r = r * z + lbl_8027142C;
    return r * s + lbl_802A663C[quad];
}
}

extern "C" {
extern const float lbl_80271430;
extern const float lbl_80271434;
extern const float lbl_80271438;
extern const float lbl_8027143C;
extern const float lbl_80271440;
extern const float lbl_80271444;
extern const float lbl_80271448;
extern const float lbl_8027144C;
extern const float lbl_80271450;
extern const float lbl_80271454;
extern const float lbl_80271458;

// 0x80135DFC (328 bytes): x_sincos__FfRfRf
void x_sincos__FfRfRf(float x, float* s, float* c) {
    if (x < lbl_80271430 || x > lbl_80271434) {
        x = x_ModAngle__Ff(x);
    }
    while (x < lbl_80271438) {
        x += lbl_8027143C;
    }
    while (x >= lbl_8027143C) {
        x -= lbl_8027143C;
    }
    float cx;
    if (x < lbl_80271440) {
        cx = lbl_80271440 - x;
    } else if (x < lbl_80271444) {
        cx = lbl_80271440 - x;
        x = lbl_80271444 - x;
    } else if (x < lbl_80271448) {
        cx = x - lbl_80271448;
        x = lbl_80271444 - x;
    } else {
        cx = x - lbl_80271448;
        x = x - lbl_8027143C;
    }
    float x2 = x * x;
    float cx2 = cx * cx;
    *s = (((x2 * lbl_80271458 + lbl_80271454) * x2 - lbl_80271450) * x2 + lbl_8027144C) * x;
    *c = (((cx2 * lbl_80271458 + lbl_80271454) * cx2 - lbl_80271450) * cx2 + lbl_8027144C) * cx;
}
}

extern "C" {
extern float x_floor__Ff(float);
extern const float lbl_8027145C;
extern const float lbl_80271460;
extern const float lbl_80271464;
extern const double lbl_80271468;

static inline float x_round_floor_inline(float v) {
    union {
        float f;
        unsigned short s[2];
    } u;
    u.f = v;
    unsigned short* p = &u.s[1];
    int bits = ((u.s[0] >> 7) & 0xFF) - 0x7F;
    if (bits < 0) {
        if (v < lbl_8027145C) {
            return lbl_80271464;
        }
        return lbl_8027145C;
    }
    bits = 23 - bits;
    while (bits > 15) {
        *p-- = 0;
        bits -= 16;
    }
    if (bits > 0) {
        *p &= safe_bmask_218[bits];
    }
    if (v < lbl_8027145C && u.f != v) {
        u.f = (float)((double)u.f - lbl_80271468);
    }
    return u.f;
}

// 0x80135F44 (308 bytes): x_round__Fff
float x_round__Fff(float x, float y) {
    float q = x / y;
    if (q < lbl_8027145C) {
        float r = x_floor__Ff(q - lbl_80271460);
        x -= x - r * y;
    } else {
        float r = x_round_floor_inline(q + lbl_80271460);
        x -= x - r * y;
    }
    return x;
}
}

extern "C" {
struct Vec3Clip {
    float x, y, z;
};
extern const float lbl_80271470;
extern const float lbl_80271474;
extern const float lbl_80271478;
extern float lbl_8027147C;

// 0x80136078 (468 bytes): fn_80136078 — clip polygon against plane (nx,ny,nz,d).
int fn_80136078(Vec3Clip* dst, int* dstCount, const Vec3Clip* src, int srcCount, float nx, float ny, float nz, float d) {
    int outCount = 0;
    int clipped = 0;
    *dstCount = 0;
    if (srcCount == 0) {
        return 0;
    }
    const Vec3Clip* prev = &src[srcCount - 1];
    int prevIn = ((prev->x * nx + prev->y * ny + prev->z * nz + d) >= lbl_80271470);
    for (int i = 0; i < srcCount; i++) {
        const Vec3Clip* cur = &src[i];
        int curIn = ((cur->x * nx + cur->y * ny + cur->z * nz + d) >= lbl_80271470);
        if (prevIn) {
            *dst++ = *prev;
            outCount++;
        }
        if (prevIn != curIn) {
            clipped = 1;
            Vec3Clip* out = dst++;
            outCount++;
            float d0 = prev->x * nx + prev->y * ny + prev->z * nz + d;
            float d1 = cur->x * nx + cur->y * ny + cur->z * nz + d;
            int inside0 = !(d0 < lbl_80271470);
            int outside1 = d1 < lbl_80271470;
            if (inside0 == outside1) {
                d1 = d0 - d1;
                if (d1 < lbl_80271474 && d1 > lbl_80271478) {
                    // Retail loads this constant inside the loop.
                    d1 = *(volatile const float*)&lbl_8027147C;
                } else {
                    d1 = d0 / d1;
                }
                float t = d1;
                out->x = prev->x + t * (cur->x - prev->x);
                out->y = prev->y + t * (cur->y - prev->y);
                out->z = prev->z + t * (cur->z - prev->z);
            }
        }
        prev = cur;
        prevIn = curIn;
    }
    *dstCount = outCount;
    return clipped;
}
}

extern "C" {
extern double lbl_802A6630;
extern float lbl_802A6638;
extern double lbl_8030AD28;
extern float lbl_8030AD30;

// 0x8013624C (60 bytes): fn_8013624C — static initializer guarded by a2==0xFFFF
// and a1!=0: copy lbl_802A6630 (double) and lbl_802A6638 (float) to .bss.
void fn_8013624C(int a1, int a2) {
    if (a2 == 0xFFFF) {
        if (a1 != 0) {
            double d = lbl_802A6630;
            float f = lbl_802A6638;
            lbl_8030AD28 = d;
            lbl_8030AD30 = f;
        }
    }
}
}

extern "C" {
// 0x80136288 (100 bytes): x_sqrt__Ff
float x_sqrt__Ff(float x) {
    return PairedSqrt(x);
}
}

extern "C" {
extern const float lbl_80271490;
extern const float lbl_80271494;
extern const double lbl_80271498;
extern unsigned short safe_bmask_218[];

// 0x801362EC (192 bytes): x_ceil__Ff — IEEE-754 single-precision floor/ceil via
// halfword bitmasking (bmask$218).
float x_ceil__Ff(float x) {
    union {
        float f;
        unsigned short h[2];
    } u;
    u.f = x;
    unsigned short* p = &u.h[1];
    int bits = ((u.h[0] >> 7) & 0xff) - 0x7f;
    float r;
    if (bits < 0) {
        r = lbl_80271490;
        if (x < r) {
            r = lbl_80271494;
        }
    } else {
        bits = 23 - bits;
        while (bits > 15) {
            *p-- = 0;
            bits -= 16;
        }
        if (bits > 0) {
            *p &= safe_bmask_218[bits];
        }
        if (x < lbl_80271490 && u.f != x) {
            u.f = (float)((double)u.f - lbl_80271498);
        }
        r = u.f;
    }
    return r;
}
}

extern "C" {
extern float lbl_802714A4;

// 0x801363AC (44 bytes): x_log10__Ff — x_log(x) * log10(e).
float x_log10__Ff(float x) {
    return x_log__Ff(x) * lbl_802714A4;
}
}

extern "C" {
extern double lbl_802714B0;
extern double lbl_802714B8;
extern double lbl_802714C0;

// 0x801363D8 (152 bytes): fn_801363D8 — double floor via 2^52 rounding trick.
double fn_801363D8(double x) {
    if (x != x) {
        return x;
    }
    double big = lbl_802714B0;
    if (x >= big) {
        return x;
    }
    if (x < lbl_802714B8) {
        x = -x;
        if (x != x || x >= big) {
            return -x;
        }
        double d = (x + big) - big;
        if (x > d) {
            return -(d + lbl_802714C0);
        }
        return -d;
    }
    double d = (x + big) - big;
    if (x < d) {
        return d - lbl_802714C0;
    }
    return d;
}
}

extern "C" {
extern const double lbl_80271500;

union FrexpBits {
    double d;
    struct {
        unsigned int sign : 1;
        unsigned int exp : 11;
        unsigned int mant_hi : 20;
        unsigned int mant_lo : 32;
    } f;
};

// 0x80136470 (92 bytes): fn_80136470 — double frexp(x, exp).
double fn_80136470(double x, int* exp) {
    if (x != lbl_80271500) {
        FrexpBits b;
        b.d = x;
        int e = (int)b.f.exp - 0x3fe;
        b.f.exp = 0x3fe;
        *exp = e;
        return b.d;
    }
    *exp = 0;
    return lbl_80271500;
}
}

extern "C" {
// 0x801364CC (76 bytes): x_1oversqrt__Ff — zero is replaced by 0.001.
float x_1oversqrt__Ff(float x) {
    if (x == 0.0f) x = 0.001f;
    return (float)PairedInvSqrt(x);
}
}

extern "C" {
extern float lbl_80271534;
extern float lbl_80271538;

// 0x80136518 (44 bytes): x_cos__Ff — x_sin(x + PI/2).
float x_cos__Ff(float x) {
    return x_sin__Ff(x + lbl_80271534);
}
}

extern "C" {
// 0x80136544 (52 bytes): x_tan__Ff — x_sincos(x, &s, &c); return s / c.
float x_tan__Ff(float x) {
    float s, c;
    x_sincos__FfRfRf(x, &s, &c);
    return s / c;
}
}

extern "C" {
// 0x80136578 (44 bytes): x_acos__Ff — PI/2 - x_asin(x).
float x_acos__Ff(float x) {
    return lbl_80271538 - x_asin__Ff(x);
}
}

extern "C" {
extern const float lbl_8027153C;
extern const float lbl_80271540;
extern const float lbl_80271544;
extern const float lbl_80271548;
extern const float lbl_8027154C;
extern const float lbl_80271550;
extern const float lbl_80271554;
extern const float lbl_80271558;
extern const float lbl_8027155C;
extern const float lbl_80271560;
extern const float lbl_80271564;
extern const float lbl_80271568;

// 0x801365A4 (176 bytes): x_atan__Ff — range-reduced minimax polynomial for atan(x).
float x_atan__Ff(float x) {
    float sign = (x < lbl_8027153C) ? lbl_80271540 : lbl_80271544;
    float ax = x * sign;
    float z = (ax - lbl_80271544) / (ax + lbl_80271544);
    float z2 = z * z;
    float r = z2 * lbl_80271548 + lbl_8027154C;
    r = r * z2 - lbl_80271550;
    r = r * z2 + lbl_80271554;
    r = r * z2 - lbl_80271558;
    r = r * z2 + lbl_8027155C;
    r = r * z2 - lbl_80271560;
    r = r * z2 + lbl_80271564;
    r = r * z + lbl_80271568;
    return r * sign;
}
}

extern "C" {
extern float lbl_8027156C;
extern float lbl_80271570;
extern float lbl_80271574;
extern float lbl_80271578;

// 0x80136654 (184 bytes): x_ModAngle__Ff — normalize angle to [0, 2*PI).
float x_ModAngle__Ff(float a) {
    if (a > lbl_8027156C || a < lbl_80271570) {
        float two_pi = lbl_80271574;
        a = x_fmod__Fff(a, two_pi);
        if (a < lbl_80271578) {
            a += two_pi;
        }
    } else {
        while (a >= lbl_80271574) {
            a -= lbl_80271574;
        }
        while (a < lbl_80271578) {
            a += lbl_80271574;
        }
    }
    return a;
}
}

extern "C" {
extern float lbl_8027157C;
extern float lbl_80271580;
extern float lbl_80271584;
extern float lbl_80271588;
extern float lbl_8027158C;

// 0x8013670C (216 bytes): x_ModAngle2__Ff — normalize angle to [-PI, PI).
float x_ModAngle2__Ff(float a) {
    float v = a + lbl_8027157C;
    if (v > lbl_80271580 || v < lbl_80271584) {
        float two_pi = lbl_80271588;
        float t = x_fmod__Fff(v, two_pi);
        if (t < lbl_8027158C) {
            t += two_pi;
        }
        v = t;
    } else {
        while (v >= lbl_80271588) {
            v -= lbl_80271588;
        }
        while (v < lbl_8027158C) {
            v += lbl_80271588;
        }
    }
    return v - lbl_8027157C;
}
}

extern "C" {
extern float lbl_80271590;
extern float lbl_80271594;
extern float lbl_80271598;
extern float lbl_8027159C;
extern float lbl_802715A0;

// 0x801367E4 (220 bytes): x_MinAngleDiff__Fff — shortest signed angle diff.
float x_MinAngleDiff__Fff(float a, float b) {
    float v = (a - b) + lbl_80271590;
    if (v > lbl_80271594 || v < lbl_80271598) {
        float two_pi = lbl_8027159C;
        float t = x_fmod__Fff(v, two_pi);
        if (t < lbl_802715A0) {
            t += two_pi;
        }
        v = t;
    } else {
        while (v >= lbl_8027159C) {
            v -= lbl_8027159C;
        }
        while (v < lbl_802715A0) {
            v += lbl_8027159C;
        }
    }
    return v - lbl_80271590;
}
}

extern "C" {
// 0x801368C0 (44 bytes): fn_801368C0 — wrapper: fn_8013624C(1, 0xFFFF).
void fn_801368C0() {
    fn_8013624C(1, 0xFFFF);
}
}

extern "C" {
// Free-list heads and end markers: [0] = next, [1] = previous.
extern void* active_head[2] __asm__("lbl_8030AEA8");
extern void* active_tail[2] __asm__("lbl_8030AEB0");
extern void* bucket_heads[21][2] __asm__("lbl_8030AD58");
extern void* bucket_tails[21][2] __asm__("lbl_8030AE00");
extern void* global_head __asm__("_GlobalHead");
extern void* arena_blocks[] __asm__("lbl_802A6694");
extern void* main_heap __asm__("lbl_8031FF80");
extern int arena_free __asm__("lbl_8030AEB8");
extern int init_done __asm__("lbl_8030AEDC");
extern int lbl_8030AEBC, lbl_8030AEC4, lbl_8030AEC8;
extern int high_mem_head __asm__("lbl_8030AD50");
extern int low_mem_tail __asm__("lbl_8030AD54");
extern int _NumAllocs;
extern int _TinyBlockOverflows, _SmallBlockOverflows, _MediumBlockOverflows, _LargeBlockOverflows;
extern int lbl_802A667C, lbl_802A6678, lbl_802A6690;
extern char* arena_high() __asm__("fn_8003151C");
extern char* arena_low() __asm__("fn_80031524");
extern void* heap_alloc(void*, int) __asm__("fn_800312B8");
extern void fn_80136A80(unsigned int, int);

// 0x801368EC (404 bytes): x_MemoryInit — reset the free lists and counters, then
// claim the largest block the system heap can give (minus 102 KB) as the arena.
// Retail traps with an illegal instruction (.long 1) when nothing fits.
void x_MemoryInit() {
    lbl_8030AEBC = 0;
    active_head[1] = 0;
    active_tail[0] = 0;
    active_head[0] = active_tail;
    active_tail[1] = active_head;
    arena_free = 0x7FFFFFFF;
    for (int i = 0; i <= 20; i++) {
        bucket_heads[i][0] = bucket_tails[i];
        bucket_tails[i][0] = 0;
        bucket_heads[i][1] = 0;
        bucket_tails[i][1] = bucket_heads[i];
    }
    lbl_8030AEC8 = 32;
    global_head = 0;
    high_mem_head = 0;
    low_mem_tail = 0;
    _NumAllocs = 0;
    lbl_8030AEC4 = 0;
    _TinyBlockOverflows = 0;
    _SmallBlockOverflows = 0;
    _MediumBlockOverflows = 0;
    _LargeBlockOverflows = 0;
    lbl_802A667C = 1;
    lbl_802A6678 = 1;
    int size = arena_high() - arena_low();
    size -= 102 * 1024;
    while ((arena_blocks[0] = heap_alloc(main_heap, size)) == 0) {
        size -= 1024;
        if (size == 0) *(volatile int*)0 = 0;
    }
    arena_free = size;
    fn_80136A80((unsigned int)arena_blocks[0], size);
    lbl_802A6690 = 1;
    init_done = 1;
}
}

extern "C" {
extern int lbl_8030AEC8;
extern void* _GlobalHead;
extern void* fn_801385F0(void*);
extern void* lbl_8030AD58[];

// 0x80136A80 (332 bytes): fn_80136A80 — x_AddArena: align arena [base, base+sz)
// to 32B, insert into sorted _GlobalHead list, coalesce via fn_801385F0, and
// insert into size-bucket free list lbl_8030AD58.
void fn_80136A80(unsigned int base, int size) {
    unsigned int end = (base + size) & ~31u;
    unsigned int aligned = (base + 31u) & ~31u;
    int sz = (int)(end - aligned);
    if (sz <= 1023 || sz < lbl_8030AEC8) {
        return;
    }
    char* blk = (char*)aligned;
    char* head = (char*)_GlobalHead;
    int zero = 0;
    *(int*)(blk + 20) = sz;
    *(short*)(blk + 28) = 1;
    *(int*)(blk + 0) = zero;
    *(int*)(blk + 4) = zero;
    *(int*)(blk + 8) = zero;
    *(int*)(blk + 12) = zero;
    *(void**)(blk + 16) = blk;
    *(int*)(blk + 24) = zero;
    *(short*)(blk + 30) = (short)zero;
    if (head == 0) {
        _GlobalHead = blk;
    } else if ((unsigned int)blk < (unsigned int)head) {
        *(void**)(blk + 8) = head;
        *(void**)(head + 12) = blk;
        _GlobalHead = blk;
    } else {
        char* cur = head;
        while (cur != 0) {
            if ((unsigned int)blk < (unsigned int)cur) {
                *(void**)(blk + 8) = cur;
                char* prev = *(char**)(cur + 12);
                *(void**)(blk + 12) = prev;
                *(void**)(prev + 8) = blk;
                *(void**)(*(char**)(blk + 8) + 12) = blk;
                break;
            }
            if (*(void**)(cur + 8) == 0) {
                *(void**)(cur + 8) = blk;
                *(void**)(blk + 12) = cur;
                break;
            }
            cur = *(char**)(cur + 8);
        }
    }
    blk = (char*)fn_801385F0(blk);
    int bsz = *(int*)(blk + 20) >> 1;
    int bucket = 0;
    while (bsz > 0 && bucket < 20) {
        bucket++;
        bsz >>= 1;
    }
    void** slot = (void**)((char*)lbl_8030AD58 + (bucket << 3));
    *(void**)(blk + 4) = slot;
    *(void**)blk = *slot;
    *slot = blk;
    *(void**)(*(char**)blk + 4) = blk;
}
}

extern "C" {
extern void* _gkTinyBlockAllocator;
extern void* _gkSmallBlockAllocator;
extern void* _gkMediumBlockAllocator;
extern void* _gkLargeBlockAllocator;
extern void safe_small_block_allocator_dtor(void*, int);

// 0x80136BCC (260 bytes): x_SmallBlockKill — destroy all four small-block
// allocators and delete their backing buffers.
void x_SmallBlockKill() {
    if (_gkTinyBlockAllocator != 0) {
        void* buf = *(void**)_gkTinyBlockAllocator;
        safe_small_block_allocator_dtor(_gkTinyBlockAllocator, 3);
        _gkTinyBlockAllocator = 0;
        if (buf != 0) {
            __builtin_vec_delete(buf);
        }
    }
    if (_gkSmallBlockAllocator != 0) {
        void* buf = *(void**)_gkSmallBlockAllocator;
        safe_small_block_allocator_dtor(_gkSmallBlockAllocator, 3);
        _gkSmallBlockAllocator = 0;
        if (buf != 0) {
            __builtin_vec_delete(buf);
        }
    }
    if (_gkMediumBlockAllocator != 0) {
        void* buf = *(void**)_gkMediumBlockAllocator;
        safe_small_block_allocator_dtor(_gkMediumBlockAllocator, 3);
        _gkMediumBlockAllocator = 0;
        if (buf != 0) {
            __builtin_vec_delete(buf);
        }
    }
    if (_gkLargeBlockAllocator != 0) {
        void* buf = *(void**)_gkLargeBlockAllocator;
        safe_small_block_allocator_dtor(_gkLargeBlockAllocator, 3);
        _gkLargeBlockAllocator = 0;
        if (buf != 0) {
            __builtin_vec_delete(buf);
        }
    }
}
}

struct HeapBlock {
    HeapBlock* nextFree;
    HeapBlock* prevFree;
    HeapBlock* nextGlobal;
    HeapBlock* prevGlobal;
    unsigned char* start;
    int size;
    int reqSize;
    unsigned short isFree;
    short isHigh;
};

struct BlockAlloc {
    int fields[4];
    int count;
};

extern "C" {
extern const char lbl_80271614[];
extern const char lbl_80271618[];
extern const char lbl_80271660[];
extern const char lbl_802716C0[];
extern const char lbl_802716E0[];
extern const char lbl_80271700[];
extern const char lbl_80271720[];
extern const char lbl_80271760[];
extern const char lbl_802717A0[];
extern const char lbl_80271800[];
extern const char lbl_80271854[];
extern const char lbl_80271858[];
extern const char lbl_8027185C[];
extern const char lbl_80271860[];
extern const char lbl_80271868[];
extern const char lbl_8027186C[];
extern const char lbl_80271870[];
extern const char lbl_80271874[];
extern const char lbl_8027188C[];
extern const char lbl_802718A0[];
extern const char lbl_802718B4[];
extern const char lbl_802718D8[];
extern const char lbl_802718EC[];
extern const char lbl_80271900[];
extern const char lbl_80271944[];
extern const char lbl_80271988[];
extern const char lbl_802719CC[];
extern const char lbl_80271A10[];
extern const char lbl_80271A38[];
extern const char lbl_80271A60[];
extern const char lbl_80271A88[];

extern const char* x_format(const char*, ...) __asm__("fn_8013A098");
extern void x_printf__FPCce(const char*, ...);
extern void x_fprintf__FPUiPCce(void*, const char*, ...);
extern void (*lbl_802A6670)(void (*)(const char*));
extern void* lbl_802A6714;
extern void PrintDumpInfo__FPCc(const char*);
extern HeapBlock* heapHead __asm__("_GlobalHead");
extern unsigned int lbl_8030AD50, lbl_8030AD54;
extern int _TinyBlockOverflows, _SmallBlockOverflows, _MediumBlockOverflows, _LargeBlockOverflows;
extern BlockAlloc* tinyBlocks __asm__("_gkTinyBlockAllocator");
extern BlockAlloc* smallBlocks __asm__("_gkSmallBlockAllocator");
extern BlockAlloc* mediumBlocks __asm__("_gkMediumBlockAllocator");
extern BlockAlloc* largeBlocks __asm__("_gkLargeBlockAllocator");
extern void (*_STDIO_Close)(void*);

// Prints to the dump file when one is open, else to the console.
static inline void PrintLine(void* file, const char* text) {
    if (file != 0) {
        x_fprintf__FPUiPCce(file, text);
    } else {
        x_printf__FPCce(text);
    }
}
static inline int TotalAllocated() {
    int total = 0;
    for (HeapBlock* block = heapHead; block != 0; block = block->nextGlobal) {
        if (block->isFree == 0) total += block->size;
    }
    return total;
}
static inline int TotalFree() {
    int total = 0;
    for (HeapBlock* block = heapHead; block != 0; block = block->nextGlobal) {
        if (block->isFree == 1) total += block->size;
    }
    return total;
}
static inline int LargestFree() {
    int largest = 0;
    for (HeapBlock* block = heapHead; block != 0; block = block->nextGlobal) {
        if (block->isFree == 1 && block->size > largest) largest = block->size;
    }
    return largest;
}
static inline int SizeBin(int size) {
    int bin = 0;
    while ((size >>= 1) > 0 && bin < 20) bin++;
    return bin;
}
static inline int BlocksInUse(BlockAlloc* allocator) {
    int count = 0;
    if (allocator != 0) count = allocator->count;
    return count;
}

// 0x80136CD0 (2312 bytes): fn_80136CD0 — x_DumpHeapInfo: print every heap block
// and the block-allocator statistics. H: high memory, B: break in the address
// range, F/R: front/rear waste.
void fn_80136CD0(const char*, int) {
    unsigned char* blockEnd = 0;
    int wasted = 0;
    void* file = 0;
    if (lbl_802A6670 != 0) {
        lbl_802A6714 = file;
        lbl_802A6670(PrintDumpInfo__FPCc);
        lbl_802A6714 = 0;
    }
    HeapBlock* block = heapHead;
    PrintLine(file, x_format(lbl_80271614));
    PrintLine(file, x_format(lbl_80271618));
    PrintLine(file, x_format(lbl_80271660));
    PrintLine(file, x_format(lbl_80271614));
    PrintLine(file, x_format(lbl_802716C0, TotalAllocated()));
    PrintLine(file, x_format(lbl_802716E0, TotalFree()));
    PrintLine(file, x_format(lbl_80271700, LargestFree()));
    PrintLine(file, x_format(lbl_80271614));
    PrintLine(file, x_format(lbl_80271720));
    PrintLine(file, x_format(lbl_80271760));
    PrintLine(file, x_format(lbl_802717A0));
    PrintLine(file, x_format(lbl_80271800));
    PrintLine(file, x_format(lbl_802717A0));
    while (block != 0) {
        if (block->isFree == 0 && block->isHigh == 1) {
            PrintLine(file, x_format(lbl_80271854));
        } else {
            PrintLine(file, x_format(lbl_80271858));
        }
        if (blockEnd != block->start) {
            PrintLine(file, x_format(lbl_8027185C));
        } else {
            PrintLine(file, x_format(lbl_80271858));
        }
        if (block->isFree != 0) {
            PrintLine(file, x_format(lbl_80271860));
        } else {
            if (block->start != (unsigned char*)block) {
                PrintLine(file, x_format(lbl_80271868));
            } else {
                PrintLine(file, x_format(lbl_80271858));
            }
            if (block->start + block->size != (unsigned char*)block + (((block->reqSize + 31) & ~31) + 32)) {
                PrintLine(file, x_format(lbl_8027186C));
            } else {
                PrintLine(file, x_format(lbl_80271870));
            }
        }
        PrintLine(file, x_format(lbl_80271874, block->start, block->size, block->reqSize));
        if (block->isFree == 0) wasted += block->size - block->reqSize;
        blockEnd = block->start + block->size;
        if (block->isFree != 0) {
            PrintLine(file, x_format(lbl_8027188C, SizeBin(block->size)));
        } else {
            PrintLine(file, x_format(lbl_802718A0, block->isHigh));
        }
        PrintLine(file, x_format(lbl_80271614));
        block = block->nextGlobal;
    }
    PrintLine(file, x_format(lbl_80271660));
    PrintLine(file, x_format(lbl_802718B4, wasted));
    PrintLine(file, x_format(lbl_802718D8, lbl_8030AD50));
    PrintLine(file, x_format(lbl_802718EC, lbl_8030AD54));
    PrintLine(file, x_format(lbl_80271900, _TinyBlockOverflows));
    PrintLine(file, x_format(lbl_80271944, _SmallBlockOverflows));
    PrintLine(file, x_format(lbl_80271988, _MediumBlockOverflows));
    PrintLine(file, x_format(lbl_802719CC, _LargeBlockOverflows));
    PrintLine(file, x_format(lbl_80271A10, BlocksInUse(tinyBlocks)));
    PrintLine(file, x_format(lbl_80271A38, BlocksInUse(smallBlocks)));
    PrintLine(file, x_format(lbl_80271A60, BlocksInUse(mediumBlocks)));
    PrintLine(file, x_format(lbl_80271A88, BlocksInUse(largeBlocks)));
    if (file != 0) _STDIO_Close(file);
}
}

extern "C" {
extern int _NumAllocs;
extern void* _GlobalHead;
extern void* lbl_8030AEA8;
extern int lbl_8030AEBC;
extern int lbl_8030AEC8;
extern void* lbl_8030AD58[];

struct s_mem_block_hdr {
    s_mem_block_hdr* nextFree;
    s_mem_block_hdr* prevFree;
    s_mem_block_hdr* nextGlobal;
    s_mem_block_hdr* prevGlobal;
    unsigned char* start;
    int size;
    int reqSize;
    short isFree;
    short isHigh;
};

// 0x801375D8 (748 bytes): fn_801375D8 — split and allocate block at alignedPtr.
void* fn_801375D8(void* blkVoid, unsigned char* alignedPtr, int reqSize, const char* file, int line) {
    (void)file;
    (void)line;
    s_mem_block_hdr* block = (s_mem_block_hdr*)blkVoid;
    _NumAllocs++;
    s_mem_block_hdr* alloc = (s_mem_block_hdr*)(alignedPtr - 32);
    int leadSize = (int)((unsigned char*)alloc - block->start);
    unsigned char* tailPtr = alignedPtr + ((reqSize + 31) & ~31);
    int tailSize = (int)((block->start + block->size) - tailPtr);

    block->prevFree->nextFree = block->nextFree;
    block->nextFree->prevFree = block->prevFree;
    block->prevFree = 0;
    block->nextFree = 0;

    s_mem_block_hdr saved = *block;
    alloc->isFree = 1;
    alloc->isHigh = 0;
    alloc->start = saved.start;
    alloc->size = saved.size;
    alloc->prevGlobal = saved.prevGlobal;
    alloc->nextFree = 0;
    alloc->prevFree = 0;
    alloc->reqSize = 0;
    alloc->nextGlobal = saved.nextGlobal;
    if (alloc->nextGlobal != 0) {
        alloc->nextGlobal->prevGlobal = alloc;
    }
    if (alloc->prevGlobal != 0) {
        alloc->prevGlobal->nextGlobal = alloc;
    } else {
        _GlobalHead = alloc;
    }

    alloc->isFree = 0;
    alloc->reqSize = reqSize;
    s_mem_block_hdr* activeHead = (s_mem_block_hdr*)&lbl_8030AEA8;
    alloc->prevFree = activeHead;
    alloc->nextFree = activeHead->nextFree;
    activeHead->nextFree = alloc;
    alloc->nextFree->prevFree = alloc;

    if (leadSize >= lbl_8030AEC8) {
        s_mem_block_hdr* lead = (s_mem_block_hdr*)alloc->start;
        lead->prevGlobal = 0;
        lead->isFree = 1;
        lead->isHigh = 0;
        lead->nextFree = 0;
        lead->prevFree = 0;
        lead->nextGlobal = 0;
        lead->start = (unsigned char*)lead;
        lead->size = leadSize;
        lead->reqSize = 0;
        alloc->start = (unsigned char*)alloc;
        alloc->size -= leadSize;
        lead->prevGlobal = alloc->prevGlobal;
        if (lead->prevGlobal != 0) {
            lead->prevGlobal->nextGlobal = lead;
        } else {
            _GlobalHead = lead;
        }
        lead->nextGlobal = alloc;
        alloc->prevGlobal = lead;
        int b = 0;
        int sz = lead->size;
        while ((sz >>= 1) > 0 && b < 20) {
            b++;
        }
        lead->prevFree = (s_mem_block_hdr*)&lbl_8030AD58[b * 2];
        lead->nextFree = (s_mem_block_hdr*)lbl_8030AD58[b * 2];
        lbl_8030AD58[b * 2] = lead;
        lead->nextFree->prevFree = lead;
    }

    if (tailSize >= lbl_8030AEC8) {
        s_mem_block_hdr* tail = (s_mem_block_hdr*)tailPtr;
        tail->nextGlobal = 0;
        tail->isFree = 1;
        tail->isHigh = 0;
        tail->nextFree = 0;
        tail->prevFree = 0;
        tail->prevGlobal = 0;
        tail->start = (unsigned char*)tail;
        tail->size = tailSize;
        tail->reqSize = 0;
        alloc->size -= tailSize;
        tail->nextGlobal = alloc->nextGlobal;
        if (tail->nextGlobal != 0) {
            tail->nextGlobal->prevGlobal = tail;
        }
        tail->prevGlobal = alloc;
        alloc->nextGlobal = tail;
        int b = 0;
        int sz = tail->size;
        while ((sz >>= 1) > 0 && b < 20) {
            b++;
        }
        tail->prevFree = (s_mem_block_hdr*)&lbl_8030AD58[b * 2];
        tail->nextFree = (s_mem_block_hdr*)lbl_8030AD58[b * 2];
        lbl_8030AD58[b * 2] = tail;
        tail->nextFree->prevFree = tail;
    }

    lbl_8030AEBC += alloc->size;
    return alloc;
}
}

extern "C" {
extern unsigned int lbl_8030AEDC;
extern unsigned int lbl_8030AD50;
extern unsigned int lbl_8030AD54;
extern int lbl_8030AEC4;
extern void ignore_arena_count__FRCUi(const unsigned int*);

// 0x801378C4 (812 bytes): fn_801378C4 — free and coalesce s_mem_block.
void fn_801378C4(void* blkVoid) {
    s_mem_block_hdr* blk = (s_mem_block_hdr*)blkVoid;
    unsigned int cnt1 = lbl_8030AEDC;
    ignore_arena_count__FRCUi(&cnt1);
    if (blk->isHigh == 1 && (unsigned int)blk->start <= lbl_8030AD50 && (unsigned int)blk->start + (unsigned int)blk->size >= lbl_8030AD50) {
        lbl_8030AD50 = 0;
        s_mem_block_hdr* walk = blk->nextGlobal;
        if (walk != 0) {
            unsigned int found = 0;
            do {
                if (*(int*)&walk->isFree == 1) {
                    found = (unsigned int)walk->start;
                }
                walk = walk->nextGlobal;
            } while (walk != 0 && found == 0);
            lbl_8030AD50 = found;
        }
    }
    if (blk->isHigh == 0 && (unsigned int)blk->start <= lbl_8030AD54 && (unsigned int)blk->start + (unsigned int)blk->size >= lbl_8030AD54) {
        lbl_8030AD54 = 0;
        s_mem_block_hdr* walk = blk->prevGlobal;
        if (walk != 0) {
            unsigned int found = 0;
            do {
                if (*(int*)&walk->isFree == 0) {
                    found = (unsigned int)walk->start + (unsigned int)walk->reqSize - 1;
                }
                walk = walk->prevGlobal;
            } while (walk != 0 && found == 0);
            lbl_8030AD54 = found;
        }
    }
    lbl_8030AEBC -= blk->size;
    blk->isFree = 1;
    blk->prevFree->nextFree = blk->nextFree;
    blk->nextFree->prevFree = blk->prevFree;
    blk->nextFree = 0;
    blk->prevFree = 0;
    s_mem_block_hdr* nextG = blk->nextGlobal;
    s_mem_block_hdr* prevG = blk->prevGlobal;
    int sz = blk->size;
    blk = (s_mem_block_hdr*)blk->start;
    blk->size = sz;
    blk->start = (unsigned char*)blk;
    blk->reqSize = 0;
    blk->isFree = 1;
    blk->isHigh = 0;
    blk->nextFree = 0;
    blk->prevFree = 0;
    blk->prevGlobal = prevG;
    blk->nextGlobal = nextG;
    if (nextG != 0) {
        nextG->prevGlobal = blk;
    }
    if (prevG != 0) {
        prevG->nextGlobal = blk;
    } else {
        _GlobalHead = blk;
    }
    lbl_8030AEC4++;
    s_mem_block_hdr* cur = blk;
    s_mem_block_hdr* prev = cur->prevGlobal;
    s_mem_block_hdr* next = cur->nextGlobal;
    if (prev != 0 && *(unsigned short*)&prev->isFree != 0 && prev->start + prev->size == cur->start) {
        prev->prevFree->nextFree = prev->nextFree;
        prev->nextFree->prevFree = prev->prevFree;
        prev->nextFree = 0;
        prev->prevFree = 0;
        prev->nextGlobal = next;
        if (next != 0) {
            next->prevGlobal = prev;
        }
        prev->size += cur->size;
        cur = prev;
    }
    if (next != 0 && *(unsigned short*)&next->isFree != 0 && cur->start + cur->size == next->start) {
        next->prevFree->nextFree = next->nextFree;
        next->nextFree->prevFree = next->prevFree;
        next->nextFree = 0;
        next->prevFree = 0;
        cur->nextGlobal = next->nextGlobal;
        if (cur->nextGlobal != 0) {
            cur->nextGlobal->prevGlobal = cur;
        }
        cur->size += next->size;
    }
    int b = 0;
    int sz2 = cur->size;
    while ((sz2 >>= 1) > 0 && b < 20) {
        b++;
    }
    cur->prevFree = (s_mem_block_hdr*)(lbl_8030AD58 + b * 2);
    cur->nextFree = *(s_mem_block_hdr**)(lbl_8030AD58 + b * 2);
    *(s_mem_block_hdr**)(lbl_8030AD58 + b * 2) = cur;
    cur->nextFree->prevFree = cur;
    unsigned int cnt2 = lbl_8030AEDC;
    ignore_arena_count__FRCUi(&cnt2);
}
}

extern "C" {
extern void* lbl_8030AD58[];
extern void* lbl_8030AE00[];
extern void* lbl_8030AE04[];
extern unsigned int lbl_8030AD50;
extern unsigned int lbl_8030AD54;
extern const char lbl_80271AC0[];
extern const char lbl_80271AF0[];
extern const char lbl_80271B04[];
extern void x_printf__FPCce(const char*, ...);

// 0x80137BF0 (412 bytes): FindAlignedMemory__FPP11s_mem_blockPPUcii
void FindAlignedMemory__FPP11s_mem_blockPPUcii(void** outBlock, unsigned char** outPtr, int size, int alignShift) {
    unsigned int alignMask = (1u << alignShift) - 1;
    int tmp = ((size + 31) & ~31) + 32;
    int bucket = 0;
    while ((tmp >>= 1) > 0 && bucket < 20) {
        bucket++;
    }
    int i = bucket;
    size = (size + 31) & ~31;
    void* bestBlock = 0;
    unsigned char* bestPtr = 0;
    int checked = 0;
    for (; i <= 20; i++) {
        void* node = lbl_8030AD58[i * 2];
        while (node != &lbl_8030AE00[i * 2]) {
            int bsize = *(int*)((char*)node + 0x14);
            if (bsize - 32 >= size) {
                unsigned char* aligned = (unsigned char*)node + 32;
                aligned = (unsigned char*)(((unsigned int)aligned + alignMask) & ~alignMask);
                if (aligned + size <= *(unsigned char**)((char*)node + 0x10) + bsize) {
                    if (bestBlock == 0 || (unsigned int)node < (unsigned int)bestBlock) {
                        bestPtr = aligned;
                        bestBlock = node;
                    }
                }
            }
            node = *(void**)node;
            checked++;
        }
    }
    if (lbl_8030AD50 != 0 && (unsigned int)bestPtr >= lbl_8030AD50) {
        x_printf__FPCce(lbl_80271AC0);
    }
    if (checked > 10000) {
        x_printf__FPCce(lbl_80271AF0, checked);
    }
    if (bestBlock != 0) {
        unsigned int top = (unsigned int)bestPtr + (unsigned int)size;
        if (lbl_8030AD54 == 0 || top > lbl_8030AD54) {
            lbl_8030AD54 = top - 1;
        }
    }
    *outBlock = bestBlock;
    *outPtr = bestPtr;
}
}

extern "C" {
extern void* _gkTinyBlockAllocator;
extern void* _gkSmallBlockAllocator;
extern void* _gkMediumBlockAllocator;
extern void* _gkLargeBlockAllocator;
extern void* Allocate__20CSmallBlockAllocatorUi(void*, unsigned int);
extern int _TinyBlockOverflows;
extern int _SmallBlockOverflows;
extern int _MediumBlockOverflows;
extern int _LargeBlockOverflows;
extern int lbl_802A667C;
extern int lbl_802A6690;
extern void* lbl_802A6694[];
extern void* lbl_8031FF80;
extern void* fn_800312B8(void*, int);
extern void fn_80136A80(unsigned int, int);
extern int fn_800AD304();

// 0x80137D8C (812 bytes): x_fn_hmalloc__FiPCci — main heap allocator.
void* x_fn_hmalloc__FiPCci(int size, int alignShift, const char* file, int line) {
retry:
    if (size == 0) {
        return (void*)-16;
    }
    {
        unsigned int cnt = lbl_8030AEDC;
        ignore_arena_count__FRCUi(&cnt);
    }
    if (_gkTinyBlockAllocator != 0 && (unsigned int)size <= *(unsigned int*)((char*)_gkTinyBlockAllocator + 8)) {
        void* p = Allocate__20CSmallBlockAllocatorUi(_gkTinyBlockAllocator, (unsigned int)size);
        if (p != 0) {
            unsigned int cnt = lbl_8030AEDC;
            ignore_arena_count__FRCUi(&cnt);
            return p;
        }
        _TinyBlockOverflows++;
    } else if (_gkSmallBlockAllocator != 0 && (unsigned int)size <= *(unsigned int*)((char*)_gkSmallBlockAllocator + 8)) {
        void* p = Allocate__20CSmallBlockAllocatorUi(_gkSmallBlockAllocator, (unsigned int)size);
        if (p != 0) {
            unsigned int cnt = lbl_8030AEDC;
            ignore_arena_count__FRCUi(&cnt);
            return p;
        }
        _SmallBlockOverflows++;
    } else if (_gkMediumBlockAllocator != 0 && (unsigned int)size <= *(unsigned int*)((char*)_gkMediumBlockAllocator + 8)) {
        void* p = Allocate__20CSmallBlockAllocatorUi(_gkMediumBlockAllocator, (unsigned int)size);
        if (p != 0) {
            unsigned int cnt = lbl_8030AEDC;
            ignore_arena_count__FRCUi(&cnt);
            return p;
        }
        _MediumBlockOverflows++;
    } else if (_gkLargeBlockAllocator != 0 && (unsigned int)size <= *(unsigned int*)((char*)_gkLargeBlockAllocator + 8)) {
        void* p = Allocate__20CSmallBlockAllocatorUi(_gkLargeBlockAllocator, (unsigned int)size);
        if (p != 0) {
            unsigned int cnt = lbl_8030AEDC;
            ignore_arena_count__FRCUi(&cnt);
            return p;
        }
        _LargeBlockOverflows++;
    }
    void* blk;
    unsigned char* ptr;
    FindAlignedMemory__FPP11s_mem_blockPPUcii(&blk, &ptr, size, alignShift);
    if (blk == 0 && lbl_802A667C != 0) {
        int grow = 0x100000;
        int need = size + (lbl_8030AEC8 + lbl_8030AEC8) + 64;
        if (grow < need) {
            grow = need;
        }
        int alignedGrow = (grow + 31) & ~31;
        int i = 0;
        while (i <= 31 && lbl_802A6694[i] != 0) {
            i++;
        }
        if (i <= 31) {
            void* mem = fn_800312B8(lbl_8031FF80, alignedGrow);
            lbl_802A6694[i] = mem;
            if (mem != 0) {
                fn_80136A80((unsigned int)mem, alignedGrow);
                lbl_802A6690++;
                FindAlignedMemory__FPP11s_mem_blockPPUcii(&blk, &ptr, size, alignShift);
            }
        }
    }
    if (blk == 0) {
        if (fn_800AD304() != 0) {
            unsigned int cnt = lbl_8030AEDC;
            ignore_arena_count__FRCUi(&cnt);
            goto retry;
        }
        {
            unsigned int cnt = lbl_8030AEDC;
            ignore_arena_count__FRCUi(&cnt);
        }
        goto ret_null;
    }
    blk = fn_801375D8(blk, ptr, size, file, line);
    {
        unsigned int cnt = lbl_8030AEDC;
        ignore_arena_count__FRCUi(&cnt);
    }
    if (blk != 0) {
        return (char*)blk + 32;
    }
ret_null:
    return 0;
}
}

extern "C" {
extern void ignore_arena_count__FRCUi(const unsigned int*);
extern unsigned int lbl_8030AEDC;

static inline void FindHighAlignedMemory(void** outBlock, unsigned char** outPtr, int size, int alignShift) {
    unsigned int alignMask = (1u << alignShift) - 1;
    int alignedSize = (size + 31) & ~31;
    void* bestBlock = 0;
    unsigned char* bestPtr = 0;
    for (int i = 20; i > 0; i--) {
        void* node = lbl_8030AE04[i * 2];
        while (node != &lbl_8030AD58[i * 2]) {
            int bsize = *(int*)((char*)node + 0x14);
            if (bsize - 32 >= alignedSize) {
                unsigned char* addr = (unsigned char*)node + bsize - alignedSize;
                addr = (unsigned char*)(((unsigned int)addr + alignMask) & ~alignMask);
                if (addr + alignedSize <= *(unsigned char**)((char*)node + 0x10) + bsize) {
                    if ((unsigned int)node > (unsigned int)bestBlock) {
                        bestPtr = addr;
                        bestBlock = node;
                    }
                }
            }
            node = *(void**)((char*)node + 4);
        }
    }
    if (bestBlock != 0) {
        if ((unsigned int)bestPtr > lbl_8030AD54 || (unsigned int)bestPtr > lbl_8030AD50) {
            if (lbl_8030AD50 == 0 || (unsigned int)bestPtr < lbl_8030AD50) {
                lbl_8030AD50 = (unsigned int)bestPtr;
            }
        } else {
            x_printf__FPCce(lbl_80271B04);
            bestBlock = 0;
            bestPtr = 0;
        }
    }
    *outBlock = bestBlock;
    *outPtr = bestPtr;
}

// 0x801380B8 (484 bytes): fn_801380B8 — high-memory aligned allocator.
void* fn_801380B8(int size, int alignShift, const char* file, int line) {
    if (size == 0) {
        return (void*)-16;
    }
    unsigned int cnt1 = lbl_8030AEDC;
    ignore_arena_count__FRCUi(&cnt1);
    void* outBlock;
    unsigned char* outPtr;
    FindHighAlignedMemory(&outBlock, &outPtr, size, alignShift);
    if (outBlock == 0) {
        return x_fn_hmalloc__FiPCci(size, alignShift, file, line);
    }
    outBlock = fn_801375D8(outBlock, outPtr, size, file, line);
    *(unsigned short*)((char*)outBlock + 0x1E) = 1;
    unsigned int cnt2 = lbl_8030AEDC;
    ignore_arena_count__FRCUi(&cnt2);
    return outBlock ? ((char*)outBlock + 32) : 0;
}
}

extern "C" {
extern void* _gkTinyBlockAllocator;
extern void* _gkSmallBlockAllocator;
extern void* _gkMediumBlockAllocator;
extern void* _gkLargeBlockAllocator;
extern int Free__20CSmallBlockAllocatorPv(void*, void*);

// 0x8013829C (192 bytes): __dt__8CPosTypeFv — x_free: ignore -16 and 0, try
// tiny/small/medium/large block allocators, fallback to fn_801378C4(ptr - 32).
void __dt__8CPosTypeFv(void* ptr) {
    if (ptr == (void*)-16 || ptr == 0) {
        return;
    }
    if (_gkTinyBlockAllocator != 0 && Free__20CSmallBlockAllocatorPv(_gkTinyBlockAllocator, ptr) != 0) {
        return;
    }
    if (_gkSmallBlockAllocator != 0 && Free__20CSmallBlockAllocatorPv(_gkSmallBlockAllocator, ptr) != 0) {
        return;
    }
    if (_gkMediumBlockAllocator != 0 && Free__20CSmallBlockAllocatorPv(_gkMediumBlockAllocator, ptr) != 0) {
        return;
    }
    if (_gkLargeBlockAllocator != 0 && Free__20CSmallBlockAllocatorPv(_gkLargeBlockAllocator, ptr) != 0) {
        return;
    }
    fn_801378C4((char*)ptr - 32);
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
extern void (*lbl_802A6674)();
extern void* lbl_802A6694[32];
extern void* lbl_8031FF80;
extern void fn_800313B4(void*, void*);
extern unsigned int lbl_8030AEDC;
extern void ignore_arena_count__FRCUi(const unsigned int*);
extern int lbl_802A6678;

// 0x801383B8 (144 bytes): x_MemoryKill__Fv — invoke kill callback if set,
// free up to 32 arenas in lbl_802A6694 via fn_800313B4, ignore arena count,
// and clear lbl_802A6678.
void x_MemoryKill__Fv() {
    if (lbl_802A6674 != 0) {
        lbl_802A6674();
    }
    unsigned int cnt;
    unsigned int* count = &cnt;
    int i;
    for (i = 0; i < 32; i++) {
        if (lbl_802A6694[i] != 0) {
            fn_800313B4(lbl_8031FF80, lbl_802A6694[i]);
        }
    }
    cnt = lbl_8030AEDC;
    ignore_arena_count__FRCUi(count);
    lbl_802A6678 = 0;
}
}

extern "C" {
extern void* __nwa__FUiPCci(unsigned int, const char*, int);
extern void* __20CSmallBlockAllocatorPvUiUi(void*, void*, unsigned int, unsigned int);

// 0x80138448 (240 bytes): fn_80138448 — x_SmallBlockInit: allocate backing
// buffers and construct the four CSmallBlockAllocator pools (32/64/96/128 B).
void fn_80138448(unsigned int nTiny, unsigned int nSmall, unsigned int nMed, unsigned int nLarge) {
    void** tinyPool = &_gkTinyBlockAllocator;
    unsigned int szTiny = nTiny << 5;
    void* bufTiny = __nwa_1arg(szTiny);
    void** smallPool = &_gkSmallBlockAllocator;
    unsigned int szSmall = nSmall << 6;
    void** medPool = &_gkMediumBlockAllocator;
    unsigned int szMed = nMed * 96;
    *tinyPool = __20CSmallBlockAllocatorPvUiUi(__nw__FUi(28), bufTiny, szTiny, 32);
    void** largePool = &_gkLargeBlockAllocator;
    unsigned int szLarge = nLarge << 7;
    void* bufSmall = __nwa_1arg(szSmall);
    *smallPool = __20CSmallBlockAllocatorPvUiUi(__nw__FUi(28), bufSmall, szSmall, 64);
    void* bufMed = __nwa_1arg(szMed);
    *medPool = __20CSmallBlockAllocatorPvUiUi(__nw__FUi(28), bufMed, szMed, 96);
    void* bufLarge = __nwa_1arg(szLarge);
    *largePool = __20CSmallBlockAllocatorPvUiUi(__nw__FUi(28), bufLarge, szLarge, 128);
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
// 0x801385F0 (244 bytes): fn_801385F0 — coalesce adjacent free heap blocks
// (prev at +12, next at +8) when contiguous and marked free (+28 != 0).
void* fn_801385F0(void* blk) {
    char* cur = (char*)blk;
    char* prev = *(char**)(cur + 12);
    char* next = *(char**)(cur + 8);
    if (prev != 0 && *(unsigned short*)(prev + 28) != 0 &&
        *(unsigned int*)(prev + 16) + *(unsigned int*)(prev + 20) == *(unsigned int*)(cur + 16)) {
        *(void**)(*(char**)(prev + 4)) = *(void**)prev;
        *(void**)(*(char**)prev + 4) = *(void**)(prev + 4);
        *(void**)prev = 0;
        *(void**)(prev + 4) = 0;
        *(char**)(prev + 8) = next;
        if (next != 0) {
            *(char**)(next + 12) = prev;
        }
        *(unsigned int*)(prev + 20) += *(unsigned int*)(cur + 20);
        cur = prev;
    }
    if (next != 0 && *(unsigned short*)(next + 28) != 0 &&
        *(unsigned int*)(cur + 16) + *(unsigned int*)(cur + 20) == *(unsigned int*)(next + 16)) {
        *(void**)(*(char**)(next + 4)) = *(void**)next;
        *(void**)(*(char**)next + 4) = *(void**)(next + 4);
        *(void**)next = 0;
        *(void**)(next + 4) = 0;
        char* after = *(char**)(next + 8);
        *(char**)(cur + 8) = after;
        if (after != 0) {
            *(char**)(after + 12) = cur;
        }
        *(unsigned int*)(cur + 20) += *(unsigned int*)(next + 20);
    }
    return cur;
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
extern "C" void fn_801380B8_ref() __asm__("fn_801380B8");

void fn_8013875C() {
    fn_801380B8_ref();
}
}

extern "C" {
extern void* _GlobalHead;

struct ArenaLink {
    int pad[2];
    ArenaLink* next;
    ArenaLink* prev;
    void* owner;
    int size;

    ArenaLink*& Next() { return next; }
};

// 0x8013877C (68 bytes): fn_8013877C — walk the _GlobalHead list to its last
// node (node->next == 0), then store the head at out1 and tail + tail[0x14]
// (the tail's size field) at out2.
void fn_8013877C(void** out1, void** out2) {
    ArenaLink* cur = (ArenaLink*)_GlobalHead;
    while (cur != 0) {
        ArenaLink* next = cur->next;
        if (next == 0) break;
        cur = cur->Next();
    }
    *out1 = _GlobalHead;
    *out2 = (char*)cur + cur->size;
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

