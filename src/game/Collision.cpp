// Vexx (GJXP51) - CCollision: the result of one collision test and what follows from it
// INFERRED: the file name, from the class.
// Range: 0x8011A958 - 0x8011B3A8 (2640 bytes, 12 functions)
//
// Class and function names are from the PS2 build. Member names are descriptive.
//
// Built with -mps-float. Owns .rodata 0x8026DD80-0x8026DDA4, so the float constants up to Reset() must stay literals.
// The original file goes on to 0x8026DDDC, but a string and a 0.0001 that no function here reads come in between
// (code that the original linker removed). The constants after them are therefore external.

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void Negate() {
        x = -x;
        y = -y;
        z = -z;
    }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    vector3 Cross(const vector3& v) const { return vector3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x); }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    bool Normalize();
};
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator*(const vector3& v, float s) { return vector3(v.x * s, v.y * s, v.z * s); }
inline float Absolute(float value) { return value < 0.0f ? -value : value; }

extern "C" {
float x_1oversqrt__Ff(float);
}

inline bool vector3::Normalize() {
    float lengthSquared = LengthSquared();
    bool valid = lengthSquared >= 1e-25f;
    if (valid) {
        *this *= x_1oversqrt__Ff(lengthSquared);
    }
    return valid;
}

class CMaterial {
public:
    char pad0[8];
    int m_types; // 8
};

#include "game/game_allocator.hpp"
#include "game/x_string_field.hpp"
#include "game/collision_part.hpp"

struct CCollisionGeometry {
    char pad0[12];
    CCollisionPart** m_parts; // 12

    CCollisionPart* const& Part(unsigned int index) const { return m_parts[index]; }
};

struct CActorSurface {
    char pad0[20];
    int m_materialTypes; // 20
};

class CActor {
public:
    char pad0[164];
    CCollisionGeometry* m_geometry; // 164
    char pad168[356];
    CActorSurface* m_surface; // 524

    int MaterialTypes() const { return m_surface ? m_surface->m_materialTypes : 0; }

    vector3 WorldDirection(const vector3&) const __asm__("WorldDirection__6CActorCFRC7vector3");
    vector3 UnscaledWorldDirection(const vector3&) const __asm__("UnscaledWorldDirection__6CActorCFRC7vector3");
    void GetUnscaledWorldDirection(vector3&) const __asm__("GetUnscaledWorldDirection__6CActorCFR7vector3");
    void GetWorldPosition(vector3&) const __asm__("GetWorldPosition__6CActorCFR7vector3");
};

#include "game/collision_record.hpp"

inline void GetLeftOver(const CCollision* self, vector3& out, float whole) {
    float left = whole - self->m_contact.m_fraction;
    out.x = self->m_movement.x * left;
    out.y = self->m_movement.y * left;
    out.z = self->m_movement.z * left;
}
inline void GetBounced(const CCollision* self, vector3& out) {
    const vector3& normal = self->m_contact.m_normal;
    GetLeftOver(self, out, 1.0f);
    vector3 along = normal * out.Dot(normal);
    out -= along * 2.0f;
}
inline void GetSourcePosition(const CCollision* self, vector3& out) {
    const Intersection::CContact& contact = self->m_contact;
    if (contact.m_fraction <= 0.0001f)
        out = self->m_start;
    else
        contact.MovePoint(out, self->m_start, self->m_movement);
}
inline const CCollisionPart* TargetPart(const CCollision* self) {
    return self->m_targetPart >= 0 ? self->m_target->m_geometry->Part(self->m_targetPart) : 0;
}

// The movement that is left after the hit, mirrored in the surface.
void CCollision::GetBouncedMovement(vector3& out) const {
    GetBounced(this, out);
}

vector3 CCollision::BouncedMovement() const {
    vector3 bounced;
    GetBounced(this, bounced);
    return bounced;
}

