// Vexx (GJXP51): the sorted triangles of the alpha manager
// Range: 0x8020492C - 0x80204DF8. Owns .rodata 0x80289300-0x80289378.
// A source file of its own in the original: its constants begin with the strings of the shared headers. The file name is INFERRED.
#include "game/enemies_world_combat_tail_types.hpp"

// Strings of the inline functions in the shared headers. The code that used them is gone, but retail keeps one copy for each source file.
extern "C" {
extern const char lbl_80289300[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028932C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80289348[] = "Filename not saved in release builds.";
}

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

extern "C" // 0x8020492C (1228 bytes): draws the sorted triangles. Those with the same matrix and material go into one batch.
void SystemDraw__16CPS2AlphaManagerFRC7matrix4(CPS2AlphaManager* self, const Matrix* world) {
    if (!self->count)
        return;
    GXSetZMode(1, 3, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(10, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxDesc(14, 1);
    GXSetVtxAttrFmt(7, 9, 1, 4, 0);
    GXSetVtxAttrFmt(7, 10, 0, 4, 0);
    GXSetVtxAttrFmt(7, 11, 1, 5, 0);
    GXSetVtxAttrFmt(7, 13, 1, 4, 0);
    GXSetVtxAttrFmt(7, 14, 1, 4, 0);
    g_Materials->SetupLights(world, 4);
    GXSetBlendMode(1, 4, 5, 0);
    int lastMaterial = -2;
    int first = 0;
    int drawn = 0;
    while (drawn < self->count - self->savedCount[self->level]) {
        int i;
        for (i = first; i < self->count - self->savedCount[self->level]; ++i) {
            if (self->entries[self->sorted[i]->entry].matrix != -1) {
                DRAW_SetL2W__FPC7matrix4PC7matrix4(&self->matrices[self->entries[self->sorted[i]->entry].matrix], 0);
                first = i;
                i = self->count - self->savedCount[self->level];
            }
        }
        if (lastMaterial != self->entries[self->sorted[first]->entry].material) {
            lastMaterial = self->entries[self->sorted[first]->entry].material;
            _g_pMaterialManager->ActivateMaterial(lastMaterial, 0, g_Game->time, 0);
            GXSetCullMode(0);
        }
        int batch[1024];
        batch[0] = first;
        int batchSize = 1;
        int depth = self->sorted[first]->depth;
        int material = self->entries[self->sorted[first]->entry].material;
        int matrix = self->entries[self->sorted[first]->entry].matrix;
        for (i = first + 1; i < self->count - self->savedCount[self->level]; ++i) {
            if (depth - 50000 > self->sorted[i]->depth)
                i = self->count - self->savedCount[self->level];
            else if (self->entries[self->sorted[i]->entry].matrix == matrix &&
                     self->entries[self->sorted[i]->entry].material == material)
                batch[batchSize++] = i;
        }
        GXBegin(144, 7, batchSize * 3);
        for (int i = 0; i < batchSize; ++i) {
            ++drawn;
            float alpha = self->entries[self->sorted[batch[i]]->entry].alpha;
            const AlphaTriangle* triangle = self->entries[self->sorted[batch[i]]->entry].triangle;
            self->entries[self->sorted[batch[i]]->entry].matrix = -1;
            for (int j = 0; j < 3; ++j) {
                GXPosition3f32(triangle->positions[j].x, triangle->positions[j].y, triangle->positions[j].z);
                GXPosition3f32(triangle->normals[j].x, triangle->normals[j].y, triangle->normals[j].z);
                GXColor4u8(triangle->colors[j].r, triangle->colors[j].g, triangle->colors[j].b,
                           (u8)(int)((uint)triangle->colors[j].a * alpha));
                GXTexCoord2f32(triangle->textures[j][0], triangle->textures[j][1]);
                GXTexCoord2f32(triangle->textures2[j][0], triangle->textures2[j][1]);
            }
        }
    }
    // The retail code has this loop without a body.
    for (int i = 0; i < self->count - self->savedCount[self->level]; ++i) {
    }
}
