#include "game/view.hpp"
inline void view::GetFrustum(f32& FrustumSX, f32& FrustumSY)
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
inline xbool view::PointInView(system System, const vector3& P)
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
// Retail oriented-box clipping and external scratch storage.
extern "C" {
extern const float lbl_80258A98,lbl_80258A9C,lbl_80258AA0;
extern const int lbl_80258A38[24];
extern vector3 lbl_802E79C0[24];
extern int lbl_802E7AE0;
void* fn_8003C3E8(void*,int,int,...);
xbool PolyInView__4viewFP7vector3iR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3Rf(vector3*,int&,const vector3*,int,float,float,float,float);
}
inline void* operator new[](__SIZE_TYPE__,vector3* where) { return where; }
static inline void ViewOrientedFrustum(view* self,float& sx,float& sy) {
    if(self->m_DirtyFlags&DIRTY_FRUSTUM) {
        float yfov;
        self->GetYFOV(yfov);
        float half=lbl_80258A98;
        float tx=x_tan(self->m_XFOV*half);
        float one=lbl_80258A9C;
        self->m_FrustumSX=one/tx;
        self->m_FrustumSY=one/x_tan(yfov*half);
        self->m_DirtyFlags&=~DIRTY_FRUSTUM;
    }
    sx=self->m_FrustumSX;sy=self->m_FrustumSY;
}
static inline xbool ViewOrientedPoly(vector3* pVert, s32 NVerts,
                        vector3& TopN,  f32& TopD,
                        vector3& BotN,  f32& BotD,
                        vector3& LftN,  f32& LftD,
                        vector3& RgtN,  f32& RgtD,
                        vector3& NearN, f32& NearD,
                        vector3& FarN,  f32& FarD)
{
    
    if(!lbl_802E7AE0) { new(lbl_802E79C0) vector3[24]; lbl_802E7AE0=1; }
    vector3* DstV0=lbl_802E79C0; vector3* DstV1;

    DstV1 = DstV0 + NVerts * 3;

    PolyInView__4viewFP7vector3iR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3Rf(DstV0, NVerts, pVert, NVerts, NearN.X, NearN.Y, NearN.Z, NearD);
    if (NVerts == 0) return FALSE;

    PolyInView__4viewFP7vector3iR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3Rf(DstV1, NVerts, DstV0, NVerts, LftN.X, LftN.Y, LftN.Z, LftD);
    if (NVerts == 0) return FALSE;

    PolyInView__4viewFP7vector3iR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3Rf(DstV0, NVerts, DstV1, NVerts, BotN.X, BotN.Y, BotN.Z, BotD);
    if (NVerts == 0) return FALSE;

    PolyInView__4viewFP7vector3iR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3Rf(DstV1, NVerts, DstV0, NVerts, RgtN.X, RgtN.Y, RgtN.Z, RgtD);
    if (NVerts == 0) return FALSE;

    PolyInView__4viewFP7vector3iR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3Rf(DstV0, NVerts, DstV1, NVerts, TopN.X, TopN.Y, TopN.Z, TopD);
    if (NVerts == 0) return FALSE;

    PolyInView__4viewFP7vector3iR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3Rf(DstV1, NVerts, DstV0, NVerts, FarN.X, FarN.Y, FarN.Z, FarD);
    if (NVerts == 0) return FALSE;

    return TRUE;
}

xbool view::OrientedBBoxInView(vector3& Corner, vector3* pAxis)
{
    s32 i, j;
    vector3 VL[4];
    vector3 PlaneN[6];
    f32 PlaneD[6];
    vector3 BD[8];

    // Retail first checks the supplied corner for trivial acceptance.
    {
        vector3 MD;
        f32 FX, FY;
        vector3 V;

        ViewOrientedFrustum(this,FX,FY);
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
            vector3 BestPt; BestPt=Corner;
            vector3 WorstPt; WorstPt=Corner;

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
        s32 VertInCount[8];
        fn_8003C3E8(VertInCount,0,32);
        // Preserve the retail 456-byte clipping frame.
        struct {
            s32 planeOutCount[6];
            
        } counts;
        fn_8003C3E8(counts.planeOutCount,0,24);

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
                    counts.planeOutCount[i]++;
                }
            }

            if (counts.planeOutCount[i] == 8)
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

        VL[0] = BD[lbl_80258A38[(i << 2) + 0]];
        VL[1] = BD[lbl_80258A38[(i << 2) + 1]];
        VL[2] = BD[lbl_80258A38[(i << 2) + 2]];
        VL[3] = BD[lbl_80258A38[(i << 2) + 3]];

        Result = ViewOrientedPoly(VL, 4, PlaneN[3], PlaneD[3],
                                   PlaneN[4], PlaneD[4],
                                   PlaneN[1], PlaneD[1],
                                   PlaneN[2], PlaneD[2],
                                   PlaneN[0], PlaneD[0],
                                   PlaneN[5], PlaneD[5]);

        if (Result == TRUE) return TRUE;
    }

    return FALSE;
}
