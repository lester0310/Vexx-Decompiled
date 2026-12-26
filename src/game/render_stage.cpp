// Vexx (GJXP51) - Material stages
// Range: 0x801FC1FC - 0x801FEF00 (11524 bytes, 3 functions). Owns .rodata 0x80288C78-0x80288CE0.
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
int s_DeferredRenderCalls __attribute__((aligned(8))) = 0;  // number of calls of DeferredRender
int lbl_802A7E64 = 1;  // use the scales of DrawSettings for the ambient light
float lbl_802A7E68 = 0.0f;
int lbl_802A7E6C = 0;
int s_IndirectStageActive = 0;
int s_StageModes[16] = {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2};
int s_TevStageNumbers[16] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
int s_TexMapNumbers[8] = {0, 1, 2, 3, 4, 5, 6, 7};
int s_TexCoordNumbers[8] = {0, 1, 2, 3, 4, 5, 6, 7};
int s_TexMatrixNumbers[10] = {30, 33, 36, 39, 42, 45, 48, 51, 54, 57};  // GX_TEXMTX0 to GX_TEXMTX9
int s_PostTexMatrixNumbers[10] = {64, 67, 70, 73, 76, 79, 82, 85, 88, 91};  // GX_DTTMTX0 to GX_DTTMTX9

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80288C08[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80288C34[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80288C50[] = "Filename not saved in release builds.";
}

extern "C" {
extern const float lbl_80288CE0;   // 0.05; outside of the .rodata range of this file, which must end at a multiple of 8

void Activate__11CPS2TextureFifPC10CAnimTimeri(AnimatedTexture* self, int stage, float time, const TextureTimer* timer, int isBlended) {
    int flags = 0;
    lbl_802A7E6C = isBlended;
    if (self->bitmapCount) {
        float fraction = 1.0f;
        float position = 0.0f;
        int frame = 0;
        int next = 0;
        float nextPosition = 0.0f;
        if (self->bitmapCount > 1) {
            if (timer) {
                flags = timer->flags;
                position = GetFrame__10CAnimTimerCFf(timer, time);
                if (isBlended) nextPosition = GetPrevFrame__10CAnimTimerCFf(timer, time);
                fraction = self->bitmapCount * nextPosition;
                fraction -= static_cast<float>(x_floor__Fd(fraction));
            } else if (self->timer) {
                flags = self->timer->flags;
                position = GetFrame__10CAnimTimerCFf(self->timer, time);
                if (isBlended) nextPosition = GetPrevFrame__10CAnimTimerCFf(self->timer, time);
                fraction = self->bitmapCount * nextPosition;
                fraction -= static_cast<float>(x_floor__Fd(fraction));
            }
            frame = static_cast<int>(self->bitmapCount * position);
            next = static_cast<int>(self->bitmapCount * nextPosition);
            if (frame > self->bitmapCount - 1) frame = self->bitmapCount - 1;
            if (next > self->bitmapCount - 1) next = self->bitmapCount - 1;
        } else {
            isBlended = 0;
        }
        if (isBlended) {
            int first, second;
            if (flags & 4) {
                if ((flags & 1) && position > nextPosition) {
                    first = frame;
                    second = next;
                } else if (nextPosition > position) {
                    first = next;
                    second = frame;
                } else {
                    first = frame;
                    second = next;
                }
            } else if (flags & 1) {
                first = next;
                second = frame;
            } else {
                first = frame;
                second = next;
            }
            if (first > self->bitmapCount || first < 0) VRAM_ActivateTextureOnly__FP8x_bitmapi(Bitmap__12CBaseTextureFi(self, 0), stage);
            else VRAM_ActivateTextureOnly__FP8x_bitmapi(Bitmap__12CBaseTextureFi(self, first), stage);
            if (second > self->bitmapCount || second < 0) VRAM_ActivateTextureOnly__FP8x_bitmapi(Bitmap__12CBaseTextureFi(self, 0), stage);
            else VRAM_ActivateTextureOnly__FP8x_bitmapi(Bitmap__12CBaseTextureFi(self, second), stage + 1);
            lbl_802A7E68 = fraction;
        } else {
            if (frame > self->bitmapCount || frame < 0) VRAM_ActivateTextureOnly__FP8x_bitmapi(Bitmap__12CBaseTextureFi(self, 0), stage);
            else VRAM_ActivateTextureOnly__FP8x_bitmapi(Bitmap__12CBaseTextureFi(self, frame), stage);
        }
    }
}

// Name INFERRED (not recovered): describes what the code does.
void SetupTevStage__Fiiiiiiifii(int stage, int mode, int isDetailed, int, int isAdded, int isModulated, int isAlphaFixed, float opacity, int isChained, int isAlphaKept) {
    if (mode == 7) opacity = *reinterpret_cast<const float*>(reinterpret_cast<const char*>(&lbl_8030AA38) + 88);
    s_StageModes[stage] = mode;
    int previous = 3;
    if (isChained && stage != 0 && s_StageModes[stage - 1] == 12) previous = 2;
    if (ENG_GetAlphaBlendEnable() == 1) return;
    int color = 10;
    int alpha = 5;
    if (mode != 20 && mode != 21 && static_cast<unsigned int>(stage) <= 10) {
        ENG_SetConstantColor__Fif(stage, opacity);
        ENG_SetStageConstantColor__Fii(stage, stage);
        if (!isChained && opacity < 1.0f) ENG_SetStageConstantAlpha__Fii(stage, stage);
        else ENG_SetStageConstantAlpha__Fii(stage, 17);
    }
    if (stage != 0) {
        color = 0;
        alpha = 0;
    }
    switch (mode) {
        case 20:
            ENG_SetStageConstantAlpha__Fii(stage, 13);
            GXSetTevColorIn(stage, 15, 15, 12, 0);
            GXSetTevAlphaIn(stage, 7, 6, 0, 7);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            break;
        case 21:
            ENG_SetStageConstantAlpha__Fii(stage, 14);
            GXSetTevColorIn(stage, 15, 15, 12, 0);
            GXSetTevAlphaIn(stage, 7, 6, 0, 7);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            break;
        case 9:
            alpha = 5;
            if (opacity < 1.0f) alpha = 6;
            if (isDetailed) {
                GXSetTevColorIn(stage, 15, 8, 4, isAdded ? 0 : 15);
                if (isModulated) {
                    GXSetTevAlphaIn(stage, 7, 6, 6, isAdded ? 0 : 7);
                } else {
                    GXSetTevAlphaIn(stage, 7, 4, isAlphaFixed ? 6 : (isAlphaKept ? 6 : alpha), isAdded ? 0 : 7);
                }
            } else {
                GXSetTevColorIn(stage, 15, 8, 10, isAdded ? 0 : 15);
                GXSetTevAlphaIn(stage, 7, isModulated ? 6 : 4, isAlphaFixed ? 6 : (isAlphaKept ? 6 : alpha), isAdded ? 0 : 7);
            }
            if (isDetailed) {
                GXSetTevColorOp(stage, 0, 0, 1, 1, 0);
            } else {
                GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            }
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, isAlphaFixed ? 1 : 0);
            break;
        case 10:
            if (isDetailed) {
                GXSetTevColorIn(stage, 15, 8, 12, 15);
                GXSetTevAlphaIn(stage, 7, isModulated ? 6 : 4, isAlphaKept ? 6 : 5, 7);
            } else {
                GXSetTevColorIn(stage, 15, 8, 12, 15);
                GXSetTevAlphaIn(stage, 7, isModulated ? 6 : 4, isAlphaKept ? 6 : 5, 7);
            }
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, isAlphaFixed ? 1 : 0);
            break;
        case 11:
            GXSetTevColorIn(stage, 8, 0, isChained ? previous : 11, 15);
            GXSetTevAlphaIn(stage, 7, isAlphaKept ? 6 : 5, isAlphaKept ? 6 : 0, 7);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, isAlphaFixed ? 1 : 0);
            break;
        case 12:
            GXSetTevColorIn(stage, 15, 14, 8, 15);
            GXSetTevAlphaIn(stage, 7, 6, 4, 7);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 1);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 1);
            break;
        case 13:
            GXSetTevColorIn(stage, 15, previous, 8, 0);
            GXSetTevAlphaIn(stage, 7, 7, 7, alpha);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            break;
        case 14:
            GXSetTevColorIn(stage, 15, isChained ? previous : 14, 8, 0);
            GXSetTevAlphaIn(stage, 7, 7, 7, isChained ? 5 : alpha);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            break;
        case 15:
            {
                int source = isChained ? 5 : 0;
                GXSetTevColorIn(stage, 15, 8, 0, 15);
                GXSetTevAlphaIn(stage, 7, 4, source, 7);
                GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            }
            break;
        case 1:
            if (stage == 0) {
                GXSetTevColorIn(stage, 15, 13, 8, 15);
                GXSetTevAlphaIn(stage, 7, 4, 5, 7);
            } else {
                GXSetTevColorIn(stage, 15, isChained ? previous : 14, 8, 0);
                GXSetTevAlphaIn(stage, 7, 6, isChained ? 6 : 4, alpha);
            }
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            break;
        case 16:
            GXSetTevColorIn(stage, 15, 0, 4, 15);
            GXSetTevAlphaIn(stage, 7, 7, 7, 0);
            GXSetTevColorOp(stage, 0, 0, 1, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            break;
        case 17:
            GXSetTevColorIn(stage, 15, 0, 10, 15);
            GXSetTevAlphaIn(stage, 7, 7, 7, 6);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            break;
        case 6:
            GXSetTevColorIn(stage, 15, 12, 13, 10);
            GXSetTevAlphaIn(stage, 7, 6, 6, 7);
            GXSetTevColorOp(stage, 1, 0, 1, 0, 2);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 2);
            break;
        case 7:
            if (lbl_802A7E64) {
                GXSetTevColorIn(1, 8, 12, 14, 4);
                GXSetTevAlphaIn(1, 7, 6, 6, 7);
                GXSetTevColorOp(1, 0, 0, 0, 1, 2);
                GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
            } else {
                GXSetTevColorIn(stage, 15, 8, 10, 15);
                GXSetTevAlphaIn(stage, 7, 6, 6, 7);
                GXSetTevColorOp(stage, 0, 0, 0, 1, 2);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            }
            break;
        case 8:
            if (lbl_802A7E64) {
                GXSetTevColorIn(stage, 8, 15, 7, 4);
                GXSetTevAlphaIn(stage, 7, 6, 6, 7);
                GXSetTevColorOp(stage, 0, 0, 0, 1, 2);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            } else {
                GXSetTevColorIn(stage, 15, 8, 10, 15);
                GXSetTevAlphaIn(stage, 7, 6, 6, 7);
                GXSetTevColorOp(stage, 0, 0, 0, 1, 2);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            }
            break;
        case 0:
            GXSetTevColorIn(stage, 15, 0, 8, 15);
            GXSetTevAlphaIn(stage, 7, 4, alpha, 7);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            break;
        case 2:
            GXSetTevColorIn(stage, color, 8, 9, 15);
            GXSetTevAlphaIn(stage, 7, 7, 7, alpha);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            break;
        case 3:
            GXSetTevColorIn(stage, color, 12, 8, 15);
            GXSetTevAlphaIn(stage, 7, 4, alpha, 7);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            break;
        case 4:
            GXSetTevColorIn(stage, 15, 15, 15, 8);
            GXSetTevAlphaIn(stage, 7, 7, 7, 4);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            break;
        case 5:
            GXSetTevColorIn(stage, 15, 15, 15, color);
            GXSetTevAlphaIn(stage, 7, 7, 7, alpha);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            break;
        case 18:
            ENG_SetStageConstantColor__Fii(stage, 12);
            GXSetTevColorIn(stage, 15, 14, 8, 15);
            GXSetTevAlphaIn(stage, 7, 6, 4, 7);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            break;
        case 19:
            ENG_SetStageConstantColor__Fii(stage, 12);
            GXSetTevColorIn(stage, 8, 14, 15, 0);
            GXSetTevAlphaIn(stage, 7, 4, 6, 0);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            break;
        case 22:
            GXSetTevColorIn(stage, 15, 15, 15, 15);
            GXSetTevAlphaIn(stage, 7, 5, 4, 7);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 3);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 3);
            break;
        case 23:
            GXSetTevColorIn(stage, 0, 15, 7, 15);
            GXSetTevAlphaIn(stage, 7, 7, 7, 0);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 3);
            break;
        case 24:
            GXSetTevColorIn(stage, 15, 10, 8, 15);
            GXSetTevAlphaIn(stage, 7, 4, 5, 7);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            break;
    }
}

