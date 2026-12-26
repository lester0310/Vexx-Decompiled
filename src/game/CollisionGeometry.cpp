// Vexx (GJXP51) - CCollisionGeometry: the collision parts of an actor
// Range: 0x8011B3A8 - 0x8011D718 (9072 bytes, 18 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x8026DDDC-0x8026DEC8, so the constants must stay literals.
//
// Class and function names are from the PS2 build. Member names are descriptive.

typedef unsigned int uint;

extern "C" {
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
}

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    bool Normalize() {
        float lengthSquared = LengthSquared();
        bool valid = lengthSquared >= 1e-25f;
        if (valid)
            *this *= x_1oversqrt__Ff(lengthSquared);
        return valid;
    }
};
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline float Max(float a, float b) { return a >= b ? a : b; }
inline float Absolute(float value) { return value < 0.0f ? -value : value; }

struct matrix4 {
    float m[4][4];

    vector3 Rotate(const vector3& v) const {
        return vector3(m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z, m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z,
                       m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z);
    }
    vector3 Transform(const vector3& v) const {
        return vector3(m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z + m[3][0], m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z + m[3][1],
                       m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z + m[3][2]);
    }
    matrix4& operator*=(const matrix4& b);
    // For a matrix that only scales, rotates and moves
    bool InvertSRT() {
        matrix4 source(*this);
        float c1 = m[1][1] * m[2][2] - m[1][2] * m[2][1];
        float c0 = m[1][0] * m[2][2] - m[1][2] * m[2][0];
        float c2 = m[1][0] * m[2][1] - m[1][1] * m[2][0];
        float determinant = m[0][0] * c1 - m[0][1] * c0 + m[0][2] * c2;
        if (Absolute(determinant) < 0.0001f)
            return false;
        determinant = 1.0f / determinant;

        m[0][0] = determinant * c1;
        m[0][1] = -determinant * (source.m[0][1] * source.m[2][2] - source.m[0][2] * source.m[2][1]);
        m[0][2] = determinant * (source.m[0][1] * source.m[1][2] - source.m[0][2] * source.m[1][1]);
        m[0][3] = 0.0f;
        m[1][0] = -determinant * c0;
        m[1][1] = determinant * (source.m[0][0] * source.m[2][2] - source.m[0][2] * source.m[2][0]);
        m[1][2] = -determinant * (source.m[0][0] * source.m[1][2] - source.m[0][2] * source.m[1][0]);
        m[1][3] = 0.0f;
        m[2][0] = determinant * c2;
        m[2][1] = -determinant * (source.m[0][0] * source.m[2][1] - source.m[0][1] * source.m[2][0]);
        m[2][2] = determinant * (source.m[0][0] * source.m[1][1] - source.m[0][1] * source.m[1][0]);
        m[2][3] = 0.0f;
        m[3][0] = -(source.m[3][0] * m[0][0] + source.m[3][1] * m[1][0] + source.m[3][2] * m[2][0]);
        m[3][1] = -(source.m[3][0] * m[0][1] + source.m[3][1] * m[1][1] + source.m[3][2] * m[2][1]);
        m[3][2] = -(source.m[3][0] * m[0][2] + source.m[3][1] * m[1][2] + source.m[3][2] * m[2][2]);
        m[3][3] = 1.0f;
        return true;
    }
};
matrix4 Multiply(const matrix4& a, const matrix4& b) __asm__("__ml__FRC7matrix4RC7matrix4");
inline matrix4& matrix4::operator*=(const matrix4& b) {
    *this = Multiply(*this, b);
    return *this;
}

class CSkeleton {
public:
    void GetBindMatrix(int bone, matrix4& out) const __asm__("GetBindMatrix__Q24Anim9CSkeletonCFiR7matrix4");
};

