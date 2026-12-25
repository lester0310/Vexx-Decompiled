struct CylinderVec3 {
    float x, y, z;
};

struct CCylinderCollisionPart {
    char pad[0x2C];
    float m_Radius;
    char pad30[4];
    void* m_Vtable;
    CylinderVec3 m_Dimensions;
};

extern "C" {
void __ct__14CCollisionPartFQ214CCollisionPart8KindType(void* self, int kind);
extern void* __vt__22CCylinderCollisionPart;
// Half scale, half scale, negative half scale, and unit radius.
extern const float lbl_8026E30C, lbl_8026E310, lbl_8026E314, lbl_8026E318;
// Boundary tolerance (zero), origin (zero), and wireframe segments (12).
extern const float lbl_8026E31C, lbl_8026E320, lbl_8026E324;
float x_sqrt__Ff(float);
void RenderCylinderWireFrame__9RenderingFRC7vector3RC7vector35colorf(const CylinderVec3*, const CylinderVec3*, const unsigned int*, float);

void fn_801229DC(CCylinderCollisionPart* self, float r)
{
    self->m_Radius = r;
}

CCylinderCollisionPart* __ct__22CCylinderCollisionPartFv(CCylinderCollisionPart* self)
{
    __ct__14CCollisionPartFQ214CCollisionPart8KindType(self, 3);
    self->m_Vtable = &__vt__22CCylinderCollisionPart;
    return self;
}

// SetRadius
void SetRadius__22CCylinderCollisionPartFv(CCylinderCollisionPart* self)
{
    const CylinderVec3* d = &self->m_Dimensions;
    float width = d->x >= d->z ? d->x : d->z;
    float halfH = d->y * lbl_8026E30C;
    float halfR = width * lbl_8026E30C;
    self->m_Radius = x_sqrt__Ff(halfR * halfR + halfH * halfH);
}

// FindCollision
int FindCollision__22CCylinderCollisionPartCFR10CCollisionRC7vector3RC7vector3f(const CCylinderCollisionPart*, void*, const CylinderVec3*, const CylinderVec3*, float) { return 0; }

// ContainsPoint
int ContainsPoint__22CCylinderCollisionPartCFRC7vector3(const CCylinderCollisionPart* self, const CylinderVec3* point)
{
    const CylinderVec3* d = &self->m_Dimensions;
    float x = point->x / (d->x * lbl_8026E310);
    float z = point->z / (d->z * lbl_8026E310);
    float top = point->y - d->y * lbl_8026E310;
    float bottom = d->y * lbl_8026E314 - point->y;
    return x * x + z * z <= lbl_8026E318 && top <= lbl_8026E31C && bottom <= lbl_8026E31C;
}

// Render
void Render__22CCylinderCollisionPartCF5color(const CCylinderCollisionPart* self, const unsigned int* color)
{
    struct { unsigned int copy, pad; CylinderVec3 origin; } frame;
    frame.copy = *color;
    CylinderVec3* p = &frame.origin;
    p->x = lbl_8026E320;
    p->y = lbl_8026E320;
    p->z = lbl_8026E320;
    RenderCylinderWireFrame__9RenderingFRC7vector3RC7vector35colorf(p, &self->m_Dimensions, &frame.copy, lbl_8026E324);
}

// TestIntersectionWithSphere
int TestIntersectionWithSphere__22CCylinderCollisionPartCFRC7vector3f(const CCylinderCollisionPart*, const CylinderVec3*, float) { return 0; }
// FindIntersectionWithSphere
int FindIntersectionWithSphere__22CCylinderCollisionPartCFR7vector3RC7vector3f(const CCylinderCollisionPart*, CylinderVec3*, const CylinderVec3*, float) { return 0; }
}
