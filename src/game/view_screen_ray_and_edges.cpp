#include "game/view.hpp"
// --- Begin src/game/view_ray.cpp ---
#include "game/view.hpp"

extern "C" const float lbl_80258A00,lbl_80258A04,lbl_80258A08,lbl_80258A0C;
static inline void RaySubtract(vector3& d,const vector3& e) { *(float*)((char*)&d+0)-=e.X;*(float*)((char*)&d+4)-=e.Y;*(float*)((char*)&d+8)-=e.Z; }
static inline f32 RayNormalize(vector3& d)
{
    f32 inverse=0.0f;
    f32 length=d.X*d.X+d.Y*d.Y+d.Z*d.Z;
    if(length>=lbl_80258A08) {
        inverse=x_1oversqrt(length);
        d.X*=inverse;d.Y*=inverse;d.Z*=inverse;
    } else {
        f32 x=d.X*lbl_80258A0C,y=d.Y*lbl_80258A0C,z=d.Z*lbl_80258A0C;
        length=x*x+y*y+z*z;
        if(length>=lbl_80258A08) {
            inverse=x_1oversqrt(length);
            d.X=x*inverse;d.Y=y*inverse;d.Z=z*inverse;
        }
    }
    return inverse;
}
void view::GetScreenRay(system System,f32 SX,f32 SY,vector3& Dir)
{
    vector3 Eye(lbl_80258A00,lbl_80258A00,lbl_80258A00);
    struct ProjectLocals { f32 XC0,XC1,YC0,YC1; f32 pad[6]; } coeff;
    GetProjection(coeff.XC0,coeff.XC1,coeff.YC0,coeff.YC1);
    Dir.Z=lbl_80258A04;
    Dir.X=(SX-coeff.XC0)*(Dir.Z/coeff.XC1);
    Dir.Y=(SY-coeff.YC0)*(Dir.Z/coeff.YC1);
    ConvertPoint(System,Dir,V_CAMERA,Dir);
    ConvertPoint(System,Eye,V_CAMERA,Eye);
    RaySubtract(Dir,Eye);
    RayNormalize(Dir);
}


extern "C" const float lbl_80258A10,lbl_80258A14,lbl_80258A18;
static inline void ViewEdgesFrustum(view* self,f32& sx,f32& sy) {
    if(self->m_DirtyFlags&DIRTY_FRUSTUM) {
        // Retain the retail inline-frustum local extent (YFOV at stack+24).
        radian yfov[7];
        self->GetYFOV(yfov[0]);
        f32 half=lbl_80258A10;
        f32 tx=x_tan(self->m_XFOV*half);
        f32 one=lbl_80258A14;
        self->m_FrustumSX=one/tx;
        self->m_FrustumSY=one/x_tan(yfov[0]*half);
        self->m_DirtyFlags&=~DIRTY_FRUSTUM;
    }
    sx=self->m_FrustumSX;sy=self->m_FrustumSY;
}
void view::GetViewEdges(system System,
                         vector3& TLEdge,
                         vector3& TREdge,
                         vector3& BLEdge,
                         vector3& BREdge)
{
    if ((m_DirtyFlags & DIRTY_EDGES) || (m_VESystem != System))
    {
        f32 FSX, FSY, DX, DY, DZ, L;
        // Its lifetime spans the frustum call; initialization follows sqrt.
        vector3 EY;

        ViewEdgesFrustum(this,FSX,FSY);

        DZ  = lbl_80258A14;
        DY  = DZ / FSY;
        DX  = DZ / FSX;
        L   = DZ/x_sqrt(DX*DX+DY*DY+DZ);
        DZ = L;
        DX *= L;
        DY *= L;

        EY.X=EY.Y=EY.Z=lbl_80258A18;

        m_VETL.X =  DX;  m_VETL.Y =  DY;  m_VETL.Z = DZ;
        m_VETR.X = -DX;  m_VETR.Y =  DY;  m_VETR.Z = DZ;
        m_VEBL.X =  DX;  m_VEBL.Y = -DY;  m_VEBL.Z = DZ;
        m_VEBR.X = -DX;  m_VEBR.Y = -DY;  m_VEBR.Z = DZ;

        ConvertPoint(System, m_VETL, V_CAMERA, m_VETL);
        ConvertPoint(System, m_VETR, V_CAMERA, m_VETR);
        ConvertPoint(System, m_VEBL, V_CAMERA, m_VEBL);
        ConvertPoint(System, m_VEBR, V_CAMERA, m_VEBR);
        ConvertPoint(System, EY,     V_CAMERA, EY);

        m_VETL -= EY;
        m_VETR -= EY;
        m_VEBL -= EY;
        m_VEBR -= EY;

        m_DirtyFlags &= ~(DIRTY_EDGES);
        m_VESystem = System;
    }

    TLEdge = m_VETL;
    TREdge = m_VETR;
    BLEdge = m_VEBL;
    BREdge = m_VEBR;
}

static inline void SphereIntersectionFrustum(view* self,f32& FX,f32& FY,f32& YFOV) {
    if(self->m_DirtyFlags & DIRTY_FRUSTUM) {
        self->GetYFOV(YFOV);
        f32 half=0.5f;
        f32 tangent=x_tan(self->m_XFOV*half);
        f32 one=1.0f;
        self->m_FrustumSX=one/tangent;
        self->m_FrustumSY=one/x_tan(YFOV*half);
        self->m_DirtyFlags&=~DIRTY_FRUSTUM;
    }
    FX=self->m_FrustumSX; FY=self->m_FrustumSY;
}
xbool view::SphereInView(system System,const vector3& P,f32 Radius) {
    f32 FX,FY,Offset;
    vector3 V;
    struct Frame { float frustumY; float YFOV; float pad[10]; } frame;
    ConvertPoint(V_CAMERA,V,System,P);
    SphereIntersectionFrustum(this,FX,FY,frame.frustumY);
    if(V.Z+Radius<m_ZNear)return FALSE;
    if(V.Z-Radius>m_ZFar)return FALSE;
    f32 half=0.5f;
    f32 rightAngle=1.57079637f;
    Offset=Radius/x_cos(rightAngle-m_XFOV*half);
    if(V.X*FX>V.Z+Offset)return FALSE;
    if(-V.X*FX>V.Z+Offset)return FALSE;
    GetYFOV(frame.YFOV);
    Offset=Radius/x_cos(rightAngle-frame.YFOV*half);
    if(V.Y*FY>V.Z+Offset)return FALSE;
    if(-V.Y*FY>V.Z+Offset)return FALSE;
    return TRUE;
}
