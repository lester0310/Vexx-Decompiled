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

#ifdef TARGET_GC
extern const f32 gCleanZero __asm__("lbl_80258980");
extern const f32 gCleanOne __asm__("lbl_80258984");
extern const f32 gCleanEpsilon __asm__("lbl_80258988");
extern const f32 gCleanEpsilonScale __asm__("lbl_8025898C");
extern const f32 gViewZero __asm__("lbl_80258990");
extern const f32 gViewOne __asm__("lbl_80258994");
extern const f32 gViewXFOV __asm__("lbl_80258998");
extern const f32 gViewNear __asm__("lbl_8025899C");
extern const f32 gViewFar __asm__("lbl_802589A0");
#else
static const f32 gCleanZero = 0.0f;
static const f32 gCleanOne = 1.0f;
static const f32 gCleanEpsilon = 1.0e-7f;
static const f32 gCleanEpsilonScale = 1000000.0f;
static const f32 gViewZero = 0.0f;
static const f32 gViewOne = 1.0f;
static const f32 gViewXFOV = 1.57079637f;
static const f32 gViewNear = 10.0f;
static const f32 gViewFar = 10000.0f;
#endif

inline f32 vector3::Normalize(void)
{
    float inv;
    float len = X * X + Y * Y + Z * Z;
    if (len >= gCleanEpsilon) {
        inv = x_1oversqrt(len);
        X *= inv;
        Y *= inv;
        Z *= inv;
    } else {
        float x = X * gCleanEpsilonScale;
        float y = Y * gCleanEpsilonScale;
        float z = Z * gCleanEpsilonScale;
        len = (x * x) + (y * y) + (z * z);
        if (len >= gCleanEpsilon) {
            inv = x_1oversqrt(len);
            X = x * inv;
            Y = y * inv;
            Z = z * inv;
        }
    }
    return inv;
}

inline void matrix4::Zero(void)
{
    M[0][0] = M[0][1] = M[0][2] = M[0][3] =
    M[1][0] = M[1][1] = M[1][2] = M[1][3] =
    M[2][0] = M[2][1] = M[2][2] = M[2][3] =
    M[3][0] = M[3][1] = M[3][2] = M[3][3] = 0.0f;
}

inline void matrix4::Identity(void)
{
    M[0][1] = M[0][2] = M[0][3] =
    M[1][0] = M[1][2] = M[1][3] =
    M[2][0] = M[2][1] = M[2][3] =
    M[3][0] = M[3][1] = M[3][2] = 0.0f;
    M[0][0] = M[1][1] = M[2][2] = M[3][3] = 1.0f;
}

inline vector3 Cross(const vector3& V1, const vector3& V2)
{
    return vector3((V1.Y * V2.Z) - (V1.Z * V2.Y),
                   (V1.Z * V2.X) - (V1.X * V2.Z),
                   (V1.X * V2.Y) - (V1.Y * V2.X));
}

#ifndef TARGET_GC
void matrix4::SetColumns(const vector3& vX, const vector3& vY, const vector3& vZ)
{
    M[0][0] = vX.X; M[0][1] = vX.Y; M[0][2] = vX.Z;
    M[1][0] = vY.X; M[1][1] = vY.Y; M[1][2] = vY.Z;
    M[2][0] = vZ.X; M[2][1] = vZ.Y; M[2][2] = vZ.Z;
}
#endif

inline void matrix4::Orthogonalize(void)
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

    VZ = Cross(VX, VY);
    VY = Cross(VZ, VX);

    SetColumns(VX, VY, VZ);
    float pad[8];
    (void)pad;
}

extern "C" void Clean(view *self)
{
    f32 Len0, Len1, Len2;
    s32 i;

    self->m_CleanCount--;
    if (self->m_CleanCount > 0)
        return;

    Len0 = Len1 = Len2 = gCleanZero;
    for (i = 0; i < 3; i++)
    {
        Len0 += self->m_WorldOrient.M[0][i] * self->m_WorldOrient.M[0][i];
        Len1 += self->m_WorldOrient.M[1][i] * self->m_WorldOrient.M[1][i];
        Len2 += self->m_WorldOrient.M[2][i] * self->m_WorldOrient.M[2][i];
    }

    Len0 = gCleanOne / x_sqrt(Len0);
    Len1 = gCleanOne / x_sqrt(Len1);
    Len2 = gCleanOne / x_sqrt(Len2);

    for (i = 0; i < 3; i++)
    {
        self->m_WorldOrient.M[0][i] *= Len0;
        self->m_WorldOrient.M[1][i] *= Len1;
        self->m_WorldOrient.M[2][i] *= Len2;
    }

    self->m_WorldOrient.Orthogonalize();

    self->m_CleanCount = VIEW_CLEAN_COUNT;

    self->m_WorldOrient.M[3][0] = gCleanZero;
    self->m_WorldOrient.M[3][1] = gCleanZero;
    self->m_WorldOrient.M[3][2] = gCleanZero;
    self->m_WorldOrient.M[3][3] = gCleanOne;
    self->m_WorldOrient.M[0][3] = gCleanZero;
    self->m_WorldOrient.M[1][3] = gCleanZero;
    self->m_WorldOrient.M[2][3] = gCleanZero;

    self->m_DirtyFlags |= DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES |
                          DIRTY_EDGES | DIRTY_YFOV;
}

extern "C" void *__ct__4viewFv(view *self)
{
    s32 ViewR = 640;
    s32 ViewB = 480;
    s32 CleanCount = VIEW_CLEAN_COUNT;
    u32 DirtyFlags = DIRTY_ALL;

    x_memset(self, 0, 4);

    self->m_WorldPos.Zero();
    self->m_WorldOrient.Identity();

    self->m_CleanCount  = CleanCount;
    self->m_ViewL       = 0;
    self->m_ViewT       = 0;
    self->m_ViewR       = ViewR;
    self->m_ViewB       = ViewB;
    self->m_AspectRatio = 1.0f;
    self->m_XFOV        = gViewXFOV;
    self->m_ZNear       = gViewNear;
    self->m_ZFar        = gViewFar;
    self->m_DirtyFlags  = DirtyFlags;
    self->m_Locked      = 0;
    self->m_Pad04       = 0;

    return self;
}
