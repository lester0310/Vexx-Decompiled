#include "game/view.hpp"
extern "C" const float lbl_80258AA4,lbl_80258AA8,lbl_80258AAC;
static inline vector3 ViewBBoxDivide(const vector3& v,float divisor) {
    float inverse=lbl_80258AA8/divisor;
    return vector3(v.X*inverse,v.Y*inverse,v.Z*inverse);
}
xbool view::BBoxInView(const vector3& MN,const vector3& MX) {
    {
        vector3 Eye,Dir;
        float XC0,XC1,YC0,YC1;
        GetPosition(Eye);
        GetProjection(XC0,XC1,YC0,YC1);
        GetScreenRay(V_WORLD,XC0,YC0,Dir);
        Eye=Eye+ViewBBoxDivide(Dir*(m_ZNear+m_ZFar),lbl_80258AA4);
        if(Eye.X>=MN.X && Eye.X<=MX.X && Eye.Y>=MN.Y && Eye.Y<=MX.Y && Eye.Z>=MN.Z && Eye.Z<=MX.Z)
            return TRUE;
    }
    vector3 Corner;
    vector3 Axis[3];
    Corner=MN;
    Axis[0].X=MX.X-MN.X; Axis[0].Y=lbl_80258AAC;Axis[0].Z=lbl_80258AAC;
    Axis[1].X=lbl_80258AAC;Axis[1].Y=MX.Y-MN.Y;Axis[1].Z=lbl_80258AAC;
    Axis[2].X=lbl_80258AAC;Axis[2].Y=lbl_80258AAC;Axis[2].Z=MX.Z-MN.Z;
    return OrientedBBoxInView(Corner,Axis);
}

static inline void SphereContainmentFrustum(view* self,f32& FX,f32& FY,f32& YFOV) {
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
extern "C" xbool fn_800111B4(view* self,view::system System,const vector3& P,f32 Radius) {
    f32 FX,FY,Offset;
    vector3 V;
    struct Frame { float frustumY; float YFOV; float pad[10]; } frame;
    self->ConvertPoint(view::V_CAMERA,V,System,P);
    SphereContainmentFrustum(self,FX,FY,frame.frustumY);
    if(V.Z-Radius<=self->m_ZNear)return TRUE;
    if(V.Z+Radius>=self->m_ZFar)return TRUE;
    f32 half=0.5f;
    f32 rightAngle=1.57079637f;
    Offset=Radius/x_cos(rightAngle-self->m_XFOV*half);
    if(V.X*FX>V.Z-Offset)return TRUE;
    if(-V.X*FX>V.Z-Offset)return TRUE;
    self->GetYFOV(frame.YFOV);
    Offset=Radius/x_cos(rightAngle-frame.YFOV*half);
    if(V.Y*FY>V.Z-Offset)return TRUE;
    return -V.Y*FY>V.Z-Offset;
}
