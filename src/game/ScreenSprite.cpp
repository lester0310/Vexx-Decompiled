// Vexx (GJXP51) - CScreenSprite: a picture at a place of the screen
// INFERRED: the file name, from the class.
// Range: 0x8012F758 - 0x8013031C (3012 bytes, 15 functions). Built with -mps-float.
#pragma implementation "screen_sprite.hpp"
#include "game/camera.hpp"
#include "game/render_counter.hpp"
#include "game/screen_sprite.hpp"

extern CRenderCounter QuagmireDrawCounter__13GameProfiling;

struct Color : CScreenSprite::CColor {};

struct SpriteGame {
    CLevel* m_level;
    char unknown4[136];
    float m_time;  // 140

    int ScreenWidth() __asm__("safe_cgame_screen_width");
    int ScreenHeight() __asm__("safe_cgame_screen_height");
    void GetDataFileName(const char* name, char* path) const __asm__("GetDataFileName__5CGameCFPCcPc");
};
class CMaterialManager {
public:
    int LoadImageFile(const char* path, int* width, int* height) __asm__("LoadImageFile__16CMaterialManagerFPCcPiPi");
    void DeleteMaterial(int material) __asm__("safe_delete_material");

    char unknown0[12620];
    // 12620: the method table
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void ActivateMaterial(int material, float time, int, int);
};

extern "C" {
extern SpriteGame* _g_Game;
extern CMaterialManager* _g_pMaterialManager;
void Fatal__FPCce(const char*, ...);
unsigned int DRAW_SetMode__FUi(unsigned int);
void VRAM_SetWrapMode__Fii(int, int);  // 0: clamp, 1: repeat
const CCameraView* ENG_GetActiveView__Fv();
int CameraCount__6CLevelCFv(const CLevel*);
CCamera* Camera__6CLevelCFi(const CLevel*, int);
void DRAW_SpriteUV__Ffffffffff5color(CScreenSprite::CColor color, float x, float y, float z, float width, float height, float left, float top, float right, float bottom);
}

// 0x8012F758 (300 bytes)
void CScreenSprite::ComputeHotPointOffset(HotPoint point, vector2* offset) {
    switch (point) {
    case kTopLeft:
        offset->Set(0.0f, 0.0f);
        break;
    case kTop:
        offset->Set(-0.5f, 0.0f);
        break;
    case kTopRight:
        offset->Set(-1.0f, 0.0f);
        break;
    case kLeft:
        offset->Set(0.0f, -0.5f);
        break;
    case kCentre:
        offset->Set(-0.5f, -0.5f);
        break;
    case kRight:
        offset->Set(-1.0f, -0.5f);
        break;
    case kBottomLeft:
        offset->Set(0.0f, -1.0f);
        break;
    case kBottom:
        offset->Set(-0.5f, -1.0f);
        break;
    case kBottomRight:
        offset->Set(-1.0f, -1.0f);
        break;
    default:
        Fatal__FPCce("CScreenSprite::ComputePosition... hotPoint == '%d'???", point);
        break;
    }
}

// 0x8012F884 (1760 bytes)
// Draws one texture as a rectangle, in the active view, in that of the camera or on the whole screen.
void CScreenSprite::Draw(HotPoint point, float x, float y, int index, float alpha, float scaleX, float scaleY, int usesActiveView) {
    if (index == -1) return;
    int top = 0, left = 0, right = 0, bottom = 0;
    CCamera* camera = 0;
    int width, height;
    CCameraView screen;
    CCameraView saved;
    if (_g_Game->m_level != 0) camera = _g_Game->m_level->m_renderCamera;
    saved = *ENG_GetActiveView__Fv();
    if (usesActiveView) {
        saved = *ENG_GetActiveView__Fv();
        saved.GetViewport(left, top, right, bottom);
        width = right - left;
        height = bottom - top;
    } else if (camera == 0) {
        saved = *ENG_GetActiveView__Fv();
        width = _g_Game->ScreenWidth();
        height = _g_Game->ScreenHeight();
        screen = saved;
        screen.SetViewport(0, 0, width, height);
        screen.Activate();
    } else if (m_isInCamera) {
        saved = *_g_Game->m_level->m_renderCamera->View();
        saved.GetViewport(left, top, right, bottom);
        width = right - left;
        height = bottom - top;
    } else {
        // Only once in a frame: with the last camera.
        CLevel* level = _g_Game->m_level;
        CCamera* last = Camera__6CLevelCFi(level, CameraCount__6CLevelCFv(level) - 1);
        if (_g_Game->m_level->m_renderCamera != last) return;
        width = _g_Game->ScreenWidth();
        height = _g_Game->ScreenHeight();
        screen = saved;
        screen.SetViewport(0, 0, width, height);
        screen.Activate();
    }
    x *= (float)width;
    y *= (float)height;
    x += (float)left;
    y += (float)top;
    float drawnWidth = (float)m_textures[index].Width() * scaleX;
    float drawnHeight = (float)m_textures[index].Height() * scaleY;
    vector2 offset;
    ComputeHotPointOffset(point, &offset);
    x += offset.x * drawnWidth;
    y += offset.y * drawnHeight;
    QuagmireDrawCounter__13GameProfiling += 2;
    _g_pMaterialManager->ActivateMaterial(m_textures[index].m_material, _g_Game->m_time, 0, 0);
    DRAW_SetMode__FUi(usesActiveView ? 0x05353333 : 0x05553333);
    if (m_isClamped) {
        VRAM_SetWrapMode__Fii(0, 0);
    } else {
        VRAM_SetWrapMode__Fii(1, 1);
    }
    m_color.a = (unsigned char)(alpha * 255.0f);
    DRAW_SpriteUV__Ffffffffff5color(m_color, x, y, -1.0f, drawnWidth, drawnHeight, m_left, m_top, m_right, m_bottom);
    DRAW_SetMode__FUi(0x05335335);
    VRAM_SetWrapMode__Fii(1, 1);
    saved.Activate();
}

