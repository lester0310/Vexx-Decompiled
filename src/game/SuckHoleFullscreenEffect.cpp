// Vexx (GJXP51) - CSuckHoleFullscreenEffect: the picture is sucked into a point
// INFERRED: the file name, from the class.
// Range: 0x8007D2EC - 0x8007DE70.
#pragma implementation "suck_hole_effect.hpp"
#include "game/post_effect_and_sound_types.hpp"

#pragma interface

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80261B50[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80261B7C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80261B98[] = "Filename not saved in release builds.";
extern const char lbl_80261BC0[] = "SuckHoleFullscreenEffect";  // s_pClassname points to it
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
const char* s_pClassname__25CSuckHoleFullscreenEffect __attribute__((aligned(8))) = lbl_80261BC0;  // the name of the effect

// 0x8007D2EC
CSuckHoleFullscreenEffect::CSuckHoleFullscreenEffect(float number, float)
    : CFullscreenEffect(s_pClassname__25CSuckHoleFullscreenEffect), depth(0), oldTarget(0), unknown88(number), unknown92(0.0f), unknown96(0.0f),
      unknown100(1.0f), unknown104(0.0f), inward(0), unknown124(1), unknown128(1), unknown136(0) {
    quadCount = 64;
    points = new Vec3[81];
    offsets = new Vec3[81];
    texCoords = new TexCoord[81];
    colors = new Color[81];
    stripPoints = new Vec3[quadCount * 6];
    stripTexCoords = new TexCoord[quadCount * 6];
    stripColors = new Color[quadCount * 6];
    unknown72 = new float[81];
    unknown76 = new float[81];
    x_bitmap* screen = ENG_GetRenderTarget__Fv();
    float width = screen->Width();
    float height = screen->Height();
    Vec3 corner;
    float step = 0.125f;
    corner.x = 0.0f;
    corner.y = 0.0f;
    Vec3 center;
    center.x = width * 0.5f;
    center.y = height * 0.5f;
    center.z = 1.0f;
    float stepX = width * step;
    float stepY = height * step;
    float v = 0.0f;
    float y = 0.0f;
    for (int i = 0; i < 9; ++i, y += stepY, v += step) {
        float x = 0.0f;
        float u = 0.0f;
        for (int j = 0; j < 9; ++j) {
            points[i * 9 + j].x = x;
            points[i * 9 + j].y = y;
            points[i * 9 + j].z = 1.0f;
            texCoords[i * 9 + j].u = u;
            texCoords[i * 9 + j].v = v;
            colors[i * 9 + j].r = 255;
            colors[i * 9 + j].g = 255;
            colors[i * 9 + j].b = 255;
            colors[i * 9 + j].a = 255;
            x += stepX;
            u += step;
        }
    }
    SetCoordinateTarget(width * 0.5f, height * 0.5f, 1);
    unknown96 = 4.5f;
}

// 0x8007D648
void CSuckHoleFullscreenEffect::Reset() {
    x_bitmap* screen = ENG_GetRenderTarget__Fv();
    float width = screen->Width();
    float height = screen->Height();
    float radius = x_sqrt__Ff(width * width + height * height) * 0.5f;
    for (int i = 0; i < 9; ++i) {
        for (int j = 0; j < 9; ++j) {
            if (inward == 0) {
                unknown72[i * 9 + j] = 0.0f;
                unknown76[i * 9 + j] = Length(offsets[i * 9 + j]) / radius;
                unknown76[i * 9 + j] += (1.0f - Length(offsets[i * 9 + j]) / radius) * 0.5f;
            } else {
                unknown72[i * 9 + j] = 1.0f;
                unknown76[i * 9 + j] = -(1.0f - Length(offsets[i * 9 + j]) / radius);
                unknown76[i * 9 + j] += -(Length(offsets[i * 9 + j]) / radius) * 0.5f;
            }
        }
    }
    unknown96 = 2.5f;
    unknown92 = 0.0f;
    unknown104 = 0.0f;
    unknown124 = 1;
    unknown136 = 0;
}

// 0x8007D890
CSuckHoleFullscreenEffect::~CSuckHoleFullscreenEffect() {
    if (points) {
        delete[] points;
        points = 0;
        delete[] texCoords;
        texCoords = 0;
        delete[] colors;
        colors = 0;
        delete[] stripPoints;
        stripPoints = 0;
        delete[] stripTexCoords;
        stripTexCoords = 0;
        delete[] stripColors;
        stripColors = 0;
    }
    if (offsets) {
        delete[] offsets;
        offsets = 0;
        delete[] unknown72;
        unknown72 = 0;
        delete[] unknown76;
        unknown76 = 0;
    }
}

// 0x8007D990
void CSuckHoleFullscreenEffect::PreRender() {
    if (isActive()) {
        if (depth == 0 && unknown128 == 0) {
            oldTarget = ENG_GetRenderTarget__Fv();
            ENG_SetRenderTarget__FP8x_bitmap(s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect);
            ENG_ClearRenderTarget__Fii(1, 1);
            view screen;
            screen = _s_pPostProcessing__15CPostProcessing->camera->View();
            screen.SetViewport(0, 0, s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect->Width(), s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect->Height());
            _s_pPostProcessing__15CPostProcessing->camera->cameraView = screen;
        }
        ++depth;
    }
}

// 0x8007DB9C
void CSuckHoleFullscreenEffect::PostRender() {
    if (isActive()) {
        if (depth > 0) {
            --depth;
            if (depth == 0 && unknown128 == 0) {
                ENG_SetRenderTarget__FP8x_bitmap(oldTarget);
                view screen;
                screen = _s_pPostProcessing__15CPostProcessing->camera->View();
                screen.SetViewport(0, 0, oldTarget->Width(), oldTarget->Height());
                _s_pPostProcessing__15CPostProcessing->camera->cameraView = screen;
            }
        }
        if (unknown128 != unknown124) {
            unknown128 = unknown124;
            unknown132 = 1;
        }
    }
}

// 0x8007DDA8
void CSuckHoleFullscreenEffect::Set(int state_) { state = state_; }

// A string of the inline functions that wait for a resource, not used in this build
extern const char lbl_80261C18[] = "Blocking on an async load for CRC=%x.\n";

// 0x8007DDB0
void CSuckHoleFullscreenEffect::SetCoordinateTarget(float x, float y, int inward_) {
    target.x = x;
    target.y = y;
    target.z = 1.0f;
    inward = inward_;
    for (int i = 0; i < 9; ++i) {
        for (int j = 0; j < 9; ++j) {
            offsets[i * 9 + j].x = target.x - points[i * 9 + j].x;
            offsets[i * 9 + j].y = target.y - points[i * 9 + j].y;
            offsets[i * 9 + j].z = target.z - points[i * 9 + j].z;
        }
    }
    Reset();
}

// 0x8007DE68
void CSuckHoleFullscreenEffect::Display() {}

// 0x8007DE6C
void CSuckHoleFullscreenEffect::Clear() {}
