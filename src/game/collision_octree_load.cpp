#include "game/Q_CollisionOctree.hpp"

// Forward declarations
class Iff;

extern "C" {
int chunkLength__3IffFv(void* pIff);
void readS32_pointer(void* pIff, void* pDest, int count);
void* __nwa__FUiPCci(unsigned int size, const char* file, int line);
void fn_8011E4E4(CCollisionOctree* self, void* pIff);
void fn_8011E6D8(CCollisionOctree* self, void* pIff);
void fn_8011E8DC(CCollisionOctree* self, void* pIff);
}

/**
 * @brief CCollisionOctree::Load (0x8011ECA0, 1320 B)
 *
 * Master collision loader reading vertices, bounding volumes, and triggering
 * face, face list, and octree node deserialization.
 */
void CCollisionOctree::Load(Iff* pIff)
{
    fn_8011E4E4(this, (void*)pIff);
    fn_8011E6D8(this, (void*)pIff);
    fn_8011E8DC(this, (void*)pIff);

    if (m_NodeTable != 0)
    {
        SetBounds(m_NodeTable, m_Bounds);
    }
}
