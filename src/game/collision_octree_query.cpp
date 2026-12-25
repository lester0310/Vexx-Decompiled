#include "game/Q_CollisionOctree.hpp"
#include "game/game_allocator.hpp"

namespace x_std
{
    template<class T> 
    const T & max( const T & x , const T & y );
}

extern "C" {
bool TouchesRay__20CCollisionOctreeNodeCFRC7vector3RC7vector3(const COneWayOctree<CCollisionOctreeNode>* pNode, const vector3& start, const vector3& end);
bool FindCollisionWithRay__Q215CollisionOctree5CFaceCFR10CCollisionRC7vector3RC7vector3(const CollisionOctree::CFace* pFace, CCollision* pCollision, const vector3& start, const vector3& end);
float fn_802256B8(const CCollision* pCollision);
bool MightTouchMovingSphere__20CCollisionOctreeNodeCFRC11CSphereCast(const COneWayOctree<CCollisionOctreeNode>* pNode, const CSphereCast& sphereCast);
bool FindCollisionFromSphere__20CCollisionOctreeNodeCFR10CCollisionRC11CSphereCast(const COneWayOctree<CCollisionOctreeNode>* pNode, CCollision* pCollision, const CSphereCast& sphereCast);
bool FindCollisionFromSphere__16CCollisionOctreeFR10CCollisionPC37COneWayOctree_20CCollisionOctreeNode_RC11CSphereCastRCQ212Intersection4CBox(CCollision& collision,
                 const COneWayOctree<CCollisionOctreeNode>* pNode,
                 const CSphereCast& sphereCast,
                 const Intersection::CBox& box);
bool FindCachedCollisionFromSphere__16CCollisionOctreeFR10CCollisionRC11CSphereCastRC26CCollisionOctreeCachedInfo(CCollision& collision,
                 const CSphereCast& sphereCast,
                 const CCollisionOctreeCachedInfo& cachedInfo);
}

extern float x_sqrt(float);

static inline float x_abs(float v)
{
    float res = v;
    if (res < 0.0f)
        res = -res;
    return res;
}

float CCollisionOctree::SignedDistanceToBoundary(const COneWayOctree<CCollisionOctreeNode>* pNode,
                                                const vector3& point,
                                                float maxDist)
{
    float absMaxDist = x_abs(maxDist);

    if (pNode->m_Bounds.m_Min.X - point.X >= absMaxDist ||
        point.X - pNode->m_Bounds.m_Max.X >= absMaxDist ||
        pNode->m_Bounds.m_Min.Z - point.Z >= absMaxDist ||
        point.Z - pNode->m_Bounds.m_Max.Z >= absMaxDist ||
        pNode->m_Bounds.m_Min.Y - point.Y >= absMaxDist ||
        point.Y - pNode->m_Bounds.m_Max.Y >= absMaxDist)
    {
        return maxDist;
    }

    bool bHasChildren = (s32)pNode->m_Value.m_Flags > 0;
    if (bHasChildren)
    {
        const COneWayOctree<CCollisionOctreeNode>* const* childPtr = pNode->m_Children;
        const COneWayOctree<CCollisionOctreeNode>* const* endChild = childPtr + 7;
        do
        {
            const COneWayOctree<CCollisionOctreeNode>* child = *childPtr++;
            if (child != 0)
            {
                maxDist = SignedDistanceToBoundary(child, point, maxDist);
            }
        } while ((game_ptrdiff_t)childPtr <= (game_ptrdiff_t)endChild);
        return maxDist;
    }

    const CollisionOctree::CFace* const* faceList = pNode->m_Value.m_FaceList;
    for (s32 i = 0; i < (s32)pNode->m_Value.m_FaceCount; i++)
    {
        const CollisionOctree::CFace* face = faceList[i];
        float dist;
        {
            vector3 diff = point - *face->m_Vertices[0];
            dist = diff.Dot(face->m_Normal);
        }

        float absDist = dist;
        if (dist < 0.0f)
            absDist = -dist;

        if (absDist < absMaxDist)
        {
            vector3 projPoint = point - face->m_Normal * dist;

            s32 outsideEdge = -1;
            s32 j = 0;
            while (j < 3)
            {
                const vector3* edgeV0 = face->m_Vertices[j];
                const vector3* edgeV1 = face->m_Vertices[(j + 1) % 3];
                vector3 toPt = projPoint - *edgeV0;
                vector3 edge = *edgeV1 - *edgeV0;

                vector3 cross = face->m_Normal.Cross(edge);
                float side = toPt.Dot(cross);
                if (side > 0.0f)
                {
                    outsideEdge = j;
                    float edgeDot = toPt.Dot(edge);
                    float edgeLenSq = edge.SquaredLength();

                    if (edgeDot <= 0.0f)
                    {
                        vector3 vDiff = point - *edgeV0;
                        float distSq = vDiff.SquaredLength();
                        if (distSq < maxDist * maxDist)
                        {
                            maxDist = x_sqrt(distSq);
                            if (dist < 0.0f)
                                maxDist = -maxDist;
                            absMaxDist = x_abs(maxDist);
                        }
                    }
                    else if (edgeDot >= edgeLenSq)
                    {
                        vector3 vDiff = point - *edgeV1;
                        float distSq = vDiff.SquaredLength();
                        if (distSq < maxDist * maxDist)
                        {
                            maxDist = x_sqrt(distSq);
                            if (dist < 0.0f)
                                maxDist = -maxDist;
                            absMaxDist = x_abs(maxDist);
                        }
                    }
                    else
                    {
                        float pad[6];
                        float dSq = maxDist * maxDist - dist * dist;
                        float sideSq = side * side;
                        if (sideSq <= edgeLenSq * dSq)
                        {
                            maxDist = x_sqrt(dist * dist + sideSq / edgeLenSq);
                            if (dist < 0.0f)
                                maxDist = -maxDist;
                            absMaxDist = x_abs(maxDist);
                        }
                    }
                }

                j++;
                if (outsideEdge >= 0)
                    break;
            }

            if (outsideEdge < 0)
            {
                maxDist = dist;
                absMaxDist = x_abs(maxDist);
            }

        }
    }

    return maxDist;
}

