#ifndef GAME_POST_PROCESSING_EFFECT_HPP
#define GAME_POST_PROCESSING_EFFECT_HPP
// CPostProcessing::CEffect and CPostProcessing::CFullscreenEffect: what an effect on the picture does before, during and after the drawing.
// PostProcessing.cpp writes the class tables (PostProcessing_table). materials_effects_types.hpp includes this after UserVector.
#pragma interface

// The interface of an object that uses an effect
struct CEffectUser {
    virtual ~CEffectUser();
    virtual void unknown1() = 0;
    virtual void unknown2() = 0;
};

// CPostProcessing::CEffect
struct CEffect {
    enum State { StateOff, StateOn, StateHeld };
    int id;                     // 0
    char* name;                 // 4
    int state;                  // 8
    UserVector users;           // 12
    int unknown28;              // 28
    CEffect(const char* name_);
    virtual ~CEffect();         // table at 32
    virtual void PreRender();
    virtual void PostRender();
    virtual void PostRenderAfterOverlays();
    virtual void Set(int state_);
    int isActive() const;
};

// CPostProcessing::CFullscreenEffect
struct CFullscreenEffect : CEffect {
    CFullscreenEffect(const char* name_);
    virtual ~CFullscreenEffect();
    virtual void Display();
    virtual void DisplayAfterOverlays();
    virtual void Clear();
};

// Retail has no separate copy of this function
#pragma interface "post_processing_effect_inlines"
inline int CEffect::isActive() const { return static_cast<unsigned int>(state - 1) <= 1; }
#pragma interface

#endif
