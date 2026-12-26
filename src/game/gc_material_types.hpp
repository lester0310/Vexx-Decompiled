#ifndef GAME_GC_MATERIAL_TYPES_HPP
#define GAME_GC_MATERIAL_TYPES_HPP
// Declarations that GC_MaterialManager.cpp, GC_ShadowManager.cpp share.
// Vexx (GJXP51): materials, lights and shadows on the GameCube
// Range: 0x801FEF00 - 0x80201EE8. An empty body is a stub: that function is not written yet.
#include "game/enemies_world_combat_tail_types.hpp"

// Hardware write-gather pipe at 0xCC008000 (provided by ldscript.ld).
union PPCWGPipe {
    unsigned short u16;
    short s16;
    float f32;
    unsigned char u8;
};
extern volatile PPCWGPipe GXWGFifo;

static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}
static inline void GXTexCoord2f32(float u, float v) {
    GXWGFifo.f32 = u;
    GXWGFifo.f32 = v;
}

static inline void GXPosition3f32(float x, float y, float z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

#endif