class CActor {
public:
    void GetCollisionHotPoint(int bone, matrix4& out) const __asm__("GetCollisionHotPoint__6CActorCFiR7matrix4");
    CSkeleton* Skeleton() const __asm__("Skeleton__6CActorCFv");
    vector3 UnscaledWorldPosition(const vector3& point) const __asm__("UnscaledWorldPosition__6CActorCFRC7vector3");
    vector3 UnscaledLocalPosition(const vector3& point) const __asm__("UnscaledLocalPosition__6CActorCFRC7vector3");
    const matrix4* Refresh() const __asm__("Refresh__6CActorCFv");

    const matrix4& WorldMatrix() const {
        if (m_moved) {
            const_cast<CActor*>(this)->CalculateWorldMatrix(m_parent ? m_parent->Refresh() : 0);
            const_cast<CActor*>(this)->m_moved = 0;
        }
        return m_world;
    }

    char pad0[50];
    unsigned char m_moved;  // 50
    char pad51[73];
    CActor* m_parent;       // 124
    char pad128[264];
    matrix4 m_world;        // 392
    char pad456[152];
    // 608: table of virtual functions
#define SLOT(n) virtual void Slot##n();
#define SLOTS(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOTS(1) SLOTS(2) SLOTS(3) SLOTS(4) SLOTS(5) SLOTS(6) SLOTS(7) SLOTS(8)
    SLOT(90) SLOT(91) SLOT(92) SLOT(93) SLOT(94) SLOT(95) SLOT(96)
    virtual void CalculateWorldMatrix(const matrix4* parent); // 97
#undef SLOTS
#undef SLOT
};

#include "game/collision_record.hpp"

struct CGameClassAllocator {
    void* operator new(uint size) __asm__("__nw__19CGameClassAllocatorUi");
    void operator delete(void* p) __asm__("__dl__19CGameClassAllocatorPv");
};

#include "game/x_string_field.hpp"
#include "game/collision_part_kinds.hpp"

#include "game/collision_geometry_class.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026DDDC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026DE08[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026DE24[] = "Filename not saved in release builds.";
}

CCollisionPart* CCollisionGeometry::AddBoxPart(const vector3& size) {
    CBoxCollisionPart* part = new CBoxCollisionPart;
    part->m_halfSize = size;
    part->m_halfSize *= 0.5f;
    part->SetRadius();
    return Add(part);
}

// Constants that only functions removed by the linker used. INFERRED: their type.
extern const float lbl_8026DE50 = 0.5f;
extern const float lbl_8026DE54 = 12.0f;
extern const float lbl_8026DE58 = 0.0f;

bool CCollisionGeometry::FindClosestBlockingCollisionFromSphere(CCollision& collision, const CActor& actor, const vector3& start,
                                                                const vector3& movement, float radius) const {
    CCollision closest;
    vector3 worldStart(0.0f, 0.0f, 0.0f);
    vector3 worldMovement(0.0f, 0.0f, 0.0f);
    int closestPart = -1;
    bool haveWorld = false;
    for (int i = 0; i < m_parts.size(); ++i) {
        const CCollisionPart* part = m_parts[i];
        if (part->m_isActive && part->m_isSolid && !(part->m_info.m_flags & 2)) {
            bool found;
            if (part->m_info.m_hotPoint >= 0) {
                matrix4 bone;
                actor.GetCollisionHotPoint(part->m_info.m_hotPoint, bone);
                matrix4 toBone = bone;
                toBone.InvertSRT();
                vector3 boneStart = toBone.Transform(start);
                vector3 boneMovement = toBone.Rotate(movement);
                found = part->FindCollision(collision, boneStart, boneMovement, radius);
                if (found) {
                    const matrix4& world = actor.WorldMatrix();
                    collision.m_contact.m_normal = world.Rotate(bone.Rotate(collision.m_contact.m_normal));
                    collision.m_contact.m_normal.Normalize();
                    collision.m_contact.m_touchPoint = world.Transform(bone.Transform(collision.m_contact.m_touchPoint));
                }
            } else {
                if (!haveWorld) {
                    const matrix4& world = actor.WorldMatrix();
                    haveWorld = true;
                    worldStart = world.Transform(start);
                    worldMovement = world.Rotate(movement);
                }
                found = part->FindCollision(collision, worldStart - part->m_info.m_position, worldMovement, radius);
            }
            if (found && (closestPart < 0 || collision.m_contact.m_fraction < closest.m_contact.m_fraction)) {
                closestPart = i;
                closest = collision;
            }
        }
    }
    if (closestPart >= 0) {
        collision = closest;
        collision.m_targetPart = closestPart;
    }
    return closestPart >= 0;
}

