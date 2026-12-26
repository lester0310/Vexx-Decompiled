// Vexx (GJXP51) - Quad renderer
// Range: 0x801F7DBC - 0x801F856C (1968 bytes, 6 functions). Owns .rodata 0x802887BC-0x80288800.
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
int lbl_802A7E50 __attribute__((aligned(8))) = 0;
int g_ParticleRenderHelper = 1;
float lbl_802A7E58 = 1.3f;  // no code of the game reads it

// INFERRED: the name
struct TexturePoint {
    TexturePoint(float x_, float y_) : x(x_), y(y_) {}
    float x, y;
};

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8028874C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80288778[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80288794[] = "Filename not saved in release builds.";
}

extern "C" {
void RenderParticleTable__FR20CRenderParticleTableiiP8x_bitmap(QuadRenderer* self) {
    SetMaterialAlpha__19CPS2MaterialManagerFif(MATERIALS, 0, 1.0f);
    if (g_ParticleRenderHelper) g_ParticleRenderHelper = 0;
    if (self->count) {
        Color grey;
        grey.r = 127;
        grey.g = 127;
        grey.b = 127;
        grey.a = 255;
        GXSetChanAmbColor(0, grey);
        GXSetChanMatColor(0, grey);
        GXSetChanCtrl(0, 1, 0, 1, 0, 0, 2);
        GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(11, 1);
        GXSetVtxDesc(13, 1);
        GXSetCurrentMtx(18);
        GXSetVtxAttrFmt(7, 9, 1, 4, 0);
        GXSetVtxAttrFmt(7, 11, 1, 5, 0);
        GXSetVtxAttrFmt(7, 13, 1, 4, 0);
        Color saved = FOG->color;
        for (int i = self->firstList; i <= self->lastList; i++) {
            PortalQuad* quad = self->lists.At(i).first;
            if (quad) {
                MATERIALS->ActivateMaterial(static_cast<QuadTexture*>(quad->texture)->owner->set->At(i), 0, 0, 0.0f);
                switch (quad->flags & 7) {
                    case 0:
                        GXSetBlendMode(1, 4, 5, 0);
                        break;
                    case 1:
                        GXSetBlendMode(1, 4, 1, 0);
                        FOG->SetColor(Color(0, 0, 0, 0));
                        break;
                    case 2:
                        GXSetBlendMode(3, 4, 5, 0);
                        FOG->SetColor(Color(0, 0, 0, 0));
                        break;
                }
                GXSetZMode(1, 3, 0);
                GXSetCullMode(0);
                GXSetChanCtrl(0, 0, 1, 1, 0, 0, 2);
                GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);
                RenderParticleList__FPv(quad);
                FOG->SetColor(saved);
            }
        }
        DRAW_SetMode__FUi(0x5335335);
        GXSetZMode(1, 6, 0);
        lbl_802A7E50 = 0;
    }
}

// Name INFERRED (not recovered): describes what the code does.
void RenderParticleList__FPv(PortalQuad* first) {
    int count = 0;
    int blend = -1;
    PortalVertex vertices[4];
    PortalQuad* quad;
    for (quad = first; quad; quad = quad->next) count++;
    if (count) {
        for (quad = first; quad; quad = quad->next) {
            lbl_802A7E50++;
            if (blend != (quad->flags & 7)) blend = quad->flags & 7;
            if (quad->flags & 8) {
                RenderSimples__11CEmitSimpleFv(quad->texture);
            } else if (quad->matrix.m[3][3] == 1.0f) {
                LoadViewMatrix__FRC7matrix4i(quad->matrix, 0);
                GXBegin(128, 7, 4);
                QuadTexture* texture = static_cast<QuadTexture*>(quad->texture);
                FrameSheet* sheet = texture->sheet;
                if (!texture->IsSet(0x100000)) UpdateAnimation__9CParticleFv(texture);
                FrameRect& rect = sheet->frames[texture->frame & (sheet->size * sheet->size - 1)];
                Vector2 topLeft, bottomRight;
                topLeft.Set(rect.left, rect.top);
                bottomRight.Set(rect.right, rect.bottom);
                vertices[0].uv.Set(topLeft.x, bottomRight.y);
                vertices[1].uv.Set(bottomRight.x, bottomRight.y);
                vertices[2].uv.Set(bottomRight.x, topLeft.y);
                vertices[3].uv.Set(topLeft.x, topLeft.y);
                for (int i = 0; i < 4; i++) {
                    vertices[i].position.x = quad->corners[i].x;
                    vertices[i].position.y = quad->corners[i].y;
                    vertices[i].position.z = 0.0f;
                    vertices[i].color = quad->color;
                    WritePosition(vertices[i].position.x, vertices[i].position.y, vertices[i].position.z);
                    WRITE_PIPE.u32 = vertices[i].color;
                    WRITE_PIPE.f32 = vertices[i].uv.x;
                    WRITE_PIPE.f32 = vertices[i].uv.y;
                }
            }
        }
        GXFlush();
        GXSetBlendMode(1, 4, 5, 0);
    }
}

void RenderOneSimpleUV__FR7matrix4R5colorR7vector2R7vector2R7vector2R7vector2R7vector2R7vector2(const WorldMatrix& matrix, const unsigned int& color, const Vector2& a, const Vector2& b, const Vector2& c, const Vector2& d, const Vector2& uvMin, const Vector2& uvMax) {
    Vector3 positions[4];
    Vector2 uvs[4];
    positions[0].x = a.x;
    positions[0].y = a.y;
    positions[0].z = 0.0f;
    uvs[0].x = uvMin.x;
    uvs[0].y = uvMax.y;
    positions[1].x = b.x;
    positions[1].y = b.y;
    positions[1].z = 0.0f;
    uvs[1] = uvMax;
    positions[2].x = c.x;
    positions[2].y = c.y;
    positions[2].z = 0.0f;
    uvs[2].x = uvMax.x;
    uvs[2].y = uvMin.y;
    positions[3].x = d.x;
    positions[3].y = d.y;
    positions[3].z = 0.0f;
    uvs[3] = uvMin;
    unsigned int value = color;
    LoadViewMatrix__FRC7matrix4i(matrix, 0);
    GXBegin(128, 7, 4);
    for (int i = 0; i < 4; i++) {
        WritePosition(positions[i].x, positions[i].y, positions[i].z);
        WRITE_PIPE.u32 = value;
        WRITE_PIPE.f32 = uvs[i].x;
        WRITE_PIPE.f32 = uvs[i].y;
    }
}

void RenderSetSimpleVars__FQ28CPartDef18PART_TEXBLEND_TYPEi() {
}

void RenderResetSimpleVars__Fv() {
}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_802887D0[] = "Blocking on an async load for CRC=%x.\n";

void RenderOneSimple__FR7matrix4R5colorR7vector2R7vector2R7vector2R7vector2(int argument0, int argument1, int argument2, int argument3, int argument4, int argument5) {
    static TexturePoint uvMin(0.0f, 0.0f);
    static TexturePoint uvMax(1.0f, 1.0f);
    RenderOneSimpleUV__FR7matrix4R5colorR7vector2R7vector2R7vector2R7vector2R7vector2R7vector2(*reinterpret_cast<const WorldMatrix*>(argument0), *reinterpret_cast<const unsigned int*>(argument1), *reinterpret_cast<const Vector2*>(argument2),
                *reinterpret_cast<const Vector2*>(argument3), *reinterpret_cast<const Vector2*>(argument4), *reinterpret_cast<const Vector2*>(argument5),
                reinterpret_cast<const Vector2&>(uvMin), reinterpret_cast<const Vector2&>(uvMax));
}
}
