// Vexx (GJXP51) - CCollisionGeometry: the list of collision parts of an actor
// Range: 0x8011CFC0 - 0x8011D718 (1880 bytes, 13 functions). Built with -mps-float.
//
// Class and function names are from the PS2 build. Member names are descriptive.

typedef unsigned int uint;

extern "C" float x_sqrt__Ff(float);

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
};
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline float Max(float a, float b) { return a >= b ? a : b; }

struct CGameClassAllocator {
    void* operator new(uint size) __asm__("__nw__19CGameClassAllocatorUi");
    void operator delete(void* p) __asm__("__dl__19CGameClassAllocatorPv");
};

#include "game/x_string_field.hpp"
#include "game/collision_part_kinds.hpp"

#include "game/collision_geometry_class.hpp"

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
