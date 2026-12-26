#ifndef GAME_COLLISION_GEOMETRY_CLASS_HPP
#define GAME_COLLISION_GEOMETRY_CLASS_HPP
// CCollisionGeometry: the list of the collision parts of an actor (24 bytes)
// Class and function names are from the PS2 build. INFERRED: the names of the fields.
// Include collision_part_kinds.hpp first. Max() is a function of the file that includes this.

class CActor;
class CCollision;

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
    void erase(CCollisionPart** part) __asm__("erase__Q25x_std64vector_P14CCollisionPart_Q25x_std28allocator_P14CCollisionPart__FPP14CCollisionPart");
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
    CCollisionPart* const& Part(uint index) const { return m_parts[index]; }
    CCollisionPart* AddSpherePart(float radius);
    void AddSphereParts(int count, float radius);
    CCollisionPart* AddEllipsoidPart(const vector3& radii);
    CCollisionPart* AddCylinderPart(const vector3& size);
    CCollisionPart* AddCylinderPart(const vector3& size, const vector3& position);
    bool ContainsPoint(const vector3& point) const;
    void SetAllActive(int active);
    CCollisionPart* AddBoxPart(const vector3& size);
    bool FindClosestBlockingCollisionFromSphere(CCollision& collision, const CActor& actor, const vector3& start, const vector3& movement,
                                                float radius) const;
    bool FindClosestBlockingCollisionFromSphere(CCollision& collision, const CActor& actor, const vector3& start, const vector3& movement,
                                                float radius, uint kinds) const;
    float SignedDistanceToBoundary(const vector3& point) const;
    int ClosestPartWhichIntersectsSphere(vector3& closest, const vector3& center, float radius, const CActor& actor, uint kinds) const;


    CCollisionPart* Add(CCollisionPart* part) {
        m_parts.push_back(part);
        m_radius = Max(m_radius, part->m_info.m_position.Length() + part->m_radius);
        return part;
    }

    float m_radius;    // 4
    PartList m_parts;  // 8
};
#endif
