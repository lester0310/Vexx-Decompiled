#include "game/view.hpp"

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
        vector3 Eye(0.0f, 0.0f, 0.0f);
        vector3 FarPt(0.0f, 0.0f, 0.0f);
        vector3 NearPt(0.0f, 0.0f, 0.0f);

        GetFrustum(FX, FY);

        XLen = x_1oversqrt(FX * FX + 1.0f);
        YLen = x_1oversqrt(FY * FY + 1.0f);
        m_TopN.X  = 0.0f;         m_TopN.Y  = (-FY) * YLen; m_TopN.Z  = YLen;
        m_BotN.X  = 0.0f;         m_BotN.Y  = ( FY) * YLen; m_BotN.Z  = YLen;
        m_LftN.X  = (-FX) * XLen; m_LftN.Y  = 0.0f;         m_LftN.Z  = XLen;
        m_RgtN.X  = ( FX) * XLen; m_RgtN.Y  = 0.0f;         m_RgtN.Z  = XLen;
        m_NearN.X = 0.0f;         m_NearN.Y = 0.0f;         m_NearN.Z = 1.0f;
        m_FarN.X  = 0.0f;         m_FarN.Y  = 0.0f;         m_FarN.Z  = -1.0f;
        NearPt.Z  = m_ZNear;
        FarPt.Z   = m_ZFar;

        ConvertPoint(System, m_TopN,  V_CAMERA, m_TopN);
        ConvertPoint(System, m_BotN,  V_CAMERA, m_BotN);
        ConvertPoint(System, m_LftN,  V_CAMERA, m_LftN);
        ConvertPoint(System, m_RgtN,  V_CAMERA, m_RgtN);
        ConvertPoint(System, m_NearN, V_CAMERA, m_NearN);
        ConvertPoint(System, m_FarN,  V_CAMERA, m_FarN);
        ConvertPoint(System, Eye,     V_CAMERA, Eye);
        ConvertPoint(System, NearPt,  V_CAMERA, NearPt);
        ConvertPoint(System, FarPt,   V_CAMERA, FarPt);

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
        m_NearD = -(m_NearN.X * NearPt.X + m_NearN.Y * NearPt.Y + m_NearN.Z * NearPt.Z);
        m_FarD  = -(m_FarN.X * FarPt.X + m_FarN.Y * FarPt.Y + m_FarN.Z * FarPt.Z);

        m_DirtyFlags &= ~(DIRTY_PLANES);
        m_VPSystem = System;
    }

    TopN  = m_TopN;   TopD  = m_TopD;
    BotN  = m_BotN;   BotD  = m_BotD;
    LftN  = m_LftN;   LftD  = m_LftD;
    RgtN  = m_RgtN;   RgtD  = m_RgtD;
    NearN = m_NearN;  NearD = m_NearD;
    FarN  = m_FarN;   FarD  = m_FarD;
}
