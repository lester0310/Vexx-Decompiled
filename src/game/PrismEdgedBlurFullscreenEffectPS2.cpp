// Vexx (GJXP51) - Prism edged blur: draws the picture 16 times, a little smaller each time
// Range: 0x801F1A6C - 0x801F259C (2864 bytes, 8 functions). INFERRED: the file name, from the class of the PS2 build; the GameCube file
// may have had another ending.
// Built with -mps-float. Owns .rodata 0x80287C78-0x80287D98 and .bss 0x8031ED34-0x8031ED54, so the constants must stay literals.
#include "game/minigame_decls.hpp"
typedef ScreenCamera EffectCamera;
typedef CameraVector EffectCameras;
typedef EffectUser EffectFilter;
typedef ScreenBitmap EffectBitmap;
#include "game/fullscreen_effect_classes.hpp"

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
float moveAlpha_906 __attribute__((aligned(8))) = 0.95f;  // strength of the edge blur
int doMoveAlpha_909 = 0;            // whether the camera moved

class CPrismEdgedBlurFullscreenEffectPS2 : public CPrismEdgedBlurFullscreenEffect {
public:
    CPrismEdgedBlurFullscreenEffectPS2();
    virtual ~CPrismEdgedBlurFullscreenEffectPS2();
    virtual void PreRender();
    virtual void PostRender();
    virtual void Display();
    virtual void Clear();
    void Display(float u0, float v0, float u1, float v1, float width, float height, float x, float y);

    ScreenCamera* m_camera;  // 56: that it draws for now
};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80287C78[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80287CA4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80287CC0[] = "Filename not saved in release builds.";

// The texts of the constructor and the destructor. They stand here because both were probably inline functions of the class.
extern const char lbl_80287CE8[] = "Post: Prismedgedblur created\n";
extern const char lbl_80287D08[] = "Post: Prismedgedblur destroyed\n";
}

// 0x801F1A6C (1436 bytes)
void CPrismEdgedBlurFullscreenEffectPS2::Display() {
    if (!IsActive() && m_cameras.empty())
        return;
    ScreenBitmap* target = getRenderTarget();
    beginMaterials();
    updateFog();
    DRAW_SetMode__FUi(0x05555333);
    if (FrameStore_Capture__FPviiiii(ScreenCopies::Get(), 1, 0, 0, 1, 0)) {
        beginMaterials();
        GXSetNumTevStages(1);
        GXLoadTexObj(ScreenCopies::Get()->Screen(), 0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevOp(0, 0);
        ENG_SetAlphaBlendEnable__Fi(1);
        GXSetZMode(1, 7, 1);
        GXSetBlendMode(1, 1, 0, 3);
        GXSetCullMode(0);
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
                    m_camera = *item;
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
            m_camera = screenEffects->camera;
            u0 = v0 = 0.0f;
            u1 = v1 = 1.0f;
            Display(u0, v0, u1, v1, width, height, 0.0f, 0.0f);
        }
        GXSetZMode(1, 3, 1);
        GXSetBlendMode(1, 4, 5, 0);
        ENG_SetAlphaBlendEnable__Fi(0);
        beginMaterials();
    }
}

struct BlurColor {
    unsigned char r, g, b, a;
    BlurColor(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) : r(r_), g(g_), b(b_), a(a_) {}
};
void DrawScreen(BlurColor, float x, float y, float z, float width, float height, float u0, float v0, float u1, float v1) __asm__("DRAW_SpriteUV__Ffffffffff5color");

// 0x801F2008 (1080 bytes)
void CPrismEdgedBlurFullscreenEffectPS2::Display(float u0, float v0, float u1, float v1, float width, float height, float x, float y) {
    unsigned char red = static_cast<unsigned char>(m_red * 255.0f);
    unsigned char green = static_cast<unsigned char>(m_green * 255.0f);
    unsigned char blue = static_cast<unsigned char>(m_blue * 255.0f);
    float strength = 1.0f;
    float drawnWidth = width;
    float drawnHeight = height;
    int steps = 16;
    float inset = 0.1f;
    float left = u0;
    float top = v0;
    float right = u1;
    float bottom = v1;
    float lastWidth = drawnWidth * 0.6f;
    float lastHeight = drawnHeight * 0.6f;
    ScreenCamera* camera = m_camera;
    if (camera) {
        static AiVec3 lastPosition;
        static AiVec3 lastRotation;
        AiVec3 position = camera->position;
        AiVec3 rotation;
        GetRotations__6CActorCFP7radian3(camera, &rotation);
        AiVec3 moved;
        moved = position - lastPosition;
        if (x_sqrt__Ff(moved.SquaredLength()) > 0.25f) {
            doMoveAlpha_909 = 1;
            if (moveAlpha_906 > 0.1f)
                moveAlpha_906 -= 0.026666667f;
            lastPosition = position;
            lastRotation = rotation;
        } else if (doMoveAlpha_909 == 1) {
            if (moveAlpha_906 < 0.95f) {
                moveAlpha_906 += 0.006666667f;
            } else {
                moveAlpha_906 = 0.95f;
                doMoveAlpha_909 = 0;
            }
        }
    } else {
        doMoveAlpha_909 = 0;
    }
    float stepWidth = (lastWidth - width) / steps;
    float stepHeight = (lastHeight - height) / steps;
    float stepU = (u1 - u0) * inset / steps;
    float stepV = (v1 - v0) * inset / steps;
    for (int i = 0; i < steps; ++i) {
        if (i > 0) {
            if (doMoveAlpha_909 == 1)
                strength = moveAlpha_906;
            else if (i < steps - 1)
                strength = 0.7f;
            else
                strength = 0.95f;
        } else {
            strength = 1.0f;
        }
        DrawScreen(BlurColor(red, green, blue, static_cast<unsigned char>(strength * 255.0f)), x + width * 0.5f - drawnWidth * 0.5f, y + height * 0.5f - drawnHeight * 0.5f, 1.0f, drawnWidth, drawnHeight,
            left, top, right, bottom);
        drawnWidth += stepWidth;
        drawnHeight += stepHeight;
        left += stepU;
        right -= stepU;
        top += stepV;
        bottom -= stepV;
    }
}

// 0x801F2440 (40 bytes)
CPrismEdgedBlurFullscreenEffect* CPrismEdgedBlurFullscreenEffect::Alloc() { return new CPrismEdgedBlurFullscreenEffectPS2; }

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_80287D70[] = "Blocking on an async load for CRC=%x.\n";

// 0x801F2468 (120 bytes)
CPrismEdgedBlurFullscreenEffectPS2::CPrismEdgedBlurFullscreenEffectPS2() : m_camera(0) {
    x_printf__FPCce(lbl_80287CE8);
    m_target = getRenderTarget();
    FrameStore_AddUser__FPv(ScreenCopies::Get());
}

// 0x801F24E0 (112 bytes)
CPrismEdgedBlurFullscreenEffectPS2::~CPrismEdgedBlurFullscreenEffectPS2() {
    FrameStore_Release__FPv(ScreenCopies::Get());
    x_printf__FPCce(lbl_80287D08);
}

// 0x801F2550 (32 bytes)
void CPrismEdgedBlurFullscreenEffectPS2::PreRender() {
    if (!IsActive())
        return;
    ++m_users;
}

// 0x801F2570 (40 bytes)
void CPrismEdgedBlurFullscreenEffectPS2::PostRender() {
    if (!IsActive())
        return;
    if (m_users <= 0)
        return;
    --m_users;
}

// 0x801F2598 (4 bytes)
void CPrismEdgedBlurFullscreenEffectPS2::Clear() {}
