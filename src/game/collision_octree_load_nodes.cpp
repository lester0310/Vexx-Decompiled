#include "game/Q_CollisionOctree.hpp"

// Forward declarations
class Iff;

extern "C" {
int chunkLength__3IffFv(void* pIff);
void readS32_pointer(void* pIff, void* pDest, int count);
void* __nwa__FUiPCci(unsigned int size, const char* file, int line);
void fn_802477E8(void* pNode);
void fn_8024F7DC(void* pAllocator, void* pPtr);
}

/**
 * @brief CCollisionOctree::LoadOctreeNodes (0x8011E8DC, 964 B)
 *
 * Reads OcNo chunk from MTF Iff format and builds the hierarchical octree node table.
 */
extern "C" void fn_8011E8DC(CCollisionOctree* self, void* pIff)
{
    int chunkLen = chunkLength__3IffFv(pIff);
    int nodeCount = 0;
    readS32_pointer(pIff, &nodeCount, 1);
    chunkLen -= 4;

    self->m_NodeCount = nodeCount;
    unsigned int tableSize = (unsigned int)nodeCount * 0x44;
    void* nodeMem = __nwa__FUiPCci(tableSize + 8, "CollisionOctree.cpp", 512);

    COneWayOctree<CCollisionOctreeNode>* nodes = 0;
    if (nodeMem != 0)
    {
        *(int*)nodeMem = nodeCount;
        nodes = (COneWayOctree<CCollisionOctreeNode>*)((char*)nodeMem + 8);
        for (int i = 0; i < nodeCount; ++i)
        {
            fn_802477E8(&nodes[i]);
        }
    }

    self->m_NodeTable = nodes;
    self->m_MemoryUsage.m_NodeBytes += tableSize;
    self->m_MemoryUsage.m_TotalBytes += tableSize;
}
