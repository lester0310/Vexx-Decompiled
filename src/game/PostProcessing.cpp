// Vexx (GJXP51) - CPostProcessing and its effect base classes: 0x8007B84C - 0x8007C52C
// INFERRED: the file name, from the class.
#pragma implementation "post_processing_effect.hpp"
#include "game/materials_effects_types.hpp"

extern "C" {
void Reset__8x_bitmapFv(x_bitmap*);
int VRAM_GetRenderTargetBitmapFormat__Fv();
int VRAM_GetRenderTargetSuggestedHeight__Fv();
int VRAM_GetRenderTargetSuggestedWidth__Fv();
void SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii(x_bitmap*, int format, int width, int height);
void VRAM_RegisterRenderTarget__FR8x_bitmapi(x_bitmap*, int);
void VRAM_UnRegisterRenderTarget(x_bitmap*) __asm__("UNREF__FRCQ25x_std84vector_");
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
int s_nextID__Q215CPostProcessing7CEffect __attribute__((aligned(8))) = 1;            // the id of the next effect
int s_installed__Q215CPostProcessing17CFullscreenEffect = 0;            // users of the shared render target
x_bitmap* s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect = 0;      // the shared render target
CPostProcessing* _s_pPostProcessing__15CPostProcessing = 0;
}

struct x_bitmap {
    int words[8];
    x_bitmap() { Reset__8x_bitmapFv(this); }
    ~x_bitmap();
};

inline void useSharedTarget() {
    if (s_installed__Q215CPostProcessing17CFullscreenEffect == 0) {
        s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect = new x_bitmap;
        SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii(s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect, VRAM_GetRenderTargetBitmapFormat__Fv(),
            VRAM_GetRenderTargetSuggestedHeight__Fv(), VRAM_GetRenderTargetSuggestedWidth__Fv());
        VRAM_RegisterRenderTarget__FR8x_bitmapi(s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect, 0);
    }
    ++s_installed__Q215CPostProcessing17CFullscreenEffect;
}

inline void releaseSharedTarget() {
    if (s_installed__Q215CPostProcessing17CFullscreenEffect > 0)
        --s_installed__Q215CPostProcessing17CFullscreenEffect;
    if (s_installed__Q215CPostProcessing17CFullscreenEffect == 0) {
        VRAM_UnRegisterRenderTarget(s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect);
        delete s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect;
        s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect = 0;
    }
}

inline int nextEffectId() { return s_nextID__Q215CPostProcessing7CEffect++; }

// The separate copies of these functions have their retail names below
#pragma interface "post_processing_effect_inlines"
inline CEffect::CEffect(const char* name_) : state(0), unknown28(0) {
    name = new char[x_strlen__FPCc(name_) + 1];
    x_strcpy__FPcPCc(name, name_);
    id = nextEffectId();
}
inline CEffect::~CEffect() {
    if (name) {
        delete[] name;
        name = 0;
    }
    users.clear();
}
inline CFullscreenEffect::CFullscreenEffect(const char* name_) : CEffect(name_) { useSharedTarget(); }
inline CFullscreenEffect::~CFullscreenEffect() { releaseSharedTarget(); }

#pragma interface

inline CPostProcessing::CPostProcessing() : camera(0), unknown68(0), unknown72(0) {
    effects.reserve(16);
    newEffects.reserve(16);
    fullscreen.reserve(16);
    newFullscreen.reserve(16);
    enabled = 1;
    useSharedTarget();
}
inline CPostProcessing::~CPostProcessing() {
    releaseSharedTarget();
    fullscreen.clear();
    effects.clear();
    newFullscreen.clear();
    newEffects.clear();
}

