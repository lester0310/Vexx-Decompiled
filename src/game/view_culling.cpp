#include "game/view.hpp"

xbool view::PointInView(system System, const vector3& P)
{
    f32 FX, FY;
    vector3 V;

    if (System == V_WORLD)
    {
        matrix4 M;
        GetW2VMatrix(M);
        V.X = (M.M[0][0] * P.X) + (M.M[1][0] * P.Y) + (M.M[2][0] * P.Z) + M.M[3][0];
        V.Y = (M.M[0][1] * P.X) + (M.M[1][1] * P.Y) + (M.M[2][1] * P.Z) + M.M[3][1];
        V.Z = (M.M[0][2] * P.X) + (M.M[1][2] * P.Y) + (M.M[2][2] * P.Z) + M.M[3][2];
    }
    else
    {
        ConvertPoint(V_CAMERA, V, System, P);
    }

    GetFrustum(FX, FY);

    if ( V.Z      < m_ZNear) return FALSE;
    if ( V.Z      > m_ZFar)  return FALSE;
    if ( V.X * FX > V.Z)     return FALSE;
    if (-V.X * FX > V.Z)     return FALSE;
    if ( V.Y * FY > V.Z)     return FALSE;
    if (-V.Y * FY > V.Z)     return FALSE;

    return TRUE;
}

xbool view::SphereInView(system System, const vector3& P, f32 Radius)
{
    f32 FX, FY;
    f32 Offset;
    radian YFOV;
    vector3 V;

    ConvertPoint(V_CAMERA, V, System, P);
    GetFrustum(FX, FY);

    if (V.Z + Radius < m_ZNear) return FALSE;
    if (V.Z - Radius > m_ZFar)  return FALSE;

    Offset = Radius / x_cos(R_90 - (m_XFOV * 0.5f));
    if ( V.X * FX > V.Z + Offset) return FALSE;
    if (-V.X * FX > V.Z + Offset) return FALSE;

    GetYFOV(YFOV);
    Offset = Radius / x_cos(R_90 - (YFOV * 0.5f));
    if ( V.Y * FY > V.Z + Offset) return FALSE;
    if (-V.Y * FY > V.Z + Offset) return FALSE;

    return TRUE;
}
