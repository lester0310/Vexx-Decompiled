// Vexx (GJXP51) - Material stages
// Range: 0x801FC1FC - 0x801FEF00 (11524 bytes, 3 functions). Owns .rodata 0x80288C78-0x80288CE0.
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

extern "C" {
extern const float lbl_80288CE0;   // 0.05; outside of the .rodata range of this file, which must end at a multiple of 8

void fn_801FC1FC(AnimatedTexture* self, int stage, float time, const TextureTimer* timer, int isBlended) {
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
                if (isBlended) nextPosition = fn_800FA2F0(timer, time);
                fraction = self->bitmapCount * nextPosition;
                fraction -= static_cast<float>(fn_801363D8(fraction));
            } else if (self->timer) {
                flags = self->timer->flags;
                position = GetFrame__10CAnimTimerCFf(self->timer, time);
                if (isBlended) nextPosition = fn_800FA2F0(self->timer, time);
                fraction = self->bitmapCount * nextPosition;
                fraction -= static_cast<float>(fn_801363D8(fraction));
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
            if (first > self->bitmapCount || first < 0) fn_8000D220(Bitmap__12CBaseTextureFi(self, 0), stage);
            else fn_8000D220(Bitmap__12CBaseTextureFi(self, first), stage);
            if (second > self->bitmapCount || second < 0) fn_8000D220(Bitmap__12CBaseTextureFi(self, 0), stage);
            else fn_8000D220(Bitmap__12CBaseTextureFi(self, second), stage + 1);
            lbl_802A7E68 = fraction;
        } else {
            if (frame > self->bitmapCount || frame < 0) fn_8000D220(Bitmap__12CBaseTextureFi(self, 0), stage);
            else fn_8000D220(Bitmap__12CBaseTextureFi(self, frame), stage);
        }
    }
}