void Activate__15CPS2RenderStageFfPC10CAnimTimeri(RenderStage* self, int, int mode, float, float opacity) {
    int lastMap = 0;
    int numTev = 0;
    int hasDetail = 0;
    int count = 0;
    int numColors = 0;
    int numPasses = 0;
    int order[16] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    int i;
    float identity[3][4];
    PSMTXIdentity(identity);
    if (s_IndirectStageActive == 1) {
        GXSetTevDirect(0);
        GXSetNumIndStages(0);
        s_IndirectStageActive = 0;
    }
    for (i = 0; i < self->stageCount; i++) {
        TextureStage& stage = self->stages[i];
        if (stage.uv.type) Update__11CUVModifierFf(&stage.uv);
    }
    if (lbl_802A7E6C) {
        ENG_SetConstantColor__Fif(12, lbl_802A7E68);
        if (!ENG_GetAlphaBlendEnable()) {
            GXSetTexCoordGen2(s_TexCoordNumbers[0], 0, 4, 60, 0, 125);
            GXSetTevOrder(s_TevStageNumbers[numTev], s_TexCoordNumbers[0], s_TexMapNumbers[0], 4);
        }
        SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 18, 0, 0, 0, 0, 0, 1.0f, 0, 1);
        numTev++;
        if (!ENG_GetAlphaBlendEnable()) GXSetTevOrder(s_TevStageNumbers[numTev], s_TexCoordNumbers[0], s_TexMapNumbers[1], 4);
        SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 19, 0, 0, 0, 0, 0, 1.0f, 0, 1);
        numTev++;
        lastMap = 1;
    } else {
        for (i = 0; i < self->stageCount; i++) {
            int operation = self->stages[i].operation;
            if (operation == 3) hasDetail = 1;
        }
        if (EFFECT_FLAG(0) && !self->isShadowed) {
            for (i = 0; i < self->stageCount; i++) {
                int operation = self->stages[i].operation;
                if (operation == 3 && self->stages[0].operation != 20) {
                    order[count] = i;
                    if (lbl_802A7E64) count++;
                    count++;
                    hasDetail = 1;
                }
            }
        }
        if (EFFECT_FLAG(5)) {
            for (i = 0; i < self->stageCount; i++) {
                switch (self->stages[i].operation) {
                    case 1:
                    case 2:
                        if (!(self->isShadowed && count > 0)) {
                            int isPaired = 0;
                            if (i > 0 && (self->stages[i - 1].operation == 4 || self->stages[i - 1].operation == 15)) isPaired = 1;
                            if (IsNewStage(order, count, i) && !isPaired) {
                                if (numColors == 2) count--;
                                order[count++] = i;
                                numColors++;
                            }
                        }
                        break;
                }
            }
        }
        if (EFFECT_FLAG(4)) {
            for (i = 0; i < self->stageCount; i++) {
                switch (self->stages[i].operation) {
                    case 4:
                    case 5:
                    case 15:
                        order[count++] = i;
                        if (i + 1 < self->stageCount) order[count++] = i + 1;
                        break;
                }
            }
        }
        if (EFFECT_FLAG(3)) {
            for (i = 0; i < self->stageCount; i++) {
                switch (self->stages[i].operation) {
                    case 20:
                    case 21:
                        if (IsNewStage(order, count, i) && numPasses <= 3 && numColors <= 3) {
                            order[count++] = i;
                            numPasses++;
                        }
                        break;
                }
            }
        }
        if (EFFECT_FLAG(2) && !self->isShadowed) {
            for (i = 0; i < self->stageCount; i++) {
                switch (self->stages[i].operation) {
                    case 6:
                    case 7:
                    case 19:
                        if (IsNewStage(order, count, i)) order[count++] = i;
                        break;
                }
            }
        }
        if (EFFECT_FLAG(1)) {
            for (i = 0; i < self->stageCount; i++) {
                switch (self->stages[i].operation) {
                    case 10:
                    case 11:
                        if (IsNewStage(order, count, i) && numPasses <= 3 && numColors <= 3) {
                            order[count++] = i;
                            numPasses++;
                        }
                        break;
                }
            }
        }
        for (i = 0; i < self->stageCount; i++) {
            switch (self->stages[i].operation) {
                case 0:
                    if (count == 0 && IsNewStage(order, count, i) && numPasses <= 3) {
                        order[count++] = i;
                        numPasses++;
                    }
                    break;
            }
        }
        if (!self->isShadowed && MATERIALS->hasShadow && MATERIALS->shadowView) {
            order[count++] = 1024;
            order[count++] = 1025;
        }
        int isMaskReady = 0;
        int isMasked = 0;
        int isPair = 0;
        int numTextures = 0;
        int wasPair = 0;
        int position = 0;
        while (position < count) {
            // The loop counter of above is also the stage index here; "position" counts the list.
            i = order[position];
            int isLit = mode == 0;
            int filter = 4;
            TextureStage* stage = &self->stages[i];
            TextureStage* nextStage = stage;
            int next = order[position + 1];
            if (next < self->stageCount) nextStage = &self->stages[next];
            if (i < self->stageCount) {
                switch (stage->filter) {
                    case 0:
                        break;
                    case 1:
                        filter = 5;
                        break;
                }
            }
            if (isPair) {
                isPair = 0;
                wasPair = 1;
            } else if (wasPair) {
                wasPair = 0;
            }
            if (i == 1024) {
                i = self->stageCount;
                if (i > lastMap) lastMap = i;
                VRAM_SetStageWrapMode__Fiii(0, 0, i);
                VRAM_ActivateTextureOnly__FP8x_bitmapi(*reinterpret_cast<void**>(MATERIALS->shadowView + 456), i);
                VRAM_SetStageWrapMode__Fiii(1, 1, i);
                if (!ENG_GetAlphaBlendEnable()) {
                    GXSetTexCoordGen2(s_TexCoordNumbers[i], 0, 0, s_TexMatrixNumbers[9], 0, 125);
                    GXSetTevOrder(s_TevStageNumbers[numTev], s_TexCoordNumbers[i], s_TexMapNumbers[i], 5);
                }
                SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 22, 0, 0, 0, 0, 0, 1.0f, 0, 1);
                numTev++;
                position++;
            } else if (i == 1025) {
                if (!ENG_GetAlphaBlendEnable()) GXSetTevOrder(s_TevStageNumbers[numTev], 255, 255, 4);
                SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 23, 0, 0, 0, 0, 0, 1.0f, 0, 1);
                numTev++;
                position++;
            } else {
                switch (self->stages[i].operation) {
                case 3:
                    if (i > lastMap) lastMap = i;
                    if (lbl_802A7E64) {
                        if (!ENG_GetAlphaBlendEnable()) {
                            GXSetTexCoordGen2(s_TexCoordNumbers[i], 1, filter, 60, 0, 125);
                            GXSetTevOrder(s_TevStageNumbers[numTev], s_TexCoordNumbers[i], s_TexMapNumbers[i], 4);
                        }
                        SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 6, hasDetail, 0, 0, 0, 0, 1.0f, 0, 1);
                        numTev++;
                        position++;
                    }
                    if (!ENG_GetAlphaBlendEnable()) {
                        GXSetTexCoordGen2(s_TexCoordNumbers[i], 1, filter, 60, 0, 125);
                        GXSetTevOrder(s_TevStageNumbers[numTev], s_TexCoordNumbers[i], s_TexMapNumbers[i], 4);
                    }
                    SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 7, hasDetail, 0, 0, 0, 0, 1.0f, 0, 1);
                    numTev++;
                    position++;
                    hasDetail = 1;
                    break;
                case 15:
                    if (count - position > 1 && self->stageCount > 1 &&
                        (self->stages[i + 1].operation == 1 ||
                            self->stages[i + 1].operation == 20 ||
                            self->stages[i + 1].operation == 6 ||
                            self->stages[i + 1].operation == 19 ||
                            self->stages[i + 1].operation == 10)) {
                        isPair = 1;
                        wasPair = 0;
                        isLit = 0;
                    } else {
                        isPair = 0;
                        wasPair = 0;
                        isLit = 1;
                    }
                case 1:
                case 2:
                    {
                        float alpha = stage->bias;
                        if (self->stages[i].operation == 15) alpha = nextStage->bias;
                        {
                            float scale[3][4];
                            float translation[3][4];
                            float matrix[3][4];
                            PSMTXScale(scale, self->stages[i].scale.x, self->stages[i].scale.y, 0.0f);
                            PSMTXTrans(translation, self->stages[i].uv.value.x, self->stages[i].uv.value.y, 1.0f);
                            PSMTXConcat(scale, translation, matrix);
                            if (!ENG_GetAlphaBlendEnable()) GXLoadTexMtxImm(matrix, s_TexMatrixNumbers[i], 1);
                        }
                        if (i > lastMap) lastMap = i;
                        if (!ENG_GetAlphaBlendEnable()) {
                            GXSetTexCoordGen2(s_TexCoordNumbers[i], 1, filter, s_TexMatrixNumbers[i], 0, 125);
                            GXSetTevOrder(s_TevStageNumbers[numTev], s_TexCoordNumbers[i], s_TexMapNumbers[i], 4);
                        }
                        if (numTextures == 0) {
                            if (numColors > 1) {
                                SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 10, hasDetail, 0, isMasked, isLit, isPair, alpha, wasPair, 1);
                            } else {
                                SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 9, hasDetail, 0, isMasked, isLit, isPair, alpha, wasPair, mode == 2 ? 0 : 1);
                            }
                        } else if (numTextures == 1) {
                            SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 11, hasDetail, 0, isMasked, isLit, isPair, 1.0f, wasPair, 1);
                        }
                        numTextures++;
                        numTev++;
                        position++;
                        if (isMasked) isMasked = 0;
                        break;
                    }
                case 20:
                case 21:
                    {
                        float scale[3][4];
                        float translation[3][4];
                        float matrix[3][4];
                        PSMTXScale(scale, self->stages[i].scale.x, self->stages[i].scale.y, 0.0f);
                        PSMTXTrans(translation, self->stages[i].uv.value.x, self->stages[i].uv.value.y, 1.0f);
                        PSMTXConcat(scale, translation, matrix);
                        if (!ENG_GetAlphaBlendEnable()) GXLoadTexMtxImm(matrix, s_TexMatrixNumbers[i], 1);
                    }
                    if (i > lastMap) lastMap = i;
                    if (!ENG_GetAlphaBlendEnable()) {
                        GXSetTexCoordGen2(s_TexCoordNumbers[i], 1, filter, s_TexMatrixNumbers[i], 0, 125);
                        GXSetTevOrder(s_TevStageNumbers[numTev], s_TexCoordNumbers[i], s_TexMapNumbers[i], 4);
                    }
                    SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 1, hasDetail, 1, isMasked, 0, 0, stage->bias, wasPair, 1);
                    numTev++;
                    position++;
                    if (isMasked) isMasked = 0;
                    break;
                case 10:
                case 11:
                    {
                        float scale[3][4];
                        float translation[3][4];
                        float matrix[3][4];
                        PSMTXScale(scale, self->stages[i].scale.x, self->stages[i].scale.y, 0.0f);
                        PSMTXTrans(translation, self->stages[i].uv.value.x, self->stages[i].uv.value.y, 1.0f);
                        PSMTXConcat(scale, translation, matrix);
                        if (!ENG_GetAlphaBlendEnable()) GXLoadTexMtxImm(matrix, s_TexMatrixNumbers[i], 1);
                    }
                    if (i > lastMap) lastMap = i;
                    if (!ENG_GetAlphaBlendEnable()) {
                        GXSetTexCoordGen2(s_TexCoordNumbers[i], 1, filter, s_TexMatrixNumbers[i], 0, 125);
                        GXSetTevOrder(s_TevStageNumbers[numTev], s_TexCoordNumbers[i], s_TexMapNumbers[i], 4);
                    }
                    if (numTextures == 0) {
                        if (numColors > 1) {
                            SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 10, hasDetail, 0, isMasked, 0, 0, 1.0f, 0, 1);
                        } else {
                            SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 15, hasDetail, 0, isMasked, 0, 0, stage->bias, wasPair, 1);
                        }
                    } else {
                        SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 15, hasDetail, 0, isMasked, 0, 0, stage->bias, wasPair, 1);
                    }
                    numTev++;
                    position++;
                    if (isMasked) isMasked = 0;
                    break;
                case 0:
                    {
                        float scale[3][4];
                        float translation[3][4];
                        float matrix[3][4];
                        PSMTXScale(scale, self->stages[i].scale.x, self->stages[i].scale.y, 0.0f);
                        PSMTXTrans(translation, self->stages[i].uv.value.x, self->stages[i].uv.value.y, 1.0f);
                        PSMTXConcat(scale, translation, matrix);
                        if (!ENG_GetAlphaBlendEnable()) GXLoadTexMtxImm(matrix, s_TexMatrixNumbers[i], 1);
                    }
                    if (i > lastMap) lastMap = i;
                    if (!ENG_GetAlphaBlendEnable()) {
                        GXSetTexCoordGen2(s_TexCoordNumbers[i], 1, filter, s_TexMatrixNumbers[i], 0, 125);
                        GXSetTevOrder(s_TevStageNumbers[numTev], s_TexCoordNumbers[i], s_TexMapNumbers[i], 4);
                    }
                    SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 24, hasDetail, 0, isMasked, 0, 0, 1.0f, 0, 1);
                    numTev++;
                    position++;
                    if (isMasked) isMasked = 0;
                    break;
                case 4:
                case 5:
                    {
                        float scale[3][4];
                        float translation[3][4];
                        float matrix[3][4];
                        PSMTXScale(scale, self->stages[i].scale.x, self->stages[i].scale.y, 0.0f);
                        PSMTXTrans(translation, self->stages[i].uv.value.x, self->stages[i].uv.value.y, 1.0f);
                        PSMTXConcat(scale, translation, matrix);
                        if (!ENG_GetAlphaBlendEnable()) GXLoadTexMtxImm(matrix, s_TexMatrixNumbers[i], 1);
                    }
                    if (i > lastMap) lastMap = i;
                    if (!ENG_GetAlphaBlendEnable()) {
                        GXSetTexCoordGen2(s_TexCoordNumbers[i], 1, filter, s_TexMatrixNumbers[i], 0, 125);
                        GXSetTevOrder(s_TevStageNumbers[numTev], s_TexCoordNumbers[i], s_TexMapNumbers[i], 4);
                    }
                    isPair = 1;
                    SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 12, hasDetail, 1, 0, 0, 0, nextStage->bias, 0, 1);
                    position++;
                    wasPair = 0;
                    numTev++;
                    isMaskReady = 1;
                    break;
                case 6:
                case 7:
                case 19:
                    {
                        WorldMatrix camera;
                        float normal[3][4];
                        GetCurrentCameraMatrix(MATERIALS->level, camera.m);
                        PSMTXCopy(camera.m, normal);
                        if (!ENG_GetAlphaBlendEnable()) GXLoadTexMtxImm(normal, s_TexMatrixNumbers[i], 0);
                        float translation[3][4];
                        float scale[3][4];
                        float matrix[3][4];
                        PSMTXScale(scale, 0.5f, -0.5f, 0.0f);
                        PSMTXTrans(translation, 0.5f, 0.5f, 1.0f);
                        PSMTXConcat(translation, scale, matrix);
                        if (!ENG_GetAlphaBlendEnable()) GXLoadTexMtxImm(matrix, s_PostTexMatrixNumbers[i], 0);
                        if (i > lastMap) lastMap = i;
                        if (!ENG_GetAlphaBlendEnable()) {
                            GXSetTexCoordGen2(s_TexCoordNumbers[i], 0, 1, s_TexMatrixNumbers[i], 0, s_PostTexMatrixNumbers[i]);
                            GXSetTevOrder(s_TevStageNumbers[numTev], s_TexCoordNumbers[i], s_TexMapNumbers[i], 4);
                        }
                        if (isMaskReady) {
                            SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 13, hasDetail, 1, 0, 0, 0, stage->bias, 1, 1);
                        } else {
                            SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 14, hasDetail, 0, 0, 0, 0, stage->bias, wasPair, 1);
                        }
                        numTev++;
                        position++;
                        if (isMaskReady) {
                            isMaskReady = 0;
                            isMasked = 1;
                        }
                        break;
                    }
                default:
                    position++;
                    break;
                }
            }
        }
        if (numTextures > 1) {
            if (hasDetail) {
                if (!ENG_GetAlphaBlendEnable()) GXSetTevOrder(s_TevStageNumbers[numTev], 255, 255, 4);
                SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 16, hasDetail, 0, 0, 0, 0, 1.0f, 0, 1);
                numTev++;
            } else {
                if (!ENG_GetAlphaBlendEnable()) GXSetTevOrder(s_TevStageNumbers[numTev], 255, 255, 4);
                SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 17, 0, 0, 0, 0, 0, 1.0f, 0, 1);
                numTev++;
            }
        }
        if (opacity < 1.0f && MATERIALS->isFogged) {
            if (!ENG_GetAlphaBlendEnable()) GXSetTevOrder(s_TevStageNumbers[numTev], 255, 255, 4);
            ENG_SetConstantColor__Fif(14, opacity);
            SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 21, 0, 0, 0, 0, 0, 1.0f, 0, 1);
            numTev++;
        } else if (MATERIALS->isFogged) {
            if (!ENG_GetAlphaBlendEnable()) GXSetTevOrder(s_TevStageNumbers[numTev], 255, 255, 4);
            SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 20, 0, 0, 0, 0, 0, 1.0f, 0, 1);
            numTev++;
        } else if (opacity < 1.0f) {
            if (!ENG_GetAlphaBlendEnable()) GXSetTevOrder(s_TevStageNumbers[numTev], 255, 255, 4);
            ENG_SetConstantColor__Fif(14, opacity);
            SetupTevStage__Fiiiiiiifii(s_TevStageNumbers[numTev], 21, 0, 0, 0, 0, 0, 1.0f, 0, 1);
            numTev++;
        }
    }
    if (!ENG_GetAlphaBlendEnable()) {
        if (MATERIALS->hasShadow) GXSetNumChans(2);
        else GXSetNumChans(1);
    }
    if (numTev == 0) {
        if (!ENG_GetAlphaBlendEnable()) {
            GXSetNumTevStages(self->stageCount);
            GXSetNumTexGens(self->stageCount);
        }
    } else if (!ENG_GetAlphaBlendEnable()) {
        GXSetNumTevStages(numTev);
        GXSetNumTexGens(lastMap + 1);
    }
    if (self->isShadowed) {
        ENG_SetConstantColor__Fif(0, 0.8980392f);
        ENG_SetStageConstantAlpha__Fii(s_TevStageNumbers[0], 0);
        GXSetTevAlphaIn(s_TevStageNumbers[0], 7, 6, 5, 7);
        GXSetTevAlphaOp(s_TevStageNumbers[0], 0, 0, 0, 1, 0);
        GXSetNumTexGens(2);
        GXSetTexCoordGen2(s_TexCoordNumbers[1], 1, 4, 60, 0, 125);
        GXSetIndTexOrder(0, s_TexCoordNumbers[1], s_TexMapNumbers[1]);
        GXSetIndTexCoordScale(0, 0, 0);
        GXSetTevIndWarp(s_TevStageNumbers[0], 0, 1, 0, 1);
        float matrix[2][3];
        float size = lbl_80288CE0;
        matrix[0][2] = 0.0f;
        matrix[1][1] = size * 0.5f;
        matrix[0][0] = size * 0.5f;
        matrix[1][2] = 0.0f;
        matrix[1][0] = 0.0f;
        matrix[0][1] = 0.0f;
        GXSetNumIndStages(1);
        GXSetIndTexMtx(1, matrix, 1);
        s_IndirectStageActive = 1;
    }
    ENG_SendConstantColors__Fi(0);
    lbl_802A7E6C = 0;
    const int* debug = reinterpret_cast<const int*>(&lbl_8030AA38);
    if (debug[10]) {
        int isBright = s_DeferredRenderCalls / 30 & 1;
        PlainColor colors[10] = {
            {0, 0, 255, 255}, {0, 128, 128, 255}, {0, 192, 0, 255}, {255, 255, 0, 255}, {255, 128, 0, 255},
            {255, 0, 0, 255}, {255, 0, 255, 255}, {255, 255, 255, 255}, {GetFlash(isBright), 0, 0, 255}, {GetFlash(isBright), GetFlash(isBright), 0, 255},
        };
        GXSetNumTevStages(1);
        GXSetNumTexGens(0);
        GXSetTevKColor(0, reinterpret_cast<const Color&>(colors[numTev]));
        GXSetTevColorIn(0, 15, 15, 15, 14);
        GXSetTevAlphaIn(0, 7, 7, 7, 6);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevKColorSel(0, 12);
        GXSetTevKAlphaSel(0, 0);
    } else if (debug[11]) {
        PlainColor color = {0, 0, 32, 32};
        GXSetNumTevStages(1);
        GXSetNumTexGens(0);
        GXSetTevKColor(0, reinterpret_cast<const Color&>(color));
        GXSetTevColorIn(0, 15, 15, 15, 14);
        GXSetTevAlphaIn(0, 7, 7, 7, 6);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevKColorSel(0, 12);
        GXSetTevKAlphaSel(0, 28);
        GXSetBlendMode(1, 4, 1, 0);
    } else if (debug[9]) {
        if (hasDetail) {
            GXSetNumTevStages(2);
            GXSetNumTexGens(1);
            for (int i = 0; i < numTev; i++) {
                if (self->stages[i].operation == 3) {
                    GXSetTexCoordGen2(0, 1, 5, 60, 0, 125);
                    GXSetTevOrder(0, 0, s_TexMapNumbers[i], 4);
                    GXSetTevOrder(1, 0, s_TexMapNumbers[i], 4);
                }
            }
            GXSetTevColorIn(0, 15, 12, 13, 10);
            GXSetTevAlphaIn(0, 7, 6, 6, 7);
            GXSetTevColorOp(0, 1, 0, 1, 0, 0);
            GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
            GXSetTevColorIn(1, 15, 12, 8, 0);
            GXSetTevAlphaIn(1, 7, 6, 6, 7);
            GXSetTevColorOp(1, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
        } else {
            GXSetNumTevStages(1);
            GXSetNumTexGens(0);
            GXSetTevColorIn(0, 15, 12, 10, 15);
            GXSetTevAlphaIn(0, 7, 6, 6, 7);
            GXSetTevColorOp(0, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        }
    }
}
}
