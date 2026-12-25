#include "game/Q_CollisionOctree.hpp"

extern "C" {
bool MightTouchMovingSphere__20CCollisionOctreeNodeCFRC11CSphereCast(const COneWayOctree<CCollisionOctreeNode>* pNode, const CSphereCast& sphereCast)
{
    float radius = sphereCast.m_Radius;
    const vector3& movement = sphereCast.m_Movement;

    float minX = pNode->m_Bounds.m_Min.X - radius;
    float maxX = pNode->m_Bounds.m_Max.X + radius;
    float minY = pNode->m_Bounds.m_Min.Y - radius;
    float maxY = pNode->m_Bounds.m_Max.Y + radius;
    float minZ = pNode->m_Bounds.m_Min.Z - radius;
    float maxZ = pNode->m_Bounds.m_Max.Z + radius;

    float endY = sphereCast.m_Start.Y + movement.Y;
    float endX = sphereCast.m_Start.X + movement.X;
    float endZ = sphereCast.m_Start.Z + movement.Z;
    vector3 end;
    end.X = endX;
    end.Y = endY;
    end.Z = endZ;

    CollisionOctree::m_DebugCountForSphereLeafCheck++;

    if ((sphereCast.m_Start.X >= minX && sphereCast.m_Start.X <= maxX &&
         sphereCast.m_Start.Y >= minY && sphereCast.m_Start.Y <= maxY &&
         sphereCast.m_Start.Z >= minZ && sphereCast.m_Start.Z <= maxZ) ||
        (end.X >= minX && end.X <= maxX &&
         end.Y >= minY && end.Y <= maxY &&
         end.Z >= minZ && end.Z <= maxZ))
    {
        CollisionOctree::m_DebugCountForEarlyOutSphereLeafCheck++;
        return true;
    }

    // Plane 1: X = minX
    float dStartXMin = sphereCast.m_Start.X - minX;
    float dEndXMin = end.X - minX;
    if (dStartXMin * dEndXMin < 0.0f)
    {
        float t = dStartXMin / (dStartXMin - dEndXMin);
        float y = sphereCast.m_Start.Y + t * (end.Y - sphereCast.m_Start.Y);
        if (y >= minY && y <= maxY)
        {
            float z = sphereCast.m_Start.Z + t * (end.Z - sphereCast.m_Start.Z);
            if (z >= minZ && z <= maxZ)
                return true;
        }
    }
    else if (dStartXMin < 0.0f)
    {
        return false;
    }

    // Plane 2: X = maxX
    float dStartXMax = sphereCast.m_Start.X - maxX;
    float dEndXMax = end.X - maxX;
    if (dStartXMax * dEndXMax < 0.0f)
    {
        float t = dStartXMax / (dStartXMax - dEndXMax);
        float y = sphereCast.m_Start.Y + t * (end.Y - sphereCast.m_Start.Y);
        if (y >= minY && y <= maxY)
        {
            float z = sphereCast.m_Start.Z + t * (end.Z - sphereCast.m_Start.Z);
            if (z >= minZ && z <= maxZ)
                return true;
        }
    }
    else if (dStartXMax > 0.0f)
    {
        return false;
    }

    // Plane 3: Z = minZ
    float dStartZMin = sphereCast.m_Start.Z - minZ;
    float dEndZMin = end.Z - minZ;
    if (dStartZMin * dEndZMin < 0.0f)
    {
        float t = dStartZMin / (dStartZMin - dEndZMin);
        float y = sphereCast.m_Start.Y + t * (end.Y - sphereCast.m_Start.Y);
        if (y >= minY && y <= maxY)
        {
            float x = sphereCast.m_Start.X + t * (end.X - sphereCast.m_Start.X);
            if (x >= minX && x <= maxX)
                return true;
        }
    }
    else if (dStartZMin < 0.0f)
    {
        return false;
    }

    // Plane 4: Z = maxZ
    float dStartZMax = sphereCast.m_Start.Z - maxZ;
    float dEndZMax = end.Z - maxZ;
    if (dStartZMax * dEndZMax < 0.0f)
    {
        float t = dStartZMax / (dStartZMax - dEndZMax);
        float y = sphereCast.m_Start.Y + t * (end.Y - sphereCast.m_Start.Y);
        if (y >= minY && y <= maxY)
        {
            float x = sphereCast.m_Start.X + t * (end.X - sphereCast.m_Start.X);
            if (x >= minX && x <= maxX)
                return true;
        }
    }
    else if (dStartZMax > 0.0f)
    {
        return false;
    }

    // Plane 5: Y = minY
    float dStartYMin = sphereCast.m_Start.Y - minY;
    float dEndYMin = end.Y - minY;
    if (dStartYMin * dEndYMin < 0.0f)
    {
        float t = dStartYMin / (dStartYMin - dEndYMin);
        float x = sphereCast.m_Start.X + t * (end.X - sphereCast.m_Start.X);
        if (x >= minX && x <= maxX)
        {
            float z = sphereCast.m_Start.Z + t * (end.Z - sphereCast.m_Start.Z);
            if (z >= minZ && z <= maxZ)
                return true;
        }
    }
    else if (dStartYMin < 0.0f)
    {
        return false;
    }

    // Plane 6: Y = maxY
    float dStartYMax = sphereCast.m_Start.Y - maxY;
    float dEndYMax = end.Y - maxY;
    if (dStartYMax * dEndYMax < 0.0f)
    {
        float t = dStartYMax / (dStartYMax - dEndYMax);
        float x = sphereCast.m_Start.X + t * (end.X - sphereCast.m_Start.X);
        if (x >= minX && x <= maxX)
        {
            float z = sphereCast.m_Start.Z + t * (end.Z - sphereCast.m_Start.Z);
            if (z >= minZ && z <= maxZ)
                return true;
        }
    }
    else if (dStartYMax > 0.0f)
    {
        return false;
    }

    return false;
}
}
