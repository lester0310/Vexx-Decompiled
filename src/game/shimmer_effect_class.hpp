#ifndef GAME_SHIMMER_EFFECT_CLASS_HPP
#define GAME_SHIMMER_EFFECT_CLASS_HPP
// CShimmerEffect and CShimmerEffectPS2, with the types that the screen effects of the GameCube share. ShimmerEffect.cpp has the functions of the base.
#include "game/minigame_decls.hpp"
typedef ScreenCamera EffectCamera;
typedef CameraVector EffectCameras;
typedef EffectUser EffectFilter;
typedef ScreenBitmap EffectBitmap;
#include "game/fullscreen_effect_classes.hpp"

class CShimmerEffect : public CPostProcessing::CEffect {
public:
    CShimmerEffect(ScreenLevel* level, EffectBitmap* bitmap);
    virtual ~CShimmerEffect();
    virtual void PreRender();                    // 2
    virtual void PostRender() = 0;               // 3
    virtual void PostRenderAfterOverlays() = 0;  // 4
    static CShimmerEffect* Alloc(ScreenLevel* level, EffectBitmap* bitmap);

    // Name INFERRED (not recovered): the level that the effect belongs to, or the one that is drawn now.
    ScreenLevel* Onto() {
        if (m_level)
            return m_level;
        return screenEffects->level;
    }

    int m_ownsBitmap;            // 36
    EffectBitmap* m_bitmap;      // 40
    ScreenLevel* m_level;        // 44
    int unknown48;
    ParticleLayer* m_particles;  // 52
};
class CShimmerEffectPS2 : public CShimmerEffect {
public:
    CShimmerEffectPS2(ScreenLevel* level, EffectBitmap* bitmap);
    virtual ~CShimmerEffectPS2();
    virtual void PreRender();
    virtual void PostRender();
    virtual void PostRenderAfterOverlays();
};

#endif
