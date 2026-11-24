#include "game/view_math_rotation_inlines.hpp"
extern "C" const float lbl_802589A4, lbl_802589A8, lbl_80258AC8, lbl_80258ACC;
inline void view::SetRotations(system System, const matrix4& mat)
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
            case V_AXIS_X: ViewMathRotateX(m_WorldOrient,Angle,lbl_802589A4,lbl_802589A8); break;
            case V_AXIS_Y: ViewMathRotateY(m_WorldOrient,Angle,lbl_802589A4,lbl_802589A8); break;
            case V_AXIS_Z: ViewMathRotateZ(m_WorldOrient,Angle,lbl_802589A4,lbl_802589A8); break;
            default: break;
        }
    }
    else if (System == V_CAMERA)
    {
        matrix4 M;
        M.M[0][1]=M.M[0][2]=M.M[0][3]=M.M[1][0]=M.M[1][2]=M.M[1][3]=
        M.M[2][0]=M.M[2][1]=M.M[2][3]=M.M[3][0]=M.M[3][1]=M.M[3][2]=lbl_802589A4;
        M.M[0][0]=M.M[1][1]=M.M[2][2]=M.M[3][3]=lbl_802589A8;
        switch (Axis)
        {
            case V_AXIS_X: ViewMathRotateX(M,Angle,lbl_802589A4,lbl_802589A8); break;
            case V_AXIS_Y: ViewMathRotateY(M,Angle,lbl_802589A4,lbl_802589A8); break;
            case V_AXIS_Z: ViewMathRotateZ(M,Angle,lbl_802589A4,lbl_802589A8); break;
            default: break;
        }
        matrix4 result;
#ifdef TARGET_GC
        fn_802213BC(&result,&m_WorldOrient,&M);
#else
        result=m_WorldOrient*M;
#endif
        m_WorldOrient=result;
    }

    Clean();
    m_DirtyFlags |= (DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES | DIRTY_EDGES);
}
