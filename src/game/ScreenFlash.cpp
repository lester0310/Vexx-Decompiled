// Screen flash, 0x800EC998 - 0x800ECF78.
// INFERRED: the file name, from the class.
#pragma implementation "screen_flash.hpp"
#include "game/screen_flash.hpp"
#include "game/camera_class.hpp"
#include "game/color.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80269BB8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80269BE4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80269C00[] = "Filename not saved in release builds.";
}

class CAnimTimer;
class CMaterialManagerFields {
public:
    char unknown0[12496];
    int m_plainMaterial;     // 12496. INFERRED: the name
    char unknown12500[120];
};
// The order of the virtual functions is from the method table (0x802A9C80)
class CMaterialManager : public CMaterialManagerFields {
public:
    virtual ~CMaterialManager();  // 1
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void ActivateMaterial(int material, int stage, float time, const CAnimTimer* timer);  // 10
};

extern "C" {
extern CMaterialManager* _g_pMaterialManager;
void DRAW_SetMode__FUi(int mode);
void DRAW_Rectangle__Ffffff5color5color5color5color(color, color, color, color, float left, float top, float depth, float width, float height);
void ENG_GetResolution__FRiRi(int& width, int& height);
}

static inline float DistanceSquared(const vector3& a, const vector3& b) {
    vector3 away(a.x - b.x, a.y - b.y, a.z - b.z);
    return away.LengthSquared();
}

// 0x800EC998
void CScreenFlash::Update(float time) {
    if (m_phase) {
        m_elapsedTime += time;
        switch (m_phase) {
        case kFadesIn:
            if (m_elapsedTime >= m_inTime) {
                m_phase = kHolds;
                m_intensity = m_strength;
            } else m_intensity = m_strength * (m_elapsedTime / m_inTime);
            break;
        case kHolds:
            if (m_elapsedTime >= m_outStart) m_phase = kFadesOut;
            break;
        case kFadesOut:
        default:
            if (m_elapsedTime >= m_totalTime) {
                m_phase = kDone;
                m_intensity = 0.0f;
                End();
            } else m_intensity = m_strength * ((m_outTime - (m_elapsedTime - m_outStart)) / m_outTime);
            break;
        }
        m_level->m_opacity = 1.0f - m_intensity;
    }
}

// 0x800ECABC
void CScreenFlash::Render() {
    CCamera* camera = m_level->m_renderCamera;
    if ((camera || !m_camera) && m_phase && (!m_camera || camera == m_camera)) {
        float level = m_intensity;
        if (m_distance > 0.0f) {
            float range = m_distance * m_distance;
            const vector3& from = camera->m_position;
            const vector3& to = m_position;
            float distance = DistanceSquared(to, from);
            if (!(distance <= range)) return;
            level *= (range - distance) / range;
        }
        int left, top, right, bottom;
        if (camera) {
            camera->View()->GetViewport(left, top, right, bottom);
        } else {
            int width, height;
            ENG_GetResolution__FRiRi(width, height);
            left = 0;
            right = width;
            top = 0;
            bottom = height;
        }
        float width = right - left;
        float height = bottom - top;
        color shown(m_red * 255.0f, m_green * 255.0f, m_blue * 255.0f, level * 255.0f);
        float depth = 0.0f;
        _g_pMaterialManager->ActivateMaterial(_g_pMaterialManager->m_plainMaterial, 0, depth, 0);
        DRAW_SetMode__FUi(0x05553533);
        DRAW_Rectangle__Ffffff5color5color5color5color(shown, shown, shown, shown, left, top, depth, width, height);
        DRAW_SetMode__FUi(0x05335335);
    }
}

extern "C" {
// String of the inline functions that wait for a resource.
extern const char lbl_80269C44[] = "Blocking on an async load for CRC=%x.\n";
// Constants that no function here reads: they belong to functions that the original linker removed.
extern const float lbl_80269C6C[] = {1.0f, 0.2f, 0.075f, 0.0f};
}

// 0x800ECDD8
CScreenFlash::CScreenFlash(float red, float green, float blue, float strength, float holdTime, float inTime, float outTime, float radius,
                           const CCamera* camera) {
    Initialize(red, green, blue, strength, holdTime, inTime, outTime, radius);
    m_camera = camera;
}

// 0x800ECEA4
CScreenFlash::~CScreenFlash() {}

// 0x800ECED4
void CScreenFlash::Initialize(float red, float green, float blue, float strength, float holdTime, float inTime, float outTime, float radius) {
    m_red = red;
    m_green = green;
    m_blue = blue;
    m_strength = strength;
    m_inTime = inTime;
    m_holdTime = holdTime;
    m_outTime = outTime;
    m_totalTime = inTime + holdTime + outTime;
    m_outStart = inTime + holdTime;
    m_distance = radius;
    m_elapsedTime = 0.0f;
    if (inTime == 0.0f) {
        m_phase = kHolds;
        m_intensity = strength;
    } else {
        m_phase = kFadesIn;
        m_intensity = 0.0f;
    }
    SetRenderOrder(118);
    m_camera = 0;
    AddPublicSetting(static_cast<PublicSettingType>(0x80000));
}

// No code of the game reads these
extern "C" {
extern const float lbl_80269C80 = 0.0f;
extern const float lbl_80269C84 = 0.0f;
}
