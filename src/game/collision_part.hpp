#ifndef GAME_COLLISION_PART_HPP
#define GAME_COLLISION_PART_HPP
// CCollisionPart: one part of the collision geometry of an actor (56 bytes), and its four kinds.
//
// Class and function names are from the PS2 build. INFERRED: the names of the fields come from what the code does with them.
// The file that includes this needs complete classes vector3, x_std::string and CGameClassAllocator first (the files have their own forms).

class CCollision;
class CCollisionOctree;
class CTextFileParser;
struct color;

class CCollisionPart : public CGameClassAllocator {     // the empty base class takes the first 4 bytes
public:
    enum KindType { KIND_NONE, KIND_SPHERE, KIND_BOX, KIND_CYLINDER, KIND_OCTREE };

    struct CPartInfo {
        vector3 m_position;             // 0
        vector3 m_size;                 // 12
        short m_bone;                   // 24: or less than 0
        short m_hotPoint;               // 26: or less than 0
        unsigned char m_kind;           // 28: KindType
        unsigned char m_flags;          // 29
        int m_materialTypes;            // 32
        x_std::string m_name;           // 36

        CPartInfo();
        CCollisionPart* New() const;
        int ParseProperty(CTextFileParser& parser);
    };

    CPartInfo m_info;                   // 4
    float m_radius;                     // 44
    unsigned char m_isActive;           // 48
    unsigned char m_isSolid;            // 49
    // 52: table of virtual functions (0x802B1040)

    CCollisionPart(KindType kind);
    void Initialize();
    virtual ~CCollisionPart();                                                                                                  // 1
    virtual void SetRadius(float radius);                                                                                       // 2
    virtual void SetRadius() = 0;                                                                                               // 3
    virtual bool FindCollision(CCollision& collision, const vector3& start, const vector3& movement, float radius) const = 0;   // 4
    virtual float SignedDistanceToBoundary(const vector3& point) const = 0;                                                     // 5
    virtual bool ContainsPoint(const vector3& point) const;                                                                     // 6
    virtual bool TestIntersectionWithSphere(const vector3& center, float radius) const;                                         // 7
    virtual bool FindIntersectionWithSphere(vector3& closest, const vector3& center, float radius) const = 0;                   // 8
    virtual void Render(color lines) const = 0;                                                                                 // 9
};
#endif
