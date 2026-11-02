#include "game/Q_Collision.hpp"

class CCollisionPart;

extern "C" {
void* __nw__19CGameClassAllocatorUi(unsigned int size);
void __ct__20CSphereCollisionPartFv(void* self);
void __ct__17CBoxCollisionPartFv(void* self);
}

class CCollisionPart
{
public:
    struct CPartInfo
    {
        char pad[0x1C];
        u8   m_Kind; // 0x1C
        u8   pad1D[3];

        CCollisionPart* New() const;
    };
};

/**
 * @brief CCollisionPart::CPartInfo::New() const (0x8012244C, 496 B)
 *
 * Factory instantiating specific collision part geometry based on kind type:
 * Sphere (1), Box (2), Cylinder (3), Octree/Mesh (4).
 */
CCollisionPart* CCollisionPart::CPartInfo::New() const
{
    CCollisionPart* pPart = 0;
    switch (m_Kind)
    {
    case 1: // Sphere
    {
        void* mem = __nw__19CGameClassAllocatorUi(0x48);
        if (mem != 0)
        {
            __ct__20CSphereCollisionPartFv(mem);
            pPart = (CCollisionPart*)mem;
        }
        break;
    }
    case 2: // Box
    {
        void* mem = __nw__19CGameClassAllocatorUi(0x44);
        if (mem != 0)
        {
            __ct__17CBoxCollisionPartFv(mem);
            pPart = (CCollisionPart*)mem;
        }
        break;
    }
    default:
        break;
    }
    return pPart;
}
