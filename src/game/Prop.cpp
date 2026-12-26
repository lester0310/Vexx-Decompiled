// Prop, 0x800E80A4 - 0x800E8A5C.
// INFERRED: the file name, from the class.
#pragma implementation "prop.hpp"
#include "game/prop.hpp"

extern "C" void x_sincos__FfRfRf(float, float&, float&);

// INFERRED: the names of the functions for a matrix
inline void Identity(matrix4& matrix) {
    matrix.M[0][1] = matrix.M[0][2] = matrix.M[0][3] = matrix.M[1][0] = matrix.M[1][2] = matrix.M[1][3] = matrix.M[2][0] = matrix.M[2][1] = matrix.M[2][3] = matrix.M[3][0] = matrix.M[3][1] = matrix.M[3][2] = 0.0f;
    matrix.M[0][0] = matrix.M[1][1] = matrix.M[2][2] = matrix.M[3][3] = 1.0f;
}
inline void Scale(matrix4& matrix, const vector3& v) {
    matrix.M[0][0] *= v.x; matrix.M[0][1] *= v.x; matrix.M[0][2] *= v.x; matrix.M[0][3] *= v.x;
    matrix.M[1][0] *= v.y; matrix.M[1][1] *= v.y; matrix.M[1][2] *= v.y; matrix.M[1][3] *= v.y;
    matrix.M[2][0] *= v.z; matrix.M[2][1] *= v.z; matrix.M[2][2] *= v.z; matrix.M[2][3] *= v.z;
}
inline void SetEulerRotation(matrix4& matrix, const vector3& angles) {
    float sx, cx, sy, cy, sz, cz;
    x_sincos__FfRfRf(angles.x, sx, cx);
    x_sincos__FfRfRf(angles.y, sy, cy);
    x_sincos__FfRfRf(angles.z, sz, cz);
    Identity(matrix);
    float sxsz = sx * sz;
    float sxcz = sx * cz;
    matrix.M[0][0] = cy * cz + sy * sxsz;
    matrix.M[0][1] = cx * sz;
    matrix.M[0][2] = cy * sxsz - sy * cz;
    matrix.M[1][0] = sy * sxcz - sz * cy;
    matrix.M[1][1] = cx * cz;
    matrix.M[1][2] = sy * sz + sxcz * cy;
    matrix.M[2][0] = cx * sy;
    matrix.M[2][1] = -sx;
    matrix.M[2][2] = cx * cy;
}
inline void SetTranslation(matrix4& matrix, const vector3& v) { matrix.M[3][0] = v.x; matrix.M[3][1] = v.y; matrix.M[3][2] = v.z; }

struct GameDetail { char unknown0[44]; float m_nearDistance, m_farDistance; };
struct Game { char unknown0[156]; GameDetail* m_detail; char unknown160[28]; float m_alpha; };
// INFERRED: the names
inline void Clear(CProp::CTotalCount& count) { count.m_count = 0; count.m_highest = 0; }
inline void Increment(CProp::CTotalCount& count) { if (++count.m_count > count.m_highest) count.m_highest = count.m_count; }
inline void Decrement(CProp::CTotalCount& count) { --count.m_count; }

