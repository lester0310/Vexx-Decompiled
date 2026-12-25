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
    if (level && (camera || !self->cameras.empty()) && Camera__6CLevelCFi(level, 0))
        missing = 0;
    if (!missing && self->particles->count) {
        beginMaterials();
        DRAW_SetMode__FUi(0x05555335);
        if (!fn_801F6988(ScreenCopies::Get(), 1, 0, 0, 0, 0))
            return;
        fn_800137F8(1, 0, 1, 1.0f, 0.5f, 1, 1, 0, 0, 1, 1);
        int width, height;
        ENG_GetResolution__FRiRi(width, height);
        fn_801F603C(ScreenCopies::Get(), width, height, 1, 1);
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
        if (!fn_801F6B88(ScreenCopies::Get(), 1, 0, 1, 1)) {
            fn_8002E9CC(1, 4, 5, 0);
            return;
        }
        fn_8002E6E8(1);
        fn_8002CE7C(ScreenCopies::Get()->Screen(), 0);
        fn_8002CE7C(ScreenCopies::Get()->Bumps(), 1);
        fn_8002E50C(0, 0, 0, 255);
        fn_8002DCE4(0, 3);
        fn_8002A56C(1);
        fn_8002A29C(0, 1, 4, 60, 0, 125);
        fn_8002DB1C(1);
        fn_8002D9E4(0, 0, 1);
        fn_8002D810(0, 1, 1);
        fn_8002DB90(0, 0, 1, 0, 1);
        float amount = 0.1f;
        float half = 0.5f;
        float warp[2][3] = {
            { amount * half, 0.0f, 0.0f },
            { 0.0f, amount * half, 0.0f },
        };
        fn_8002D6B0(1, warp, 1);
        fn_800137F8(1, 1, 0, 1.0f, 0.0f, 0, 0, 0, 0, 0, 1);
        fn_8002DB48(0);
        fn_8002DB1C(0);
    }
    fn_8002E9CC(1, 4, 5, 0);
}

// 0x801F3A50 (2100 bytes)
void PostRenderAfterOverlays__17CShimmerEffectPS2Fv(ShimmerEffect* self) {
    if (!self->IsActive())
        return;
    ScreenBitmap* target = getRenderTarget();
    ScreenCamera* camera = screenEffects->camera;
    ScreenLevel* level = currentLevel(self);
    if (level && (camera || !self->cameras.empty()) && self->particles->count && hasSecondStage(self->particles) == 1) {
        beginMaterials();
        DRAW_SetMode__FUi(0x05555335);
        if (!fn_801F6988(ScreenCopies::Get(), 1, 0, 0, 1, 0))
            return;
        fn_800137F8(1, 0, 1, 1.0f, 0.5f, 1, 1, 0, 0, 1, 1);
        int width, height;
        ENG_GetResolution__FRiRi(width, height);
        fn_801F603C(ScreenCopies::Get(), width, height, 1, 1);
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
            screenEffects->SetWarpCount(2);
            screenEffects->SetWarp(0, 0.002f, 0.5f, 0.4f, 1.0f);
            screenEffects->SetWarp(1, 1.0f, 1.0f, 0.0f, 0.0f);
            renderParticles(self->particles, matrix, 2);
            screenEffects->warps = 0;
            if (_g_pMaterialManager)
                _g_pMaterialManager->RenderDeferred(1, 1);
        }
        if (!fn_801F6B88(ScreenCopies::Get(), 1, 0, 1, 1)) {
            fn_8002E9CC(1, 4, 5, 0);
            return;
        }
        fn_8002E6E8(1);
        fn_8002CE7C(ScreenCopies::Get()->Screen(), 0);
        fn_8002CE7C(ScreenCopies::Get()->Bumps(), 1);
        fn_8002E50C(0, 0, 0, 255);
        fn_8002DCE4(0, 3);
        fn_8002A56C(1);
        fn_8002A29C(0, 1, 4, 60, 0, 125);
        fn_8002DB1C(1);
        fn_8002D9E4(0, 0, 1);
        fn_8002D810(0, 1, 1);
        fn_8002DB90(0, 0, 1, 0, 1);
        float amount = 0.1f;
        float half = 0.5f;
        float warp[2][3] = {
            { amount * half, 0.0f, 0.0f },
            { 0.0f, amount * half, 0.0f },
        };
        fn_8002D6B0(1, warp, 1);
        fn_800137F8(1, 1, 0, 1.0f, 0.0f, 0, 0, 0, 0, 0, 1);
        fn_8002DB48(0);
        fn_8002DB1C(0);
    }
    fn_8002E9CC(1, 4, 5, 0);
}
}
