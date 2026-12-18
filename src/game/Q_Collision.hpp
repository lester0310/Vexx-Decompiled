#ifndef GAME_Q_COLLISION_HPP
#define GAME_Q_COLLISION_HPP

/**
 * @file Q_Collision.hpp
 * @brief High-level collision query and contact response data structures.
 *
 * Reconstructed and verified for Vexx (GameCube PAL GJXP51).
 *
 * PROVENANCE & GROUND TRUTH EVIDENCE:
 *  - Verified Target DOL Disassembly (build/GJXP51/asm/auto_01_800FE04C_text.s):
 *      0x8011A958 (GetBouncedMovement__10CCollisionCFR7vector3)
 *      0x8011AAD0 (CalculateUnitTangent__10CCollisionCFR7vector3)
 *      0x8011AD40 (SetSourceAndTargetInfo__10CCollisionFPC6CActorPC6CActorRC7vector3RC7vector3)
 *      0x8011AEF4 (CCollision::Reverse)
 *      0x8011B008 (CCollision::Reset)
 *      0x8011B0E4 (SourcePosition__10CCollisionCFv)
 *      0x8011B180 (TargetEdge__10CCollisionCFi)
 *      0x8011B23C (LeftOverMovement__10CCollisionCFv)
 *      0x8011B2B8 (GetLeftOverMovement__10CCollisionCFR7vector3)
 *      0x8011B2F0 (UnitTangent__10CCollisionCFv)
 *      0x8011B344 (FaceNormal__10CCollisionCFv)
 *  - Vexx PS2 ELF .symtab (analysis-notes/runs/root-data/vexx_ps2_funcs.tsv: 0x00263a20 - 0x00264460)
 *  - Quagmire / RedStar default.map (GameEngine:Collision.obj)
 *  - Turok 4 debug binary assert strings (Shared/World/Collision/CollisionResponse.h)
 */

#include "game/view.hpp"

// Platform-standard primitive types
typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef short          s16;

// Forward declarations
class CActor;
class CMaterial;
class CCollisionPart;
class CCollision;
class CSphereCast;
struct sphere;

namespace Intersection
{
    /**
     * @brief Point of contact details between two colliding entities.
     * Evidence:
     *  - CCollision::Reset (0x8011B008) copies 7 words (28 bytes = 0x1C) from CContact into CCollision+0x14.
     *  - Size: 28 bytes (Fraction 4 B + TouchPoint 12 B + Normal 12 B).
     */
    class CContact
    {
    public:
        // CContact();

        f32 Fraction() const { return m_Fraction; }
        void SetFraction(f32 fraction);

        const vector3& TouchPoint() const;
        void SetTouchPoint(const vector3& point);
        vector3& SetTouchPoint();

        const vector3& Normal() const;
        void SetNormal(const vector3& normal);
        vector3& SetNormal();

        vector3 MovePoint(const vector3& v1, const vector3& v2) const;
        void Reverse();

    public:
        // Layout: 28 bytes (0x1C)
        f32     m_Fraction;   // 0x00 (4 bytes)
        vector3 m_TouchPoint; // 0x04 - 0x10 (12 bytes)
        vector3 m_Normal;     // 0x10 - 0x1C (12 bytes)
    };

    /**
     * @brief Axis-aligned bounding box used for intersection tests and culling.
     */
    class CBox
    {
    public:
        // CBox();

        void Enclose(const vector3& point, f32 radius);
        void Enclose(const struct sphere& s);
        void Enclose(const CSphereCast& sphereCast);
        bool MightIntersect(const struct sphere& s) const;

    public:
        // Layout: 24 bytes (0x18)
        vector3 m_Min; // 0x00 - 0x0C (12 bytes)
        vector3 m_Max; // 0x0C - 0x18 (12 bytes)
    };

    class CSphereToSegmentContact
    {
    public:
        CSphereToSegmentContact();
    };
} // namespace Intersection

/**
 * @brief Moving sphere cast parameter definition.
 */
class CSphereCast
{
public:
    CSphereCast();
    CSphereCast(const vector3& start, f32 radius, const vector3& movement);

    void Zero();

public:
    // Layout: 28 bytes (0x1C)
    vector3 m_Start;    // 0x00 - 0x0C (12 bytes)
    f32     m_Radius;   // 0x0C (4 bytes)
    vector3 m_Movement; // 0x10 - 0x1C (12 bytes)
};