bool CCollisionOctree::FindCollisionWithRay(CCollision& collision,
                                           COneWayOctree<CCollisionOctreeNode>* pNode,
                                           const vector3& start,
                                           const vector3& end)
{
    CCollision localCol;
    volatile s32 dummy[2];
    COneWayOctree<CCollisionOctreeNode>* pNode_r30 = pNode;
    const vector3& r_start = start;
    const vector3& r_end = end;
    CCollision* r_collision = &collision;
    bool bHit = false;

    if (TouchesRay__20CCollisionOctreeNodeCFRC7vector3RC7vector3(pNode_r30, r_start, r_end))
    {
        bool bHasChildren = (s32)pNode_r30->m_Value.m_Flags > 0;
        if (bHasChildren)
        {
            const COneWayOctree<CCollisionOctreeNode>* const* childBase;
            {
                childBase = pNode_r30->m_Children;
            }
            for (s32 i = 0; i < 8; i++)
            {
                COneWayOctree<CCollisionOctreeNode>* child = (COneWayOctree<CCollisionOctreeNode>*)childBase[i];
                if (child != 0)
                {
                    if (FindCollisionWithRay(localCol, child, r_start, r_end))
                    {
                        if (bHit)
                        {
                            const CCollision* pLocal = &localCol;
                            float localDist = fn_802256B8(pLocal);
                            bool bCloser = localDist < fn_802256B8(r_collision);
                            if (!bCloser)
                                goto skip_interior;
                        }
                        *r_collision = localCol;
                    skip_interior:
                        bHit = true;
                    }
                }
            }
        }
        else
        {
            const CollisionOctree::CFace* const* faceList = pNode_r30->m_Value.m_FaceList;
            CollisionOctree::m_DebugCountForRayCastInLeaf++;
            bool leafHit = false;
            for (s32 i = 0; i < (s32)pNode_r30->m_Value.m_FaceCount; i++)
            {
                if (FindCollisionWithRay__Q215CollisionOctree5CFaceCFR10CCollisionRC7vector3RC7vector3(faceList[i], &localCol, r_start, r_end))
                {
                    if (leafHit)
                    {
                        float localDist = fn_802256B8(&localCol);
                        bool bCloser = localDist < fn_802256B8(r_collision);
                        if (!bCloser)
                            goto skip_leaf;
                    }
                    *r_collision = localCol;
                skip_leaf:
                    leafHit = true;
                }
            }

bHit = leafHit;
        }
    }

    return bHit;
}


