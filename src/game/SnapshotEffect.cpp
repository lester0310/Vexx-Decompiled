// Vexx (GJXP51) - CSnapshotEffect: copies the picture to a bitmap that materials can use
// Range: 0x80218AA0 - 0x80218D2C (652 bytes). INFERRED: the file name, from the class.
// Owns .rodata 0x8028AE04-0x8028AEAC.
#include "game/post_effect_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8028AE04[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028AE30[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028AE4C[] = "Filename not saved in release builds.";
extern const char lbl_8028AE74[] = "SnapshotEffect";  // s_pClassname__15CSnapshotEffect points to it
extern const char lbl_8028AE84[] = "Blocking on an async load for CRC=%x.\n";
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
extern "C" const char* s_pClassname__15CSnapshotEffect;
const char* s_pClassname__15CSnapshotEffect __attribute__((aligned(8))) = lbl_8028AE74;

struct MaterialManager {
    char unknown0[12620];
    VirtualEntry* table;            // 12620
};
extern MaterialManager* _g_pMaterialManager;

struct CPostProcessing {
    char unknown0[64];
    x_bitmap* source;               // 64
    struct Screen* screen;          // 68
};
extern CPostProcessing* _s_pPostProcessing__15CPostProcessing;

struct Screen {
    char unknown0[860];
    VirtualEntry* table;            // 860
};

struct SnapshotView {
    int words[308];
    SnapshotView();
    ~SnapshotView();
};
struct CSnapshotEffect : Effect {
    int ownsBitmap;                 // 36
    x_bitmap* bitmap;               // 40
    int hasSource;                  // 44
    SnapshotView source;            // 48
    Screen* screen;                 // 1280
    x_material* opaque;             // 1284
    x_material* blended;            // 1288
    CSnapshotEffect(x_bitmap* bitmap_);
    ~CSnapshotEffect();
    void Update();
    void Begin();
    virtual void Unknown6();
    virtual void Snap();
    virtual void Unknown8();
    virtual x_material* GetOpaque();
    virtual x_material* GetBlended();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
};

// Both are functions of their own here: as methods the compiler would keep copies of them.
static inline x_bitmap* SourceOf(CSnapshotEffect& effect) {
    if (effect.hasSource)
        return reinterpret_cast<x_bitmap*>(&effect.source);
    return _s_pPostProcessing__15CPostProcessing->source;
}
static inline Screen* ScreenOf(const CSnapshotEffect& effect) {
    if (effect.screen)
        return effect.screen;
    return _s_pPostProcessing__15CPostProcessing->screen;
}

CSnapshotEffect::CSnapshotEffect(x_bitmap* bitmap_) : Effect(s_pClassname__15CSnapshotEffect), ownsBitmap(0), hasSource(0), screen(0) {
    if (bitmap_) {
        bitmap = bitmap_;
        ownsBitmap = 0;
    } else {
        makeBitmap(bitmap, ownsBitmap);
    }
    opaque = VIRTUAL_CALL(AddMaterialCall, _g_pMaterialManager, _g_pMaterialManager->table, 4), bitmap, 0, 0);
    blended = VIRTUAL_CALL(AddMaterialCall, _g_pMaterialManager, _g_pMaterialManager->table, 4), bitmap, 0, 1);
}

CSnapshotEffect::~CSnapshotEffect() {
    DeleteMaterial(_g_pMaterialManager, opaque);
    freeBitmap(bitmap, ownsBitmap);
}

// 0x80218C4C
x_material* CSnapshotEffect::GetOpaque() { return opaque; }

// 0x80218C54
x_material* CSnapshotEffect::GetBlended() { return blended; }

// 0x80218C5C - 0x80218C6C
void CSnapshotEffect::Unknown11() {}
void CSnapshotEffect::Unknown12() {}
void CSnapshotEffect::Update() {}
void CSnapshotEffect::Unknown6() {}
void CSnapshotEffect::Unknown8() {}

void CSnapshotEffect::Snap() {
    x_bitmap* target = ENG_GetRenderTarget__Fv();
    ENG_SetRenderTarget__FP8x_bitmap(bitmap);
    ENG_ClearRenderTarget__Fii(1, 1);
    x_bitmap* from = SourceOf(*this);
    Screen* onto = ScreenOf(*this);
    if (onto && from)
        VIRTUAL_CALL(DrawCall, onto, onto->table, 10), from);
    ENG_SetRenderTarget__FP8x_bitmap(target);
}

// 0x80218D24, 0x80218D28
void CSnapshotEffect::Begin() {}
void CSnapshotEffect::Unknown13() {}

// INFERRED: nothing reads it, and its purpose is unknown.
int lbl_802A8110[32] __attribute__((aligned(8))) = {10000};
