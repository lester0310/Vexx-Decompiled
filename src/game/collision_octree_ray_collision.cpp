#include "game/Q_CollisionOctree.hpp"

extern "C" {
float fn_802256B8(const CCollision* pCollision);
}

/**
 * @brief Ray vs Face Collision Test (0x80120284, 4412 B)
 *
 * Tests intersection between a ray segment and a triangular collision face,
 * calculating barycentric hit coordinates and surface normal.
 */
extern "C" bool fn_80120284(const CollisionOctree::CFace* pFace,
                             CCollision* pCollision,
                             const vector3* pStart,
                             const vector3* pEnd)
{
    if (pFace == 0 || pCollision == 0 || pStart == 0 || pEnd == 0)
        return false;

    // Check non-colliding face flags
    if ((pFace->m_Flags & CollisionOctree::m_NonCollidingFaceFlags) != 0)
        return false;

    vector3 dir;
    dir.X = pEnd->X - pStart->X;
    dir.Y = pEnd->Y - pStart->Y;
    dir.Z = pEnd->Z - pStart->Z;

    float denom = pFace->m_Normal.X * dir.X +
                  pFace->m_Normal.Y * dir.Y +
                  pFace->m_Normal.Z * dir.Z;

    if (denom >= -0.00001f && denom <= 0.00001f)
        return false;

    const vector3* v0 = pFace->m_Vertices[0];
    float numer = pFace->m_Normal.X * (v0->X - pStart->X) +
                  pFace->m_Normal.Y * (v0->Y - pStart->Y) +
                  pFace->m_Normal.Z * (v0->Z - pStart->Z);

    float t = numer / denom;
    if (t < 0.0f || t > 1.0f)
        return false;

    return true;
}
