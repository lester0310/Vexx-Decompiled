// Camera actor, 0x800DCD78 - 0x800DDBA4.
// INFERRED: the file name, from the class.
// INFERRED: the member names. The class and most function names come from the PS2 build.
#pragma implementation "swoosh_particles_types.hpp"
#pragma implementation "camera_class.hpp"
#include "game/camera_math.hpp"

extern "C" {
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
}
inline float x_abs(float a) { return a < 0.0f ? (float)-a : a; }
inline void Identity(matrix4& m) {
    m.M[0][1] = m.M[0][2] = m.M[0][3] = m.M[1][0] = m.M[1][2] = m.M[1][3] = m.M[2][0] = m.M[2][1] = m.M[2][3] = m.M[3][0] = m.M[3][1] = m.M[3][2] = 0.0f;
    m.M[0][0] = m.M[1][1] = m.M[2][2] = m.M[3][3] = 1.0f;
}
inline void SetTranslation(matrix4& m, float x, float y, float z) { m.M[3][3] = 1.0f; m.M[3][0] = x; m.M[3][1] = y; m.M[3][2] = z; }
inline void SetupEulerRotate(matrix4& m, const radian3& angles) {
    float sx, cx, sy, cy, sz, cz;
    x_sincos__FfRfRf(angles.x, sx, cx);
    x_sincos__FfRfRf(angles.y, sy, cy);
    x_sincos__FfRfRf(angles.z, sz, cz);
    float sxsz = sx * sz;
    float sxcz = sx * cz;
    m.M[0][0] = cy * cz + sy * sxsz;
    m.M[0][1] = cx * sz;
    m.M[0][2] = cy * sxsz - sy * cz;
    m.M[1][0] = sy * sxcz - sz * cy;
    m.M[1][1] = cx * cz;
    m.M[1][2] = sy * sz + sxcz * cy;
    m.M[2][0] = cx * sy;
    m.M[2][1] = -sx;
    m.M[2][2] = cx * cy;
    m.M[0][3] = m.M[1][3] = m.M[2][3] = 0.0f;
}
// Inverse of a matrix with rotation, scale and translation.
inline bool InvertSRT(matrix4& m) {
    matrix4 Src(m);
    float Determinant;
    float c1 = m.M[1][1] * m.M[2][2] - m.M[1][2] * m.M[2][1];
    float c0 = m.M[1][0] * m.M[2][2] - m.M[1][2] * m.M[2][0];
    float c2 = m.M[1][0] * m.M[2][1] - m.M[1][1] * m.M[2][0];
    Determinant = m.M[0][0] * c1 - m.M[0][1] * c0 + m.M[0][2] * c2;
    if (x_abs(Determinant) < 0.0001f)
        return false;
    Determinant = 1.0f / Determinant;
    m.M[0][0] = Determinant * c1;
    m.M[0][1] = -Determinant * (Src.M[0][1] * Src.M[2][2] - Src.M[0][2] * Src.M[2][1]);
    m.M[0][2] = Determinant * (Src.M[0][1] * Src.M[1][2] - Src.M[0][2] * Src.M[1][1]);
    m.M[0][3] = 0.0f;
    m.M[1][0] = -Determinant * c0;
    m.M[1][1] = Determinant * (Src.M[0][0] * Src.M[2][2] - Src.M[0][2] * Src.M[2][0]);
    m.M[1][2] = -Determinant * (Src.M[0][0] * Src.M[1][2] - Src.M[0][2] * Src.M[1][0]);
    m.M[1][3] = 0.0f;
    m.M[2][0] = Determinant * c2;
    m.M[2][1] = -Determinant * (Src.M[0][0] * Src.M[2][1] - Src.M[0][1] * Src.M[2][0]);
    m.M[2][2] = Determinant * (Src.M[0][0] * Src.M[1][1] - Src.M[0][1] * Src.M[1][0]);
    m.M[2][3] = 0.0f;
    m.M[3][0] = -(Src.M[3][0] * m.M[0][0] + Src.M[3][1] * m.M[1][0] + Src.M[3][2] * m.M[2][0]);
    m.M[3][1] = -(Src.M[3][0] * m.M[0][1] + Src.M[3][1] * m.M[1][1] + Src.M[3][2] * m.M[2][1]);
    m.M[3][2] = -(Src.M[3][0] * m.M[0][2] + Src.M[3][1] * m.M[1][2] + Src.M[3][2] * m.M[2][2]);
    m.M[3][3] = 1.0f;
    return true;
}
extern "C" void __ml__FRC7matrix4RC7matrix4(matrix4* result, const matrix4* a, const matrix4* b);
inline matrix4& operator*=(matrix4& m, const matrix4& other) {
    matrix4 product;
    __ml__FRC7matrix4RC7matrix4(&product, &m, &other);
    m = product;
    return m;
}
inline void Zero(vector3& v) { v.x = v.y = v.z = 0.0f; }
inline vector3 operator*(const matrix4& m, const vector3& v) {
    return vector3(m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z + m.M[3][0],
                   m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z + m.M[3][1],
                   m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z + m.M[3][2]);
}

