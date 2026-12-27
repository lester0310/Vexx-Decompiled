#ifndef GAME_ACTOR_COLLISION_RESPONSE_HPP
#define GAME_ACTOR_COLLISION_RESPONSE_HPP
// What the unit actor_collision_response needs besides the shared classes: classes of which it uses only a part, and math in the spelling
// of this file. The class names are from the PS2 build. INFERRED: the names of the small functions.
#include "game/x_std_string.hpp"
#include "game/paired_matrix.hpp"
#include "game/actor.hpp"
#include "game/path_followers.hpp"
#include "game/collision_subspace.hpp"
#include "game/collision_part_kinds.hpp"
#include "game/game_settings.hpp"
#include "game/actor_accessors.hpp"

extern "C" {
float x_ModAngle__Ff(float angle);
void Zero__6sphereFv(vector3* center);  // a sphere: the position and the radius of an actor
void __ml__FRC7matrix4RC7matrix4(matrix4* result, const matrix4* a, const matrix4* b);
CMachineConnection** sym_pop_back_connection(MachineConnections* connections);
}

// The parts of the classes that this file uses
class CPaths {
public:
    CPath* PathWithId(int id) const;
};
class CRegion {
public:
    void ApplyTo(CActor& actor, float time, vector3& gravity, float scale);
};
class CLinkCauseIterator {
public:
    CLinkCauseIterator() : m_links(0), m_current(0) {}

    const CLinks* m_links;  // 0
    short m_cause;          // 4
    int unknown8;
    const void* m_current;  // 12
};
class CPendingLinkEvents : public VectorOf<void*> {
public:
    ~CPendingLinkEvents();
    void Update(float time, CLevel& level, CActor* actor);
};
class CRechargingLinkCauses : public VectorOf<int> {
public:
    ~CRechargingLinkCauses();
    void Update(float time);
};
class CActorShadow {
public:
    int unknown0;
    float m_size;  // 4: INFERRED, the name. 0 for no shadow
};
// Turns an actor from its movement. AutoSpin.cpp has all of it.
class CAutoSpin {
public:
    struct CMode {
        int IsOn() const { return m_kind ? 1 : 0; }

        int m_kind;
        float m_speed, m_rate, m_maximum;
    };
    void Update(CActor& actor, float time, const vector3& movement);

    int unknown0;
    CMode m_pitch;  // 4
    CMode m_yaw;    // 20
    CMode m_roll;   // 36
};
// What a geometry file has. Geometry.cpp has all of it.
class CGeometryResources {
public:
    CMeshResource* m_mesh;
    CCollisionOctree* m_collision;  // 4
};
class CGeometryResourceManager {
public:
    char unknown0[72];
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual CGeometryResources* Resource(int number);  // 4
};
class CControllers {
public:
    int IsActive(int player) const { return m_active & (1 << player); }

    char unknown0[8];
    int m_active;  // 8: one bit for each player
};
class CGame {
public:
    void LogWarning(const char* format, ...);

    char unknown0[132];
    float m_timeStep;            // 132
    char unknown136[20];
    CGameSettings* m_settings;   // 156
    char unknown160[52];
    CControllers* m_controllers; // 212
};
extern CGame* _g_Game;

