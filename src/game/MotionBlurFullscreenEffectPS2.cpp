// Vexx (GJXP51) - Motion blur: draws the last picture over the new one
// Range: 0x801F10D4 - 0x801F1A6C (2456 bytes, 9 functions). INFERRED: the file name, from the class of the PS2 build; the GameCube file
// may have had another ending.
// Built with -mps-float. Owns .rodata 0x80287B88-0x80287C78, so the constants must stay literals.
#include "game/minigame_decls.hpp"
typedef ScreenCamera EffectCamera;
typedef CameraVector EffectCameras;
typedef EffectUser EffectFilter;
typedef ScreenBitmap EffectBitmap;
#include "game/fullscreen_effect_classes.hpp"

class CMotionBlurFullscreenEffectPS2 : public CMotionBlurFullscreenEffect {
public:
    CMotionBlurFullscreenEffectPS2();
    virtual ~CMotionBlurFullscreenEffectPS2();
    virtual void PreRender();
    virtual void PostRender();
    virtual void Set(EffectState state);
    virtual void Display();
    virtual void Clear();
    void Display(float u0, float v0, float u1, float v1, float width, float height, float x, float y);

    ScreenCamera* m_camera;  // 48
};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80287B88[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80287BB4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80287BD0[] = "Filename not saved in release builds.";

// The texts of the constructor and the destructor. They stand here because both were probably inline functions of the class.
extern const char lbl_80287BF8[] = "Post: Motionblur created\n";
extern const char lbl_80287C14[] = "Post: Motionblur destroyed\n";
}

// 0x801F10D4 (1524 bytes)
void CMotionBlurFullscreenEffectPS2::Display() {
    if (!IsActive())
        return;
    beginMaterials();
    updateFog();
    DRAW_SetMode__FUi(0x05555333);
    beginMaterials();
    GXSetNumTevStages(1);
    if (ScreenCopies::Get()->Screen()) {
        GXLoadTexObj(ScreenCopies::Get()->Screen(), 0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevOp(0, 0);
        ENG_SetAlphaBlendEnable__Fi(1);
        GXSetZMode(1, 7, 1);
        GXSetBlendMode(1, 4, 5, 3);
        GXSetCullMode(0);
        ScreenBitmap* target = getRenderTarget();
        float u0, v0, u1, v1;
        if (!m_cameras.empty()) {
            for (ScreenCamera** item = m_cameras.begin(); item != m_cameras.end(); ++item) {
                ScreenCamera* camera = *item;
                if (!m_filter || m_filter->Uses(camera)) {
                    view seen;
                    seen = camera->View();
                    int left, top, right, bottom;
                    seen.GetViewport(left, top, right, bottom);
                    float x0 = left;
                    float y0 = top;
                    float x1 = right;
                    float y1 = bottom;
                    float width = x1 - x0;
                    float height = y1 - y0;
                    float scaleX = 1.0f / target->Width();
                    float scaleY = 1.0f / target->Height();
                    u0 = x0;
                    v0 = y0;
                    u1 = x1;
                    v1 = y1;
                    Display(u0 * scaleX, v0 * scaleY, u1 * scaleX, v1 * scaleY, width, height, x0, y0);
                }
            }
        } else {
            float width = target->Width();
            float height = target->Height();
            u0 = v0 = 0.0f;
            u1 = v1 = 1.0f;
            Display(u0, v0, u1, v1, width, height, 0.0f, 0.0f);
        }
        GXSetZMode(1, 3, 1);
        GXSetBlendMode(1, 4, 5, 0);
        ENG_SetAlphaBlendEnable__Fi(0);
        beginMaterials();
        ScreenCopies::Get()->isCurrent = 0;
        FrameStore_Capture__FPviiiii(ScreenCopies::Get(), 1, 0, 0, 0, 0);
        ScreenCopies::Get()->isCurrent = 1;
    }
}

// 0x801F16C8 (452 bytes)
void CMotionBlurFullscreenEffectPS2::Display(float u0, float v0, float u1, float v1, float width, float height, float x, float y) {
    Vertex positions[6];
    TexCoord uvs[6];
    VertexColor colors[6];
    float right = x + width;
    float bottom = y + height;
    int white = 255;
    unsigned char alpha = static_cast<unsigned char>(m_amount * 255.0f);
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
    DRAW_2DTriangles__FiPC7vector3PC5colorPC7vector2PC7vector3i(count + 1, positions, colors, uvs, 0, 0);
}

// 0x801F188C (40 bytes)
CMotionBlurFullscreenEffect* CMotionBlurFullscreenEffect::Alloc() { return new CMotionBlurFullscreenEffectPS2; }

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_80287C4C[] = "Blocking on an async load for CRC=%x.\n";

// 0x801F18B4 (120 bytes)
CMotionBlurFullscreenEffectPS2::CMotionBlurFullscreenEffectPS2() : m_camera(0) {
    x_printf__FPCce(lbl_80287BF8);
    m_target = getRenderTarget();
    FrameStore_AddUser__FPv(ScreenCopies::Get());
}

// 0x801F192C (136 bytes)
CMotionBlurFullscreenEffectPS2::~CMotionBlurFullscreenEffectPS2() {
    ScreenCopies::Get()->isCurrent = 0;
    FrameStore_Release__FPv(ScreenCopies::Get());
    x_printf__FPCce(lbl_80287C14);
}

// 0x801F19B4 (80 bytes)
void CMotionBlurFullscreenEffectPS2::Set(EffectState state) {
    m_state = state;
    if (state == kOff)
        ScreenCopies::Get()->isCurrent = state;
}

// 0x801F1A04 (60 bytes)
void CMotionBlurFullscreenEffectPS2::PreRender() {
    if (!IsActive())
        return;
    if (m_users == 0)
        m_camera = screenEffects->camera;
    ++m_users;
}

// 0x801F1A40 (40 bytes)
void CMotionBlurFullscreenEffectPS2::PostRender() {
    if (!IsActive())
        return;
    if (m_users <= 0)
        return;
    --m_users;
}

// 0x801F1A68 (4 bytes)
void CMotionBlurFullscreenEffectPS2::Clear() {}
