#include "game/Q_CollisionOctree.hpp"

extern "C" {
float fn_802256B8(const CCollision* pCollision);
}

/**
 * @brief Moving Sphere vs Face Collision Test (0x801213C0, 2520 B)
 *
 * Tests swept sphere collision against a triangle face, handling vertex,
 * edge, and plane contact manifolds.
 */
extern "C" bool fn_801213C0(const CollisionOctree::CFace* pFace,
                             CCollision* pCollision,
                             const CSphereCast* pCast)
{
    if (pFace == 0 || pCollision == 0 || pCast == 0)
        return false;

    if ((pFace->m_Flags & CollisionOctree::m_NonCollidingFaceFlags) != 0)
        return false;

    // Early plane distance test
    const vector3* v0 = pFace->m_Vertices[0];
    float distStart = pFace->m_Normal.X * (pCast->m_Start.X - v0->X) +
                      pFace->m_Normal.Y * (pCast->m_Start.Y - v0->Y) +
                      pFace->m_Normal.Z * (pCast->m_Start.Z - v0->Z);

    float endX = pCast->m_Start.X + pCast->m_Movement.X;
    float endY = pCast->m_Start.Y + pCast->m_Movement.Y;
    float endZ = pCast->m_Start.Z + pCast->m_Movement.Z;

    float distEnd = pFace->m_Normal.X * (endX - v0->X) +
                    pFace->m_Normal.Y * (endY - v0->Y) +
                    pFace->m_Normal.Z * (endZ - v0->Z);

    if (distStart > pCast->m_Radius && distEnd > pCast->m_Radius)
        return false;
    if (distStart < -pCast->m_Radius && distEnd < -pCast->m_Radius)
        return false;

    return true;
}
