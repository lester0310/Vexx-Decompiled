// Vexx (GJXP51) - Motion blur effect: drawing
// Range: 0x801F10D4 - 0x801F18B4 (2016 bytes, 3 functions)
// Built with -mps-float. Owns .rodata 0x80287C30-0x80287C78, so the constants must stay literals.
#include "game/minigame_decls.hpp"

extern "C" {
// 0x801F10D4 (1524 bytes)
void Display__30CMotionBlurFullscreenEffectPS2Fv(MotionBlurEffect* self) {
    if (!self->IsActive())
        return;
    beginMaterials();
    updateFog();
    DRAW_SetMode__FUi(0x05555333);
    beginMaterials();
    GXSetNumTevStages(1);
    if (ScreenCopies::Get()->Screen()) {
        GXLoadTexObj(ScreenCopies::Get()->Screen(), 0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevOp(0, 0);
        ENG_SetAlphaBlendEnable__Fi(1);
        GXSetZMode(1, 7, 1);
        GXSetBlendMode(1, 4, 5, 3);
        GXSetCullMode(0);
        ScreenBitmap* target = getRenderTarget();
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
                    u0 = x0;
                    v0 = y0;
                    u1 = x1;
                    v1 = y1;
                    Display__30CMotionBlurFullscreenEffectPS2Fffffffff(self, u0 * scaleX, v0 * scaleY, u1 * scaleX, v1 * scaleY, width, height, x0, y0);
                }
            }
        } else {
            float width = target->Width();
            float height = target->Height();
            u0 = v0 = 0.0f;
            u1 = v1 = 1.0f;
            Display__30CMotionBlurFullscreenEffectPS2Fffffffff(self, u0, v0, u1, v1, width, height, 0.0f, 0.0f);
        }
        GXSetZMode(1, 3, 1);
        GXSetBlendMode(1, 4, 5, 0);
        ENG_SetAlphaBlendEnable__Fi(0);
        beginMaterials();
        ScreenCopies::Get()->isCurrent = 0;
        fn_801F6988(ScreenCopies::Get(), 1, 0, 0, 0, 0);
        ScreenCopies::Get()->isCurrent = 1;
    }
}

// 0x801F16C8 (452 bytes)
void Display__30CMotionBlurFullscreenEffectPS2Fffffffff(MotionBlurEffect* self, float u0, float v0, float u1, float v1, float width, float height, float x, float y) {
    Vertex positions[6];
    TexCoord uvs[6];
    VertexColor colors[6];
    float right = x + width;
    float bottom = y + height;
    int white = 255;
    unsigned char alpha = static_cast<unsigned char>(self->amount * 255.0f);
    int count = 0;
    positions[count].x = x;
    positions[count].y = y;
    positions[count].z = 1.0f;
    uvs[count].u = u0;
    uvs[count].v = v0;
    colors[count].r = white;
    colors[count].g = white;
    colors[count].b = white;
    colors[count].a = alpha;
    ++count;
    positions[count].x = right;
    positions[count].y = y;
    positions[count].z = 1.0f;
    uvs[count].u = u1;
    uvs[count].v = v0;
    colors[count].r = white;
    colors[count].g = white;
    colors[count].b = white;
    colors[count].a = alpha;
    ++count;
    positions[count].x = right;
    positions[count].y = bottom;
    positions[count].z = 1.0f;
    uvs[count].u = u1;
    uvs[count].v = v1;
    colors[count].r = white;
    colors[count].g = white;
    colors[count].b = white;
    colors[count].a = alpha;
    ++count;
    positions[count].x = x;
    positions[count].y = y;
    positions[count].z = 1.0f;
    uvs[count].u = u0;
    uvs[count].v = v0;
    colors[count].r = white;
    colors[count].g = white;
    colors[count].b = white;
    colors[count].a = alpha;
    ++count;
    positions[count].x = right;
    positions[count].y = bottom;
    positions[count].z = 1.0f;
    uvs[count].u = u1;
    uvs[count].v = v1;
    colors[count].r = white;
    colors[count].g = white;
    colors[count].b = white;
    colors[count].a = alpha;
    ++count;
    positions[count].x = x;
    positions[count].y = bottom;
    positions[count].z = 1.0f;
    uvs[count].u = u0;
    uvs[count].v = v1;
    colors[count].r = white;
    colors[count].g = white;
    colors[count].b = white;
    colors[count].a = alpha;
    fn_80013DC0(count + 1, positions, colors, uvs, 0, 0);
}

// 0x801F188C (40 bytes)
int Alloc__27CMotionBlurFullscreenEffectFv() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(52));
    return __ct__30CMotionBlurFullscreenEffectPS2Fv(reinterpret_cast<Argument0_fn_801F18B4*>(value10));
}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_80287C4C[] = "Blocking on an async load for CRC=%x.\n";
}
