#include "game/Q_Collision.hpp"

class CCollisionPart
{
public:
    void Initialize();
    bool ContainsPoint(const vector3& pt) const;
    bool TestIntersectionWithSphere(const vector3& pt, float radius) const;

    char pad[0x2C];
    float m_Radius; // 0x2C
    u8    m_Flag30; // 0x30
    u8    m_Flag31; // 0x31
    u8    pad32[2];
    void* m_Vtable; // 0x34
};

void CCollisionPart::Initialize()
{
    m_Radius = -1.0f;
    m_Flag30 = 1;
    m_Flag31 = 1;
}

extern "C" bool fn_801227C0(const CCollisionPart* self, const vector3* pt)
{
    (void)self;
    (void)pt;
    return true;
}

extern "C" bool fn_8012280C(const CCollisionPart* self, const vector3* pt, float radius)
{
    (void)self;
    (void)pt;
    (void)radius;
    return true;
}