extern "C" bool FindCollisionFromSphere__16CCollisionOctreeFR10CCollisionPC37COneWayOctree_20CCollisionOctreeNode_RC11CSphereCastRCQ212Intersection4CBox(CCollision& collision,
                            const COneWayOctree<CCollisionOctreeNode>* pNode,
                            const CSphereCast& sphereCast,
                            const Intersection::CBox& box)
{
    CCollision localCol;
    volatile s32 dummy[4];
    bool bHit = false;

    bool bTouch = false;
    if (box.m_Min.X < pNode->m_Bounds.m_Max.X &&
        box.m_Max.X > pNode->m_Bounds.m_Min.X &&
        box.m_Min.Z < pNode->m_Bounds.m_Max.Z &&
        box.m_Max.Z > pNode->m_Bounds.m_Min.Z &&
        box.m_Min.Y < pNode->m_Bounds.m_Max.Y &&
        box.m_Max.Y > pNode->m_Bounds.m_Min.Y)
    {
        bTouch = true;
    }

    if (bTouch)
    {
        if (MightTouchMovingSphere__20CCollisionOctreeNodeCFRC11CSphereCast(pNode, sphereCast))
        {
            bool bHasChildren = (s32)pNode->m_Value.m_Flags > 0;
            if (bHasChildren)
            {
                float bestDist = 100000.0f;
                const COneWayOctree<CCollisionOctreeNode>* const* childPtr = pNode->m_Children;
                const COneWayOctree<CCollisionOctreeNode>* const* endChild = childPtr + 7;
                do
                {
                    const COneWayOctree<CCollisionOctreeNode>* child = *childPtr++;
                    if (child != 0)
                    {
                        if (FindCollisionFromSphere__16CCollisionOctreeFR10CCollisionPC37COneWayOctree_20CCollisionOctreeNode_RC11CSphereCastRCQ212Intersection4CBox(localCol, child, sphereCast, box))
                        {
                            bHit = true;
                            const CCollision* pBest = &localCol;
                            float dist = localCol.m_contact.m_fraction;
                            if (dist < bestDist)
                            {
                                bestDist = dist;
                                collision = *pBest;
                                if (dist <= 0.0f)
                                    return true;
                            }
                        }
                    }
                } while ((game_ptrdiff_t)childPtr <= (game_ptrdiff_t)endChild);
            }
            else
            {
                bHit = FindCollisionFromSphere__20CCollisionOctreeNodeCFR10CCollisionRC11CSphereCast(pNode, &collision, sphereCast);
            }
        }
    }

    return bHit;
}

extern "C" bool FindCachedCollisionFromSphere__16CCollisionOctreeFR10CCollisionRC11CSphereCastRC26CCollisionOctreeCachedInfo(CCollision& collision,
                            const CSphereCast& sphereCast,
                            const CCollisionOctreeCachedInfo& cachedInfo)
{
    CCollision localCol;
    volatile s32 dummy[4];
    float bestDist = 100000.0f;
    bool bHit = false;
    const COneWayOctree<CCollisionOctreeNode>* const* pCur = cachedInfo.m_Nodes;
    if (pCur != cachedInfo.m_Cur)
    {
        do
        {
            const COneWayOctree<CCollisionOctreeNode>* pNode = *pCur;
            if (MightTouchMovingSphere__20CCollisionOctreeNodeCFRC11CSphereCast(pNode, sphereCast))
            {
                if (FindCollisionFromSphere__20CCollisionOctreeNodeCFR10CCollisionRC11CSphereCast(pNode, &localCol, sphereCast))
                {
                    bHit = true;
                    const CCollision* pBest = &localCol;
                    float dist = localCol.m_contact.m_fraction;
                    if (dist < bestDist)
                    {
                        bestDist = dist;
                        collision = *pBest;
                        if (dist <= 0.0f)
                            return true;
                    }
                }
            }
            pCur++;
        } while (pCur != cachedInfo.m_Cur);
    }
    return bHit;
}

extern float x_sqrt(float);

