// Combined view math suite: view_rotations through view_lookat
// Address range: 0x8000EAD0 - 0x800116B4

// --- Begin src/game/view_rotations.cpp ---
#include "game/view.hpp"

#ifdef TARGET_GC
extern "C" void fn_802213BC(matrix4* dest, const matrix4* a, const matrix4* b);
matrix4 operator*(const matrix4& a, const matrix4& b)
{
    matrix4 res;
    fn_802213BC(&res, &a, &b);
    return res;
}
#else
matrix4 operator*(const matrix4& a, const matrix4& b)
{
    matrix4 res;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            float sum = 0.0f;
            for (int k = 0; k < 4; k++) sum += a.M[i][k] * b.M[k][j];
            res.M[i][j] = sum;
        }
    }
    return res;
}
#endif

matrix4& matrix4::operator*=(const matrix4& M1)
{
    *this = *this * M1;
    return *this;
}

void matrix4::RotateX(radian Rx)
{
    matrix4 T;
    f32 S, C;
    if (Rx == 0.0f) return;
    x_sincos(Rx, S, C);
    T.Identity();
    T.M[1][1] =  C;
    T.M[2][1] = -S;
    T.M[1][2] =  S;
    T.M[2][2] =  C;
    *this = T * *this;
}

void matrix4::RotateY(radian Ry)
{
    matrix4 T;
    f32 S, C;
    if (Ry == 0.0f) return;
    x_sincos(Ry, S, C);
    T.Identity();
    T.M[0][0] =  C;
    T.M[2][0] =  S;
    T.M[0][2] = -S;
    T.M[2][2] =  C;
    *this = T * *this;
}

void matrix4::RotateZ(radian Rz)
{
    matrix4 T;
    f32 S, C;
    if (Rz == 0.0f) return;
    x_sincos(Rz, S, C);
    T.Identity();
    T.M[0][0] =  C;
    T.M[1][0] = -S;
    T.M[0][1] =  S;
    T.M[1][1] =  C;
    *this = T * *this;
}

void view::SetRotations(system System, const matrix4& mat)
{
    m_WorldOrient = mat;
    Clean();
    m_DirtyFlags |= (DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES | DIRTY_EDGES);
}

void view::Pivot(system System, axis Axis, radian Angle)
{
    if (System == V_WORLD)
    {
        switch (Axis)
        {
            case V_AXIS_X: m_WorldOrient.RotateX(Angle); break;
            case V_AXIS_Y: m_WorldOrient.RotateY(Angle); break;
            case V_AXIS_Z: m_WorldOrient.RotateZ(Angle); break;
            default: break;
        }
    }
    else if (System == V_CAMERA)
    {
        matrix4 M;
        M.Identity();
        switch (Axis)
        {
            case V_AXIS_X: M.RotateX(Angle); break;
            case V_AXIS_Y: M.RotateY(Angle); break;
            case V_AXIS_Z: M.RotateZ(Angle); break;
            default: break;
        }
        m_WorldOrient *= M;
    }

    Clean();
    m_DirtyFlags |= (DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES | DIRTY_EDGES);
}

void view::LookAt(const vector3& From, const vector3& To, const vector3& Up, s32 Flag)
{
    vector3 ZAxis = To - From;
    ZAxis.Normalize();

    vector3 XAxis = ZAxis.Cross(Up);
    XAxis.Normalize();

    vector3 YAxis = XAxis.Cross(ZAxis);

    m_WorldOrient.Identity();
    m_WorldOrient.M[0][0] = XAxis.X;
    m_WorldOrient.M[1][0] = XAxis.Y;
    m_WorldOrient.M[2][0] = XAxis.Z;

    m_WorldOrient.M[0][1] = YAxis.X;
    m_WorldOrient.M[1][1] = YAxis.Y;
    m_WorldOrient.M[2][1] = YAxis.Z;

    m_WorldOrient.M[0][2] = -ZAxis.X;
    m_WorldOrient.M[1][2] = -ZAxis.Y;
    m_WorldOrient.M[2][2] = -ZAxis.Z;

    m_WorldPos = From;

    if (Flag != 0)
    {
        Clean();
    }
    m_DirtyFlags |= (DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES | DIRTY_EDGES);
}

void view::SetMatrix(const matrix4& Orient)
{
    m_WorldOrient.Identity();
    m_WorldOrient = Orient * m_WorldOrient;
    Clean();
    m_DirtyFlags |= (DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES | DIRTY_EDGES);
}