extern "C" const char lbl_802702C8[] = "Blocking on an async load for CRC=%x.\n";

// 0x8012FF64 (116 bytes)
CScreenSprite::CScreenSprite(int count) {
    CTexture texture;
    const CTexture& none = texture;
    Initialize();
    texture.m_material = -1;
    m_textures.resize(count, none);
}

// 0x8012FFD8 (212 bytes)
CScreenSprite::~CScreenSprite() {
    for (unsigned int i = 0; i < (unsigned int)m_textures.size(); i++) {
        int material = m_textures[i].m_material;
        if (material != -1) _g_pMaterialManager->DeleteMaterial(material);
    }
    m_textures.clear();
    Initialize();
}

// INFERRED: the name. Two members are set by reference in retail: that changes the order of the stores.
template <class T>
static inline void Assign(T& member, const T& value) {
    member = value;
}

// Initialize reads its 0 like a variable: it is declared without `const` here and defined after it.
extern float zero __asm__("lbl_802702F0");
extern const float one __asm__("lbl_802702F4");

// 0x801300AC (108 bytes)
void CScreenSprite::Initialize() {
    Assign(m_index, -1);
    Assign(m_alignment, static_cast<int>(kTopLeft));
    m_position.x = m_position.y = zero;
    m_scale.x = one;
    m_scale.y = one;
    m_isVisible = 1;
    m_left = m_top = zero;
    m_right = one;
    m_bottom = one;
    m_alpha = one;
    m_isInCamera = 1;
    m_color.Fill(-1);
    m_isClamped = 1;
}

extern "C" {
extern const float lbl_802702F0 = 0.0f;
extern const float lbl_802702F4 = 1.0f;
}

// 0x80130118 (4 bytes)
void CScreenSprite::Update(float time) {}

// 0x8013011C (76 bytes)
void CScreenSprite::Render() {
    if (m_isVisible) Draw(static_cast<HotPoint>(m_alignment), m_position.x, m_position.y, m_index, m_alpha, m_scale.x, m_scale.y, 0);
}

// 0x80130168 (188 bytes)
// Replaces one texture. Returns 1 if the new one is loaded.
int CScreenSprite::Load(int index, const char* fileName) {
    int isLoaded = 0;
    if (index >= 0 && (unsigned int)index < (unsigned int)m_textures.size()) {
        char path[260];
        _g_Game->GetDataFileName(fileName, path);
        CTexture& texture = m_textures[index];
        int material = _g_pMaterialManager->LoadImageFile(path, &texture.m_sides[0].m_pixels, &texture.m_sides[1].m_pixels);
        if (texture.m_material != -1) _g_pMaterialManager->DeleteMaterial(texture.m_material);
        texture.m_material = material;
        isLoaded = material != -1;
    }
    return isLoaded;
}

// 0x80130224 (64 bytes)
void CScreenSprite::DrawTexture(float alpha) { Draw(static_cast<HotPoint>(m_alignment), m_position.x, m_position.y, m_index, alpha, m_scale.x, m_scale.y, 0); }

// 0x80130264 (12 bytes)
void CScreenSprite::SetPosition(float x, float y) { m_position.Set(x, y); }

// 0x80130270 (12 bytes)
void CScreenSprite::SetScale(float x, float y) { m_scale.Set(x, y); }

// 0x8013027C (120 bytes)
void CScreenSprite::SetRectangle(float left, float top, float right, float bottom) {
    SetPosition(left, top);
    SetScale(right, bottom);
}

// 0x801302F4 (20 bytes)
void CScreenSprite::SetUV(float left, float top, float right, float bottom) {
    m_left = left;
    m_top = top;
    m_right = right;
    m_bottom = bottom;
}

// 0x80130308 (8 bytes)
void CScreenSprite::SetAlpha(float alpha) { m_alpha = alpha; }

// 0x80130310 (12 bytes)
void CScreenSprite::SetColor(Color color) { m_color = color; }

// Strings of the inline functions in x_debug.hpp, emitted by this file
extern "C" {
extern const char lbl_802702F8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80270324[] = "OS HALTED in DebugHalt()\n";
}
