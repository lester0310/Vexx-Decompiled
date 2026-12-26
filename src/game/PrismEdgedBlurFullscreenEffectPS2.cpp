// Vexx (GJXP51) - Prism edged blur: draws the picture 16 times, a little smaller each time
// Range: 0x801F1A6C - 0x801F259C (2864 bytes, 8 functions). INFERRED: the file name, from the class of the PS2 build; the GameCube file
// may have had another ending.
// Built with -mps-float. Owns .rodata 0x80287C78-0x80287D98 and .bss 0x8031ED34-0x8031ED54, so the constants must stay literals.
#include "game/minigame_decls.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80287C78[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80287CA4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80287CC0[] = "Filename not saved in release builds.";

// The texts of the constructor and the destructor. They stand here because both were probably inline functions of the class.
extern const char lbl_80287CE8[] = "Post: Prismedgedblur created\n";
extern const char lbl_80287D08[] = "Post: Prismedgedblur destroyed\n";
}

extern "C" {
// 0x801F1A6C (1436 bytes)
void Display__34CPrismEdgedBlurFullscreenEffectPS2Fv(TintedBlurEffect* self) {
    if (!self->IsActive() && self->cameras.empty())
        return;
    ScreenBitmap* target = getRenderTarget();
    beginMaterials();
    updateFog();
    DRAW_SetMode__FUi(0x05555333);
    if (fn_801F6988(ScreenCopies::Get(), 1, 0, 0, 1, 0)) {
        beginMaterials();
        GXSetNumTevStages(1);
        GXLoadTexObj(ScreenCopies::Get()->Screen(), 0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevOp(0, 0);
        ENG_SetAlphaBlendEnable__Fi(1);
        GXSetZMode(1, 7, 1);
        GXSetBlendMode(1, 1, 0, 3);
        GXSetCullMode(0);
        float u0, v0, u1, v1;
        if (!self->cameras.empty()) {
            for (ScreenCamera** item = self->cameras.begin(); item != self->cameras.end(); ++item) {
                ScreenCamera* camera = *item;
                if (!self->user || self->user->Uses(camera)) {
                    view seen;
                    seen = camera->View();
                    int left, top, right, bottom;
                    seen.GetViewport(left, top, right, bottom);
                    float x0 = left;
                    float y0 = top;
                    float x1 = right;
                    float y1 = bottom;
                    float width = x1 - x0;
                    float height = y1 - y0;
                    float scaleX = 1.0f / target->Width();
                    float scaleY = 1.0f / target->Height();
                    self->camera = *item;
                    u0 = x0;
                    v0 = y0;
                    u1 = x1;
                    v1 = y1;
                    Display__34CPrismEdgedBlurFullscreenEffectPS2Fffffffff(self, u0 * scaleX, v0 * scaleY, u1 * scaleX, v1 * scaleY, width, height, x0, y0);
                }
            }
        } else {
            float width = target->Width();
            float height = target->Height();
            self->camera = screenEffects->camera;
            u0 = v0 = 0.0f;
            u1 = v1 = 1.0f;
            Display__34CPrismEdgedBlurFullscreenEffectPS2Fffffffff(self, u0, v0, u1, v1, width, height, 0.0f, 0.0f);
        }
        GXSetZMode(1, 3, 1);
        GXSetBlendMode(1, 4, 5, 0);
        ENG_SetAlphaBlendEnable__Fi(0);
        beginMaterials();
    }
}

struct BlurColor {
    unsigned char r, g, b, a;
    BlurColor(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) : r(r_), g(g_), b(b_), a(a_) {}
};
void DrawScreen(BlurColor, float x, float y, float z, float width, float height, float u0, float v0, float u1, float v1) __asm__("fn_80012AD8");

// 0x801F2008 (1080 bytes)
void Display__34CPrismEdgedBlurFullscreenEffectPS2Fffffffff(TintedBlurEffect* self, float u0, float v0, float u1, float v1, float width, float height, float x, float y) {
    unsigned char red = static_cast<unsigned char>(self->red * 255.0f);
    unsigned char green = static_cast<unsigned char>(self->green * 255.0f);
    unsigned char blue = static_cast<unsigned char>(self->blue * 255.0f);
    float strength = 1.0f;
    float drawnWidth = width;
    float drawnHeight = height;
    int steps = 16;
    float inset = 0.1f;
    float left = u0;
    float top = v0;
    float right = u1;
    float bottom = v1;
    float lastWidth = drawnWidth * 0.6f;
    float lastHeight = drawnHeight * 0.6f;
    ScreenCamera* camera = self->camera;
    if (camera) {
        static AiVec3 lastPosition;
        static AiVec3 lastRotation;
        AiVec3 position = camera->position;
        AiVec3 rotation;
        GetRotations__6CActorCFP7radian3(camera, &rotation);
        AiVec3 moved;
        moved = position - lastPosition;
        if (x_sqrt__Ff(moved.SquaredLength()) > 0.25f) {
            lbl_802A7E34 = 1;
            if (lbl_802A7E30 > 0.1f)
                lbl_802A7E30 -= 0.026666667f;
            lastPosition = position;
            lastRotation = rotation;
        } else if (lbl_802A7E34 == 1) {
            if (lbl_802A7E30 < 0.95f) {
                lbl_802A7E30 += 0.006666667f;
            } else {
                lbl_802A7E30 = 0.95f;
                lbl_802A7E34 = 0;
            }
        }
    } else {
        lbl_802A7E34 = 0;
    }
    float stepWidth = (lastWidth - width) / steps;
    float stepHeight = (lastHeight - height) / steps;
    float stepU = (u1 - u0) * inset / steps;
    float stepV = (v1 - v0) * inset / steps;
    for (int i = 0; i < steps; ++i) {
        if (i > 0) {
            if (lbl_802A7E34 == 1)
                strength = lbl_802A7E30;
            else if (i < steps - 1)
                strength = 0.7f;
            else
                strength = 0.95f;
        } else {
            strength = 1.0f;
        }
        DrawScreen(BlurColor(red, green, blue, static_cast<unsigned char>(strength * 255.0f)), x + width * 0.5f - drawnWidth * 0.5f, y + height * 0.5f - drawnHeight * 0.5f, 1.0f, drawnWidth, drawnHeight,
            left, top, right, bottom);
        drawnWidth += stepWidth;
        drawnHeight += stepHeight;
        left += stepU;
        right -= stepU;
        top += stepV;
        bottom -= stepV;
    }
}
}

extern "C" {
// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_80287D70[] = "Blocking on an async load for CRC=%x.\n";
}

extern "C" {
// 0x801F2440 (40 bytes)
int Alloc__31CPrismEdgedBlurFullscreenEffectFv() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(60));
    return __ct__34CPrismEdgedBlurFullscreenEffectPS2Fv(reinterpret_cast<Argument0_fn_801F2468*>(value10));
}

