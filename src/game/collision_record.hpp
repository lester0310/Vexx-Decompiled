#ifndef GAME_COLLISION_RECORD_HPP
#define GAME_COLLISION_RECORD_HPP
// CCollision: the result of one collision test (104 bytes). Its functions are in collision.cpp.
//
// Class and function names are from the PS2 build. INFERRED: the names of the fields come from what the code does with them.
// The file that includes this needs a complete vector3 first. The files have their own forms of that class.

class CActor;
class CMaterial;

namespace Intersection {
// Where a moving object touches a surface
struct CContact {
    float m_fraction;               // 0: of the movement, before the contact
    vector3 m_touchPoint;           // 4
    vector3 m_normal;               // 16

    float Fraction() const { return m_fraction; }
    void Reset() __asm__("Reset__Q212Intersection8CContactFv");
    void MovePoint(vector3& out, const vector3& start, const vector3& movement) const __asm__("GetSourcePosition__10CCollisionCFR7vector3");
    void Reverse();
};
}

class CCollision {
public:
    struct CFace {
        vector3 m_normal;               // 0
        const vector3* m_vertices[3];   // 12
        // One 32-bit number from the file. The order of its parts in memory depends on the byte order of the processor.
#ifdef TARGET_GC
        unsigned char m_byte24;         // 24
        unsigned char m_flags;          // 25
        unsigned short m_materialIndex; // 26: counted from 1
#else
        unsigned short m_materialIndex;
        unsigned char m_flags;
        unsigned char m_byte24;
#endif
    };

    const CFace* m_face;                // 0
    int m_hit;                          // 4
    int unknown8[3];
    Intersection::CContact m_contact;   // 20
    CActor* m_source;                   // 48
    CActor* m_target;                   // 52
    vector3 m_start;                    // 56
    vector3 m_movement;                 // 68
    CMaterial* m_material;              // 80
    int m_materialTypes;                // 84
    int m_targetVertex;                 // 88: below 0 when no vertex was hit
    int m_targetEdge;                   // 92: below 0 when no edge was hit
    int m_sourcePart;                   // 96
    int m_targetPart;                   // 100

    float Fraction() const { return m_contact.m_fraction; }
    const vector3& TouchPoint() const { return m_contact.m_touchPoint; }
    const vector3& Normal() const { return m_contact.m_normal; }
    CActor* Target() const { return m_target; }
    const CMaterial* Material() const { return m_material; }
    int MaterialTypes() const { return m_materialTypes; }
    vector3& SetMovement() { return m_movement; }

    void Reset(const Intersection::CContact* contact, const CFace* face);
    void Reverse(const vector3& start);
    void SetSourceAndTargetInfo(const CActor* source, const CActor* target, const vector3& start, const vector3& movement);
    vector3 SourcePosition() const;
    vector3 TargetEdge(int edge) const;
    vector3 FaceNormal() const;
    vector3 LeftOverMovement() const;
    void GetLeftOverMovement(vector3& out) const;
    vector3 BouncedMovement() const;
    void GetBouncedMovement(vector3& out) const;
    vector3 UnitTangent() const;
    void CalculateUnitTangent(vector3& out) const;
};

#endif