struct CameraSettings { float value0; };
struct CGame {
    char field0[156];
    CameraSettings* settings;               // 156
    char fieldA0[20];
    float fieldOfView;                      // 180: degrees
};
extern "C" {
void SetZLimits__4viewff(CCameraView*, float nearZ, float farZ);
void SetXFOV__4viewf(CCameraView*, float angle);
void GetMatrix__C4viewP7matrix4(const CCameraView*, matrix4*);
void GetV2WMatrix__4viewFR7matrix4(CCameraView*, matrix4&);
void SetPosition__4viewQ24view6systemRC7vector3(CCameraView*, int system, const vector3&);
void HorizLookAt__4viewFQ24view6systemRC7vector3(CCameraView*, int system, const vector3&);
extern CGame* _g_Game;
extern const vector3 m_ZAxis__6CActor;

}

// Strings of the inline functions in x_debug.hpp.
extern "C" const char lbl_80268684[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern "C" const char lbl_802686B0[] = "OS HALTED in DebugHalt()\n";
extern "C" const char lbl_802686CC[] = "Filename not saved in release builds.";

// 0x800DCD78 (356 bytes): Initialize__7CCameraFv
void CCamera::Initialize() {
    SetZLimits__4viewff(&m_view, 0.1f, 2000.0f);
    SetXFOV__4viewf(&m_view, _g_Game->fieldOfView * 0.017453292f);
    Zero(m_shake);
    m_kinds |= 0x1000;
    m_farDistance = _g_Game->settings->value0;
    m_portalPosition.Set(0.0f, 0.0f, 0.0f);
    m_forward.Set(1.0f, 0.0f, 0.0f);
    Identity(m_viewToWorld);
    Identity(m_worldToView);
    m_renderKind = 0;
    unknown115 = 1;
    AddPublicSetting(PublicSettingType(0x80000));
}

// 0x800DCEDC (1476 bytes): RecomputeMatrices__7CCameraCFPC7matrix4
void CCamera::RecomputeMatrices(const matrix4* parent) const {
    matrix4 matrix;
    {
        radian3 angles = m_rotation.Angles();
        SetupEulerRotate(matrix, angles);
        const vector3& position = m_position;
        SetTranslation(matrix, position.x, position.y, position.z);
        if (parent == 0)
            m_objectToWorld = matrix;
        else {
            m_objectToWorld = *parent;
            m_objectToWorld *= matrix;
        }
    }
    m_worldToObject = m_objectToWorld;
    InvertSRT(m_worldToObject);
    SetPosition__4viewQ24view6systemRC7vector3(const_cast<CCameraView*>(&m_view), 0, m_position);
    m_matrixParts = 15;
    m_oldParts = 0;
}

// 0x800DD4A0 (1064 bytes): HandleLevelPreRender__7CCameraFv
void CCamera::HandleLevelPreRender() {
    GetMatrix__C4viewP7matrix4(&m_view, &m_viewToWorld);
    m_worldToView = m_viewToWorld;
    InvertSRT(m_worldToView);
    m_forward = m_viewToWorld * m_ZAxis__6CActor;
    Normalize(m_forward);
}

// String of the inline functions that wait for a resource.
extern "C" const char lbl_80268728[] = "Blocking on an async load for CRC=%x.\n";
// Not read by any code. INFERRED: it belongs to a function that the original linker removed.
extern "C" const float lbl_80268750[] = {0.0f};

extern "C" const CActor::dynamic_cast_info_type m_dynamic_cast_info__6CActor;
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CActor::dynamic_cast_info_type CCamera::m_dynamic_cast_info __attribute__((aligned(8))) = {&m_dynamic_cast_info__6CActor};

const CActor::dynamic_cast_info_type* CCamera::dynamic_cast_info() const { return &m_dynamic_cast_info; }
void CCamera::ActorCrossedPortal(CActor*, CPortal*, CActor*) {}

// 0x800DD8D8 (76 bytes): __ct__7CCameraFv
CCamera::CCamera() { Initialize(); }

// 0x800DD924 (76 bytes): __ct__7CCameraFPCcPCcPCc
CCamera::CCamera(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) { Initialize(); }

// 0x800DD970 (80 bytes): __dt__7CCameraFv
CCamera::~CCamera() {}

// 0x800DD9C0 (132 bytes): SetLookAtPoint__7CCameraFRC7vector3RC7vector3
void CCamera::SetLookAtPoint(const vector3& position, const vector3& target) {
    SetPosition(position);
    SetPosition__4viewQ24view6systemRC7vector3(&m_view, 0, position);
    SetLookAtPoint(target + m_shake);
}

// 0x800DDA44 (104 bytes)
void CCamera::SetLookAtPoint(const vector3& target) {
    HorizLookAt__4viewFQ24view6systemRC7vector3(&m_view, 0, target + m_shake);
}

// 0x800DDAAC (152 bytes): AddCameraShake__7CCameraFff
void CCamera::AddCameraShake(float x, float y) {
    m_shake += WorldDirection(vector3(x, y, 0.0f));
    SetPosition__4viewQ24view6systemRC7vector3(&m_view, 0, m_position);
}

// 0x800DDB44 (28 bytes). Ends the shake.
void CCamera::HandleLevelPostRender() { Zero(m_shake); }

// 0x800DDB60 (36 bytes)
void CCamera::GetViewToWorldMatrix(matrix4& matrix) const { GetV2WMatrix__4viewFR7matrix4(const_cast<CCameraView*>(&m_view), matrix); }

// 0x800DDB84 (32 bytes)
void CCamera::Update(float time) { CActor::Update(time); }

// Not read by any code. INFERRED: they belong to functions that the original linker removed.
extern "C" const float lbl_8026875C[] = {0.0f, 1e8f};
