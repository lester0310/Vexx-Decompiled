#include "game/view.hpp"
#include "game/raw_fields.hpp"
#include "game/x_memory.hpp"

#ifndef TARGET_GC
#include <cmath>
#include <cstring>
static inline float x_1oversqrt(float v) { return 1.0f / std::sqrt(v); }
static inline float x_sqrt(float v) { return std::sqrt(v); }
static inline float x_abs(float v) { return std::fabs(v); }
#else
extern float x_1oversqrt(float);
extern float x_sqrt(float);
static inline float x_abs(float v) { return v < 0.0f ? -v : v; }
#endif

void vector3::Normalize(void)
{
    float len = X * X + Y * Y + Z * Z;
    if (len > 0.0f) {
        float inv = x_1oversqrt(len);
        X *= inv;
        Y *= inv;
        Z *= inv;
    }
}

void matrix4::Zero(void)
{
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            M[i][j] = 0.0f;
}

void matrix4::Identity(void)
{
    Zero();
    M[0][0] = 1.0f;
    M[1][1] = 1.0f;
    M[2][2] = 1.0f;
    M[3][3] = 1.0f;
}

void matrix4::SetColumns(const vector3& vX, const vector3& vY, const vector3& vZ)
{
    M[0][0] = vX.X; M[0][1] = vX.Y; M[0][2] = vX.Z;
    M[1][0] = vY.X; M[1][1] = vY.Y; M[1][2] = vY.Z;
    M[2][0] = vZ.X; M[2][1] = vZ.Y; M[2][2] = vZ.Z;
}

void matrix4::Orthogonalize(void)
{
    vector3 VX, VY, VZ;

    VX.X = M[0][0];
    VX.Y = M[0][1];
    VX.Z = M[0][2];

    VY.X = M[1][0];
    VY.Y = M[1][1];
    VY.Z = M[1][2];

    VX.Normalize();
    VY.Normalize();

    VZ.X = VX.Y * VY.Z - VX.Z * VY.Y;
    VZ.Y = VX.Z * VY.X - VX.X * VY.Z;
    VZ.Z = VX.X * VY.Y - VX.Y * VY.X;

    VY.X = VZ.Y * VX.Z - VZ.Z * VX.Y;
    VY.Y = VZ.Z * VX.X - VZ.X * VX.Z;
    VY.Z = VZ.X * VY.Y - VZ.Y * VX.X;

    SetColumns(VX, VY, VZ);
}

extern "C" void Clean(view *self)
{
    f32 Dot0, Dot1, Dot2;
    f32 Len0, Len1, Len2;
    s32 i;

    self->m_CleanCount--;
    if (self->m_CleanCount > 0)
        return;

    Dot0 = Dot1 = Dot2 = 0.0f;
    Len0 = Len1 = Len2 = 0.0f;
    for (i = 0; i < 3; i++)
    {
        Len0 += self->m_WorldOrient.M[0][i] * self->m_WorldOrient.M[0][i];
        Len1 += self->m_WorldOrient.M[1][i] * self->m_WorldOrient.M[1][i];
        Len2 += self->m_WorldOrient.M[2][i] * self->m_WorldOrient.M[2][i];
    }

    if (Len0 > 0.0f)
        Len0 = 1.0f / x_sqrt(Len0);
    if (Len1 > 0.0f)
        Len1 = 1.0f / x_sqrt(Len1);
    if (Len2 > 0.0f)
        Len2 = 1.0f / x_sqrt(Len2);

    for (i = 0; i < 3; i++)
    {
        self->m_WorldOrient.M[0][i] *= Len0;
        self->m_WorldOrient.M[1][i] *= Len1;
        self->m_WorldOrient.M[2][i] *= Len2;
    }

    for (i = 0; i < 3; i++)
    {
        Dot0 += self->m_WorldOrient.M[0][i] * self->m_WorldOrient.M[1][i];
        Dot1 += self->m_WorldOrient.M[1][i] * self->m_WorldOrient.M[2][i];
        Dot2 += self->m_WorldOrient.M[2][i] * self->m_WorldOrient.M[0][i];
    }

    if ((x_abs(Dot0) > 0.01f) ||
        (x_abs(Dot1) > 0.01f) ||
        (x_abs(Dot2) > 0.01f))
    {
        self->m_WorldOrient.Orthogonalize();
    }

    self->m_CleanCount = VIEW_CLEAN_COUNT;
}

extern "C" void *__ct__4viewFv(view *self)
{
    x_memset(self, 0, 4);

    self->m_WorldPos.Zero();
    self->m_WorldOrient.Identity();

    self->m_CleanCount  = VIEW_CLEAN_COUNT;
    self->m_ViewL       = 0;
    self->m_ViewT       = 0;
    self->m_ViewR       = 640;
    self->m_ViewB       = 480;
    self->m_AspectRatio = 1.0f;
    self->m_XFOV        = 1.04719755f;

    self->m_ZNear       = 10.0f;
    self->m_ZFar        = 1000.0f;
    self->m_DirtyFlags  = DIRTY_ALL;
    self->m_Locked      = 0;

    return self;
}
