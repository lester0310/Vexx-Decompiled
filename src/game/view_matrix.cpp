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