extern "C" {
// 0x8007B84C
CFullscreenEffect* __ct__Q215CPostProcessing17CFullscreenEffectFPCc(void* place, const char* name) {
    return new (static_cast<x_std_PlacementNewDummy*>(place)) CFullscreenEffect(name);
}

// 0x8007B94C
CPostProcessing* __ct__15CPostProcessingFv(CPostProcessing* place) {
    return new (reinterpret_cast<x_std_PlacementNewDummy*>(place)) CPostProcessing;
}

// 0x8007BA64: StartRender
void StartRender__15CPostProcessingFv(CPostProcessing* self) {
    if (self->enabled) {
        if (self->newFullscreen.size() != 0) {
            CFullscreenEffect** end = self->newFullscreen.end();
            for (CFullscreenEffect** item = self->newFullscreen.begin(); item != end; ++item)
                self->fullscreen.push_back(*item);
            self->newFullscreen.clear();
        }
        {
            CFullscreenEffect** end = self->fullscreen.end();
            for (CFullscreenEffect** item = self->fullscreen.begin(); item != end; ++item)
                (*item)->PreRender();
        }
        if (self->newEffects.size() != 0) {
            CEffect** end = self->newEffects.end();
            for (CEffect** item = self->newEffects.begin(); item != end; ++item)
                self->effects.push_back(*item);
            self->newEffects.clear();
        }
        {
            CEffect** end = self->effects.end();
            for (CEffect** item = self->effects.begin(); item != end; ++item)
                (*item)->PreRender();
        }
    }
}
}

// 0x8007BB98
// Name INFERRED (not recovered): describes what the code does.
void CEffect::Set(int state_) { state = state_; }

extern "C" {
// 0x8007BBA0
CEffect* __ct__Q215CPostProcessing7CEffectFPCc(void* place, const char* name) {
    return new (static_cast<x_std_PlacementNewDummy*>(place)) CEffect(name);
}

// 0x8007BC2C
void __dt__Q215CPostProcessing7CEffectFv(CEffect* self, int flags) {
    self->CEffect::~CEffect();
    if (flags & 1)
        __builtin_delete(self);
}
}

// 0x8007BCA4
void CEffect::PreRender() {}

// 0x8007BCA8
void CEffect::PostRender() {}

// 0x8007BCAC
void CEffect::PostRenderAfterOverlays() {}

// 0x8007BCB0
// Name INFERRED (not recovered): describes what the code does.
CEffectUser::~CEffectUser() {}

extern "C" {
// 0x8007BCE4
void __dt__Q215CPostProcessing17CFullscreenEffectFv(CFullscreenEffect* self, int flags) {
    self->CFullscreenEffect::~CFullscreenEffect();
    if (flags & 1)
        __builtin_delete(self);
}
}

// 0x8007BDB0
void CFullscreenEffect::Display() {}

// 0x8007BDB4
void CFullscreenEffect::DisplayAfterOverlays() {}

// 0x8007BDB8
void CFullscreenEffect::Clear() {}

