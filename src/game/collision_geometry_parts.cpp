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

// The empty base class takes the first 4 bytes. The table of virtual functions is at 52.
struct CCollisionPart : CGameClassAllocator {
    vector3 m_position;   // 4
    char unknown16[28];
    float m_radius;       // 44
    unsigned char m_active; // 48
    // 52: virtual functions
    virtual ~CCollisionPart();
    virtual void SetRadius(float radius);
    virtual void SetRadius();
    virtual float SignedDistanceToBoundary(const vector3& point) const;
    virtual void Render() const;
    virtual bool ContainsPoint(const vector3& point) const;
};
struct CSphereCollisionPart : CCollisionPart {
    int m_isSphere;       // 56
    vector3 m_radii;      // 60
    CSphereCollisionPart() __asm__("__ct__20CSphereCollisionPartFv");
    void SetRadii(const vector3& radii) __asm__("SetRadius__20CSphereCollisionPartFRC7vector3");
};
struct CCylinderCollisionPart : CCollisionPart {
    vector3 m_size;       // 56
    CCylinderCollisionPart() __asm__("__ct__22CCylinderCollisionPartFv");
};

struct PartAllocator {
    PartAllocator() {}
};
struct PartList {
    int word0;                 // 0
    CCollisionPart** m_begin;  // 4
    CCollisionPart** m_end;    // 8
    CCollisionPart** m_limit;  // 12

    PartList(const PartAllocator& allocator = PartAllocator()) __asm__("__ct__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__FRCQ25x_std28allocator_P14CCollisionPart_");
    ~PartList();
    void push_back(CCollisionPart* const& part) __asm__("push_back__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__FRCP14CCollisionPart");
    void pop_back() __asm__("pop_back__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__Fv");
    void erase(CCollisionPart** part) __asm__("fn_80247694");
    void reserve(int count) __asm__("reserve__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__FUi");
    int size() const { return m_end - m_begin; }
    bool empty() const { return m_end <= m_begin; }
    CCollisionPart*& back() { return m_end[-1]; }
    CCollisionPart* const& operator[](uint i) const { return m_begin[i]; }
};

class CCollisionGeometry : public CGameClassAllocator {
public:
    CCollisionGeometry();
    ~CCollisionGeometry();
    void SetRadius();
    void Clear();
    void RemovePart(int index);
    CCollisionPart* AddPart(CCollisionPart* part);
    CCollisionPart* AddSpherePart(float radius);
    void AddSphereParts(int count, float radius);
    CCollisionPart* AddEllipsoidPart(const vector3& radii);
    CCollisionPart* AddCylinderPart(const vector3& size);
    CCollisionPart* AddCylinderPart(const vector3& size, const vector3& position);
    bool ContainsPoint(const vector3& point) const;
    void SetAllActive(int active);

private:
    CCollisionPart* Add(CCollisionPart* part) {
        m_parts.push_back(part);
        m_radius = Max(m_radius, part->m_position.Length() + part->m_radius);
        return part;
    }

    float m_radius;    // 4
    PartList m_parts;  // 8
};

CCollisionGeometry::CCollisionGeometry() { m_radius = 0.0f; }

CCollisionGeometry::~CCollisionGeometry() { Clear(); }

// The radius around the origin that holds all parts.
void CCollisionGeometry::SetRadius() {
    m_radius = 0.0f;
    for (int i = 0; i < m_parts.size(); ++i) {
        const CCollisionPart* part = m_parts[i];
        m_radius = Max(m_radius, part->m_position.Length() + part->m_radius);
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
    part->SetRadii(radii);
    return Add(part);
}

CCollisionPart* CCollisionGeometry::AddCylinderPart(const vector3& size) {
    return AddCylinderPart(size, vector3(0.0f, 0.0f, 0.0f));
}

CCollisionPart* CCollisionGeometry::AddCylinderPart(const vector3& size, const vector3& position) {
    CCylinderCollisionPart* part = new CCylinderCollisionPart;
    part->m_size = size;
    part->SetRadius();
    part->m_position = position;
    return Add(part);
}

bool CCollisionGeometry::ContainsPoint(const vector3& point) const {
    bool inside = false;
    for (int i = 0; !inside && i < m_parts.size(); ++i) {
        const CCollisionPart* part = m_parts[i];
        inside = part->m_active && part->ContainsPoint(point - part->m_position);
    }
    return inside;
}

void CCollisionGeometry::SetAllActive(int active) {
    for (int i = 0; i < m_parts.size(); ++i)
        m_parts[i]->m_active = active;
}
