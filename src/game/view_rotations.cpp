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
