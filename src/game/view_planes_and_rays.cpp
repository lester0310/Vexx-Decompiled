#include "game/view.hpp"

extern "C" const float lbl_802589F0,lbl_802589F4,lbl_802589F8,lbl_802589FC;
static inline void ViewPlanesFrustum(view* self,f32& sx,f32& sy) {
    if(self->m_DirtyFlags&DIRTY_FRUSTUM) {
        radian yfov;
        self->GetYFOV(yfov);
        f32 half=lbl_802589F4;
        f32 tx=x_tan(self->m_XFOV*half);
        f32 one=lbl_802589F8;
        self->m_FrustumSX=one/tx;
        self->m_FrustumSY=one/x_tan(yfov*half);
        self->m_DirtyFlags&=~DIRTY_FRUSTUM;
    }
    sx=self->m_FrustumSX;sy=self->m_FrustumSY;
}
void view::GetViewPlanes(system System,
                          vector3& TopN,  f32& TopD,
                          vector3& BotN,  f32& BotD,
                          vector3& LftN,  f32& LftD,
                          vector3& RgtN,  f32& RgtD,
                          vector3& NearN, f32& NearD,
                          vector3& FarN,  f32& FarD)
{
    if ((m_DirtyFlags & DIRTY_PLANES) || (m_VPSystem != System))
    {
        f32 FX, FY;
        f32 XLen, YLen;
        vector3 Eye(lbl_802589F0, lbl_802589F0, lbl_802589F0);
        vector3 FarPt(lbl_802589F0, lbl_802589F0, lbl_802589F0);
        vector3 NearPt(lbl_802589F0, lbl_802589F0, lbl_802589F0);

        // Keep both point addresses live through conversion and plane dots.
        vector3* nearPoint=&NearPt; vector3* farPoint=&FarPt;
        ViewPlanesFrustum(this,FX,FY);

        XLen = lbl_802589F8/x_sqrt(FX*FX+lbl_802589F8);
        YLen = lbl_802589F8/x_sqrt(FY*FY+lbl_802589F8);
        m_TopN.X  = lbl_802589F0;         m_TopN.Y  = (-FY) * YLen; m_TopN.Z  = YLen;
        m_BotN.X  = lbl_802589F0;         m_BotN.Y  = ( FY) * YLen; m_BotN.Z  = YLen;
        m_LftN.X  = (-FX) * XLen; m_LftN.Y  = lbl_802589F0;         m_LftN.Z  = XLen;
        m_RgtN.X  = ( FX) * XLen; m_RgtN.Y  = lbl_802589F0;         m_RgtN.Z  = XLen;
        m_NearN.X = lbl_802589F0;         m_NearN.Y = lbl_802589F0;         m_NearN.Z = lbl_802589F8;
        m_FarN.X  = lbl_802589F0;         m_FarN.Y  = lbl_802589F0;         m_FarN.Z  = lbl_802589FC;
        nearPoint->Z  = m_ZNear;
        farPoint->Z   = m_ZFar;

        ConvertPoint(System, m_TopN,  V_CAMERA, m_TopN);
        ConvertPoint(System, m_BotN,  V_CAMERA, m_BotN);
        ConvertPoint(System, m_LftN,  V_CAMERA, m_LftN);
        ConvertPoint(System, m_RgtN,  V_CAMERA, m_RgtN);
        ConvertPoint(System, m_NearN, V_CAMERA, m_NearN);
        ConvertPoint(System, m_FarN,  V_CAMERA, m_FarN);
        ConvertPoint(System, Eye,     V_CAMERA, Eye);
        ConvertPoint(System, *nearPoint,  V_CAMERA, *nearPoint);
        ConvertPoint(System, *farPoint,   V_CAMERA, *farPoint);

        m_TopN  -= Eye;
        m_BotN  -= Eye;
        m_LftN  -= Eye;
        m_RgtN  -= Eye;
        m_NearN -= Eye;
        m_FarN  -= Eye;

        m_TopD  = -(m_TopN.X * Eye.X + m_TopN.Y * Eye.Y + m_TopN.Z * Eye.Z);
        m_BotD  = -(m_BotN.X * Eye.X + m_BotN.Y * Eye.Y + m_BotN.Z * Eye.Z);
        m_LftD  = -(m_LftN.X * Eye.X + m_LftN.Y * Eye.Y + m_LftN.Z * Eye.Z);
        m_RgtD  = -(m_RgtN.X * Eye.X + m_RgtN.Y * Eye.Y + m_RgtN.Z * Eye.Z);
        m_NearD = -(m_NearN.X * nearPoint->X + m_NearN.Y * nearPoint->Y + m_NearN.Z * nearPoint->Z);
        m_FarD  = -(m_FarN.X * farPoint->X + m_FarN.Y * farPoint->Y + m_FarN.Z * farPoint->Z);

        m_DirtyFlags &= ~(DIRTY_PLANES);
        m_VPSystem = System;
    }

    TopN=m_TopN;BotN=m_BotN;LftN=m_LftN;RgtN=m_RgtN;NearN=m_NearN;FarN=m_FarN;
    TopD=m_TopD;BotD=m_BotD;LftD=m_LftD;RgtD=m_RgtD;NearD=m_NearD;FarD=m_FarD;
}


// --- End src/game/view_planes.cpp ---
