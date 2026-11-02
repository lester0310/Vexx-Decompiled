#include "game/Q_Collision.hpp"

extern "C" {
void __ct__14CCollisionPartFQ214CCollisionPart8KindType(void* self, int kind);
float x_sqrt__Ff(float);
extern void* lbl_802B1098;
}

class CCylinderCollisionPart
{
public:
    CCylinderCollisionPart();
    virtual ~CCylinderCollisionPart();

    char pad[0x2C];
    float m_Radius; // 0x2C
    u8    pad30[4];
    void* m_Vtable; // 0x34
    float m_Dimensions[3]; // 0x38
};

extern "C" void fn_801229DC(CCylinderCollisionPart* self, float r)
{
    self->m_Radius = r;
}

CCylinderCollisionPart::CCylinderCollisionPart()
{
    __ct__14CCollisionPartFQ214CCollisionPart8KindType(this, 3);
    m_Vtable = &lbl_802B1098;
}

extern "C" void fn_80122A24(CCylinderCollisionPart* self)
{
    float maxDim = self->m_Dimensions[0];
    if (self->m_Dimensions[2] > maxDim)
        maxDim = self->m_Dimensions[2];

    float halfH = self->m_Dimensions[1] * 0.5f;
    float halfR = maxDim * 0.5f;
    self->m_Radius = x_sqrt__Ff(halfH * halfH + halfR * halfR);
}

extern "C" void fn_80122A90()
{
}

extern "C" bool fn_80122A98(void* self, void* pPt)
{
    (void)self;
    (void)pPt;
    return true;
}

extern "C" bool fn_80122B28(void* self, void* pPt, float r)
{
    (void)self;
    (void)pPt;
    (void)r;
    return true;
}

extern "C" void fn_80122B7C()
{
}

extern "C" void fn_80122B84()
{
}
