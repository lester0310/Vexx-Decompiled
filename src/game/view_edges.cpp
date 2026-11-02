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