bool CCollisionGeometry::FindClosestBlockingCollisionFromSphere(CCollision& collision, const CActor& actor, const vector3& start,
                                                                const vector3& movement, float radius, uint kinds) const {
    CCollision closest;
    vector3 worldStart(0.0f, 0.0f, 0.0f);
    vector3 worldMovement(0.0f, 0.0f, 0.0f);
    int closestPart = -1;
    bool haveWorld = false;
    for (int i = 0; i < m_parts.size(); ++i) {
        const CCollisionPart* part = m_parts[i];
        if (part->m_isActive && part->m_isSolid && (!kinds || (part->m_info.m_flags & kinds))) {
            bool found;
            if (part->m_info.m_hotPoint >= 0) {
                matrix4 bone;
                actor.GetCollisionHotPoint(part->m_info.m_hotPoint, bone);
                matrix4 toBone = bone;
                toBone.InvertSRT();
                vector3 boneStart = toBone.Transform(start);
                vector3 boneMovement = toBone.Rotate(movement);
                found = part->FindCollision(collision, boneStart, boneMovement, radius);
                if (found) {
                    const matrix4& world = actor.WorldMatrix();
                    collision.m_contact.m_normal = world.Rotate(bone.Rotate(collision.m_contact.m_normal));
                    collision.m_contact.m_normal.Normalize();
                    collision.m_contact.m_touchPoint = world.Transform(bone.Transform(collision.m_contact.m_touchPoint));
                }
            } else {
                if (!haveWorld) {
                    const matrix4& world = actor.WorldMatrix();
                    haveWorld = true;
                    worldStart = world.Transform(start);
                    worldMovement = world.Rotate(movement);
                }
                found = part->FindCollision(collision, worldStart - part->m_info.m_position, worldMovement, radius);
            }
            if (found && (closestPart < 0 || collision.m_contact.m_fraction < closest.m_contact.m_fraction)) {
                closestPart = i;
                closest = collision;
            }
        }
    }
    if (closestPart >= 0) {
        collision = closest;
        collision.m_targetPart = closestPart;
    }
    return closestPart >= 0;
}

float CCollisionGeometry::SignedDistanceToBoundary(const vector3& point) const {
    float distance = 1e30f;
    for (int i = 0; i < m_parts.size(); ++i) {
        const CCollisionPart* part = m_parts[i];
        if (part->m_isActive) {
            float partDistance = part->SignedDistanceToBoundary(point - part->m_info.m_position);
            if (Absolute(partDistance) < Absolute(distance))
                distance = partDistance;
        }
    }
    return distance;
}

