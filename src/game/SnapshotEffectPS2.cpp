// Vexx (GJXP51) - CSnapshotEffectPS2: draws a picture of the screen
// Range: 0x801F43F8 - 0x801F47A8 (944 bytes, 11 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x80287FB8-0x8028805C, so the constants must stay literals.
#include "game/minigame_decls.hpp"
typedef ScreenCamera EffectCamera;
typedef CameraVector EffectCameras;
typedef EffectUser EffectFilter;
typedef ScreenBitmap EffectBitmap;
#include "game/fullscreen_effect_classes.hpp"

class CSnapshotEffect : public CPostProcessing::CEffect {
public:
    CSnapshotEffect(EffectBitmap* bitmap);
    virtual ~CSnapshotEffect();
    virtual void PreRender();                              // 2
    virtual void PostRender();                             // 3
    virtual void PreSnap();                                // 6
    virtual void Snap();                                   // 7
    virtual void PostSnap();                               // 8
    virtual int GetMaterialIndex();                        // 9
    virtual int GetDynamicMaterialIndex();                 // 10
    virtual void SetupToUseMaterial();                     // 11
    virtual void FinishUsingMaterial();                    // 12
    virtual void Unknown13();                              // 13: empty
    virtual void SetTextureForRender(EffectBitmap* bitmap) = 0;  // 14
    static CSnapshotEffect* Alloc(EffectBitmap* bitmap);
    static void CSnapshotEffect::GetPictureSize(int* width, int* height);
    static int InTextureRender();

    ScreenCamera* Source() {
        if (m_hasSource)
            return reinterpret_cast<ScreenCamera*>(m_source);
        return screenEffects->camera;
    }
    ScreenLevel* Onto() {
        if (m_level)
            return m_level;
        return screenEffects->level;
    }

    int m_ownsBitmap;            // 36
    EffectBitmap* m_bitmap;      // 40
    int m_hasSource;             // 44
    char m_source[1232];         // 48: a camera
    ScreenLevel* m_level;        // 1280
    int m_material;              // 1284
    int m_dynamicMaterial;       // 1288
    int unknown1292;
};
class CSnapshotEffectPS2 : public CSnapshotEffect {
public:
    CSnapshotEffectPS2(EffectBitmap* bitmap);
    virtual ~CSnapshotEffectPS2();
    virtual void PreRender();
    virtual void PostRender();
    virtual void Snap();
    virtual void SetupToUseMaterial();
    virtual void FinishUsingMaterial();
    virtual void SetTextureForRender(EffectBitmap* bitmap);
};

extern "C" {
void GXTexModeSync();

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80287FB8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80287FE4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80288000[] = "Filename not saved in release builds.";
}

// 0x801F43F8 (272 bytes)
void CSnapshotEffectPS2::SetupToUseMaterial() {
    beginMaterials();
    GXSetNumTevStages(1);
    GXLoadTexObj(ScreenCopies::Get()->Screen(), 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetTevOrder(0, 0, 0, 255);
    GXSetTevOp(0, 3);
    GXSetBlendMode(1, 1, 0, 3);
    ENG_SetAlphaBlendEnable__Fi(1);
}

// 0x801F4508 (316 bytes)
void CSnapshotEffectPS2::Snap() {
    if (ScreenCopies::Get()->isCurrent)
        return;
    DRAW_ClearScreen__Fiiiffiiiiii(1, 1, 0, 1.0f, 1.0f, 0, 1, 0, 1, 0, 1);
    ScreenCamera* source = Source();
    ScreenLevel* level = Onto();
    if (level && source)
        level->Render(source);
    FrameStore_Capture__FPviiiii(ScreenCopies::Get(), 1, 0, 0, 1, 0);
    ScreenCopies::Get()->isCurrent = 1;
}

// 0x801F4644 (56 bytes)
CSnapshotEffect* CSnapshotEffect::Alloc(EffectBitmap* bitmap) { return new CSnapshotEffectPS2(bitmap); }

// 0x801F467C (20 bytes): the size of the picture
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CSnapshotEffect::GetPictureSize(int* width, int* height) {
    *width = 640;
    *height = 480;
}

// 0x801F4690 (8 bytes)
int CSnapshotEffect::InTextureRender() {
    return 0;
}

// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_80288030[] = "Blocking on an async load for CRC=%x.\n";

// 0x801F4698 (60 bytes)
CSnapshotEffectPS2::CSnapshotEffectPS2(EffectBitmap* bitmap) : CSnapshotEffect(bitmap) {}

// 0x801F46D4 (48 bytes)
CSnapshotEffectPS2::~CSnapshotEffectPS2() {}

void CSnapshotEffectPS2::PreRender() {}
void CSnapshotEffectPS2::PostRender() {}
void CSnapshotEffectPS2::SetTextureForRender(EffectBitmap*) {}

// 0x801F4710 (152 bytes): the screen has changed, so the next effect needs a new copy.
void CSnapshotEffectPS2::FinishUsingMaterial() {
    ScreenCopies::Get()->isCurrent = 0;
    ENG_SetAlphaBlendEnable__Fi(0);
    beginMaterials();
    GXSetBlendMode(1, 4, 5, 0);
    GXTexModeSync();
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8028805C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80288088[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802880A4[] = "Filename not saved in release builds.";
extern const char lbl_802880CC[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_802880F4 = 0.0f;
}
