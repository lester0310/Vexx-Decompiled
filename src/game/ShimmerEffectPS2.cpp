// Vexx (GJXP51) - CShimmerEffectPS2: the heat haze of the console. The particles move the picture through an indirect texture.
// Range: 0x801F3208 - 0x801F43F8 (4592 bytes, 6 functions). The file name is from the PS2 build; the GameCube file may have had another ending.
// Built with -mps-float. Owns .rodata 0x80287EA8-0x80287FB8, so the constants must stay literals.
#include "game/minigame_decls.hpp"
typedef ScreenCamera EffectCamera;
typedef CameraVector EffectCameras;
typedef EffectUser EffectFilter;
typedef ScreenBitmap EffectBitmap;
#include "game/fullscreen_effect_classes.hpp"

class CShimmerEffect : public CPostProcessing::CEffect {
public:
    CShimmerEffect(ScreenLevel* level, EffectBitmap* bitmap);
    virtual ~CShimmerEffect();
    virtual void PreRender();                    // 2
    virtual void PostRender() = 0;               // 3
    virtual void PostRenderAfterOverlays() = 0;  // 4
    static CShimmerEffect* Alloc(ScreenLevel* level, EffectBitmap* bitmap);

    // The level that the effect belongs to, or the one that is drawn now. The name is ours.
    ScreenLevel* Onto() {
        if (m_level)
            return m_level;
        return screenEffects->level;
    }

    int m_ownsBitmap;            // 36
    EffectBitmap* m_bitmap;      // 40
    ScreenLevel* m_level;        // 44
    int unknown48;
    ParticleLayer* m_particles;  // 52
};
class CShimmerEffectPS2 : public CShimmerEffect {
public:
    CShimmerEffectPS2(ScreenLevel* level, EffectBitmap* bitmap);
    virtual ~CShimmerEffectPS2();
    virtual void PreRender();
    virtual void PostRender();
    virtual void PostRenderAfterOverlays();
};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80287EA8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80287ED4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80287EF0[] = "Filename not saved in release builds.";

// The texts of the constructor and the destructor. They stand here because both were probably inline functions of the class.
extern const char lbl_80287F18[] = "Post: Shimmer created\n";
extern const char lbl_80287F30[] = "Post: Shimmer destroyed\n";
}

