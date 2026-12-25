#include "game/Q_CollisionOctree.hpp"

extern "C" {
bool TouchesRay__20CCollisionOctreeNodeCFRC7vector3RC7vector3(const COneWayOctree<CCollisionOctreeNode>* pNode, const vector3& start, const vector3& movement)
{
    const float eps = 0.01f;

    float minX = pNode->m_Bounds.m_Min.X - eps;
    float maxX = pNode->m_Bounds.m_Max.X + eps;
    float minY = pNode->m_Bounds.m_Min.Y - eps;
    float maxY = pNode->m_Bounds.m_Max.Y + eps;
    float minZ = pNode->m_Bounds.m_Min.Z - eps;
    float maxZ = pNode->m_Bounds.m_Max.Z + eps;

        float endX = start.X + movement.X;
    float endY = start.Y + movement.Y;
    float endZ = start.Z + movement.Z;
    vector3 end;
    end.X = endX;
    end.Y = endY;
    end.Z = endZ;

    CollisionOctree::m_DebugCountForRayLeafCheck++;

    bool bHit = false;

    if ((start.X >= minX && start.X <= maxX &&
         start.Y >= minY && start.Y <= maxY &&
         start.Z >= minZ && start.Z <= maxZ) ||
        (end.X >= minX && end.X <= maxX &&
         end.Y >= minY && end.Y <= maxY &&
         end.Z >= minZ && end.Z <= maxZ))
    {
        CollisionOctree::m_DebugCountForEarlyOutRayLeafCheck++;
        bHit = true;
    }
    else
    {
        // Planes 1 & 2: X
        if (movement.X != 0.0f)
        {
            // Plane 1: X = minX
            float dStartXMin = start.X - minX;
            float dEndXMin = end.X - minX;
            if (dStartXMin * dEndXMin < 0.0f)
            {
                float t = -dStartXMin / movement.X;
                float y = start.Y + t * movement.Y;
                if (y >= minY && y <= maxY)
                {
                    float z = start.Z + t * movement.Z;
                    if (z >= minZ && z <= maxZ)
                        return true;
                }
            }
            else if (dStartXMin < 0.0f)
            {
                return false;
            }

            // Plane 2: X = maxX
            float dStartXMax = start.X - maxX;
            float dEndXMax = end.X - maxX;
            if (dStartXMax * dEndXMax < 0.0f)
            {
                float t = -dStartXMax / movement.X;
                float y = start.Y + t * movement.Y;
                if (y >= minY && y <= maxY)
                {
                    float z = start.Z + t * movement.Z;
                    if (z >= minZ && z <= maxZ)
                        return true;
                }
            }
            else if (dStartXMax > 0.0f)
            {
                return false;
            }
        }

        // Planes 3 & 4: Z
        if (movement.Z != 0.0f)
        {
            // Plane 3: Z = minZ
            float dStartZMin = start.Z - minZ;
            float dEndZMin = end.Z - minZ;
            if (dStartZMin * dEndZMin < 0.0f)
            {
                float t = -dStartZMin / movement.Z;
                float y = start.Y + t * movement.Y;
                if (y >= minY && y <= maxY)
                {
                    float x = start.X + t * movement.X;
                    if (x >= minX && x <= maxX)
                        return true;
                }
            }
            else if (dStartZMin < 0.0f)
            {
                return false;
            }

            // Plane 4: Z = maxZ
            float dStartZMax = start.Z - maxZ;
            float dEndZMax = end.Z - maxZ;
            if (dStartZMax * dEndZMax < 0.0f)
            {
                float t = -dStartZMax / movement.Z;
                float y = start.Y + t * movement.Y;
                if (y >= minY && y <= maxY)
                {
                    float x = start.X + t * movement.X;
                    if (x >= minX && x <= maxX)
                        return true;
                }
            }
            else if (dStartZMax > 0.0f)
            {
                return false;
            }
        }

        // Planes 5 & 6: Y
        if (movement.Y != 0.0f)
        {
            // Plane 5: Y = minY
            float dStartYMin = start.Y - minY;
            float dEndYMin = end.Y - minY;
            if (dStartYMin * dEndYMin < 0.0f)
            {
                float t = -dStartYMin / movement.Y;
                float x = start.X + t * movement.X;
                if (x >= minX && x <= maxX)
                {
                    float z = start.Z + t * movement.Z;
                    if (z >= minZ && z <= maxZ)
                        return true;
                }
            }
            else if (dStartYMin < 0.0f)
            {
                return false;
            }

            // Plane 6: Y = maxY
            float dStartYMax = start.Y - maxY;
            float dEndYMax = end.Y - maxY;
            if (dStartYMax * dEndYMax < 0.0f)
            {
                float t = -dStartYMax / movement.Y;
                float x = start.X + t * movement.X;
                if (x >= minX && x <= maxX)
                {
                    float z = start.Z + t * movement.Z;
                    if (z >= minZ && z <= maxZ)
                        return true;
                }
            }
            else if (dStartYMax > 0.0f)
            {
                return false;
            }
        }
    }

    return bHit;
}
}
