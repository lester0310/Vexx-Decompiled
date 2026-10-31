#include "game/Q_CollisionOctree.hpp"

namespace x_std
{
    template<class T> 
    const T & max( const T & x , const T & y )
    {
        return x < y ? y : x;
    }
}

extern float x_sqrt(float);

float CCollisionOctree::Radius() const
{
    float d0, d1, maxDistSq, d2, d3, d4, d5, d6, d7;

    float minX = m_Bounds.m_Min.X;
    float minY = m_Bounds.m_Min.Y;
    float maxX = m_Bounds.m_Max.X;
    float maxY = m_Bounds.m_Max.Y;
    float minZ = m_Bounds.m_Min.Z;
    float maxZ = m_Bounds.m_Max.Z;

    minX *= minX;
    minY *= minY;
    maxX *= maxX;
    maxY *= maxY;

    float xy0 = minX + minY;
    minY = maxX + minY;
    minX = minX + maxY;
    maxX = maxX + maxY;

    minZ *= minZ;
    d7 = xy0 + minZ;
    d1 = maxX + minZ;
    d3 = minY + minZ;
    d5 = minX + minZ;

    maxZ *= maxZ;
    d6 = xy0 + maxZ;
    d0 = maxX + maxZ;
    d2 = minY + maxZ;
    d4 = minX + maxZ;

    maxDistSq = x_std::max(d0, d1);
    maxDistSq = x_std::max(maxDistSq, d2);
    maxDistSq = x_std::max(maxDistSq, d3);
    maxDistSq = x_std::max(maxDistSq, d4);
    maxDistSq = x_std::max(maxDistSq, d5);
    maxDistSq = x_std::max(maxDistSq, d6);
    maxDistSq = x_std::max(maxDistSq, d7);

    return x_sqrt(maxDistSq);
}

extern "C" void fn_8012015C(CCollisionOctreeCachedInfo& cachedInfo,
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
                fn_8012015C(cachedInfo, child);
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