// 0x801F2468 (120 bytes)
int __ct__34CPrismEdgedBlurFullscreenEffectPS2Fv(Argument0_fn_801F2468* argument0) {
    __ct__31CPrismEdgedBlurFullscreenEffectFv(argument0);
    argument0->field56 = 0;
    argument0->field32 = reinterpret_cast<int>(&__vt__34CPrismEdgedBlurFullscreenEffectPS2);
    x_printf__FPCce(lbl_80287CE8);
    argument0->field40 = ENG_GetRenderTarget__Fv();
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F6D4C(lbl_802A7E40);
    return reinterpret_cast<int>(argument0);
}

// 0x801F24E0 (112 bytes)
void __dt__34CPrismEdgedBlurFullscreenEffectPS2Fv(Argument0_fn_801F24E0* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&__vt__34CPrismEdgedBlurFullscreenEffectPS2);
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F59DC(lbl_802A7E40);
    x_printf__FPCce(lbl_80287D08);
    __dt__31CPrismEdgedBlurFullscreenEffectFv(argument0, argument1);
}

// 0x801F2550 (32 bytes)
void PreRender__34CPrismEdgedBlurFullscreenEffectPS2Fv(Argument0_fn_801F2550* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    argument0->field36 = argument0->field36 + 1;
}

// 0x801F2570 (40 bytes)
void PostRender__34CPrismEdgedBlurFullscreenEffectPS2Fv(Argument0_fn_801F2570* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    if (argument0->field36 <= 0) {
        return;
    }
    argument0->field36 = argument0->field36 - 1;
}

// 0x801F2598 (4 bytes)
void fn_801F2598() {
}
}
