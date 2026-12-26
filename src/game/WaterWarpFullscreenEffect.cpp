// Vexx (GJXP51) - WaterWarpFullscreenEffect
// Range: 0x8007DE70 - 0x8007E83C.
#pragma implementation "water_warp_effect.hpp"
#include "game/post_effect_and_sound_types.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80261C48[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80261C74[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80261C90[] = "Filename not saved in release builds.";
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
const char* s_pClassname__26CWaterWarpFullscreenEffect __attribute__((aligned(8))) = "WaterWarpFullscreenEffect";  // the name of the effect
}

#pragma interface

// 0x8007DE70
CWaterWarpFullscreenEffect::CWaterWarpFullscreenEffect()
    : CFullscreenEffect(s_pClassname__26CWaterWarpFullscreenEffect),
      columns(3), rows(3), pointColumns(4), pointRows(4), pointCount(16), amount(0.03f), quadCount(9),
      oldTarget(0), depth(0), red(64), green(128), blue(255), speedScaleX(0.5f), speedScaleY(0.5f) {
    x_srand(static_cast<unsigned int>(x_GetTime__Fv()));
    int count = pointColumns * pointRows;
    ripples = new Ripple[count];
    while (count--) {
        ripples[count].limitX = x_frand__Fff(0.0f, 3.1415927f);
        ripples[count].limitY = x_frand__Fff(amount * 0.5f, amount);
        ripples[count].x = x_frand__Fff(-ripples[count].limitX, ripples[count].limitX);
        ripples[count].y = x_frand__Fff(-ripples[count].limitY, ripples[count].limitY);
        ripples[count].speedX = x_frand__Fff(-ripples[count].limitX, ripples[count].limitX) * speedScaleX;
        ripples[count].speedY = x_frand__Fff(-ripples[count].limitY, ripples[count].limitY) * speedScaleY;
        ripples[count].time = 0.0f;
    }
    points = new Vec3[pointCount];
    texCoords = new TexCoord[pointCount];
    colors = new Color[pointCount];
    stripPoints = new Vec3[quadCount * 6];
    stripTexCoords = new TexCoord[quadCount * 6];
    stripColors = new Color[quadCount * 6];
}

// 0x8007E188
void CWaterWarpFullscreenEffect::PreRender() {
    if (isActive()) {
        if (depth == 0 && users.empty()) {
            oldTarget = ENG_GetRenderTarget__Fv();
            ENG_SetRenderTarget__FP8x_bitmap(s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect);
            view screen;
            screen = _s_pPostProcessing__15CPostProcessing->camera->View();
            screen.SetViewport(0, 0, s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect->Width(), s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect->Height());
            _s_pPostProcessing__15CPostProcessing->camera->cameraView = screen;
        }
        ++depth;
    }
}

// 0x8007E390
void CWaterWarpFullscreenEffect::PostRender() {
    if (isActive() && depth > 0) {
        --depth;
        if (depth == 0 && users.empty()) {
            ENG_SetRenderTarget__FP8x_bitmap(oldTarget);
            view screen;
            screen = _s_pPostProcessing__15CPostProcessing->camera->View();
            screen.SetViewport(0, 0, oldTarget->Width(), oldTarget->Height());
            _s_pPostProcessing__15CPostProcessing->camera->cameraView = screen;
        }
    }
}

// 0x8007E588: moves the ripples
void CWaterWarpFullscreenEffect::Update() {
    if (state == StateOn || !users.empty()) {
        int count = (columns + 1) * (rows + 1);
        while (count--) {
            ripples[count].x += ripples[count].speedX * _g_Game->frameTime;
            if (ripples[count].x > 6.28318548f)
                ripples[count].x -= 6.28318548f;
            else if (ripples[count].x < -6.28318548f)
                ripples[count].x += 6.28318548f;
            ripples[count].y += ripples[count].speedY * ripples[count].time * _g_Game->frameTime;
            if (ripples[count].time < 1.0f) {
                ripples[count].time += _g_Game->frameTime;
                if (ripples[count].time < 1.0f)     // the original is wrong here: the time jumps to 1 at once
                    ripples[count].time = 1.0f;
            }
            if (Absolute(ripples[count].y) >= ripples[count].limitY) {
                ripples[count].speedY = -ripples[count].speedY;
                ripples[count].time = 0.0f;
                ripples[count].y = ripples[count].y > 0.0f ? ripples[count].limitY : -ripples[count].limitY;
            }
        }
    }
}

// 0x8007E70C
CWaterWarpFullscreenEffect::~CWaterWarpFullscreenEffect() {
    if (ripples) {
        delete[] ripples;
        ripples = 0;
    }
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
}

// 0x8007E7E4
void CWaterWarpFullscreenEffect::Clear() {
    if (isActive() && depth > 0 && users.empty())
        ENG_ClearRenderTarget__Fii(0, 1);
}

extern "C" {
// Constants of inline functions that wait for a resource or make a color, not used in this build
extern const char lbl_80261D00[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80261D28 = 255.0f;
}
