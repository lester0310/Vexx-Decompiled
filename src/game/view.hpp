#ifndef GAME_VIEW_HPP
#define GAME_VIEW_HPP

#include "game/raw_fields.hpp"

typedef float f32;
typedef int s32;
typedef unsigned int u32;
typedef int xbool;
typedef float radian;

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

#define VIEW_CLEAN_COUNT 500

#define DIRTY_PROJECT      ((u32)1<<0)
#define DIRTY_FRUSTUM      ((u32)1<<1)
#define DIRTY_W2V          ((u32)1<<2)
#define DIRTY_V2W          ((u32)1<<3)
#define DIRTY_PLANES       ((u32)1<<4)
#define DIRTY_EDGES        ((u32)1<<5)
#define DIRTY_YFOV         ((u32)1<<6)
#define DIRTY_CLIP_FRUSTUM ((u32)1<<7)
#define DIRTY_W2C          ((u32)1<<8)
#define DIRTY_CLIP_PLANES  ((u32)1<<9)
#define DIRTY_CLIPYFOV     ((u32)1<<10)
#define DIRTY_ALL          ((u32)0x00FF)

#define PI 3.14159265358979323846f
#define RADIAN(A) ((f32)(((A) * (PI / 180.0f))))
#define R_90 RADIAN(90.0f)
#define R_180 RADIAN(180.0f)

#ifdef TARGET_GC
void x_sincos(f32 Angle, f32& Sine, f32& Cosine);
f32 x_1oversqrt(f32 Val);
f32 x_tan(f32 Angle);
f32 x_atan(f32 Val);
f32 x_sqrt(f32 Val);
f32 x_cos(f32 Angle);
f32 x_atan2(f32 Y, f32 X);
#else
#include <cmath>
inline void x_sincos(f32 Angle, f32& Sine, f32& Cosine) { Sine = std::sin(Angle); Cosine = std::cos(Angle); }
inline f32 x_1oversqrt(f32 Val) { return 1.0f / std::sqrt(Val); }
inline f32 x_tan(f32 Angle) { return std::tan(Angle); }
inline f32 x_atan(f32 Val) { return std::atan(Val); }
inline f32 x_sqrt(f32 Val) { return std::sqrt(Val); }
inline f32 x_cos(f32 Angle) { return std::cos(Angle); }
inline f32 x_atan2(f32 Y, f32 X) { return std::atan2(Y, X); }
#endif

struct vector3
{
    f32 X, Y, Z;

    vector3() {}
    vector3(f32 _x, f32 _y, f32 _z) : X(_x), Y(_y), Z(_z) {}
    vector3(const vector3& v) : X(v.X), Y(v.Y), Z(v.Z) {}

    void Zero(void) { Z = 0.0f; Y = 0.0f; X = 0.0f; }
    void Set(f32 x, f32 y, f32 z) { X = x; Y = y; Z = z; }
    f32 Normalize(void);

    f32 SquaredLength(void) const
    {
        return (X * X) + (Y * Y) + (Z * Z);
    }

    f32 Dot(const vector3& V) const
    {
        return (X * V.X) + (Y * V.Y) + (Z * V.Z);
    }

    vector3 Cross(const vector3& V) const
    {
        return vector3((Y * V.Z) - (Z * V.Y),
                       (Z * V.X) - (X * V.Z),
                       (X * V.Y) - (Y * V.X));
    }

    vector3 operator-(void) const { return vector3(-X, -Y, -Z); }
    vector3& operator+=(const vector3& V) { X += V.X; Y += V.Y; Z += V.Z; return *this; }
    vector3& operator-=(const vector3& V) { X -= V.X; Y -= V.Y; Z -= V.Z; return *this; }
    vector3& operator*=(f32 Scalar) { X *= Scalar; Y *= Scalar; Z *= Scalar; return *this; }
    vector3& operator/=(f32 Scalar) { f32 inv = 1.0f / Scalar; X *= inv; Y *= inv; Z *= inv; return *this; }

    radian Pitch(void) const;
    radian Yaw(void) const;
    void PitchYaw(radian& aPitch, radian& aYaw) const;
};

inline vector3 operator+(const vector3& V1, const vector3& V2)
{
    return vector3(V1.X + V2.X, V1.Y + V2.Y, V1.Z + V2.Z);
}

inline vector3 operator-(const vector3& V1, const vector3& V2)
{
    return vector3(V1.X - V2.X, V1.Y - V2.Y, V1.Z - V2.Z);
}

inline vector3 operator*(const vector3& V, f32 Scalar)
{
    return vector3(V.X * Scalar, V.Y * Scalar, V.Z * Scalar);
}

inline vector3 operator*(f32 Scalar, const vector3& V)
{
    return vector3(V.X * Scalar, V.Y * Scalar, V.Z * Scalar);
}

inline f32 Dot(const vector3& V1, const vector3& V2)
{
    return V1.Dot(V2);
}

struct matrix4
{
    f32 M[4][4];

    void Identity(void);
    void Zero(void);
    void Orthogonalize(void);
    void Transpose(void);
    void SetTranslation(const vector3& T)
    {
        M[3][0] = T.X;
        M[3][1] = T.Y;
        M[3][2] = T.Z;
    }
    void Translate(const vector3& T);
    void RotateX(radian Rx);
    void RotateY(radian Ry);
    void RotateZ(radian Rz);

    matrix4& operator*=(const matrix4& M1);