// --- End src/game/view_rotations.cpp ---

// --- Begin src/game/view_matrix.cpp ---
#include "game/view.hpp"

void matrix4::Transpose(void)
{
    f32 t;
    t = M[1][0]; M[1][0] = M[0][1]; M[0][1] = t;
    t = M[2][0]; M[2][0] = M[0][2]; M[0][2] = t;
    t = M[3][0]; M[3][0] = M[0][3]; M[0][3] = t;
    t = M[2][1]; M[2][1] = M[1][2]; M[1][2] = t;
    t = M[3][1]; M[3][1] = M[1][3]; M[1][3] = t;
    t = M[3][2]; M[3][2] = M[2][3]; M[2][3] = t;
}

void matrix4::Translate(const vector3& T)
{
    if ((M[0][3] == 0.0f) && (M[1][3] == 0.0f) && (M[2][3] == 0.0f) && (M[3][3] == 1.0f))
    {
        M[3][0] += T.X;
        M[3][1] += T.Y;
        M[3][2] += T.Z;
    }
    else
    {
        M[0][0] += M[0][3] * T.X;
        M[1][0] += M[1][3] * T.X;
        M[2][0] += M[2][3] * T.X;
        M[3][0] += M[3][3] * T.X;

        M[0][1] += M[0][3] * T.Y;
        M[1][1] += M[1][3] * T.Y;
        M[2][1] += M[2][3] * T.Y;
        M[3][1] += M[3][3] * T.Y;

        M[0][2] += M[0][3] * T.Z;
        M[1][2] += M[1][3] * T.Z;
        M[2][2] += M[2][3] * T.Z;
        M[3][2] += M[3][3] * T.Z;
    }
}

void view::GetW2VMatrix(matrix4& W2V)
{
    if (m_DirtyFlags & DIRTY_W2V)
    {
        matrix4 M;
        vector3 T(m_WorldPos);
        T = -T;

        m_WorldOrient.M[3][0] = 0;
        m_WorldOrient.M[3][1] = 0;
        m_WorldOrient.M[3][2] = 0;
        m_WorldOrient.M[3][3] = 1;
        m_WorldOrient.M[0][3] = 0;
        m_WorldOrient.M[1][3] = 0;
        m_WorldOrient.M[2][3] = 0;

        m_W2V = m_WorldOrient;
        m_W2V.Transpose();

        M.Identity();
        M.SetTranslation(T);
        m_W2V *= M;

        m_DirtyFlags &= ~(DIRTY_W2V);
    }
    W2V = m_W2V;
}

void view::GetV2WMatrix(matrix4& V2W)
{
    if (m_DirtyFlags & DIRTY_V2W)
    {
        m_WorldOrient.M[3][0] = 0;
        m_WorldOrient.M[3][1] = 0;
        m_WorldOrient.M[3][2] = 0;
        m_WorldOrient.M[3][3] = 1;
        m_WorldOrient.M[0][3] = 0;
        m_WorldOrient.M[1][3] = 0;
        m_WorldOrient.M[2][3] = 0;

        m_V2W = m_WorldOrient;
        m_V2W.Translate(m_WorldPos);

        m_DirtyFlags &= ~(DIRTY_V2W);
    }
    V2W = m_V2W;
}

// --- End src/game/view_matrix.cpp ---

// --- Begin src/game/view_projection.cpp ---
#include "game/view.hpp"

void view::GetFrustum(f32& FrustumSX, f32& FrustumSY)
{
    if (m_DirtyFlags & DIRTY_FRUSTUM)
    {
        radian YFOV;
        GetYFOV(YFOV);
        m_FrustumSX = 1.0f / x_tan(m_XFOV * 0.5f);
        m_FrustumSY = 1.0f / x_tan(YFOV * 0.5f);
        m_DirtyFlags &= ~(DIRTY_FRUSTUM);
    }

    FrustumSX = m_FrustumSX;
    FrustumSY = m_FrustumSY;
}

void view::GetProjection(f32& ProjectXC0, f32& ProjectXC1,
                          f32& ProjectYC0, f32& ProjectYC1)
{
    if (m_DirtyFlags & DIRTY_PROJECT)
    {
        f32 FSX, FSY;
        GetFrustum(FSX, FSY);

        m_ProjectXC0 = (m_ViewR + m_ViewL) * 0.5f;
        m_ProjectYC0 = (m_ViewT + m_ViewB) * 0.5f;
        m_ProjectXC1 = -FSX * ((m_ViewR - m_ViewL) * 0.5f);
        m_ProjectYC1 = -FSY * ((m_ViewB - m_ViewT) * 0.5f);
        m_ProjectYC1 /= m_AspectRatio;

        m_DirtyFlags &= ~(DIRTY_PROJECT);
    }

    ProjectXC0 = m_ProjectXC0;
    ProjectYC0 = m_ProjectYC0;
    ProjectXC1 = m_ProjectXC1;
    ProjectYC1 = m_ProjectYC1;
}