// Math
static inline float Absolute(float value) { return value < 0.0f ? (float)-value : value; }
static inline float Dot(const vector3& a, const vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline int Differs(const radian3& a, const radian3& b) {
    int isDifferent = 1;
    if (a.x == b.x && a.y == b.y) isDifferent = a.z != b.z;
    return isDifferent;
}
static inline bool IsSame(const vector3& a, const vector3& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
static inline int SetLengthTo1(vector3& v) {
    float square = v.LengthSquared();
    float scale;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v *= scale;
        return 1;
    }
    float bigX = v.x * 1e6f;
    float bigY = v.y * 1e6f;
    float bigZ = v.z * 1e6f;
    square = bigX * bigX + bigY * bigY + bigZ * bigZ;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v.Set(bigX * scale, bigY * scale, bigZ * scale);
        return 1;
    }
    return 0;
}
static inline quaternion Product(const quaternion& p, const quaternion& q) {
    quaternion result;
    result.w = p.w * q.w - p.x * q.x - p.y * q.y - p.z * q.z;
    result.x = p.w * q.x + p.x * q.w + p.y * q.z - p.z * q.y;
    result.y = p.w * q.y + p.y * q.w + p.z * q.x - p.x * q.z;
    result.z = p.w * q.z + p.z * q.w + p.x * q.y - p.y * q.x;
    return result;
}
extern "C" float Length__10quaternionCFv(const quaternion* q);
static inline void SetLengthTo1(quaternion& q) {
    float scale = 1.0f / Length__10quaternionCFv(&q);
    q.x *= scale;
    q.y *= scale;
    q.z *= scale;
    q.w *= scale;
}
static inline quaternion QuaternionOf(const CSchizoRotation& rotation) {
    if (rotation.m_isQuaternion) return rotation.m_quaternion;
    return quaternion(rotation.m_angles);
}
static inline void CopyAngles(const CSchizoRotation& rotation, radian3& angles) { angles = rotation.m_angles; }
static inline void SetAngles(CSchizoRotation& rotation, float x, float y, float z) { rotation.EditAngles().Set(x, y, z); }
static inline quaternion CopyOfQuaternion(const CSchizoRotation& rotation) { return rotation.m_quaternion; }
static inline vector3 CopyOfZeroVector() { return CActor::m_ZeroVector; }

static inline void ClearTranslation(matrix4& m) {
    m.M[0][3] = m.M[1][3] = m.M[2][3] = m.M[3][0] = m.M[3][1] = m.M[3][2] = 0.0f;
    m.M[3][3] = 1.0f;
}
static inline void ScaleColumns(matrix4& m, const vector3& scale) {
    m.M[0][0] *= scale.x;
    m.M[0][1] *= scale.y;
    m.M[0][2] *= scale.z;
    m.M[1][0] *= scale.x;
    m.M[1][1] *= scale.y;
    m.M[1][2] *= scale.z;
    m.M[2][0] *= scale.x;
    m.M[2][1] *= scale.y;
    m.M[2][2] *= scale.z;
    m.M[3][0] *= scale.x;
    m.M[3][1] *= scale.y;
    m.M[3][2] *= scale.z;
}
static inline void SetAngles(matrix4& m, const radian3& angles) {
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
    ClearTranslation(m);
}
static inline void SetRotation(matrix4& m, const quaternion& q) {
    float x2 = 2.0f * q.x, y2 = 2.0f * q.y, z2 = 2.0f * q.z;
    float xw = x2 * q.w, yw = y2 * q.w, zw = z2 * q.w;
    float xx = x2 * q.x, xy = y2 * q.x, xz = z2 * q.x;
    float yy = y2 * q.y, yz = z2 * q.y, zz = z2 * q.z;
    m.M[0][0] = 1.0f - (yy + zz);
    m.M[1][0] = xy - zw;
    m.M[2][0] = xz + yw;
    m.M[0][1] = xy + zw;
    m.M[1][1] = 1.0f - (xx + zz);
    m.M[2][1] = yz - xw;
    m.M[0][2] = xz - yw;
    m.M[1][2] = yz + xw;
    m.M[2][2] = 1.0f - (xx + yy);
    m.M[3][0] = m.M[3][1] = m.M[3][2] = m.M[0][3] = m.M[1][3] = m.M[2][3] = 0.0f;
    m.M[3][3] = 1.0f;
}
static inline void Multiply(matrix4& m, const matrix4& other) {
    matrix4 product;
    __ml__FRC7matrix4RC7matrix4(&product, &m, &other);
    m = product;
}
static inline void PreMultiply(matrix4& m, const matrix4& other) {
    matrix4 product;
    __ml__FRC7matrix4RC7matrix4(&product, &other, &m);
    m = product;
}
static inline void Rotate(const matrix4& m, const vector3& v, vector3& out) {
    float x = v.x, y = v.y, z = v.z;
    out.x = m.M[0][0] * x + m.M[1][0] * y + m.M[2][0] * z;
    out.y = m.M[0][1] * x + m.M[1][1] * y + m.M[2][1] * z;
    out.z = m.M[0][2] * x + m.M[1][2] * y + m.M[2][2] * z;
}
static inline void Transform(const matrix4& m, const vector3& v, vector3& out) {
    float x = v.x, y = v.y, z = v.z;
    out.x = m.M[0][0] * x + m.M[1][0] * y + m.M[2][0] * z + m.M[3][0];
    out.y = m.M[0][1] * x + m.M[1][1] * y + m.M[2][1] * z + m.M[3][1];
    out.z = m.M[0][2] * x + m.M[1][2] * y + m.M[2][2] * z + m.M[3][2];
}

