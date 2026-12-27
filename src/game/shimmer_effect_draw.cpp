// Vexx (GJXP51) - Shimmer effect: drawing
// Range: 0x801F3208 - 0x801F4284 (4220 bytes, 2 functions)
// Built with -mps-float.
#include "game/minigame_decls.hpp"

extern "C" {
// 0x801F3208 (2120 bytes)
void PostRender__17CShimmerEffectPS2Fv(ShimmerEffect* self) {
    if (!self->IsActive())
        return;
    ScreenBitmap* target = getRenderTarget();
    ScreenCamera* camera = screenEffects->camera;
    ScreenLevel* level = currentLevel(self);
    int missing = 1;
    if (level && (camera || !self->cameras.empty())) {
        if (Camera__6CLevelCFi(level, 0))
            missing = 0;
        if (!missing && self->particles->count) {
            beginMaterials();
            DRAW_SetMode__FUi(0x05555335);
            if (!FrameStore_Capture__FPviiiii(ScreenCopies::Get(), 1, 0, 0, 0, 0))
                return;
            DRAW_ClearScreen__Fiiiffiiiiii(1, 0, 1, 1.0f, 0.5f, 1, 1, 0, 0, 1, 1);
            int width, height;
            ENG_GetResolution__FRiRi(width, height);
            FrameStore_ReallocateAux__FPviiii(ScreenCopies::Get(), width, height, 1, 1);
            updateFog();
            if (!self->cameras.empty()) {
                ScreenCamera* lastCamera = level->camera;
                for (ScreenCamera** item = self->cameras.begin(); item != self->cameras.end(); ++item) {
                    camera = *item;
                    if (!self->user || self->user->Uses(camera)) {
                        view seen;
                        seen = camera->View();
                        int left, top, right, bottom;
                        seen.GetViewport(left, top, right, bottom);
                        float x0 = left;
                        float y0 = top;
                        float x1 = right;
                        float y1 = bottom;
                        float width = target->Width();
                        float scaleX = quotient(1.0f, width);
                        float height = target->Height();
                        float scaleY = quotient(1.0f, height);
                        float u0 = x0 * scaleX;
                        float u1 = x1 * scaleX;
                        float v0 = y0 * scaleY;
                        float v1 = y1 * scaleY;
                        level->camera = camera;
                        beginRender(level, camera);
                        if (_g_pMaterialManager)
                            renderDeferred(_g_pMaterialManager);
                        Matrix4 matrix;
                        getViewMatrix(camera, matrix);
                        screenEffects->SetWarpCount(2);
                        screenEffects->SetWarp(0, 0.002f, 0.5f, 0.4f, 1.0f);
                        screenEffects->SetWarp(1, u1 - u0, v1 - v0, u0, v0);
                        renderParticles(self->particles, matrix, 1);
                        screenEffects->warps = 0;
                        if (_g_pMaterialManager)
                            _g_pMaterialManager->RenderDeferred(1, 1);
                        endRender(level, camera);
                    }
                }
                level->camera = lastCamera;
            } else {
                if (_g_pMaterialManager)
                    renderDeferred(_g_pMaterialManager);
                Matrix4 matrix;
                getViewMatrix(camera, matrix);
                screenEffects->SetWarpCount(2);
                screenEffects->SetWarp(0, 0.002f, 0.5f, 0.4f, 1.0f);
                screenEffects->SetWarp(1, 1.0f, 1.0f, 0.0f, 0.0f);
                renderParticles(self->particles, matrix, 1);
                screenEffects->warps = 0;
                if (_g_pMaterialManager)
                    _g_pMaterialManager->RenderDeferred(1, 1);
            }
            if (!FrameStore_CaptureAux__FPviiii(ScreenCopies::Get(), 1, 0, 1, 1)) {
                GXSetBlendMode(1, 4, 5, 0);
                return;
            }
            GXSetNumTevStages(1);
            GXLoadTexObj(ScreenCopies::Get()->Screen(), 0);
            GXLoadTexObj(ScreenCopies::Get()->Bumps(), 1);
            GXSetTevOrder(0, 0, 0, 255);
            GXSetTevOp(0, 3);
            GXSetNumTexGens(1);
            GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
            GXSetNumIndStages(1);
            GXSetIndTexOrder(0, 0, 1);
            GXSetIndTexCoordScale(0, 1, 1);
            GXSetTevIndWarp(0, 0, 1, 0, 1);
            float amount = 0.1f;
            float half = 0.5f;
            float warp[2][3] = {
                { amount * half, 0.0f, 0.0f },
                { 0.0f, amount * half, 0.0f },
            };
            GXSetIndTexMtx(1, warp, 1);
            DRAW_ClearScreen__Fiiiffiiiiii(1, 1, 0, 1.0f, 0.0f, 0, 0, 0, 0, 0, 1);
            GXSetTevDirect(0);
            GXSetNumIndStages(0);
        }
    }
    GXSetBlendMode(1, 4, 5, 0);
}

// 0x801F3A50 (2100 bytes)
void PostRenderAfterOverlays__17CShimmerEffectPS2Fv(ShimmerEffect* self) {
    if (!self->IsActive())
        return;
    // INFERRED: a variable that nothing reads, set here and at the end. Retail copies the zero of the last two warp values into a register of its
    // own (fmr f13,f31), a trace of a variable that was set to zero twice. The name and the places are guesses; a port can drop it.
    float zero;
    ScreenBitmap* target = getRenderTarget();
    ScreenCamera* camera = screenEffects->camera;
    ScreenLevel* level = currentLevel(self);
    if (level && (camera || !self->cameras.empty()) && self->particles->count && hasSecondStage(self->particles) == 1) {
        beginMaterials();
        DRAW_SetMode__FUi(0x05555335);
        if (!FrameStore_Capture__FPviiiii(ScreenCopies::Get(), 1, 0, 0, 1, 0))
            return;
        DRAW_ClearScreen__Fiiiffiiiiii(1, 0, 1, 1.0f, 0.5f, 1, 1, 0, 0, 1, 1);
        int width, height;
        ENG_GetResolution__FRiRi(width, height);
        FrameStore_ReallocateAux__FPviiii(ScreenCopies::Get(), width, height, 1, 1);
        updateFog();
        if (!self->cameras.empty()) {
            ScreenCamera* lastCamera = level->camera;
            for (ScreenCamera** item = self->cameras.begin(); item != self->cameras.end(); ++item) {
                camera = *item;
                if (!self->user || self->user->Uses(camera)) {
                    view seen;
                    seen = camera->View();
                    int left, top, right, bottom;
                    seen.GetViewport(left, top, right, bottom);
                    float x0 = left;
                    float y0 = top;
                    float x1 = right;
                    float y1 = bottom;
                    float width = target->Width();
                    float scaleX = quotient(1.0f, width);
                    float height = target->Height();
                    float scaleY = quotient(1.0f, height);
                    float u0 = x0 * scaleX;
                    float u1 = x1 * scaleX;
                    float v0 = y0 * scaleY;
                    float v1 = y1 * scaleY;
                    level->camera = camera;
                    beginRender(level, camera);
                    if (_g_pMaterialManager)
                        renderDeferred(_g_pMaterialManager);
                    Matrix4 matrix;
                    getViewMatrix(camera, matrix);
                    // INFERRED: a value that nothing reads. Retail shows that a choice by the state stood here and left no instructions (the PS2 game
                    // moves the warp here when the state is 1). The name and the values are guesses; a port can drop it.
                    float speed;
                    if (self->state == 1)
                        speed = 1.0f;
                    else
                        speed = 2.0f;
                    screenEffects->SetWarpCount(2);
                    screenEffects->SetWarp(0, 0.002f, 0.5f, 0.4f, 1.0f);
                    screenEffects->SetWarp(1, u1 - u0, v1 - v0, u0, v0);
                    renderParticles(self->particles, matrix, 2);
                    screenEffects->warps = 0;
                    if (_g_pMaterialManager)
                        _g_pMaterialManager->RenderDeferred(1, 1);
                    endRender(level, camera);
                }
            }
            level->camera = lastCamera;
        } else {
            if (_g_pMaterialManager)
                renderDeferred(_g_pMaterialManager);
            Matrix4 matrix;
            getViewMatrix(camera, matrix);
            // INFERRED: as in the loop above.
            float speed;
            if (self->state == 1)
                speed = 1.0f;
            else
                speed = 2.0f;
            screenEffects->SetWarpCount(2);
            screenEffects->SetWarp(0, 0.002f, 0.5f, 0.4f, 1.0f);
            zero = 0.0f;
            screenEffects->SetWarp(1, 1.0f, 1.0f, 0.0f, 0.0f);
            renderParticles(self->particles, matrix, 2);
            screenEffects->warps = 0;
            if (_g_pMaterialManager)
                _g_pMaterialManager->RenderDeferred(1, 1);
        }
        if (!FrameStore_CaptureAux__FPviiii(ScreenCopies::Get(), 1, 0, 1, 1)) {
            GXSetBlendMode(1, 4, 5, 0);
            return;
        }
        GXSetNumTevStages(1);
        GXLoadTexObj(ScreenCopies::Get()->Screen(), 0);
        GXLoadTexObj(ScreenCopies::Get()->Bumps(), 1);
        GXSetTevOrder(0, 0, 0, 255);
        GXSetTevOp(0, 3);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
        GXSetNumIndStages(1);
        GXSetIndTexOrder(0, 0, 1);
        GXSetIndTexCoordScale(0, 1, 1);
        GXSetTevIndWarp(0, 0, 1, 0, 1);
        float amount = 0.1f;
        float half = 0.5f;
        float warp[2][3] = {
            { amount * half, 0.0f, 0.0f },
            { 0.0f, amount * half, 0.0f },
        };
        GXSetIndTexMtx(1, warp, 1);
        zero = 0.0f;
        DRAW_ClearScreen__Fiiiffiiiiii(1, 1, 0, 1.0f, 0.0f, 0, 0, 0, 0, 0, 1);
        GXSetTevDirect(0);
        GXSetNumIndStages(0);
    }
    GXSetBlendMode(1, 4, 5, 0);
}
}
