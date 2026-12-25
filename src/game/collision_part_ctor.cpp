#include "game/Q_Collision.hpp"
#include "game/game_allocator.hpp"

// CCollisionPart constructors, SetRadius and deleting destructor (0x80122640..0x801227A4).
// Symbol names are mapped to retail spellings in tools/sym_fixups.json
// (wrappers -> __ct__..., _vt.14CCollisionPart -> __vt__14CCollisionPart).
// The two 0.0f literals own .rodata 0x8026E214/0x8026E218 (one pool per function).

inline void* operator new(game_size_t, void* p) { return p; }

namespace x_std {
class string {
public:
    string() : m_Data(m_EmptyData) {}
    ~string() { if (m_Data != m_EmptyData) Delete(); }
    void Delete();
    static char* m_EmptyData;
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

        CPartInfo()
        {
            m_Kind = 0;
            m_Flags = 0x78;
            m_Position.Zero();
            m_Size.Zero();
            m_PartIndex = -1;
            m_MaterialIndex = -1;
            m_Extra = 0;
        }
    };

    CPartInfo m_Info;   // 0x04
    f32       m_Radius; // 0x2C
    u32       m_Pad30;  // 0x30
    // vptr at 0x34 (gcc 2.95 appends the vfield after the members)

    CCollisionPart(KindType kind)
    {
        Initialize();
        m_Info.m_Kind = (u8)kind;
    }
    virtual ~CCollisionPart() {}
    virtual void SetRadius(f32 radius);
    void Initialize();
};

// CCollisionPart::SetRadius(f32) (vtable slot 2)
extern "C" void fn_80122640(CCollisionPart* self, float r)
{
    self->m_Radius = r;
}

extern "C" CCollisionPart::CPartInfo* CPartInfo_ct(CCollisionPart::CPartInfo* self)
{
    return ::new (self) CCollisionPart::CPartInfo;
}

extern "C" CCollisionPart* CCollisionPart_ct(CCollisionPart* self, CCollisionPart::KindType kind)
{
    return ::new (self) CCollisionPart(kind);
}

// CCollisionPart::~CCollisionPart() deleting destructor (vtable slot 1);
// gcc 2.95 passes the in-charge flag in r4, bit 0 = delete.
extern "C" void __dt__14CCollisionPartFv(CCollisionPart* self, int flags)
{
    self->CCollisionPart::~CCollisionPart();
    if ((flags & 1) != 0)
    {
        CGameClassAllocator::operator delete(self);
    }
}