void fn_801FC4FC(int stage, int mode, int isDetailed, int, int isAdded, int isModulated, int isAlphaFixed, float opacity, int isChained, int isAlphaKept) {
    if (mode == 7) opacity = *reinterpret_cast<const float*>(reinterpret_cast<const char*>(&lbl_8030AA38) + 88);
    lbl_802A7E74[stage] = mode;
    int previous = 3;
    if (isChained && stage != 0 && lbl_802A7E74[stage - 1] == 12) previous = 2;
    if (ENG_GetAlphaBlendEnable() == 1) return;
    int color = 10;
    int alpha = 5;
    if (mode != 20 && mode != 21 && static_cast<unsigned int>(stage) <= 10) {
        fn_80013FC4(stage, opacity);
        fn_800147E4(stage, stage);
        if (!isChained && opacity < 1.0f) fn_80014860(stage, stage);
        else fn_80014860(stage, 17);
    }
    if (stage != 0) {
        color = 0;
        alpha = 0;
    }
    switch (mode) {
        case 20:
            fn_80014860(stage, 13);
            fn_8002DE88(stage, 15, 15, 12, 0);
            fn_8002DF08(stage, 7, 6, 0, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 21:
            fn_80014860(stage, 14);
            fn_8002DE88(stage, 15, 15, 12, 0);
            fn_8002DF08(stage, 7, 6, 0, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 9:
            alpha = 5;
            if (opacity < 1.0f) alpha = 6;
            if (isDetailed) {
                fn_8002DE88(stage, 15, 8, 4, isAdded ? 0 : 15);
                if (isModulated) {
                    fn_8002DF08(stage, 7, 6, 6, isAdded ? 0 : 7);
                } else {
                    fn_8002DF08(stage, 7, 4, isAlphaFixed ? 6 : (isAlphaKept ? 6 : alpha), isAdded ? 0 : 7);
                }
            } else {
                fn_8002DE88(stage, 15, 8, 10, isAdded ? 0 : 15);
                fn_8002DF08(stage, 7, isModulated ? 6 : 4, isAlphaFixed ? 6 : (isAlphaKept ? 6 : alpha), isAdded ? 0 : 7);
            }
            if (isDetailed) {
                fn_8002DF8C(stage, 0, 0, 1, 1, 0);
            } else {
                fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            }
            fn_8002E04C(stage, 0, 0, 0, 1, isAlphaFixed ? 1 : 0);
            break;
        case 10:
            if (isDetailed) {
                fn_8002DE88(stage, 15, 8, 12, 15);
                fn_8002DF08(stage, 7, isModulated ? 6 : 4, isAlphaKept ? 6 : 5, 7);
            } else {
                fn_8002DE88(stage, 15, 8, 12, 15);
                fn_8002DF08(stage, 7, isModulated ? 6 : 4, isAlphaKept ? 6 : 5, 7);
            }
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, isAlphaFixed ? 1 : 0);
            break;
        case 11:
            fn_8002DE88(stage, 8, 0, isChained ? previous : 11, 15);
            fn_8002DF08(stage, 7, isAlphaKept ? 6 : 5, isAlphaKept ? 6 : 0, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, isAlphaFixed ? 1 : 0);
            break;
        case 12:
            fn_8002DE88(stage, 15, 14, 8, 15);
            fn_8002DF08(stage, 7, 6, 4, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 1);
            fn_8002E04C(stage, 0, 0, 0, 1, 1);
            break;
        case 13:
            fn_8002DE88(stage, 15, previous, 8, 0);
            fn_8002DF08(stage, 7, 7, 7, alpha);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 14:
            fn_8002DE88(stage, 15, isChained ? previous : 14, 8, 0);
            fn_8002DF08(stage, 7, 7, 7, isChained ? 5 : alpha);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 15:
            {
                int source = isChained ? 5 : 0;
                fn_8002DE88(stage, 15, 8, 0, 15);
                fn_8002DF08(stage, 7, 4, source, 7);
                fn_8002DF8C(stage, 0, 0, 0, 1, 0);
                fn_8002E04C(stage, 0, 0, 0, 1, 0);
            }
            break;
        case 1:
            if (stage == 0) {
                fn_8002DE88(stage, 15, 13, 8, 15);
                fn_8002DF08(stage, 7, 4, 5, 7);
            } else {
                fn_8002DE88(stage, 15, isChained ? previous : 14, 8, 0);
                fn_8002DF08(stage, 7, 6, isChained ? 6 : 4, alpha);
            }
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 16:
            fn_8002DE88(stage, 15, 0, 4, 15);
            fn_8002DF08(stage, 7, 7, 7, 0);
            fn_8002DF8C(stage, 0, 0, 1, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 17:
            fn_8002DE88(stage, 15, 0, 10, 15);
            fn_8002DF08(stage, 7, 7, 7, 6);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 6:
            fn_8002DE88(stage, 15, 12, 13, 10);
            fn_8002DF08(stage, 7, 6, 6, 7);
            fn_8002DF8C(stage, 1, 0, 1, 0, 2);
            fn_8002E04C(stage, 0, 0, 0, 1, 2);
            break;
        case 7:
            if (lbl_802A7E64) {
                fn_8002DE88(1, 8, 12, 14, 4);
                fn_8002DF08(1, 7, 6, 6, 7);
                fn_8002DF8C(1, 0, 0, 0, 1, 2);
                fn_8002E04C(1, 0, 0, 0, 1, 0);
            } else {
                fn_8002DE88(stage, 15, 8, 10, 15);
                fn_8002DF08(stage, 7, 6, 6, 7);
                fn_8002DF8C(stage, 0, 0, 0, 1, 2);
                fn_8002E04C(stage, 0, 0, 0, 1, 0);
            }
            break;
        case 8:
            if (lbl_802A7E64) {
                fn_8002DE88(stage, 8, 15, 7, 4);
                fn_8002DF08(stage, 7, 6, 6, 7);
                fn_8002DF8C(stage, 0, 0, 0, 1, 2);
                fn_8002E04C(stage, 0, 0, 0, 1, 0);
            } else {
                fn_8002DE88(stage, 15, 8, 10, 15);
                fn_8002DF08(stage, 7, 6, 6, 7);
                fn_8002DF8C(stage, 0, 0, 0, 1, 2);
                fn_8002E04C(stage, 0, 0, 0, 1, 0);
            }
            break;
        case 0:
            fn_8002DE88(stage, 15, 0, 8, 15);
            fn_8002DF08(stage, 7, 4, alpha, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 2:
            fn_8002DE88(stage, color, 8, 9, 15);
            fn_8002DF08(stage, 7, 7, 7, alpha);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 3:
            fn_8002DE88(stage, color, 12, 8, 15);
            fn_8002DF08(stage, 7, 4, alpha, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 4:
            fn_8002DE88(stage, 15, 15, 15, 8);
            fn_8002DF08(stage, 7, 7, 7, 4);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 5:
            fn_8002DE88(stage, 15, 15, 15, color);
            fn_8002DF08(stage, 7, 7, 7, alpha);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 18:
            fn_800147E4(stage, 12);
            fn_8002DE88(stage, 15, 14, 8, 15);
            fn_8002DF08(stage, 7, 6, 4, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 19:
            fn_800147E4(stage, 12);
            fn_8002DE88(stage, 8, 14, 15, 0);
            fn_8002DF08(stage, 7, 4, 6, 0);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 22:
            fn_8002DE88(stage, 15, 15, 15, 15);
            fn_8002DF08(stage, 7, 5, 4, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 3);
            fn_8002E04C(stage, 0, 0, 0, 1, 3);
            break;
        case 23:
            fn_8002DE88(stage, 0, 15, 7, 15);
            fn_8002DF08(stage, 7, 7, 7, 0);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 3);
            break;
        case 24:
            fn_8002DE88(stage, 15, 10, 8, 15);
            fn_8002DF08(stage, 7, 4, 5, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
    }
}

void fn_801FD0C8(RenderStage* self, int, int mode, float, float opacity) {
    int lastMap = 0;
    int numTev = 0;
    int hasDetail = 0;
    int count = 0;
    int numColors = 0;
    int numPasses = 0;
    int order[16] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    int i;
    float identity[3][4];
    fn_8002FE50(identity);
    if (lbl_802A7E70 == 1) {
        fn_8002DB48(0);
        fn_8002DB1C(0);
        lbl_802A7E70 = 0;
    }
    for (i = 0; i < self->stageCount; i++) {
        TextureStage& stage = self->stages[i];
        if (stage.uv.type) fn_800711DC(&stage.uv);
    }
    if (lbl_802A7E6C) {
        fn_80013FC4(12, lbl_802A7E68);
        if (!ENG_GetAlphaBlendEnable()) {
            fn_8002A29C(lbl_802A7F14[0], 0, 4, 60, 0, 125);
            fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[0], lbl_802A7EF4[0], 4);
        }
        fn_801FC4FC(lbl_802A7EB4[numTev], 18, 0, 0, 0, 0, 0, 1.0f, 0, 1);
        numTev++;
        if (!ENG_GetAlphaBlendEnable()) fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[0], lbl_802A7EF4[1], 4);
        fn_801FC4FC(lbl_802A7EB4[numTev], 19, 0, 0, 0, 0, 0, 1.0f, 0, 1);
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
                fn_8000D26C(0, 0, i);
                fn_8000D220(*reinterpret_cast<void**>(MATERIALS->shadowView + 456), i);
                fn_8000D26C(1, 1, i);
                if (!ENG_GetAlphaBlendEnable()) {
                    fn_8002A29C(lbl_802A7F14[i], 0, 0, lbl_802A7F34[9], 0, 125);
                    fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[i], lbl_802A7EF4[i], 5);
                }
                fn_801FC4FC(lbl_802A7EB4[numTev], 22, 0, 0, 0, 0, 0, 1.0f, 0, 1);
                numTev++;
                position++;
            } else if (i == 1025) {
                if (!ENG_GetAlphaBlendEnable()) fn_8002E50C(lbl_802A7EB4[numTev], 255, 255, 4);
                fn_801FC4FC(lbl_802A7EB4[numTev], 23, 0, 0, 0, 0, 0, 1.0f, 0, 1);
                numTev++;
                position++;
            } else {
                switch (self->stages[i].operation) {
                case 3:
                    if (i > lastMap) lastMap = i;
                    if (lbl_802A7E64) {
                        if (!ENG_GetAlphaBlendEnable()) {
                            fn_8002A29C(lbl_802A7F14[i], 1, filter, 60, 0, 125);
                            fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[i], lbl_802A7EF4[i], 4);
                        }
                        fn_801FC4FC(lbl_802A7EB4[numTev], 6, hasDetail, 0, 0, 0, 0, 1.0f, 0, 1);
                        numTev++;
                        position++;
                    }
                    if (!ENG_GetAlphaBlendEnable()) {
                        fn_8002A29C(lbl_802A7F14[i], 1, filter, 60, 0, 125);
                        fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[i], lbl_802A7EF4[i], 4);
                    }
                    fn_801FC4FC(lbl_802A7EB4[numTev], 7, hasDetail, 0, 0, 0, 0, 1.0f, 0, 1);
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
                            fn_80030078(scale, self->stages[i].scale.x, self->stages[i].scale.y, 0.0f);
                            fn_80030044(translation, self->stages[i].uv.value.x, self->stages[i].uv.value.y, 1.0f);
                            fn_8002FEB0(scale, translation, matrix);
                            if (!ENG_GetAlphaBlendEnable()) fn_8002F0F4(matrix, lbl_802A7F34[i], 1);
                        }
                        if (i > lastMap) lastMap = i;
                        if (!ENG_GetAlphaBlendEnable()) {
                            fn_8002A29C(lbl_802A7F14[i], 1, filter, lbl_802A7F34[i], 0, 125);
                            fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[i], lbl_802A7EF4[i], 4);
                        }
                        if (numTextures == 0) {
                            if (numColors > 1) {
                                fn_801FC4FC(lbl_802A7EB4[numTev], 10, hasDetail, 0, isMasked, isLit, isPair, alpha, wasPair, 1);
                            } else {
                                fn_801FC4FC(lbl_802A7EB4[numTev], 9, hasDetail, 0, isMasked, isLit, isPair, alpha, wasPair, mode == 2 ? 0 : 1);
                            }
                        } else if (numTextures == 1) {
                            fn_801FC4FC(lbl_802A7EB4[numTev], 11, hasDetail, 0, isMasked, isLit, isPair, 1.0f, wasPair, 1);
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
                        fn_80030078(scale, self->stages[i].scale.x, self->stages[i].scale.y, 0.0f);
                        fn_80030044(translation, self->stages[i].uv.value.x, self->stages[i].uv.value.y, 1.0f);
                        fn_8002FEB0(scale, translation, matrix);
                        if (!ENG_GetAlphaBlendEnable()) fn_8002F0F4(matrix, lbl_802A7F34[i], 1);
                    }
                    if (i > lastMap) lastMap = i;
                    if (!ENG_GetAlphaBlendEnable()) {
                        fn_8002A29C(lbl_802A7F14[i], 1, filter, lbl_802A7F34[i], 0, 125);
                        fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[i], lbl_802A7EF4[i], 4);
                    }
                    fn_801FC4FC(lbl_802A7EB4[numTev], 1, hasDetail, 1, isMasked, 0, 0, stage->bias, wasPair, 1);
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
                        fn_80030078(scale, self->stages[i].scale.x, self->stages[i].scale.y, 0.0f);
                        fn_80030044(translation, self->stages[i].uv.value.x, self->stages[i].uv.value.y, 1.0f);
                        fn_8002FEB0(scale, translation, matrix);
                        if (!ENG_GetAlphaBlendEnable()) fn_8002F0F4(matrix, lbl_802A7F34[i], 1);
                    }
                    if (i > lastMap) lastMap = i;
                    if (!ENG_GetAlphaBlendEnable()) {
                        fn_8002A29C(lbl_802A7F14[i], 1, filter, lbl_802A7F34[i], 0, 125);
                        fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[i], lbl_802A7EF4[i], 4);
                    }
                    if (numTextures == 0) {
                        if (numColors > 1) {
                            fn_801FC4FC(lbl_802A7EB4[numTev], 10, hasDetail, 0, isMasked, 0, 0, 1.0f, 0, 1);
                        } else {
                            fn_801FC4FC(lbl_802A7EB4[numTev], 15, hasDetail, 0, isMasked, 0, 0, stage->bias, wasPair, 1);
                        }
                    } else {
                        fn_801FC4FC(lbl_802A7EB4[numTev], 15, hasDetail, 0, isMasked, 0, 0, stage->bias, wasPair, 1);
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
                        fn_80030078(scale, self->stages[i].scale.x, self->stages[i].scale.y, 0.0f);
                        fn_80030044(translation, self->stages[i].uv.value.x, self->stages[i].uv.value.y, 1.0f);
                        fn_8002FEB0(scale, translation, matrix);
                        if (!ENG_GetAlphaBlendEnable()) fn_8002F0F4(matrix, lbl_802A7F34[i], 1);
                    }
                    if (i > lastMap) lastMap = i;
                    if (!ENG_GetAlphaBlendEnable()) {
                        fn_8002A29C(lbl_802A7F14[i], 1, filter, lbl_802A7F34[i], 0, 125);
                        fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[i], lbl_802A7EF4[i], 4);
                    }
                    fn_801FC4FC(lbl_802A7EB4[numTev], 24, hasDetail, 0, isMasked, 0, 0, 1.0f, 0, 1);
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
                        fn_80030078(scale, self->stages[i].scale.x, self->stages[i].scale.y, 0.0f);
                        fn_80030044(translation, self->stages[i].uv.value.x, self->stages[i].uv.value.y, 1.0f);
                        fn_8002FEB0(scale, translation, matrix);
                        if (!ENG_GetAlphaBlendEnable()) fn_8002F0F4(matrix, lbl_802A7F34[i], 1);
                    }
                    if (i > lastMap) lastMap = i;
                    if (!ENG_GetAlphaBlendEnable()) {
                        fn_8002A29C(lbl_802A7F14[i], 1, filter, lbl_802A7F34[i], 0, 125);
                        fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[i], lbl_802A7EF4[i], 4);
                    }
                    isPair = 1;
                    fn_801FC4FC(lbl_802A7EB4[numTev], 12, hasDetail, 1, 0, 0, 0, nextStage->bias, 0, 1);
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
                        fn_8002FE7C(camera.m, normal);
                        if (!ENG_GetAlphaBlendEnable()) fn_8002F0F4(normal, lbl_802A7F34[i], 0);
                        float translation[3][4];
                        float scale[3][4];
                        float matrix[3][4];
                        fn_80030078(scale, 0.5f, -0.5f, 0.0f);
                        fn_80030044(translation, 0.5f, 0.5f, 1.0f);
                        fn_8002FEB0(translation, scale, matrix);
                        if (!ENG_GetAlphaBlendEnable()) fn_8002F0F4(matrix, lbl_802A7F5C[i], 0);
                        if (i > lastMap) lastMap = i;
                        if (!ENG_GetAlphaBlendEnable()) {
                            fn_8002A29C(lbl_802A7F14[i], 0, 1, lbl_802A7F34[i], 0, lbl_802A7F5C[i]);
                            fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[i], lbl_802A7EF4[i], 4);
                        }
                        if (isMaskReady) {
                            fn_801FC4FC(lbl_802A7EB4[numTev], 13, hasDetail, 1, 0, 0, 0, stage->bias, 1, 1);
                        } else {
                            fn_801FC4FC(lbl_802A7EB4[numTev], 14, hasDetail, 0, 0, 0, 0, stage->bias, wasPair, 1);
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
                if (!ENG_GetAlphaBlendEnable()) fn_8002E50C(lbl_802A7EB4[numTev], 255, 255, 4);
                fn_801FC4FC(lbl_802A7EB4[numTev], 16, hasDetail, 0, 0, 0, 0, 1.0f, 0, 1);
                numTev++;
            } else {
                if (!ENG_GetAlphaBlendEnable()) fn_8002E50C(lbl_802A7EB4[numTev], 255, 255, 4);
                fn_801FC4FC(lbl_802A7EB4[numTev], 17, 0, 0, 0, 0, 0, 1.0f, 0, 1);
                numTev++;
            }
        }
        if (opacity < 1.0f && MATERIALS->isFogged) {
            if (!ENG_GetAlphaBlendEnable()) fn_8002E50C(lbl_802A7EB4[numTev], 255, 255, 4);
            fn_80013FC4(14, opacity);
            fn_801FC4FC(lbl_802A7EB4[numTev], 21, 0, 0, 0, 0, 0, 1.0f, 0, 1);
            numTev++;
        } else if (MATERIALS->isFogged) {
            if (!ENG_GetAlphaBlendEnable()) fn_8002E50C(lbl_802A7EB4[numTev], 255, 255, 4);
            fn_801FC4FC(lbl_802A7EB4[numTev], 20, 0, 0, 0, 0, 0, 1.0f, 0, 1);
            numTev++;
        } else if (opacity < 1.0f) {
            if (!ENG_GetAlphaBlendEnable()) fn_8002E50C(lbl_802A7EB4[numTev], 255, 255, 4);
            fn_80013FC4(14, opacity);
            fn_801FC4FC(lbl_802A7EB4[numTev], 21, 0, 0, 0, 0, 0, 1.0f, 0, 1);
            numTev++;
        }
    }
    if (!ENG_GetAlphaBlendEnable()) {
        if (MATERIALS->hasShadow) fn_8002C3C4(2);
        else fn_8002C3C4(1);
    }
    if (numTev == 0) {
        if (!ENG_GetAlphaBlendEnable()) {
            fn_8002E6E8(self->stageCount);
            fn_8002A56C(self->stageCount);
        }
    } else if (!ENG_GetAlphaBlendEnable()) {
        fn_8002E6E8(numTev);
        fn_8002A56C(lastMap + 1);
    }
    if (self->isShadowed) {
        fn_80013FC4(0, 0.8980392f);
        fn_80014860(lbl_802A7EB4[0], 0);
        fn_8002DF08(lbl_802A7EB4[0], 7, 6, 5, 7);
        fn_8002E04C(lbl_802A7EB4[0], 0, 0, 0, 1, 0);
        fn_8002A56C(2);
        fn_8002A29C(lbl_802A7F14[1], 1, 4, 60, 0, 125);
        fn_8002D9E4(0, lbl_802A7F14[1], lbl_802A7EF4[1]);
        fn_8002D810(0, 0, 0);
        fn_8002DB90(lbl_802A7EB4[0], 0, 1, 0, 1);
        float matrix[2][3];
        float size = lbl_80288CE0;
        matrix[0][2] = 0.0f;
        matrix[1][1] = size * 0.5f;
        matrix[0][0] = size * 0.5f;
        matrix[1][2] = 0.0f;
        matrix[1][0] = 0.0f;
        matrix[0][1] = 0.0f;
        fn_8002DB1C(1);
        fn_8002D6B0(1, matrix, 1);
        lbl_802A7E70 = 1;
    }
    fn_800142B8(0);
    lbl_802A7E6C = 0;
    const int* debug = reinterpret_cast<const int*>(&lbl_8030AA38);
    if (debug[10]) {
        int isBright = lbl_802A7E60 / 30 & 1;
        PlainColor colors[10] = {
            {0, 0, 255, 255}, {0, 128, 128, 255}, {0, 192, 0, 255}, {255, 255, 0, 255}, {255, 128, 0, 255},
            {255, 0, 0, 255}, {255, 0, 255, 255}, {255, 255, 255, 255}, {GetFlash(isBright), 0, 0, 255}, {GetFlash(isBright), GetFlash(isBright), 0, 255},
        };
        fn_8002E6E8(1);
        fn_8002A56C(0);
        fn_8002E1F4(0, reinterpret_cast<const Color&>(colors[numTev]));
        fn_8002DE88(0, 15, 15, 15, 14);
        fn_8002DF08(0, 7, 7, 7, 6);
        fn_8002DF8C(0, 0, 0, 0, 1, 0);
        fn_8002E04C(0, 0, 0, 0, 1, 0);
        fn_8002E268(0, 12);
        fn_8002E2D4(0, 0);
    } else if (debug[11]) {
        PlainColor color = {0, 0, 32, 32};
        fn_8002E6E8(1);
        fn_8002A56C(0);
        fn_8002E1F4(0, reinterpret_cast<const Color&>(color));
        fn_8002DE88(0, 15, 15, 15, 14);
        fn_8002DF08(0, 7, 7, 7, 6);
        fn_8002DF8C(0, 0, 0, 0, 1, 0);
        fn_8002E04C(0, 0, 0, 0, 1, 0);
        fn_8002E268(0, 12);
        fn_8002E2D4(0, 28);
        fn_8002E9CC(1, 4, 1, 0);
    } else if (debug[9]) {
        if (hasDetail) {
            fn_8002E6E8(2);
            fn_8002A56C(1);
            for (int i = 0; i < numTev; i++) {
                if (self->stages[i].operation == 3) {
                    fn_8002A29C(0, 1, 5, 60, 0, 125);
                    fn_8002E50C(0, 0, lbl_802A7EF4[i], 4);
                    fn_8002E50C(1, 0, lbl_802A7EF4[i], 4);
                }
            }
            fn_8002DE88(0, 15, 12, 13, 10);
            fn_8002DF08(0, 7, 6, 6, 7);
            fn_8002DF8C(0, 1, 0, 1, 0, 0);
            fn_8002E04C(0, 0, 0, 0, 1, 0);
            fn_8002DE88(1, 15, 12, 8, 0);
            fn_8002DF08(1, 7, 6, 6, 7);
            fn_8002DF8C(1, 0, 0, 0, 1, 0);
            fn_8002E04C(1, 0, 0, 0, 1, 0);
        } else {
            fn_8002E6E8(1);
            fn_8002A56C(0);
            fn_8002DE88(0, 15, 12, 10, 15);
            fn_8002DF08(0, 7, 6, 6, 7);
            fn_8002DF8C(0, 0, 0, 0, 1, 0);
            fn_8002E04C(0, 0, 0, 0, 1, 0);
        }
    }
}
}
