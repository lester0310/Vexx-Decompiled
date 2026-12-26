// Vexx (GJXP51) - CRadialBlurFullscreenEffect: the picture several times, each turned a little further
// INFERRED: the file name, from the class.
// Range: 0x8007CC5C - 0x8007D2EC.
#pragma implementation "radial_blur_effect.hpp"
#include "game/post_effect_and_sound_types.hpp"

#pragma interface

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80261A70[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80261A9C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80261AB8[] = "Filename not saved in release builds.";
extern const char lbl_80261AE0[] = "RadialBlurFullscreenEffect";  // s_pClassname points to it
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
const char* s_pClassname__27CRadialBlurFullscreenEffect __attribute__((aligned(8))) = lbl_80261AE0;  // the name of the effect

// 0x8007CC5C: draws the screen eight times, turned a little further each time
void CRadialBlurFullscreenEffect::Display() {
    if (!isActive())
        return;
    unsigned char r = static_cast<unsigned char>(red * 255.0f);
    unsigned char g = static_cast<unsigned char>(green * 255.0f);
    unsigned char b = static_cast<unsigned char>(blue * 255.0f);
    int width = oldTarget->Width();
    int height = oldTarget->Height();
    int halfWidth = width / 2;
    int halfHeight = height / 2;
    _g_pMaterialManager->ActivateMaterial(_g_pMaterialManager->defaultMaterial, 0, 0.0f, 0);
    DRAW_SetMode__FUi(0x05555335);
    if (_g_pFogManager)
        _g_pFogManager->Deactivate();
    ConstrainXY__15CSnapshotEffectFRiRi(1);
    ENG_SetAlphaBlendFunc__F10qblendfunc(3);
    ENG_SetFogLocked__Fi(s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect);
    Vec3 points[48];
    Color colors[48];
    TexCoord texCoords[48];
    for (int i = 0; i < 8; ++i) {
        points[i * 6].x = -halfWidth;
        points[i * 6].y = -halfHeight;
        points[i * 6].z = 0.0f;
        texCoords[i * 6].u = 0.0f;
        texCoords[i * 6].v = 0.0f;
        points[i * 6 + 1].x = halfWidth;
        points[i * 6 + 1].y = -halfHeight;
        points[i * 6 + 1].z = 0.0f;
        texCoords[i * 6 + 1].u = 1.0f;
        texCoords[i * 6 + 1].v = 0.0f;
        points[i * 6 + 2].x = halfWidth;
        points[i * 6 + 2].y = halfHeight;
        points[i * 6 + 2].z = 0.0f;
        texCoords[i * 6 + 2].u = 1.0f;
        texCoords[i * 6 + 2].v = 1.0f;
        points[i * 6 + 3].x = halfWidth;
        points[i * 6 + 3].y = halfHeight;
        points[i * 6 + 3].z = 0.0f;
        texCoords[i * 6 + 3].u = 1.0f;
        texCoords[i * 6 + 3].v = 1.0f;
        points[i * 6 + 4].x = -halfWidth;
        points[i * 6 + 4].y = halfHeight;
        points[i * 6 + 4].z = 0.0f;
        texCoords[i * 6 + 4].u = 0.0f;
        texCoords[i * 6 + 4].v = 1.0f;
        points[i * 6 + 5].x = -halfWidth;
        points[i * 6 + 5].y = -halfHeight;
        points[i * 6 + 5].z = 0.0f;
        texCoords[i * 6 + 5].u = 0.0f;
        texCoords[i * 6 + 5].v = 0.0f;
        for (int j = 0; j < 6; ++j) {
            float sine, cosine;
            float angle = -3.0f + 6.0f * (i * 0.125f);      // -3 to 3 degrees
            x_sincos__FfRfRf(angle * 0.0174532925f, sine, cosine);
            Turn(points[i * 6 + j], sine, cosine);
            points[i * 6 + j].x += halfWidth;
            points[i * 6 + j].y += halfHeight;
            colors[i * 6 + j].r = r;
            colors[i * 6 + j].g = g;
            colors[i * 6 + j].b = b;
            colors[i * 6 + j].a = 64;
        }
    }
    DRAW_2DTriangles__FiPC7vector3PC5colorPC7vector2PC7vector3i(48, points, colors, texCoords, 0, 1);
}

// A string of the inline functions that wait for a resource, not used in this build
extern const char lbl_80261B24[] = "Blocking on an async load for CRC=%x.\n";

// 0x8007D124
CRadialBlurFullscreenEffect::CRadialBlurFullscreenEffect()
    : CFullscreenEffect(s_pClassname__27CRadialBlurFullscreenEffect), depth(0), oldTarget(0), red(1.0f), green(1.0f), blue(1.0f) {}

// 0x8007D188
CRadialBlurFullscreenEffect::~CRadialBlurFullscreenEffect() {}

// 0x8007D1B8
void CRadialBlurFullscreenEffect::PreRender() {
    if (isActive()) {
        if (depth == 0 && users.empty()) {
            oldTarget = ENG_GetRenderTarget__Fv();
            ENG_SetRenderTarget__FP8x_bitmap(s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect);
        }
        ++depth;
    }
}

// 0x8007D230
void CRadialBlurFullscreenEffect::PostRender() {
    if (isActive() && depth > 0) {
        --depth;
        if (depth == 0 && users.empty())
            ENG_SetRenderTarget__FP8x_bitmap(oldTarget);
    }
}

// 0x8007D294
void CRadialBlurFullscreenEffect::Clear() {
    if (isActive() && depth > 0 && users.empty())
        ENG_ClearRenderTarget__Fii(1, 1);
}
