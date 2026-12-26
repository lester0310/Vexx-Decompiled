// Vexx (GJXP51) - CPrismEdgedBlurFullscreenEffect: the picture several times, each a little smaller
// INFERRED: the file name, from the class.
// Range: 0x8007C52C - 0x8007CC5C.
#pragma implementation "prism_edged_blur_effect.hpp"
#include "game/post_effect_and_sound_types.hpp"

#pragma interface

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80261978[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802619A4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802619C0[] = "Filename not saved in release builds.";
extern const char lbl_802619E8[] = "PrismEdgedBlurFullscreenEffect";  // s_pClassname points to it
const char* s_pClassname__31CPrismEdgedBlurFullscreenEffect = lbl_802619E8;  // the name of the effect
float moveAlpha_703 = 0.95f;  // how strong the edges are blurred
int doMoveAlpha_706 = 0;        // set while the camera moves

void CPrismEdgedBlurFullscreenEffect::Display() {
    if (!isActive())
        return;
    int width;
    if (oldTarget->hasHeader) width = oldTarget->header->width; else width = oldTarget->width;
    int height;
    if (oldTarget->hasHeader) height = oldTarget->header->height; else height = oldTarget->height;
    unsigned char r = static_cast<unsigned char>(red * 255.0f);
    unsigned char g = static_cast<unsigned char>(green * 255.0f);
    unsigned char b = static_cast<unsigned char>(blue * 255.0f);
    UseDefault();
    DRAW_SetMode__FUi(0x05555333);
    if (_g_pFogManager)
        _g_pFogManager->Deactivate();
    ENG_SetFogLocked__Fi(s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect);
    int steps = 16;
    const float one = 1.0f;
    float w = static_cast<float>(width);
    float h = static_cast<float>(height);
    float u0 = 0.0f, v0 = 0.0f;
    float u1 = one, v1 = one;
    float endU = 0.9f;
    float endW = w * 0.6f;
    float endH = h * 0.6f;
    ScreenCamera* camera = _s_pPostProcessing__15CPostProcessing->camera;
    if (camera) {
        static Vec3 lastPosition;
        static radian3 lastRotation;
        Vec3 position = camera->position;
        radian3 rotation;
        GetRotations__6CActorCFP7radian3(camera, &rotation);
        Vec3 move;
        move = position - lastPosition;
        if (Length(move) > 0.25f) {
            doMoveAlpha_706 = 1;
            if (moveAlpha_703 > 0.1f)
                moveAlpha_703 -= 0.026666667f;
            lastPosition = position;
            lastRotation = rotation;
        } else if (doMoveAlpha_706 == 1) {
            if (moveAlpha_703 < 0.95f) {
                moveAlpha_703 += 0.006666667f;
            } else {
                moveAlpha_703 = 0.95f;
                doMoveAlpha_706 = 0;
            }
        }
    } else {
        doMoveAlpha_706 = 0;
    }
    float stepW = (endW - w) / static_cast<float>(steps);
    float stepH = (endH - h) / static_cast<float>(steps);
    float stepU = (1.0f - endU) / static_cast<float>(steps);
    for (int i = 0; i < steps; ++i) {
        float alpha;
        if (i > 0) {
            if (doMoveAlpha_706 == 1)
                alpha = moveAlpha_703;
            else if (i < steps - 1)
                alpha = 0.7f;
            else
                alpha = 0.95f;
        } else {
            alpha = 1.0f;
        }
        DRAW_SpriteUV__Ffffffffff5color(Color(r, g, b, static_cast<unsigned char>(alpha * 255.0f)), static_cast<float>(width) * 0.5f - w * 0.5f,
                    static_cast<float>(height) * 0.5f - h * 0.5f, 1.0f, w, h, u0, v0, u1, v1);
        w += stepW;
        h += stepH;
        u0 += stepU;
        u1 -= stepU;
        v0 += stepU;
        v1 -= stepU;
    }
    _g_pMaterialManager->ActivateMaterial(_g_pMaterialManager->defaultMaterial, 0, 0.0f, 0);
    DRAW_SetMode__FUi(0x05533335);
}

// A string of the inline functions that wait for a resource, not used in this build
extern const char lbl_80261A44[] = "Blocking on an async load for CRC=%x.\n";

// 0x8007CA94
CPrismEdgedBlurFullscreenEffect::CPrismEdgedBlurFullscreenEffect()
    : CFullscreenEffect(s_pClassname__31CPrismEdgedBlurFullscreenEffect), depth(0), oldTarget(0), red(1.0f), green(1.0f), blue(1.0f) {}

// 0x8007CAF8
CPrismEdgedBlurFullscreenEffect::~CPrismEdgedBlurFullscreenEffect() {}

// 0x8007CB28
void CPrismEdgedBlurFullscreenEffect::PreRender() {
    if (isActive()) {
        if (depth == 0 && users.empty()) {
            oldTarget = ENG_GetRenderTarget__Fv();
            ENG_SetRenderTarget__FP8x_bitmap(s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect);
        }
        ++depth;
    }
}

// 0x8007CBA0
void CPrismEdgedBlurFullscreenEffect::PostRender() {
    if (isActive() && depth > 0) {
        --depth;
        if (depth == 0 && users.empty())
            ENG_SetRenderTarget__FP8x_bitmap(oldTarget);
    }
}

// 0x8007CC04
void CPrismEdgedBlurFullscreenEffect::Clear() {
    if (isActive() && depth > 0 && users.empty())
        ENG_ClearRenderTarget__Fii(1, 1);
}