    inline void Transform(vector3* Dest, const vector3* Source, s32 NVerts) const
    {
        s32 i;
        f32 X, Y, Z;
        for (i = 0; i < NVerts; i++)
        {
            X = Source[i].X;
            Y = Source[i].Y;
            Z = Source[i].Z;
            Dest[i].X = M[0][0] * X + M[1][0] * Y + M[2][0] * Z + M[3][0];
            Dest[i].Y = M[0][1] * X + M[1][1] * Y + M[2][1] * Z + M[3][1];
            Dest[i].Z = M[0][2] * X + M[1][2] * Y + M[2][2] * Z + M[3][2];
        }
    }

#ifdef TARGET_GC
    void SetColumns(const vector3& vX, const vector3& vY, const vector3& vZ)
        __asm__("SetColumns__7matrix4FRC7vector3RC7vector3RC7vector3");
#else
    void SetColumns(const vector3& vX, const vector3& vY, const vector3& vZ);
#endif
};

matrix4 operator*(const matrix4& a, const matrix4& b);

struct view 
{
    enum system
    {
        V_WORLD,
        V_CAMERA
    };
    
    enum axis
    {
        V_AXIS_X,
        V_AXIS_Y,
        V_AXIS_Z
    };

    view();
    ~view();

    void Clean(void);
    void SetMatrixLocked(xbool locked);
    void ConvertPoint(system destination, vector3& result, system source, const vector3& point);
    void GetW2VMatrix(matrix4& matrix);
    void GetV2WMatrix(matrix4& matrix);
    void SetPosition(system source, const vector3& position);
    void GetMatrix(matrix4* matrix) const;
    void SetViewport(s32 Left, s32 Top, s32 Right, s32 Bottom);
    void SetPixelSize(f32 pixelSize);
    void SetXFOV(radian XFOV);
    void SetZLimits(float param_1, float param_2);
    void PointToScreen(system System, const vector3& P, vector3& ScreenP);
    void GetViewport(s32& left, s32& top, s32& right, s32& bottom) const;
    void GetPosition(vector3& position) const;
    void GetXFOV(f32& fov) const;
    void GetYFOV(f32& fov) const;
    f32 CalculatePixelSizeForYFOV(f32 fov) const;
    void GetZLimits(f32& nearZ, f32& farZ) const;

    // View manipulation & orientation
    void SetRotations(system System, radian Pitch, radian Yaw, radian Roll);
    void SetRotations(system System, const matrix4& mat);
    void SetMatrix(const matrix4& mat);
    void Pivot(system System, axis Axis, radian Angle);
    void Rotate(system System, axis Axis, radian Angle);
    void Translate(system System, const vector3& Translation);
    void LookAt(const vector3& From, const vector3& To, const vector3& Up, s32 Flag);

    // Frustum, Projection & Planes
    void GetFrustum(f32& FrustumSX, f32& FrustumSY);
    void GetProjection(f32& ProjectXC0, f32& ProjectXC1, f32& ProjectYC0, f32& ProjectYC1);
    void GetViewPlanes(system System,
                       vector3& TopN,  f32& TopD,
                       vector3& BotN,  f32& BotD,
                       vector3& LftN,  f32& LftD,
                       vector3& RgtN,  f32& RgtD,
                       vector3& NearN, f32& NearD,
                       vector3& FarN,  f32& FarD);
    void GetScreenRay(system System, f32 SX, f32 SY, vector3& Dir);
    void GetViewEdges(system System,
                      vector3& TLEdge,
                      vector3& TREdge,
                      vector3& BLEdge,
                      vector3& BREdge);

    // Culling & In-View Queries
    xbool PointInView(system System, const vector3& P);
    xbool SphereInView(system System, const vector3& P, f32 Radius);
    xbool SphereOnViewFrustum(system System, const vector3& P, f32 Radius);
    xbool PolyInView(vector3* pVert, s32 NVerts,
                     vector3& TopN,  f32& TopD,
                     vector3& BotN,  f32& BotD,
                     vector3& LftN,  f32& LftD,
                     vector3& RgtN,  f32& RgtD,
                     vector3& NearN, f32& NearD,
                     vector3& FarN,  f32& FarD);
    xbool OrientedBBoxInView(vector3& Corner, vector3* pAxis);
    xbool BBoxInView(const vector3& MN, const vector3& MX);

    // High level camera operations
    void HorizLookAt(system System, const vector3& To);
    void OrbitPoint(const vector3& Point, f32 Dist, radian Pitch, radian Yaw);
    void GetPitchYaw(radian& Pitch, radian& Yaw);
    void GetYaw(radian& Yaw);

    xbool       m_Locked;
    s32         m_Pad04;
    vector3     m_WorldPos;
    s32         m_CleanCount;
    matrix4     m_WorldOrient;
    matrix4     m_W2V;
    matrix4     m_V2W;

    s32         m_ViewL;
    s32         m_ViewT;
    s32         m_ViewR;
    s32         m_ViewB;
    f32         m_AspectRatio;
    radian      m_XFOV;

    union {
        f32 m_ZNear;
        float unk_F0;
    };

    union {
        f32 m_ZFar;
        float unk_F4;
    };

    f32         m_ProjectXC0;
    f32         m_ProjectXC1;
    f32         m_ProjectYC0;
    f32         m_ProjectYC1;

    f32         m_FrustumSX;
    f32         m_FrustumSY;

    s32         m_Pad110;
    s32         m_Pad114;
    vector3     m_VETL, m_VEBL, m_VETR, m_VEBR;
    system      m_VESystem;

    vector3     m_TopN, m_BotN, m_LftN, m_RgtN, m_NearN, m_FarN;
    f32         m_TopD, m_BotD, m_LftD, m_RgtD, m_NearD, m_FarD;
    system      m_VPSystem;

    u32         m_DirtyFlags;
};

#endif // GAME_VIEW_HPP
