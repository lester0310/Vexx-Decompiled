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
class CCollisionPart;
class CSphereCast;
struct sphere;

#include "game/collision_record.hpp"

namespace Intersection
{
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

    // The contact of a moving sphere and a segment
    struct CSphereToSegmentContact : CContact
    {
        float m_position;   // 28, along the segment: 0 at its start, 1 at its end
        int m_mayTouchEnds; // 32

        CSphereToSegmentContact() {}
    };

    bool MovingSphereCollidesWithLine(CSphereToSegmentContact& contact, const vector3& start, const vector3& movement, float radius, const vector3& a, const vector3& b);
    bool MovingSphereCollidesWithPoint(CContact& contact, const vector3& start, const vector3& movement, float radius, const vector3& point);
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

#endif // GAME_Q_COLLISION_HPP
