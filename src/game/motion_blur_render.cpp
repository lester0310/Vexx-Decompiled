// Vexx (GJXP51) - Motion blur effect: rendering
// Range: 0x801F16C8 - 0x801F18B4 (492 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x80287C44-0x80287C4C, so the constants must stay literals.
#include "game/minigame_decls.hpp"

extern "C" {
// 0x801F16C8 (452 bytes)
void fn_801F16C8(MotionBlurEffect* self, float u0, float v0, float u1, float v1, float width, float height, float x, float y) {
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
int fn_801F188C() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(52));
    return fn_801F18B4(reinterpret_cast<Argument0_fn_801F18B4*>(value10));
}
}