// Parts of the actor
static inline unsigned int CountOf(const CActorSiblings& children) { return children.m_count; }
static inline CActor* FirstOf(const CActorSiblings& children) { return children.m_count ? children.m_first : 0; }
static inline CActor* NextSibling(const CActor& actor) { return static_cast<const CActorSiblingLinks&>(actor).m_next; }
static inline CActorTimers& EditTimers(CActor& actor) {
    if (actor.m_timers.IsNull()) actor.AddTimers();
    return *actor.m_timers;
}
// CActor::SetActive, where it is expanded
static inline void MakeActive(CActor& actor, int active) {
    int old = actor.m_isActive;
    actor.m_isActive = active;
    if (active != old) {
        if (active)
            actor.SuppressParticles(0);
        else
            actor.SuppressParticles(1);
    }
    if (actor.m_timers.IsSet()) EditTimers(actor).m_hide = !active ? -1.0f : 0.0f;
    actor.SetUpdateGridPlacement();
    actor.SetRenderGridPlacement();
}
static inline const CActorModeInfo* ModeInfoOf(const CActor& actor) { return actor.m_mode.Get() ? actor.m_mode->m_info : 0; }
static inline void RunAnimationLinks(CActor& actor, float from, float to) {
    CMesh* mesh = MeshOf(actor);
    actor.m_timeEvents->UpdateAnimationEvents(actor, mesh->GetCurrentAnimation(), from, to);
}
static inline int Falls(const CActor& actor) { return (actor.m_settings & 4) && (!MeshOf(actor) || !ModeHasFlag(actor, 2)); }
static inline int HasLoadedGeometry(const CActor& actor) { return actor.m_geometry ? actor.m_geometry->m_isLoaded : actor.GeometryFileName()[0] == 0; }
static inline int PathIdentifier(const CActor& actor) { return actor.m_specialties.IsNull() ? 0 : actor.m_specialties->m_pathId; }
static inline CGeometryResources* ResourcesOf(const CGeometry& geometry) { return geometry.m_file.m_manager->Resource(geometry.m_file.m_number); }
static inline void RemoveFollower(CActorSpecialties& parts) {
    delete parts.m_pathFollower;
    parts.m_pathFollower = 0;
}
static inline CCollisionGeometry* CollisionOf(const CActor& actor) { return actor.m_collision.Get(); }
static inline vector3& EditForce(CAngularPhysics& physics) { return physics.m_force; }
static inline int IsKind(const CActorMotion& motion, int kind) { return (motion.m_kind & kind) ? 1 : 0; }
static inline void Accelerate(CBasicPhysics& physics, float time) {
    physics.m_velocity.x += physics.m_force.x * time * physics.m_inverseMass;
    physics.m_velocity.y += physics.m_force.y * time * physics.m_inverseMass;
    physics.m_velocity.z += physics.m_force.z * time * physics.m_inverseMass;
    physics.m_lastForce = physics.m_force;
    physics.m_force.SetAll(0.0f);
}
static inline int IsReady(const CBounceBehaviour& bouncer) { return bouncer.m_timeLeft <= 0.0f; }
static inline int Targets(const CBounceBehaviour& bouncer, int kinds) { return (kinds & bouncer.m_targetKinds) ? 1 : 0; }
static inline int Sags(const CPlatformBehaviour& platform) { return platform.m_sag.m_type ? 1 : 0; }
static inline int TipsAroundX(const CPlatformBehaviour& platform) { return platform.m_tipX.m_type ? 1 : 0; }
static inline int TipsAroundZ(const CPlatformBehaviour& platform) { return platform.m_tipZ.m_type ? 1 : 0; }
static inline int Tips(const CPlatformBehaviour& platform) { return TipsAroundX(platform) || TipsAroundZ(platform); }
static inline float TipX(const CPlatformBehaviour& platform) { return platform.m_tipX.m_position; }
static inline float TipZ(const CPlatformBehaviour& platform) { return platform.m_tipZ.m_position; }

#endif
