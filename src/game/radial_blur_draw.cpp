// Vexx (GJXP51) - Radial blur effect: drawing
// Range: 0x801F259C - 0x801F30B4 (2840 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x80287E40-0x80287EA8, so the constants must stay literals.
#include "game/minigame_decls.hpp"

extern "C" {
// 0x801F259C (1552 bytes)
void Display__30CRadialBlurFullscreenEffectPS2Fv(TintedBlurEffect* self) {
    int users = 0;
    if (!self->cameras.empty()) {
        for (ScreenCamera** item = self->cameras.begin(); item != self->cameras.end(); ++item) {
            ScreenCamera* camera = *item;
            if (!self->user || self->user->Uses(camera) == 1)
                ++users;
        }
    }
    if (!self->IsActive() && (self->cameras.empty() || users <= 0))
        return;
    beginMaterials();
    DRAW_SetMode__FUi(0x05555335);
    if (!self->cameras.empty()) {
        if (!fn_801F6988(ScreenCopies::Get(), 1, 0, 0, 0, 0))
            return;
    } else {
        if (!fn_801F6988(ScreenCopies::Get(), 1, 0, 0, 1, 0))
            return;
    }
    beginMaterials();
    GXSetNumTevStages(1);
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
                fn_801F2BAC(self, u0 * scaleX, v0 * scaleY, u1 * scaleX, v1 * scaleY, width, height, x0, y0);
            }
        }
    } else {
        float width = target->Width();
        float height = target->Height();
        u0 = v0 = 0.0f;
        u1 = v1 = 1.0f;
        fn_801F2BAC(self, u0, v0, u1, v1, width, height, 0.0f, 0.0f);
    }
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 0);
    ENG_SetAlphaBlendEnable__Fi(0);
    beginMaterials();
}

// 0x801F2BAC (1288 bytes)
void fn_801F2BAC(TintedBlurEffect* self, float u0, float v0, float u1, float v1, float width, float height, float x, float y) {
    unsigned char red = static_cast<unsigned char>(self->red * 255.0f);
    unsigned char green = static_cast<unsigned char>(self->green * 255.0f);
    unsigned char blue = static_cast<unsigned char>(self->blue * 255.0f);
    int halfWidth = static_cast<int>(width) / 2;
    int halfHeight = static_cast<int>(height) / 2;
    float centerU = (u1 - u0) * 0.5f;
    float centerV = (v1 - v0) * 0.5f;
    float leftU = -centerU;
    float topV = -centerV;
    Vertex positions[48];
    VertexColor colors[48];
    Vertex corners[48];
    TexCoord uvs[48];
    for (int i = 0; i < 8; ++i) {
        positions[i * 6].x = -halfWidth;
        positions[i * 6].y = -halfHeight;
        positions[i * 6].z = 0.0f;
        corners[i * 6].x = leftU;
        corners[i * 6].y = topV;
        positions[i * 6 + 1].x = halfWidth;
        positions[i * 6 + 1].y = -halfHeight;
        positions[i * 6 + 1].z = 0.0f;
        corners[i * 6 + 1].x = centerU;
        corners[i * 6 + 1].y = topV;
        positions[i * 6 + 2].x = halfWidth;
        positions[i * 6 + 2].y = halfHeight;
        positions[i * 6 + 2].z = 0.0f;
        corners[i * 6 + 2].x = centerU;
        corners[i * 6 + 2].y = centerV;
        positions[i * 6 + 3].x = halfWidth;
        positions[i * 6 + 3].y = halfHeight;
        positions[i * 6 + 3].z = 0.0f;
        corners[i * 6 + 3].x = centerU;
        corners[i * 6 + 3].y = centerV;
        positions[i * 6 + 4].x = -halfWidth;
        positions[i * 6 + 4].y = halfHeight;
        positions[i * 6 + 4].z = 0.0f;
        corners[i * 6 + 4].x = leftU;
        corners[i * 6 + 4].y = centerV;
        positions[i * 6 + 5].x = -halfWidth;
        positions[i * 6 + 5].y = -halfHeight;
        positions[i * 6 + 5].z = 0.0f;
        corners[i * 6 + 5].x = leftU;
        corners[i * 6 + 5].y = topV;
        float amount = scaled(i, 0.125f);
        const float range = 6.0f;
        float angle = along(amount, -3.0f, range);
        for (int j = 0; j < 6; ++j) {
            int index = i * 6 + j;
            positions[index].x += halfWidth + x;
            positions[index].y += halfHeight + y;
            corners[index].z = 0.0f;
            turnCorner(corners[index], angle * 0.017453292f);
            uvs[index].u = corners[index].x + u0 + centerU;
            uvs[index].v = corners[index].y + v0 + centerV;
            colors[index].r = red;
            colors[index].g = green;
            colors[index].b = blue;
            colors[index].a = 64;
        }
    }
    int left, top, right, bottom;
    ENG_Get2DClipArea(left, top, right, bottom);
    int screenWidth, screenHeight;
    ENG_GetResolution__FRiRi(screenWidth, screenHeight);
    ENG_Set2DClipArea__Fiiii(0, 0, screenWidth, screenHeight);
    fn_80013DC0(48, positions, colors, uvs, 0, 1);
    ENG_Set2DClipArea__Fiiii(left, top, right, bottom);
}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_80287E7C[] = "Blocking on an async load for CRC=%x.\n";
}
