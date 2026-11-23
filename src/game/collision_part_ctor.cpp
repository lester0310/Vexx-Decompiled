#include "game/Q_Collision.hpp"

extern "C" {
void Initialize__14CCollisionPartFv(void* self);
void Delete__Q25x_std6stringFv(void* pStr);
void __dl__19CGameClassAllocatorPv(void* p);
extern void* m_EmptyData__Q25x_std6string;
}

class CCollisionPart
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
        float m_BoundsMin[3];
        float m_BoundsMax[3];
        s16   m_PartIndex;
        s16   m_MaterialIndex;
        u8    m_Kind;
        u8    m_Flags;
        u8    pad1E[2];
        void* m_Extra;
        void* m_StringData;

        CPartInfo();
    };

    CCollisionPart(KindType kind);
    virtual ~CCollisionPart();

    float m_Position[3];
    float m_Bounds[3];
    u8    m_Kind;
    u8    pad21[3];
    void* m_StringData;
    float m_Radius; // 0x2C
    void* m_Vtable; // 0x34
};

extern "C" void fn_80122640(CCollisionPart* self, float r)
{
    self->m_Radius = r;
}

CCollisionPart::CPartInfo::CPartInfo()
{
    m_BoundsMin[0] = 0.0f;
    m_BoundsMin[1] = 0.0f;
    m_BoundsMin[2] = 0.0f;
    m_BoundsMax[0] = 0.0f;
    m_BoundsMax[1] = 0.0f;
    m_BoundsMax[2] = 0.0f;
    m_Kind = 0;
    m_Flags = 0x78;
    m_PartIndex = -1;
    m_MaterialIndex = -1;
    m_Extra = 0;
    m_StringData = m_EmptyData__Q25x_std6string;
}

CCollisionPart::CCollisionPart(KindType kind)
{
    m_Kind = (u8)kind;
    m_StringData = m_EmptyData__Q25x_std6string;
    Initialize__14CCollisionPartFv(this);
}

extern "C" void fn_80122740(CCollisionPart* self, int flags)
{
    if (self->m_StringData != m_EmptyData__Q25x_std6string)
    {
        Delete__Q25x_std6stringFv(&self->m_StringData);
    }
    if ((flags & 1) != 0)
    {
        __dl__19CGameClassAllocatorPv(self);
    }
}