float CCollisionOctree::Radius() const
{
    float d0, d1, maxDistSq, d2, d3, d4, d5, d6, d7;

    d0 = m_Bounds.m_Max.X * m_Bounds.m_Max.X + m_Bounds.m_Max.Y * m_Bounds.m_Max.Y + m_Bounds.m_Max.Z * m_Bounds.m_Max.Z;
    d1 = m_Bounds.m_Max.X * m_Bounds.m_Max.X + m_Bounds.m_Max.Y * m_Bounds.m_Max.Y + m_Bounds.m_Min.Z * m_Bounds.m_Min.Z;
    d2 = m_Bounds.m_Max.X * m_Bounds.m_Max.X + m_Bounds.m_Min.Y * m_Bounds.m_Min.Y + m_Bounds.m_Max.Z * m_Bounds.m_Max.Z;
    d3 = m_Bounds.m_Max.X * m_Bounds.m_Max.X + m_Bounds.m_Min.Y * m_Bounds.m_Min.Y + m_Bounds.m_Min.Z * m_Bounds.m_Min.Z;
    d4 = m_Bounds.m_Min.X * m_Bounds.m_Min.X + m_Bounds.m_Max.Y * m_Bounds.m_Max.Y + m_Bounds.m_Max.Z * m_Bounds.m_Max.Z;
    d5 = m_Bounds.m_Min.X * m_Bounds.m_Min.X + m_Bounds.m_Max.Y * m_Bounds.m_Max.Y + m_Bounds.m_Min.Z * m_Bounds.m_Min.Z;
    d6 = m_Bounds.m_Min.X * m_Bounds.m_Min.X + m_Bounds.m_Min.Y * m_Bounds.m_Min.Y + m_Bounds.m_Max.Z * m_Bounds.m_Max.Z;
    d7 = m_Bounds.m_Min.X * m_Bounds.m_Min.X + m_Bounds.m_Min.Y * m_Bounds.m_Min.Y + m_Bounds.m_Min.Z * m_Bounds.m_Min.Z;

    maxDistSq = x_std::max(d0, d1);
    maxDistSq = x_std::max(maxDistSq, d2);
    maxDistSq = x_std::max(maxDistSq, d3);
    maxDistSq = x_std::max(maxDistSq, d4);
    maxDistSq = x_std::max(maxDistSq, d5);
    maxDistSq = x_std::max(maxDistSq, d6);
    maxDistSq = x_std::max(maxDistSq, d7);

    return x_sqrt(maxDistSq);
}

extern "C" void ListNodesTouchingBox__16CCollisionOctreeFR26CCollisionOctreeCachedInfoPC37COneWayOctree_20CCollisionOctreeNode_(CCollisionOctreeCachedInfo& cachedInfo,
                            const COneWayOctree<CCollisionOctreeNode>* pNode)
{
    const Intersection::CBox& box = cachedInfo.m_Box;
    bool bTouch = false;
    if (box.m_Min.X < pNode->m_Bounds.m_Max.X &&
        box.m_Max.X > pNode->m_Bounds.m_Min.X &&
        box.m_Min.Z < pNode->m_Bounds.m_Max.Z &&
        box.m_Max.Z > pNode->m_Bounds.m_Min.Z &&
        box.m_Min.Y < pNode->m_Bounds.m_Max.Y &&
        box.m_Max.Y > pNode->m_Bounds.m_Min.Y)
    {
        bTouch = true;
    }

    if (!bTouch)
        return;

    bool bHasChildren = (s32)pNode->m_Value.m_Flags > 0;
    if (bHasChildren)
    {
        s32 i = 0;
        if (cachedInfo.m_Cur >= cachedInfo.m_End)
            return;

        const COneWayOctree<CCollisionOctreeNode>* const* childPtr = pNode->m_Children;
        for (; i < 8; )
        {
            const COneWayOctree<CCollisionOctreeNode>* child = *childPtr++;
            if (child != 0)
            {
                ListNodesTouchingBox__16CCollisionOctreeFR26CCollisionOctreeCachedInfoPC37COneWayOctree_20CCollisionOctreeNode_(cachedInfo, child);
            }
            if (++i, cachedInfo.m_Cur >= cachedInfo.m_End)
                return;
        }
    }
    else
    {
        if (cachedInfo.m_Cur >= cachedInfo.m_End)
            return;
        *cachedInfo.m_Cur = pNode;
        cachedInfo.m_Cur++;
    }
}
