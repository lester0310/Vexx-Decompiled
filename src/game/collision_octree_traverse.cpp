#include "game/Q_CollisionOctree.hpp"

/**
 * @brief CCollisionOctree recursive traversal helper (0x8011F39C, 740 B)
 *
 * Traverses octree hierarchy to perform bounded spatial tests.
 */
extern "C" bool fn_8011F39C(const COneWayOctree<CCollisionOctreeNode>* pNode,
                             const vector3* pPoint,
                             float radius)
{
    if (pNode == 0)
        return false;

    if (pPoint->X + radius < pNode->m_Bounds.m_Min.X ||
        pPoint->X - radius > pNode->m_Bounds.m_Max.X ||
        pPoint->Y + radius < pNode->m_Bounds.m_Min.Y ||
        pPoint->Y - radius > pNode->m_Bounds.m_Max.Y ||
        pPoint->Z + radius < pNode->m_Bounds.m_Min.Z ||
        pPoint->Z - radius > pNode->m_Bounds.m_Max.Z)
    {
        return false;
    }

    if (pNode->m_Value.m_Flags != 0)
    {
        for (int i = 0; i < OCTANTS_TOTAL; ++i)
        {
            if (pNode->m_Children[i] != 0)
            {
                if (fn_8011F39C(pNode->m_Children[i], pPoint, radius))
                    return true;
            }
        }
    }

    return true;
}
