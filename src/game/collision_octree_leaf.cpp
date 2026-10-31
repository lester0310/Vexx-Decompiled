#include "game/Q_CollisionOctree.hpp"

extern "C" {
bool fn_801213C0(const CollisionOctree::CFace* pFace, CCollision* pCollision, const CSphereCast& sphereCast);

bool fn_8011DF38(const COneWayOctree<CCollisionOctreeNode>* pNode, CCollision* pCollision, const CSphereCast& sphereCast)
{
    CCollision localCol;
    volatile s32 dummy[4];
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
        if (fn_801213C0(face, &localCol, sphereCast))
        {
            float fraction = localCol.m_Contact.m_Fraction;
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
