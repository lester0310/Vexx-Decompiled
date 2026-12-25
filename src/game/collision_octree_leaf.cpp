#include "game/Q_CollisionOctree.hpp"

extern "C" {
bool FindCollisionFromSphere__Q215CollisionOctree5CFaceCFR10CCollisionRC11CSphereCast(const CollisionOctree::CFace* pFace, CCollision* pCollision, const CSphereCast& sphereCast);

bool FindCollisionFromSphere__20CCollisionOctreeNodeCFR10CCollisionRC11CSphereCast(const COneWayOctree<CCollisionOctreeNode>* pNode, CCollision* pCollision, const CSphereCast& sphereCast)
{
    CCollision localCol;
    s32 faceCount = pNode->m_Value.m_FaceCount;
    const CollisionOctree::CFace* const* faceList = pNode->m_Value.m_FaceList;
    const CollisionOctree::CFace* const* faceEnd = faceList + faceCount;
    const CollisionOctree::CFace* const* facePtr = faceList;
    CollisionOctree::m_DebugCountForSphereCastInLeaf++;
    bool bHit = false;
    float bestFraction = 100000.0f;

    while (facePtr < faceEnd)
    {
        const CollisionOctree::CFace* face = *facePtr;
        if (FindCollisionFromSphere__Q215CollisionOctree5CFaceCFR10CCollisionRC11CSphereCast(face, &localCol, sphereCast))
        {
            float fraction = localCol.m_contact.m_fraction;
            bHit = true;
            const CCollision* pBest = &localCol;
            if (fraction < bestFraction)
            {
                bestFraction = fraction;
                *pCollision = *pBest;
                if (fraction <= 0.0f)
                    break;
            }
        }
        facePtr++;
    }

    return bHit;
}
}
