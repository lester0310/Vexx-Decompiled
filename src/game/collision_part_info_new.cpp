#include "game/Q_Collision.hpp"
#include "game/game_allocator.hpp"

class CCollisionOctree;
class CCollisionPart;
class CSphereCollisionPart;
class CBoxCollisionPart;
class CCylinderCollisionPart;
class COctreeCollisionPart;

extern "C" {
extern const float lbl_8026E210;
void* __as__Q25x_std6stringFRCQ25x_std6string(void* self, const void* other);
CSphereCollisionPart* __ct__20CSphereCollisionPartFv(void* self);
CBoxCollisionPart* __ct__17CBoxCollisionPartFv(void* self);
CCylinderCollisionPart* __ct__22CCylinderCollisionPartFv(void* self);
COctreeCollisionPart* __ct__20COctreeCollisionPartFPC16CCollisionOctree(void* self, const CCollisionOctree* octree);
}

namespace x_std {
class string {
public:
    inline string& operator=(const string& other)
    {
        __as__Q25x_std6stringFRCQ25x_std6string(this, &other);
        return *this;
    }
private:
    char* m_Data;
};
}

class CCollisionPart : public CGameClassAllocator
{
public:
    enum KindType
    {
        KIND_NONE = 0,
        KIND_SPHERE = 1,
        KIND_BOX = 2,
        KIND_CYLINDER = 3,
        KIND_OCTREE = 4
    };

    struct CPartInfo
    {
        vector3       m_Position;      // 0x00
        vector3       m_Size;          // 0x0C
        s16           m_PartIndex;     // 0x18
        s16           m_MaterialIndex; // 0x1A
        u8            m_Kind;          // 0x1C
        u8            m_Flags;         // 0x1D
        void*         m_Extra;         // 0x20
        x_std::string m_Name;          // 0x24
    };

    virtual ~CCollisionPart();
    virtual void SetRadius(f32 radius);
    virtual void Initialize();

    // CGameClassAllocator empty base occupies 0x00..0x03 under ProDG.
    CPartInfo m_Info;   // 0x04
    f32       m_Radius; // 0x2C
    u32       m_Pad30;  // 0x30
    // vptr at 0x34, sizeof(CCollisionPart) == 0x38
};

class CSphereCollisionPart : public CCollisionPart
{
public:
    u8 m_SpherePad[0x10]; // 0x38..0x47, sizeof == 0x48
};

class CBoxCollisionPart : public CCollisionPart
{
public:
    vector3 m_HalfExtents; // 0x38..0x43, sizeof == 0x44
};

class CCylinderCollisionPart : public CCollisionPart
{
public:
    vector3 m_Dimensions; // 0x38..0x43, sizeof == 0x44
};

class COctreeCollisionPart : public CCollisionPart
{
public:
    const CCollisionOctree* m_Octree; // 0x38..0x3B, sizeof == 0x3C
};

/**
 * @brief CCollisionPart::CPartInfo::New() const (0x8012244C, 500 B)
 *
 * Factory instantiating specific collision part geometry based on kind type:
 * Sphere (1), Box (2), Cylinder (3), Octree/Mesh (4).
 */
extern "C" CCollisionPart* New__Q214CCollisionPart9CPartInfoCFv(const CCollisionPart::CPartInfo* self)
{
    CCollisionPart* pPart = 0;
    switch (self->m_Kind)
    {
    case CCollisionPart::KIND_NONE:
        break;
    case CCollisionPart::KIND_SPHERE:
    {
        CSphereCollisionPart* pSphere = __ct__20CSphereCollisionPartFv(
            CGameClassAllocator::operator new(sizeof(CSphereCollisionPart)));
        pSphere->SetRadius(self->m_Size.X * lbl_8026E210);
        pPart = pSphere;
        break;
    }
    case CCollisionPart::KIND_BOX:
    {
        CBoxCollisionPart* pBox = __ct__17CBoxCollisionPartFv(
            CGameClassAllocator::operator new(sizeof(CBoxCollisionPart)));
        pBox->m_HalfExtents = self->m_Size;
        pBox->m_HalfExtents *= lbl_8026E210;
        pPart = pBox;
        break;
    }
    case CCollisionPart::KIND_CYLINDER:
    {
        CCylinderCollisionPart* pCyl = __ct__22CCylinderCollisionPartFv(
            CGameClassAllocator::operator new(sizeof(CCylinderCollisionPart)));
        pCyl->m_Dimensions = self->m_Size;
        pPart = pCyl;
        break;
    }
    case CCollisionPart::KIND_OCTREE:
    {
        pPart = __ct__20COctreeCollisionPartFPC16CCollisionOctree(
            CGameClassAllocator::operator new(sizeof(COctreeCollisionPart)), 0);
        break;
    }
    default:
        break;
    }
    if (pPart != 0)
    {
        pPart->m_Info = *self;
        pPart->m_Info.m_Position = self->m_Position;
        pPart->Initialize();
    }
    return pPart;
}