extern "C" {
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80269264[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80269290[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802692AC[] = "Filename not saved in release builds.";
extern const char lbl_802692D4[] = "";

const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
void ENG_SetGlobalAlpha__Ff(float);
extern Game* _g_Game;
void __ml__FRC7matrix4RC7matrix4(matrix4*, const matrix4*);
int AddProp__16CRenderOptimizerFR5CPropRPCv(CPropTree*, CProp*, int*);
void RemoveProp__16CRenderOptimizerFR5CPropRPCv(CPropTree*, CProp*, int*);
}
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CActor::dynamic_cast_info_type CProp::m_dynamic_cast_info __attribute__((aligned(8))) = {0};  // it names no base class
// CProp::m_TotalCount. As a static member without a constructor it would become a common symbol, and retail has no constructor for it.
extern "C" CProp::CTotalCount m_TotalCount__5CProp;
CProp::CTotalCount m_TotalCount__5CProp;

inline const float& largest(const float& a, const float& b, const float& c) { return max__H1Zf_5x_stdRCX01T1_RCX01(max__H1Zf_5x_stdRCX01T1_RCX01(a, b), c); }

CProp::CProp(const CActorTypeInfo* typeInfo) {
    const GameDetail* detail = _g_Game->m_detail;
    m_typeInfo = typeInfo;
    m_nearDistance = detail->m_nearDistance * detail->m_nearDistance;
    m_farDistance = detail->m_farDistance * detail->m_farDistance;
    Identity(m_world);
    m_flags = 0;
    m_placement = 0;
    vector3 scale = m_typeInfo->m_scale;
    float size = largest(scale.x, scale.y, scale.z);
    m_radius = m_typeInfo->m_radius * size;
    if (m_typeInfo) m_typeInfo->AddReference();
    Increment(m_TotalCount__5CProp);
}

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
void CProp::RenderProp(float distance) const {
    matrix4 unused;
    vector3 unusedScale;
    if (distance <= m_nearDistance) {
        if (m_typeInfo->m_mesh) m_typeInfo->m_mesh->Render(m_world, 0.0f);
        return;
    }
    float visible = 1.0f - (distance - m_nearDistance) / (m_farDistance - m_nearDistance);
    Game* game = _g_Game;
    float saved = game->m_alpha;
    if (visible >= 1.0f / 256.0f) {
        float alpha = visible * saved;
        game->m_alpha = alpha;
        ENG_SetGlobalAlpha__Ff(alpha);
        if (m_typeInfo->m_mesh) m_typeInfo->m_mesh->Render(m_world, 0.0f);
        game->m_alpha = saved;
        ENG_SetGlobalAlpha__Ff(saved);
    }
}

const CProperty CProp::m_MemberProperties[] = {
    {"p_nd", 13, 0xC, 0},
    {"p_md", 13, 0x10, 0},
    {"p_fl", 5, 0x1C, 0},
    {0, 0, 0, 0},
};

int CProp::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        found = 1;
        if (parser == "p_nd") {
            if (m_nearDistance == 0.0f) m_nearDistance = _g_Game->m_detail->m_nearDistance;
            if (m_nearDistance < 0.0f) m_nearDistance = 1e28f;
            m_nearDistance *= m_nearDistance;
        } else if (parser == "p_md") {
            if (m_farDistance == 0.0f) m_farDistance = _g_Game->m_detail->m_farDistance;
            if (m_farDistance < 0.0f) m_farDistance = 1e28f;
            m_farDistance *= m_farDistance;
        }
        m_farDistance = max__H1Zf_5x_stdRCX01T1_RCX01(m_farDistance, m_nearDistance);
    } else if (parser == "Pos") {
        vector3 position;
        found = 1;
        if (parser.Get("Pos", &position)) SetTranslation(m_world, position);
    } else if (parser == "Rot") {
        matrix4& world = m_world;
        vector3 rotation;
        found = 1;
        parser.Get("Rot", &rotation);
        vector3 radians(rotation.x * 0.017453292f, rotation.y * 0.017453292f, rotation.z * 0.017453292f);
        matrix4 matrix;
        SetEulerRotation(matrix, radians);
        __ml__FRC7matrix4RC7matrix4(&world, &matrix);
    } else if (parser == "Scale") {
        vector3 scale;
        found = 1;
        if (parser.Get("Scale", &scale)) {
            Scale(m_world, scale);
            m_radius *= largest(scale.x, scale.y, scale.z);
        }
    }
    return found;
}

static void __sinit_Prop_cpp(int initialize, int priority) {
    if (priority == 65535 && initialize) Clear(m_TotalCount__5CProp);
}

const CActor::dynamic_cast_info_type* CProp::dynamic_cast_info() const { return &m_dynamic_cast_info; }

CProp::~CProp() {
    RemoveActorTypeInfo();
    Decrement(m_TotalCount__5CProp);
}

void CProp::Setup() {
    LoadGeometry();
    vector3 scale = m_typeInfo->m_scale;
    Scale(m_world, scale);
}

extern "C" {
// String of the inline functions that wait for a resource.
extern const char lbl_80269364[] = "Blocking on an async load for CRC=%x.\n";
// A constant that no function here reads: it belongs to a function that the original linker removed.
extern const float lbl_8026938C[] = {1e28f};
}

void CProp::LoadGeometry() {
    const CActorTypeInfo* typeInfo = m_typeInfo;
    if (!typeInfo->m_mesh) const_cast<CActorTypeInfo*>(typeInfo)->LoadGeometry();
}

void CProp::RemoveActorTypeInfo() {
    if (m_typeInfo) {
        m_typeInfo->RemoveReference();
        m_typeInfo = 0;
    }
}

void CProp::SetActorTypeInfo(const CActorTypeInfo* typeInfo) {
    if (m_typeInfo) {
        m_typeInfo->RemoveReference();
        m_typeInfo = 0;
    }
    m_typeInfo = typeInfo;
    if (typeInfo) typeInfo->AddReference();
}

void CProp::RemoveRenderPlacement(CLevel& level) {
    if (m_placement) RemoveProp__16CRenderOptimizerFR5CPropRPCv(level.m_propTree, this, &m_placement);
}

void CProp::SetRenderPlacement(CLevel& level) { AddProp__16CRenderOptimizerFR5CPropRPCv(level.m_propTree, this, &m_placement); }

extern "C" void _GLOBAL__I_Prop_cpp() { __sinit_Prop_cpp(1, 65535); }
