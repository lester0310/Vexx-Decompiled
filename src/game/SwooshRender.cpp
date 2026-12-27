// Vexx (GJXP51) - Ribbon batches
// Range: 0x801FA9A0 - 0x801FB080 (1760 bytes, 7 functions). Owns .rodata 0x80288A88-0x80288A9C.
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

struct RibbonSource* s_pCurrentSwoosh;  // the source of the ribbon that is drawn

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80288A18[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80288A44[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80288A60[] = "Filename not saved in release builds.";
}

extern "C" {
// Name INFERRED (not recovered): describes what the code does.
void LoadSwooshViewMatrix__Fv() {
    WorldMatrix viewMatrix, m;
    float out[12];
    GetW2VMatrix__4viewFR7matrix4(ENG_GetActiveView__Fv(), viewMatrix);
    m = viewMatrix;
    MakeViewRotation(out, m);
    GXLoadPosMtxImm(out, 18);
    GXSetCurrentMtx(18);
}

void RenderSwooshTable__FR18CRenderSwooshTable(RibbonBatches* self) {
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(7, 9, 1, 4, 0);
    GXSetVtxAttrFmt(7, 11, 1, 3, 0);
    GXSetVtxAttrFmt(7, 13, 1, 1, 6);
    Color saved = FOG->color;
    FOG->SetColor(Color(0, 0, 0, 0));
    GXSetCullMode(0);
    GXSetZMode(1, 3, 0);
    LoadSwooshViewMatrix__Fv();
    DRAW_SetMode__FUi(0x5333335);
    s_pCurrentSwoosh = 0;
    for (unsigned int i = 0; i < self->count; i++) {
        RenderSwooshEntry__FPv(&self->entries.At(i));
        s_pCurrentSwoosh = self->entries.At(i).source;
    }
    FOG->SetColor(saved);
    DRAW_SetMode__FUi(0x5335335);
    GXSetBlendMode(1, 4, 5, 0);
}

// Name INFERRED (not recovered): describes what the code does.
int SwooshTextureIsReady__FPv(RibbonBatch* self) {
    switch (self->source->settings->kind) {
        case 2:
            break;
        case 0:
        case 1:
        if (self->source->material == -1) {
            x_std::string path;
            x_std::string base(self->source->settings->texture);
            path.format("%s%03d%s", base.Left(base.length() - 4).c_str(), self->source->frame + 1, base.Right(4).c_str());
            int index = sym_CLoadParticle_FindTexSetNumList(self->source->owner->textures, path);
            if (index >= 0) self->source->material = self->source->owner->textures->At(index);
        }
        if (self->source->material != -1) {
            MATERIALS->ActivateMaterial(self->source->material, 0, 0, 0.0f);
        }
    }
    return 1;
}

// Name INFERRED (not recovered): describes what the code does.
void RenderSwooshStrip__FPv(RibbonBatch* self) {
    GXSetCullMode(0);
    switch (self->source->settings->blend) {
        case 0:
            GXSetBlendMode(1, 4, 5, 0);
            break;
        case 1:
            GXSetBlendMode(1, 4, 1, 0);
            break;
        case 2:
            GXSetBlendMode(3, 4, 5, 0);
            break;
    }
    GXBegin(152, 7, self->count * 2);
    for (unsigned int i = 0; i < self->count; i++) {
        const RibbonVertex& vertex = self->vertices[i];
        unsigned int color0 = vertex.color0;
        unsigned int color1 = vertex.color1;
        WritePosition(vertex.position0.x, vertex.position0.y, vertex.position0.z);
        WriteColor(PackColor(color0));
        WriteTexCoord(static_cast<int>(vertex.u0 * 64.0f), static_cast<int>(vertex.v * 64.0f));
        WritePosition(vertex.position1.x, vertex.position1.y, vertex.position1.z);
        WriteColor(PackColor(color1));
        WriteTexCoord(static_cast<int>(vertex.u1 * 64.0f), static_cast<int>(vertex.v * 64.0f));
    }
}

// Name INFERRED (not recovered): describes what the code does.
void RenderSwooshEntry__FPv(RibbonBatch* self) {
    if (s_pCurrentSwoosh != self->source) {
        OnSwooshChange__Fv();
    }
    RenderSwooshIfReady__FPv(self);
    s_pCurrentSwoosh = self->source;
}

// Name INFERRED (not recovered): describes what the code does.
void OnSwooshChange__Fv() {
}

// Name INFERRED (not recovered): describes what the code does.
void RenderSwooshIfReady__FPv(RibbonBatch* self) {
    if (SwooshTextureIsReady__FPv(self) != 0) {
        RenderSwooshStrip__FPv(self);
    }
}
}

// No code of the game reads these
extern "C" {
extern const float lbl_80288A9C = 0.0f;
}
