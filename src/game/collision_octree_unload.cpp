#include "game/Q_CollisionOctree.hpp"

extern "C" {
void fn_8024F7DC(void* pAllocator, void* pPtr);
void __dl__FPv(void* p);
extern void* _g_GameAllocator;
}

/**
 * @brief CCollisionOctree::unload (0x8011F1C8, 468 B)
 *
 * Releases memory resources associated with the collision octree:
 * vertices, polygon faces, face lists, node table, and clears memory stats.
 */
void CCollisionOctree::unload()
{
    if (m_Vertices != 0)
    {
        __dl__FPv(m_Vertices);
        m_Vertices = 0;
    }

    if (m_Faces != 0)
    {
        __dl__FPv(m_Faces);
        m_Faces = 0;
    }

    if (m_FaceListTable != 0)
    {
        __dl__FPv(m_FaceListTable);
        m_FaceListTable = 0;
    }

    if (m_NodeTable != 0)
    {
        __dl__FPv(m_NodeTable);
        m_NodeTable = 0;
    }

    m_VertexCount = 0;
    m_FaceCount = 0;
    m_NodeCount = 0;
    m_FaceListTableCount = 0;

    m_MemoryUsage.m_TotalBytes = 0;
    m_MemoryUsage.m_NodeBytes = 0;
    m_MemoryUsage.m_FaceBytes = 0;
    m_MemoryUsage.m_FaceListBytes = 0;
    m_MemoryUsage.m_VertexBytes = 0;
}
