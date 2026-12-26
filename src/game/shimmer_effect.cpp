// Vexx (GJXP51) - CShimmerEffectPS2: the heat haze of the console; shimmer_effect_draw.cpp draws it
// Range: 0x801F4284 - 0x801F43CC (328 bytes, 3 functions)
// Built with -mps-float.
#include "game/minigame_decls.hpp"
typedef ScreenCamera EffectCamera;
typedef CameraVector EffectCameras;
typedef EffectUser EffectFilter;
typedef ScreenBitmap EffectBitmap;
#include "game/fullscreen_effect_classes.hpp"

class CLevel;
class CParticleSystem;

// ShimmerEffect.cpp has its functions.
class CShimmerEffect : public CPostProcessing::CEffect {
public:
    CShimmerEffect(CLevel* level, EffectBitmap* bitmap);
    virtual ~CShimmerEffect();
    virtual void PreRender();                    // 2
    virtual void PostRender() = 0;               // 3
    virtual void PostRenderAfterOverlays() = 0;  // 4
    static CShimmerEffect* Alloc(CLevel* level, EffectBitmap* bitmap);

    int m_ownsBitmap;              // 36
    EffectBitmap* m_bitmap;        // 40
    CLevel* m_level;               // 44
    int unknown48;
    CParticleSystem* m_particles;  // 52
};
class CShimmerEffectPS2 : public CShimmerEffect {
public:
    CShimmerEffectPS2(CLevel* level, EffectBitmap* bitmap);
    virtual ~CShimmerEffectPS2();
    virtual void PreRender();
    virtual void PostRender();
    virtual void PostRenderAfterOverlays();
};

// 0x801F4284 (64 bytes)
CShimmerEffect* CShimmerEffect::Alloc(CLevel* level, EffectBitmap* bitmap) { return new CShimmerEffectPS2(level, bitmap); }

// 0x801F42C4 (128 bytes)
CShimmerEffectPS2::CShimmerEffectPS2(CLevel* level, EffectBitmap* bitmap) : CShimmerEffect(level, bitmap) {
    x_printf__FPCce(lbl_80287F18);
    FrameStore_AddUser__FPv(ScreenCopies::Get());
    FrameStore_AddAuxUser__FPv(ScreenCopies::Get());
}

// 0x801F4344 (136 bytes)
CShimmerEffectPS2::~CShimmerEffectPS2() {
    FrameStore_Release__FPv(ScreenCopies::Get());
    FrameStore_ReleaseAux__FPv(ScreenCopies::Get());
    x_printf__FPCce(lbl_80287F30);
}