/**
 * @brief Multi-step collision response and movement accumulator.
 */
class CCollisionResponse
{
public:
    s32 MovesLeft() const;
    void SetMovesLeft(s32 moves);
    vector3& SetNextMovement();

public:
    s32     m_MovesLeft;
    vector3 m_NextMovement;
};

/**
 * @brief Primary collision query and result container.
 *
 * NOTE: Non-polymorphic struct/class (no vtable).
 *
 * LAYOUT VERIFICATION (Target: GC 32-bit PowerPC, big-endian):
 *  - 0x00: m_Face (const CCollision::CFace*) [Reset: 0x8011B074, FaceNormal: 0x8011B354, Reverse: 0x8011AF68]
 *  - 0x04: m_CollisionFlags / m_Unk04 (s32, set to 1 in Reset: 0x8011B0B4) [Provisional name]
 *  - 0x08 - 0x14: Unused/provisional bytes (12 bytes)
 *  - 0x14 - 0x30: m_Contact (Intersection::CContact, 28 bytes) [Reset: 0x8011B048]
 *      + 0x14: Fraction (f32) [GetBouncedMovement: 0x8011A960, LeftOverMovement: 0x8011B26C]
 *      + 0x18: TouchPoint (vector3, 12 B) [SourcePosition: 0x8011B100, GC Sphere: 0x8011B54C]
 *      + 0x24: Normal (vector3, 12 B) [GetBouncedMovement: 0x8011A96C, SetSourceAndTargetInfo]
 *  - 0x30: m_Source (const CActor*) [SetSourceAndTargetInfo: 0x8011AD68, Reverse: 0x8011AF0C/0x8011AF20]
 *  - 0x34: m_Target (const CActor*) [SetSourceAndTargetInfo: 0x8011AD70, Reverse: 0x8011AF14/0x8011AF24]
 *  - 0x38 - 0x44: m_StartPosition (vector3, 12 B) [SetSourceAndTargetInfo: 0x8011AD8C, SourcePosition: 0x8011B11C]
 *  - 0x44 - 0x50: m_Movement (vector3, 12 B) [SetSourceAndTargetInfo: 0x8011ADA4, GetBouncedMovement: 0x8011A968]
 *  - 0x50: m_Material (const CMaterial*) [SetSourceAndTargetInfo: 0x8011ADB0, Reset: 0x8011B0CC]
 *  - 0x54: m_MaterialTypes (u32) [SetSourceAndTargetInfo: 0x8011ADC0, Reset: 0x8011B0AC, Reverse: 0x8011AFBC]
 *  - 0x58: m_TargetVertexIndex (s32, reset to -1 in Reset: 0x8011B0C0, Reverse: 0x8011AF6C]
 *  - 0x5C: m_TargetEdgeIndex (s32, reset to -1 in Reset: 0x8011B0C4, Reverse: 0x8011AF70, TargetEdge: 0x8011B1A8]
 *  - 0x60: m_SourcePartIndex (s32, reset to -1 in Reset: 0x8011B0C8, swapped in Reverse: 0x8011AF18/0x8011AF28)
 *  - 0x64: m_TargetPartIndex (s32, reset to -1 in Reset: 0x8011B0B0, swapped in Reverse: 0x8011AF1C/0x8011AF2C, TargetEdge: 0x8011B1A4)
 *  Total verified active layout span: 0x00 to 0x68 (104 bytes).
 */
class CCollision
{
public:
    class CFace
    {
    public:
        // CFace();
        s32 MaterialIndex() const;
        u8 FaceFlags() const;

    public:
        s32 m_MaterialIndex;
        u8  m_FaceFlags;
    };

public:
    // CCollision();

    // Reset and lifecycle
    void Reset(const Intersection::CContact* pContact, const CCollision::CFace* pFace);
    void SetToWorst();

    // Source entity and position queries
    void GetSourcePosition(vector3& outPos) const;
    vector3 SourcePosition() const;
    CActor* Source() const;
    const CCollisionPart* SourcePart() const;
    s32 SourcePartIndex() const;
    void SetSourcePartIndex(s32 index);

