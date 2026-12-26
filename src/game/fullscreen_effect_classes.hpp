#ifndef GAME_FULLSCREEN_EFFECT_CLASSES_HPP
#define GAME_FULLSCREEN_EFFECT_CLASSES_HPP

// The classes behind the full screen effects of the GameCube: CPostProcessing::CEffect and what derives from it. Class and function names are from
// the PS2 build. INFERRED: the names of the fields. The classes of the four effects that draw stand in their files.
// The file that includes this has its own forms of a camera, its list, its filter and a bitmap: name them first with the typedefs EffectCamera,
// EffectCameras, EffectFilter and EffectBitmap. materials_effects_types.hpp has the same classes for the files that define them.
class CPostProcessing {
public:
    class CEffect {
    public:
        enum EffectState { kOff, kOn, kHeld };

        CEffect(const char* name);
        // 32: the virtual functions
        virtual ~CEffect();                        // 1
        virtual void PreRender();                  // 2
        virtual void PostRender();                 // 3
        virtual void PostRenderAfterOverlays();    // 4
        virtual void Set(EffectState state);       // 5
        int IsActive() const { return static_cast<unsigned int>(m_state - 1) <= 1; }

        int unknown0;
        char* m_name;            // 4
        int m_state;             // 8: EffectState
        EffectCameras m_cameras; // 12: that it is drawn for; empty for all
        EffectFilter* m_filter;  // 28: decides for each camera; 0 for none
    };
    class CFullscreenEffect : public CEffect {
    public:
        CFullscreenEffect(const char* name);
        virtual ~CFullscreenEffect();
        virtual void Display();                    // 6
        virtual void DisplayAfterOverlays();       // 7
        virtual void Clear();                      // 8
    };

    CEffect* GetEffect(const char* name, int number);
    CFullscreenEffect* GetFullscreenEffect(const char* name, int number);
    void AddFullscreenEffect(CFullscreenEffect* effect);
    static CPostProcessing* _s_pPostProcessing;
};

class CMotionBlurFullscreenEffect : public CPostProcessing::CFullscreenEffect {
public:
    CMotionBlurFullscreenEffect();
    virtual ~CMotionBlurFullscreenEffect();
    virtual void PreRender();
    virtual void PostRender();
    virtual void Set(EffectState state);
    virtual void Display();
    virtual void Clear();
    static CMotionBlurFullscreenEffect* Alloc();
    static const char* s_pClassname;

    int m_users;                 // 36: PreRender without PostRender
    EffectBitmap* m_target;      // 40
    float m_amount;              // 44
};
class CPrismEdgedBlurFullscreenEffect : public CPostProcessing::CFullscreenEffect {
public:
    CPrismEdgedBlurFullscreenEffect();
    virtual ~CPrismEdgedBlurFullscreenEffect();
    virtual void PreRender();
    virtual void PostRender();
    virtual void Display();
    virtual void Clear();
    static CPrismEdgedBlurFullscreenEffect* Alloc();
    static const char* s_pClassname;
    void SetTint(float red, float green, float blue) {
        m_red = red;
        m_green = green;
        m_blue = blue;
    }

    int m_users;                 // 36
    EffectBitmap* m_target;      // 40
    float m_red, m_green, m_blue;  // 44
};
class CRadialBlurFullscreenEffect : public CPostProcessing::CFullscreenEffect {
public:
    CRadialBlurFullscreenEffect();
    virtual ~CRadialBlurFullscreenEffect();
    virtual void PreRender();
    virtual void PostRender();
    virtual void Display();
    virtual void Clear();
    static CRadialBlurFullscreenEffect* Alloc();
    static const char* s_pClassname;
    void SetTint(float red, float green, float blue) {
        m_red = red;
        m_green = green;
        m_blue = blue;
    }

    int m_users;                 // 36
    EffectBitmap* m_target;      // 40
    float m_red, m_green, m_blue;  // 44
};

#endif