// The direction of the movement along the surface. A movement straight into it gets some direction on the surface.
void CCollision::CalculateUnitTangent(vector3& out) const {
    const vector3& normal = m_contact.m_normal;
    vector3 into = normal;
    into *= m_movement.Dot(normal);
    out = m_movement;
    out -= into;
    if (out.Normalize())
        return;
    // Both branches normalize for themselves: this lets the compiler share the 1e-25 limit with the first call.
    if (Absolute(normal.z) >= 0.1f) {
        out = normal.Cross(vector3(-1.0f, 0.0f, 0.0f));
        out.Normalize();
    } else {
        out = normal.Cross(vector3(0.0f, 0.0f, -1.0f));
        out.Normalize();
    }
}

void CCollision::SetSourceAndTargetInfo(const CActor* source, const CActor* target, const vector3& start,
                                        const vector3& movement) {
    bool isLocal = m_target == 0;
    m_source = const_cast<CActor*>(source);
    m_target = const_cast<CActor*>(target);
    m_start = start;
    m_movement = movement;
    m_materialTypes = m_material ? m_material->m_types : 0;
    if (isLocal && m_target) {
        m_target->GetUnscaledWorldDirection(m_contact.m_normal);
        if (!m_contact.m_normal.Normalize())
            m_contact.m_normal.Set(0.0f, 1.0f, 0.0f);
        m_target->GetWorldPosition(m_contact.m_touchPoint);
    }
    if (!m_materialTypes) {
        const CCollisionPart* part = TargetPart(this);
        if (part)
            m_materialTypes = part->m_info.m_materialTypes;
        if (!m_materialTypes)
            m_materialTypes = target->MaterialTypes();
    }
}

// The same collision as the target sees it.
void CCollision::Reverse(const vector3& start) {
    CActor* source = m_source;
    m_source = m_target;
    m_target = source;
    int sourcePart = m_sourcePart;
    m_sourcePart = m_targetPart;
    m_targetPart = sourcePart;
    m_contact.Reverse();
    m_movement.Negate();
    m_face = 0;
    m_targetEdge = -1;
    m_targetVertex = -1;
    m_start = start;
    const CCollisionPart* part = TargetPart(this);
    m_materialTypes = 0;
    if (part)
        m_materialTypes = part->m_info.m_materialTypes;
    if (!m_materialTypes)
        m_materialTypes = m_target->MaterialTypes();
}

void CCollision::Reset(const Intersection::CContact* contact, const CFace* face) {
    if (!contact)
        m_contact.Reset();
    else
        m_contact = *contact;
    m_face = face;
    if (!contact && face)
        m_contact.m_normal = face->m_normal;
    m_target = 0;
    m_source = 0;
    m_targetVertex = -1;
    m_targetEdge = -1;
    m_sourcePart = -1;
    m_material = 0;
    m_targetPart = -1;
    m_hit = 1;
    m_materialTypes = 0;
}

// No code of the game reads these
extern "C" {
extern const char lbl_8026DDA4[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_8026DDCC = 0.0001f;
}

vector3 CCollision::SourcePosition() const {
    vector3 position;
    GetSourcePosition(this, position);
    return position;
}

vector3 CCollision::TargetEdge(int edge) const {
    int next = edge == 2 ? 0 : edge + 1;
    vector3 direction = *m_face->m_vertices[next] - *m_face->m_vertices[edge];
    if (!m_target)
        return direction;
    return m_target->WorldDirection(direction);
}

vector3 CCollision::LeftOverMovement() const {
    vector3 left = m_movement;
    left *= 1.0f - m_contact.m_fraction;
    return left;
}

void CCollision::GetLeftOverMovement(vector3& out) const {
    GetLeftOver(this, out, 1.0f);
}

vector3 CCollision::UnitTangent() const {
    vector3 tangent;
    CalculateUnitTangent(tangent);
    return tangent;
}

vector3 CCollision::FaceNormal() const {
    if (!m_face)
        return m_contact.m_normal;
    return m_target->UnscaledWorldDirection(m_face->m_normal);
}