// Returns the index of the part, or -1.
int CCollisionGeometry::ClosestPartWhichIntersectsSphere(vector3& closest, const vector3& center, float radius, const CActor& actor,
                                                         uint kinds) const {
    int closestPart = -1;
    float closestDistance = 0.0f;
    for (int i = 0; i < m_parts.size(); ++i) {
        const CCollisionPart* part = m_parts[i];
        if (part->m_isActive && (!kinds || (part->m_info.m_flags & kinds))) {
            if (part->m_info.m_hotPoint >= 0) {
                matrix4 bone;
                actor.GetCollisionHotPoint(part->m_info.m_hotPoint, bone);
                if (part->m_info.m_bone >= 0) {
                    CSkeleton* skeleton = actor.Skeleton();
                    if (skeleton) {
                        matrix4 bind;
                        skeleton->GetBindMatrix(part->m_info.m_bone, bind);
                        bone *= bind;
                    }
                }
                matrix4 toBone = bone;
                toBone.InvertSRT();
                vector3 boneCenter = toBone.Transform(actor.UnscaledWorldPosition(center));
                vector3 point;
                if (part->FindIntersectionWithSphere(point, boneCenter, radius)) {
                    point = actor.UnscaledLocalPosition(bone.Transform(point));
                    float distance = (center - point).LengthSquared();
                    if (closestPart < 0 || distance < closestDistance) {
                        closestDistance = distance;
                        closestPart = i;
                        closest = point;
                    }
                }
            } else {
                vector3 point;
                if (part->FindIntersectionWithSphere(point, center - part->m_info.m_position, radius)) {
                    point += part->m_info.m_position;
                    float distance = (center - point).LengthSquared();
                    if (closestPart < 0 || distance < closestDistance) {
                        closestDistance = distance;
                        closestPart = i;
                        closest = point;
                    }
                }
            }
        }
    }
    return closestPart;
}

// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_8026DE90[] = "Blocking on an async load for CRC=%x.\n";

CCollisionGeometry::CCollisionGeometry() { m_radius = 0.0f; }

CCollisionGeometry::~CCollisionGeometry() { Clear(); }

// The radius around the origin that holds all parts.
void CCollisionGeometry::SetRadius() {
    m_radius = 0.0f;
    for (int i = 0; i < m_parts.size(); ++i) {
        const CCollisionPart* part = m_parts[i];
        m_radius = Max(m_radius, part->m_info.m_position.Length() + part->m_radius);
    }
}

void CCollisionGeometry::Clear() {
    while (!m_parts.empty()) {
        delete m_parts.back();
        m_parts.pop_back();
    }
}

void CCollisionGeometry::RemovePart(int index) {
    if (index >= 0) {
        PartList& parts = m_parts;
        if (index < parts.size())
            parts.erase(parts.m_begin + index);
    }
}

CCollisionPart* CCollisionGeometry::AddPart(CCollisionPart* part) { return Add(part); }

CCollisionPart* CCollisionGeometry::AddSpherePart(float radius) {
    CSphereCollisionPart* part = new CSphereCollisionPart;
    part->SetRadius(radius);
    return Add(part);
}

void CCollisionGeometry::AddSphereParts(int count, float radius) {
    m_parts.reserve(m_parts.size() + count);
    for (; count > 0; --count) {
        CSphereCollisionPart* part = new CSphereCollisionPart;
        part->SetRadius(radius);
        Add(part);
    }
}

CCollisionPart* CCollisionGeometry::AddEllipsoidPart(const vector3& radii) {
    CSphereCollisionPart* part = new CSphereCollisionPart;
    part->SetRadius(radii);
    return Add(part);
}

CCollisionPart* CCollisionGeometry::AddCylinderPart(const vector3& size) {
    return AddCylinderPart(size, vector3(0.0f, 0.0f, 0.0f));
}

CCollisionPart* CCollisionGeometry::AddCylinderPart(const vector3& size, const vector3& position) {
    CCylinderCollisionPart* part = new CCylinderCollisionPart;
    part->m_size = size;
    part->SetRadius();
    part->m_info.m_position = position;
    return Add(part);
}

bool CCollisionGeometry::ContainsPoint(const vector3& point) const {
    bool inside = false;
    for (int i = 0; !inside && i < m_parts.size(); ++i) {
        const CCollisionPart* part = m_parts[i];
        inside = part->m_isActive && part->ContainsPoint(point - part->m_info.m_position);
    }
    return inside;
}

void CCollisionGeometry::SetAllActive(int active) {
    for (int i = 0; i < m_parts.size(); ++i)
        m_parts[i]->m_isActive = active;
}

// A constant that only a function removed by the linker used. INFERRED: its type.
extern const float lbl_8026DEC4 = -1.0f;