// 0x801F3208 (2120 bytes)
void CShimmerEffectPS2::PostRender() {
    if (!IsActive())
        return;
    // INFERRED: that this variable gets its value in the else arm too, where nothing reads it. Retail copies a zero into a register of its own
    // there. The same text gives f11 here and f13 in PostRenderAfterOverlays, as in retail. The name is a guess; a port can drop that assignment.
    float zero;
    ScreenBitmap* target = getRenderTarget();
    ScreenCamera* camera = screenEffects->camera;
    ScreenLevel* level = Onto();
    int missing = 1;
    if (level && (camera || !m_cameras.empty())) {
        if (Camera__6CLevelCFi(level, 0))
            missing = 0;
        if (!missing && m_particles->count) {
            beginMaterials();
            DRAW_SetMode__FUi(0x05555335);
            if (!FrameStore_Capture__FPviiiii(ScreenCopies::Get(), 1, 0, 0, 0, 0))
                return;
            DRAW_ClearScreen__Fiiiffiiiiii(1, 0, 1, 1.0f, 0.5f, 1, 1, 0, 0, 1, 1);
            int width, height;
            ENG_GetResolution__FRiRi(width, height);
            FrameStore_ReallocateAux__FPviiii(ScreenCopies::Get(), width, height, 1, 1);
            updateFog();
            if (!m_cameras.empty()) {
                ScreenCamera* lastCamera = level->camera;
                for (ScreenCamera** item = m_cameras.begin(); item != m_cameras.end(); ++item) {
                    camera = *item;
                    if (!m_filter || m_filter->Uses(camera)) {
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
                        if (m_state == 1)
                            speed = 1.0f;
                        else
                            speed = 2.0f;
                        screenEffects->SetWarpCount(2);
                        screenEffects->SetWarp(0, 0.002f, 0.5f, 0.4f, 1.0f);
                        screenEffects->SetWarp(1, u1 - u0, v1 - v0, u0, v0);
                        renderParticles(m_particles, matrix, 1);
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
                zero = 0.0f;
                getViewMatrix(camera, matrix);
                // INFERRED: as in the loop above.
                float speed;
                if (m_state == 1)
                    speed = 1.0f;
                else
                    speed = 2.0f;
                screenEffects->SetWarpCount(2);
                screenEffects->SetWarp(0, 0.002f, 0.5f, 0.4f, 1.0f);
                screenEffects->SetWarp(1, 1.0f, 1.0f, 0.0f, 0.0f);
                renderParticles(m_particles, matrix, 1);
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
            DRAW_ClearScreen__Fiiiffiiiiii(1, 1, 0, 1.0f, zero, 0, 0, 0, 0, 0, 1);
            GXSetTevDirect(0);
            GXSetNumIndStages(0);
        }
    }
    GXSetBlendMode(1, 4, 5, 0);
}

// 0x801F3A50 (2100 bytes)
void CShimmerEffectPS2::PostRenderAfterOverlays() {
    if (!IsActive())
        return;
    // INFERRED: as in PostRender.
    float zero;
    ScreenBitmap* target = getRenderTarget();
    ScreenCamera* camera = screenEffects->camera;
    ScreenLevel* level = Onto();
    if (level && (camera || !m_cameras.empty()) && m_particles->count && hasSecondStage(m_particles) == 1) {
        beginMaterials();
        DRAW_SetMode__FUi(0x05555335);
        if (!FrameStore_Capture__FPviiiii(ScreenCopies::Get(), 1, 0, 0, 1, 0))
            return;
        DRAW_ClearScreen__Fiiiffiiiiii(1, 0, 1, 1.0f, 0.5f, 1, 1, 0, 0, 1, 1);
        int width, height;
        ENG_GetResolution__FRiRi(width, height);
        FrameStore_ReallocateAux__FPviiii(ScreenCopies::Get(), width, height, 1, 1);
        updateFog();
        if (!m_cameras.empty()) {
            ScreenCamera* lastCamera = level->camera;
            for (ScreenCamera** item = m_cameras.begin(); item != m_cameras.end(); ++item) {
                camera = *item;
                if (!m_filter || m_filter->Uses(camera)) {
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
                    // INFERRED: as in PostRender.
                    float speed;
                    if (m_state == 1)
                        speed = 1.0f;
                    else
                        speed = 2.0f;
                    screenEffects->SetWarpCount(2);
                    screenEffects->SetWarp(0, 0.002f, 0.5f, 0.4f, 1.0f);
                    screenEffects->SetWarp(1, u1 - u0, v1 - v0, u0, v0);
                    renderParticles(m_particles, matrix, 2);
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
            zero = 0.0f;
            getViewMatrix(camera, matrix);
            // INFERRED: as in the loop above.
            float speed;
            if (m_state == 1)
                speed = 1.0f;
            else
                speed = 2.0f;
            screenEffects->SetWarpCount(2);
            screenEffects->SetWarp(0, 0.002f, 0.5f, 0.4f, 1.0f);
            screenEffects->SetWarp(1, 1.0f, 1.0f, 0.0f, 0.0f);
            renderParticles(m_particles, matrix, 2);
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
        DRAW_ClearScreen__Fiiiffiiiiii(1, 1, 0, 1.0f, zero, 0, 0, 0, 0, 0, 1);
        GXSetTevDirect(0);
        GXSetNumIndStages(0);
    }
    GXSetBlendMode(1, 4, 5, 0);
}

// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_80287F8C[] = "Blocking on an async load for CRC=%x.\n";

// 0x801F4284 (64 bytes)
CShimmerEffect* CShimmerEffect::Alloc(ScreenLevel* level, EffectBitmap* bitmap) { return new CShimmerEffectPS2(level, bitmap); }

// 0x801F42C4 (128 bytes)
CShimmerEffectPS2::CShimmerEffectPS2(ScreenLevel* level, EffectBitmap* bitmap) : CShimmerEffect(level, bitmap) {
    x_printf__FPCce(lbl_80287F18);
    FrameStore_AddUser__FPv(ScreenCopies::Get());
    FrameStore_AddAuxUser__FPv(ScreenCopies::Get());
}

// 0x801F4344 (136 bytes)
CShimmerEffectPS2::~CShimmerEffectPS2() {
    FrameStore_Release__FPv(ScreenCopies::Get());
    FrameStore_ReleaseAux__FPv(ScreenCopies::Get());
    x_printf__FPCce(lbl_80287F30);
}

// 0x801F43CC (44 bytes)
void CShimmerEffectPS2::PreRender() {
    CShimmerEffect::PreRender();
    // INFERRED: nothing reads this. Retail keeps the object after the call, so something here used it and was compiled away.
    // The two drawing functions make the same choice (Onto).
    ScreenLevel* level = m_level ? m_level : screenEffects->level;
}
