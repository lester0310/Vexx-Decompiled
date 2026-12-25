// Vexx (GJXP51) - CCollision: the result of one collision test and what follows from it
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
extern const float lbl_8026DDD0; // 0.0001
extern const float lbl_8026DDD4; // 1.0
extern const float lbl_8026DDD8; // 1.0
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

struct CMaterial {
    char pad0[8];
    int m_types; // 8
};

struct CCollisionPart {
    char pad0[36];
    int m_materialTypes; // 36
};

struct CCollisionGeometry {
    char pad0[12];
    CCollisionPart** m_parts; // 12

    CCollisionPart* const& Part(unsigned int index) const { return m_parts[index]; }
};

struct CActorSurface {
    char pad0[20];
    int m_materialTypes; // 20
};

struct CActor {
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

namespace Intersection {
struct CContact {
    float m_fraction;     // 0
    vector3 m_touchPoint; // 4
    vector3 m_normal;     // 16

    void Reset() __asm__("Reset__Q212Intersection8CContactFv");
    void MovePoint(vector3& out, const vector3& start, const vector3& movement) const
        __asm__("GetSourcePosition__10CCollisionCFR7vector3");
    void Reverse();
};
}

class CCollision {
public:
    struct CFace {
        vector3 m_normal;             // 0
        const vector3* m_vertices[3]; // 12
    };

    void GetBouncedMovement(vector3& out) const;
    vector3 BouncedMovement() const;
    void CalculateUnitTangent(vector3& out) const;
    void SetSourceAndTargetInfo(const CActor* source, const CActor* target, const vector3& start, const vector3& movement);
    void Reverse(const vector3& start);
    void Reset(const Intersection::CContact* contact, const CFace* face);
    vector3 SourcePosition() const;
    vector3 TargetEdge(int edge) const;
    vector3 LeftOverMovement() const;
    void GetLeftOverMovement(vector3& out) const;
    vector3 UnitTangent() const;
    vector3 FaceNormal() const;

private:
    void GetLeftOver(vector3& out, float whole) const {
        float left = whole - m_contact.m_fraction;
        out.x = m_movement.x * left;
        out.y = m_movement.y * left;
        out.z = m_movement.z * left;
    }
    void GetBounced(vector3& out) const {
        const vector3& normal = m_contact.m_normal;
        GetLeftOver(out, 1.0f);
        vector3 along = normal * out.Dot(normal);
        out -= along * 2.0f;
    }
    void GetSourcePosition(vector3& out) const {
        const Intersection::CContact& contact = m_contact;
        if (contact.m_fraction <= lbl_8026DDD0)
            out = m_start;
        else
            contact.MovePoint(out, m_start, m_movement);
    }
    const CCollisionPart* TargetPart() const {
        return m_targetPart >= 0 ? m_target->m_geometry->Part(m_targetPart) : 0;
    }

    const CFace* m_face;                // 0
    int m_hit;                          // 4
    char pad8[12];
    Intersection::CContact m_contact;   // 20
    const CActor* m_source;             // 48
    const CActor* m_target;             // 52
    vector3 m_start;                    // 56
    vector3 m_movement;                 // 68
    const CMaterial* m_material;        // 80
    int m_materialTypes;                // 84
    int m_targetVertex;                 // 88
    int m_targetEdge;                   // 92
    int m_sourcePart;                   // 96
    int m_targetPart;                   // 100
};

// The movement that is left after the hit, mirrored in the surface.
void CCollision::GetBouncedMovement(vector3& out) const {
    GetBounced(out);
}

vector3 CCollision::BouncedMovement() const {
    vector3 bounced;
    GetBounced(bounced);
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
    m_source = source;
    m_target = target;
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
        const CCollisionPart* part = TargetPart();
        if (part)
            m_materialTypes = part->m_materialTypes;
        if (!m_materialTypes)
            m_materialTypes = target->MaterialTypes();
    }
}

// The same collision as the target sees it.
void CCollision::Reverse(const vector3& start) {
    const CActor* source = m_source;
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
    const CCollisionPart* part = TargetPart();
    m_materialTypes = 0;
    if (part)
        m_materialTypes = part->m_materialTypes;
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

vector3 CCollision::SourcePosition() const {
    vector3 position;
    GetSourcePosition(position);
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
    left *= lbl_8026DDD4 - m_contact.m_fraction;
    return left;
}

void CCollision::GetLeftOverMovement(vector3& out) const {
    GetLeftOver(out, lbl_8026DDD8);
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