extern "C" {
// 0x8007BDBC: CPostProcessing::Install
void Install__15CPostProcessingFii() {
    if (_s_pPostProcessing__15CPostProcessing == 0)
        _s_pPostProcessing__15CPostProcessing = __ct__15CPostProcessingFv(static_cast<CPostProcessing*>(__nw__FUi(148)));
}

// 0x8007BE00
void CPostProcessing__Remove() {
    if (_s_pPostProcessing__15CPostProcessing) {
        __dt__15CPostProcessingFv(_s_pPostProcessing__15CPostProcessing, 3);
        _s_pPostProcessing__15CPostProcessing = 0;
    }
}

// 0x8007BE44
void __dt__15CPostProcessingFv(CPostProcessing* self, int flags) {
    self->CPostProcessing::~CPostProcessing();
    if (flags & 1)
        __builtin_delete(self);
}

// 0x8007BF24
void CPostProcessing__AddFullscreenEffect(CPostProcessing* self, CFullscreenEffect* effect) {
    if (effect)
        self->newFullscreen.push_back(effect);
}

// 0x8007BF58: RemoveFullscreenEffect
void RemoveFullscreenEffect__15CPostProcessingFPQ215CPostProcessing17CFullscreenEffect(CPostProcessing* self, CFullscreenEffect* effect) {
    if (effect) {
        for (CFullscreenEffect** item = self->fullscreen.begin(); item != self->fullscreen.end(); ++item) {
            if (*item == effect) {
                self->fullscreen.erase(item);
                return;
            }
        }
        for (CFullscreenEffect** item = self->newFullscreen.begin(); item != self->newFullscreen.end(); ++item) {
            if (*item == effect) {
                self->newFullscreen.erase(item);
                return;
            }
        }
    }
}

// 0x8007BFE4
void AddEffect__15CPostProcessingFPQ215CPostProcessing7CEffect(CPostProcessing* self, CEffect* effect) {
    if (effect)
        self->newEffects.push_back(effect);
}

// 0x8007C018: RemoveEffect
void RemoveEffect__15CPostProcessingFPQ215CPostProcessing7CEffect(CPostProcessing* self, CEffect* effect) {
    if (effect) {
        for (CEffect** item = self->effects.begin(); item != self->effects.end(); ++item) {
            if (*item == effect) {
                self->effects.erase(item);
                return;
            }
        }
        for (CEffect** item = self->newEffects.begin(); item != self->newEffects.end(); ++item) {
            if (*item == effect) {
                self->newEffects.erase(item);
                return;
            }
        }
    }
}

// 0x8007C0B0: StopRender
void StopRender__15CPostProcessingFv(CPostProcessing* self) {
    if (self->enabled) {
        for (CEffect** item = self->effects.begin(); item != self->effects.end(); ++item)
            (*item)->PostRender();
        for (CFullscreenEffect** item = self->fullscreen.begin(); item != self->fullscreen.end(); ++item)
            (*item)->PostRender();
    }
}

// 0x8007C15C: StopRenderAfterOverlays
void StopRenderAfterOverlays__15CPostProcessingFv(CPostProcessing* self) {
    if (self->enabled) {
        for (CEffect** item = self->effects.begin(); item != self->effects.end(); ++item)
            (*item)->PostRenderAfterOverlays();
        for (CFullscreenEffect** item = self->fullscreen.begin(); item != self->fullscreen.end(); ++item)
            (*item)->PostRenderAfterOverlays();
    }
}

// 0x8007C208: Display
void Display__15CPostProcessingFv(CPostProcessing* self) {
    if (self->enabled) {
        for (CFullscreenEffect** item = self->fullscreen.begin(); item != self->fullscreen.end(); ++item)
            (*item)->Display();
    }
}

// 0x8007C270: DisplayAfterOverlays
void DisplayAfterOverlays__15CPostProcessingFv(CPostProcessing* self) {
    if (self->enabled) {
        for (CFullscreenEffect** item = self->fullscreen.begin(); item != self->fullscreen.end(); ++item)
            (*item)->DisplayAfterOverlays();
    }
}

// 0x8007C2D8: Clear
void Clear__15CPostProcessingFv(CPostProcessing* self) {
    if (self->enabled) {
        for (CFullscreenEffect** item = self->fullscreen.begin(); item != self->fullscreen.end(); ++item)
            (*item)->Clear();
    }
}

// 0x8007C340: GetFullscreenEffect
CFullscreenEffect* GetFullscreenEffect__15CPostProcessingFPCci(CPostProcessing* self, const char* name, int id) {
    CFullscreenEffect* found = 0;
    CFullscreenEffect** item;
    for (item = self->fullscreen.begin(); item != self->fullscreen.end(); ++item) {
        if (x_strcmp__FPCcT0(name, (*item)->name) == 0 && (id == -1 || (*item)->id == id)) {
            found = *item;
            break;
        }
    }
    if (!found) {
        for (item = self->newFullscreen.begin(); item != self->newFullscreen.end(); ++item) {
            if (x_strcmp__FPCcT0(name, (*item)->name) == 0 && (id == -1 || (*item)->id == id)) {
                found = *item;
                break;
            }
        }
    }
    return found;
}

// 0x8007C430: GetEffect
CEffect* GetEffect__15CPostProcessingFPCci(CPostProcessing* self, const char* name, int id) {
    CEffect* found = 0;
    CEffect** item;
    for (item = self->effects.begin(); item != self->effects.end(); ++item) {
        if (x_strcmp__FPCcT0(name, (*item)->name) == 0 && (id == -1 || (*item)->id == id)) {
            found = *item;
            break;
        }
    }
    if (!found) {
        for (item = self->newEffects.begin(); item != self->newEffects.end(); ++item) {
            if (x_strcmp__FPCcT0(name, (*item)->name) == 0 && (id == -1 || (*item)->id == id)) {
                found = *item;
                break;
            }
        }
    }
    return found;
}

// 0x8007C528: an empty function; retail shares its symbol with CGame::RemoveThreading
void EndOfLevel__15CPostProcessingFv() {}
}