    // Target entity, part, and vertex/edge queries
    CActor* Target() const;
    void SetTarget(const CActor* pTarget);
    const CCollisionPart* TargetPart() const;
    s32 TargetPartIndex() const;
    void SetTargetPartIndex(s32 index);
    void SetTargetVertexIndex(s32 index);
    void SetTargetEdgeIndex(s32 index);

    vector3 TargetVertex(s32 n) const;
    vector3 TargetEdge(s32 n) const;
    const vector3& TargetLocalVertex(s32 n) const;
    vector3 TargetLocalEdge(s32 n) const;
    bool GetTargetVertexHit(vector3& outPos) const;
    bool GetTargetEdgeHit(vector3& outPos) const;

    // Movement and tangent calculations
    const vector3& Movement() const;
    vector3& SetMovement();
    void SetStartPosition(const vector3& pos);
    vector3 LeftOverMovement() const;
    void GetLeftOverMovement(vector3& outMove) const;
    void GetBouncedMovement(vector3& outMove) const;
    vector3 BouncedMovement() const;
    vector3 UnitTangent() const;
    void CalculateUnitTangent(vector3& outTangent) const;
    void Reverse(const vector3& v);

    // Intersection & Contact
    f32 Fraction() const { return m_Contact.m_Fraction; }
    void SetFraction(f32 fraction);
    bool IsBetter(const CCollision& other) const;
    const Intersection::CContact& Contact() const;
    Intersection::CContact& SetContact();
    const vector3& Normal() const;
    vector3& SetNormal();
    const vector3& TouchPoint() const;
    vector3 FaceNormal() const;

    // Material attributes
    const CMaterial* Material() const;
    void SetMaterial(const CMaterial* pMaterial);
    u32 MaterialTypes() const;
    void SetMaterialTypes(u32 types);

    // Compound setup
    void SetSourceAndTargetInfo(const CActor* pSource, const CActor* pTarget,
                                const vector3& v1, const vector3& v2);

public:
    /*
     * Concrete Evidence-Backed Layout (DOL 0x8011A958 - 0x8011B344):
     */
    const CCollision::CFace* m_Face;              // 0x00 [Reset: 0x8011B074, FaceNormal: 0x8011B354]
    s32                      m_CollisionFlags;    // 0x04 [Reset: 0x8011B0B4 = 1] (provisional name)
    u8                       m_Provisional08[12]; // 0x08 - 0x14 [Provisional padding / unverified]
    Intersection::CContact   m_Contact;            // 0x14 - 0x30 [Reset: 0x8011B048, Fraction at +0x14, TouchPoint at +0x18, Normal at +0x24]
    const CActor*            m_Source;             // 0x30 [SetSourceAndTargetInfo: 0x8011AD68]
    const CActor*            m_Target;             // 0x34 [SetSourceAndTargetInfo: 0x8011AD70]
    vector3                  m_StartPosition;      // 0x38 - 0x44 [SetSourceAndTargetInfo: 0x8011AD8C, SourcePosition: 0x8011B11C]
    vector3                  m_Movement;           // 0x44 - 0x50 [SetSourceAndTargetInfo: 0x8011ADA4, GetBouncedMovement: 0x8011A968]
    const CMaterial*         m_Material;           // 0x50 [SetSourceAndTargetInfo: 0x8011ADB0, Reset: 0x8011B0CC]
    u32                      m_MaterialTypes;      // 0x54 [SetSourceAndTargetInfo: 0x8011ADC0, Reset: 0x8011B0AC]
    s32                      m_TargetVertexIndex;  // 0x58 [Reset: 0x8011B0C0 = -1, Reverse: 0x8011AF6C]
    s32                      m_TargetEdgeIndex;    // 0x5C [Reset: 0x8011B0C4 = -1, TargetEdge: 0x8011B1A8]
    s32                      m_SourcePartIndex;    // 0x60 [Reset: 0x8011B0C8 = -1, Reverse: 0x8011AF18/0x8011AF28]
    s32                      m_TargetPartIndex;    // 0x64 [Reset: 0x8011B0B0 = -1, TargetEdge: 0x8011B1A4]
    // Remaining trailing fields/flags (e.g. m_HasMovement) are unverified in this TU slice.
};

#endif // GAME_Q_COLLISION_HPP