// --- End src/game/view_projection.cpp ---

// --- Begin src/game/view_planes.cpp ---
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

// --- End src/game/view_planes.cpp ---

// --- Begin src/game/view_ray.cpp ---
#include "game/view.hpp"

void view::GetScreenRay(system System, f32 SX, f32 SY, vector3& Dir)
{
    vector3 Eye(0.0f, 0.0f, 0.0f);
    f32 XC0, XC1;
    f32 YC0, YC1;

    GetProjection(XC0, XC1, YC0, YC1);

    Dir.Z = 1000.0f;
    Dir.X = (SX - XC0) * (Dir.Z / XC1);
    Dir.Y = (SY - YC0) * (Dir.Z / YC1);

    ConvertPoint(System, Dir, V_CAMERA, Dir);
    ConvertPoint(System, Eye, V_CAMERA, Eye);

    Dir -= Eye;
    Dir.Normalize();
}

// --- End src/game/view_ray.cpp ---

// --- Begin src/game/view_edges.cpp ---
#include "game/view.hpp"

void view::GetViewEdges(system System,
                         vector3& TLEdge,
                         vector3& TREdge,
                         vector3& BLEdge,
                         vector3& BREdge)
{
    if ((m_DirtyFlags & DIRTY_EDGES) || (m_VESystem != System))
    {
        f32 FSX, FSY, DX, DY, DZ, L;
        vector3 EY(0.0f, 0.0f, 0.0f);

        GetFrustum(FSX, FSY);

        DZ  = 1.0f;
        DY  = DZ / FSY;
        DX  = DZ / FSX;
        L   = x_1oversqrt(DX * DX + DY * DY + 1.0f);
        DZ *= L;
        DX *= L;
        DY *= L;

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

// --- End src/game/view_edges.cpp ---

// --- Begin src/game/view_culling.cpp ---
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

// --- End src/game/view_culling.cpp ---

// --- Begin src/game/view_poly_culling.cpp ---
#include "game/view.hpp"

#ifdef TARGET_GC
extern "C" xbool fn_8003C3E8(vector3* pDest, s32& NDest,
                             const vector3* pSrc, s32 NSrc,
                             f32 A, f32 B, f32 C, f32 D);
inline xbool ClipPolyToPlane(vector3* pDest, s32& NDest,
                             const vector3* pSrc, s32 NSrc,
                             f32 A, f32 B, f32 C, f32 D)
{
    return fn_8003C3E8(pDest, NDest, pSrc, NSrc, A, B, C, D);
}
#else
inline xbool ClipPolyToPlane(vector3* pDest, s32& NDest,
                             const vector3* pSrc, s32 NSrc,
                             f32 A, f32 B, f32 C, f32 D)
{
    return TRUE;
}
#endif

xbool view::PolyInView(vector3* pVert, s32 NVerts,
                        vector3& TopN,  f32& TopD,
                        vector3& BotN,  f32& BotD,
                        vector3& LftN,  f32& LftD,
                        vector3& RgtN,  f32& RgtD,
                        vector3& NearN, f32& NearD,
                        vector3& FarN,  f32& FarD)
{
    static vector3 DstV0[4 * 3 * 2];
    vector3* DstV1;

    DstV1 = DstV0 + NVerts * 3;

    ClipPolyToPlane(DstV0, NVerts, pVert, NVerts, NearN.X, NearN.Y, NearN.Z, NearD);
    if (NVerts == 0) return FALSE;

    ClipPolyToPlane(DstV1, NVerts, DstV0, NVerts, LftN.X, LftN.Y, LftN.Z, LftD);
    if (NVerts == 0) return FALSE;

    ClipPolyToPlane(DstV0, NVerts, DstV1, NVerts, BotN.X, BotN.Y, BotN.Z, BotD);
    if (NVerts == 0) return FALSE;

    ClipPolyToPlane(DstV1, NVerts, DstV0, NVerts, RgtN.X, RgtN.Y, RgtN.Z, RgtD);
    if (NVerts == 0) return FALSE;

    ClipPolyToPlane(DstV0, NVerts, DstV1, NVerts, TopN.X, TopN.Y, TopN.Z, TopD);
    if (NVerts == 0) return FALSE;

    ClipPolyToPlane(DstV1, NVerts, DstV0, NVerts, FarN.X, FarN.Y, FarN.Z, FarD);
    if (NVerts == 0) return FALSE;

    return TRUE;
}

// --- End src/game/view_poly_culling.cpp ---

// --- Begin src/game/view_bbox_culling.cpp ---
#include "game/view.hpp"

xbool view::OrientedBBoxInView(vector3& Corner, vector3* pAxis)
{
    static const s32 BoxSide[4 * 6] = {
        3, 1, 5, 7,  7, 5, 4, 6,  6, 4, 0, 2,
        2, 0, 1, 3,  2, 3, 7, 6,  5, 1, 0, 4
    };
    s32 i, j;
    vector3 VL[4];
    vector3 PlaneN[6];
    f32 PlaneD[6];
    vector3 BD[8];

    // Check if midpoint is in view for TRIVIAL ACCEPTANCE
    {
        vector3 MD;
        f32 FX, FY;
        vector3 V;

        GetFrustum(FX, FY);
        MD = Corner;

        V.X = (m_W2V.M[0][0] * MD.X) + (m_W2V.M[1][0] * MD.Y) + (m_W2V.M[2][0] * MD.Z) + m_W2V.M[3][0];
        V.Y = (m_W2V.M[0][1] * MD.X) + (m_W2V.M[1][1] * MD.Y) + (m_W2V.M[2][1] * MD.Z) + m_W2V.M[3][1];
        V.Z = (m_W2V.M[0][2] * MD.X) + (m_W2V.M[1][2] * MD.Y) + (m_W2V.M[2][2] * MD.Z) + m_W2V.M[3][2];

        if ((V.Z >= m_ZNear) &&
            (V.Z <= m_ZFar) &&
            ( V.X * FX <= V.Z) &&
            (-V.X * FX <= V.Z) &&
            ( V.Y * FY <= V.Z) &&
            (-V.Y * FY <= V.Z))
        {
            return TRUE;
        }
    }

    // Get the view planes in world space
    GetViewPlanes(V_WORLD, PlaneN[3], PlaneD[3],
                           PlaneN[4], PlaneD[4],
                           PlaneN[1], PlaneD[1],
                           PlaneN[2], PlaneD[2],
                           PlaneN[0], PlaneD[0],
                           PlaneN[5], PlaneD[5]);

    // Pick best and worst candidate for being in planes
    {
        s32 NWorstIn = 0;

        for (i = 0; i < 6; i++)
        {
            vector3 BestPt = Corner;
            vector3 WorstPt = Corner;

            for (j = 0; j < 3; j++)
            {
                if (Dot(pAxis[j], PlaneN[i]) > 0.0f)
                    BestPt += pAxis[j];
                else
                    WorstPt += pAxis[j];
            }

            if ((Dot(PlaneN[i], BestPt) + PlaneD[i]) < 0.0f)
            {
                return FALSE;
            }

            if ((Dot(PlaneN[i], WorstPt) + PlaneD[i]) >= 0.0f)
                NWorstIn++;
        }

        if (NWorstIn == 6)
        {
            return TRUE;
        }
    }

    // Build the 8 pts on cube
    BD[0] = Corner;
    BD[1] = Corner + pAxis[2];
    BD[2] = Corner + pAxis[1];
    BD[3] = Corner + pAxis[1] + pAxis[2];
    BD[4] = Corner + pAxis[0];
    BD[5] = Corner + pAxis[0] + pAxis[2];
    BD[6] = Corner + pAxis[0] + pAxis[1];
    BD[7] = Corner + pAxis[0] + pAxis[1] + pAxis[2];

    // Use the 8 verts and do TRIVIAL REJECTION & ACCEPTANCE
    {
        s32 VertInCount[8] = {0, 0, 0, 0, 0, 0, 0, 0};
        s32 PlaneOutCount[6] = {0, 0, 0, 0, 0, 0};

        for (i = 0; i < 6; i++)
        {
            for (j = 0; j < 8; j++)
            {
                if ((PlaneN[i].X * BD[j].X + PlaneN[i].Y * BD[j].Y + PlaneN[i].Z * BD[j].Z + PlaneD[i]) >= 0.0f)
                {
                    VertInCount[j]++;
                }
                else
                {
                    PlaneOutCount[i]++;
                }
            }

            if (PlaneOutCount[i] == 8)
            {
                return FALSE;
            }
        }

        for (i = 0; i < 8; i++)
        {
            if (VertInCount[i] == 6)
            {
                return TRUE;
            }
        }
    }

    // Build bounding box sides and clip individually
    for (i = 0; i < 6; i++)
    {
        s32 Result;

        VL[0] = BD[BoxSide[(i << 2) + 0]];
        VL[1] = BD[BoxSide[(i << 2) + 1]];
        VL[2] = BD[BoxSide[(i << 2) + 2]];
        VL[3] = BD[BoxSide[(i << 2) + 3]];

        Result = PolyInView(VL, 4, PlaneN[3], PlaneD[3],
                                   PlaneN[4], PlaneD[4],
                                   PlaneN[1], PlaneD[1],
                                   PlaneN[2], PlaneD[2],
                                   PlaneN[0], PlaneD[0],
                                   PlaneN[5], PlaneD[5]);

        if (Result == TRUE) return TRUE;
    }

    return FALSE;
}

xbool view::BBoxInView(const vector3& MN, const vector3& MX)
{
    vector3 Corner;
    vector3 Axis[3];

    // Check if eye is in bbox, SUPER TRIVIAL ACCEPTANCE
    {
        vector3 Eye;
        GetPosition(Eye);

        if (((Eye.X >= MN.X) && (Eye.X <= MX.X)) &&
            ((Eye.Y >= MN.Y) && (Eye.Y <= MX.Y)) &&
            ((Eye.Z >= MN.Z) && (Eye.Z <= MX.Z))) return TRUE;
    }

    Corner = MN;
    Axis[0].X = MX.X - MN.X; Axis[0].Y = 0.0f;        Axis[0].Z = 0.0f;
    Axis[1].X = 0.0f;        Axis[1].Y = MX.Y - MN.Y; Axis[1].Z = 0.0f;
    Axis[2].X = 0.0f;        Axis[2].Y = 0.0f;        Axis[2].Z = MX.Z - MN.Z;

    return OrientedBBoxInView(Corner, Axis);
}

// --- End src/game/view_bbox_culling.cpp ---

// --- Begin src/game/view_lookat.cpp ---
#include "game/view.hpp"

radian vector3::Pitch(void) const
{
    f32 L = (f32)x_sqrt((X * X) + (Z * Z));
    return -x_atan2(Y, L);
}

radian vector3::Yaw(void) const
{
    return x_atan2(X, Z);
}

void vector3::PitchYaw(radian& aPitch, radian& aYaw) const
{
    aPitch = Pitch();
    aYaw   = Yaw();
}

void view::HorizLookAt(system System, const vector3& To)
{
    vector3 V;
    vector3 WorldTo;
    radian  RX, RY;

    ConvertPoint(V_WORLD, WorldTo, System, To);
    V = WorldTo - m_WorldPos;
    V.PitchYaw(RX, RY);

    m_WorldOrient.Identity();
    m_WorldOrient.RotateX(RX);
    m_WorldOrient.RotateY(RY);

    m_CleanCount = VIEW_CLEAN_COUNT;
    m_DirtyFlags |= (DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES | DIRTY_EDGES);
}

void view::OrbitPoint(const vector3& Point, f32 Dist, radian Pitch, radian Yaw)
{
    vector3 Pos(0.0f, 0.0f, Dist);

    SetPosition(V_WORLD, Pos);
    Rotate     (V_WORLD, V_AXIS_X, Pitch);
    Rotate     (V_WORLD, V_AXIS_Y, Yaw);
    Translate  (V_WORLD, Point);
    HorizLookAt(V_WORLD, Point);
}

void view::GetPitchYaw(radian& Pitch, radian& Yaw)
{
    matrix4 V2W;
    GetV2WMatrix(V2W);

    vector3 V;
    V.Set(V2W.M[2][0], V2W.M[2][1], V2W.M[2][2]);
    V.PitchYaw(Pitch, Yaw);
}

void view::GetYaw(radian& Yaw)
{
    matrix4 V2W;
    GetV2WMatrix(V2W);

    vector3 V;
    V.Set(V2W.M[2][0], V2W.M[2][1], V2W.M[2][2]);
    Yaw = V.Yaw();
}

extern "C" void fn_8001166C(view* self, s32 flag)
{
    // Destructor cleanup helper
}

// --- End src/game/view_lookat.cpp ---

