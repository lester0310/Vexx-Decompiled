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
