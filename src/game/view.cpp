// Vexx (GJXP51) - view: the position, direction and frustum of a camera, and tests of what it can see
// Range: 0x8000E384 - 0x80011A48 (14020 bytes, 32 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x80258938-0x80258B48, so the constants must stay literals.
#include "game/view.hpp"
#include "game/x_memory.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80258938[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80258964[] = "OS HALTED in DebugHalt()\n";
}

inline f32 vector3::Normalize(void)
{
    float inv;
    float len = X * X + Y * Y + Z * Z;
    if (len >= 1.0e-7f) {
        inv = x_1oversqrt(len);
        X *= inv;
        Y *= inv;
        Z *= inv;
    } else {
        float x = X * 1000000.0f;
        float y = Y * 1000000.0f;
        float z = Z * 1000000.0f;
        len = (x * x) + (y * y) + (z * z);
        if (len >= 1.0e-7f) {
            inv = x_1oversqrt(len);
            X = x * inv;
            Y = y * inv;
            Z = z * inv;
        }
    }
    return inv;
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
}

void view::Clean()
{
    f32 Len0, Len1, Len2;
    s32 i;

    m_CleanCount--;
    if (m_CleanCount > 0)
        return;

    Len0 = Len1 = Len2 = 0.0f;
    for (i = 0; i < 3; i++)
    {
        Len0 += m_WorldOrient.M[0][i] * m_WorldOrient.M[0][i];
        Len1 += m_WorldOrient.M[1][i] * m_WorldOrient.M[1][i];
        Len2 += m_WorldOrient.M[2][i] * m_WorldOrient.M[2][i];
    }

    Len0 = 1.0f / x_sqrt(Len0);
    Len1 = 1.0f / x_sqrt(Len1);
    Len2 = 1.0f / x_sqrt(Len2);

    for (i = 0; i < 3; i++)
    {
        m_WorldOrient.M[0][i] *= Len0;
        m_WorldOrient.M[1][i] *= Len1;
        m_WorldOrient.M[2][i] *= Len2;
    }

    m_WorldOrient.Orthogonalize();

    m_CleanCount = VIEW_CLEAN_COUNT;

    m_WorldOrient.M[3][0] = 0.0f;
    m_WorldOrient.M[3][1] = 0.0f;
    m_WorldOrient.M[3][2] = 0.0f;
    m_WorldOrient.M[3][3] = 1.0f;
    m_WorldOrient.M[0][3] = 0.0f;
    m_WorldOrient.M[1][3] = 0.0f;
    m_WorldOrient.M[2][3] = 0.0f;

    m_DirtyFlags |= DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES |
                          DIRTY_EDGES | DIRTY_YFOV;
}

view::view()
{
    s32 ViewR = 640;
    s32 ViewB = 480;
    s32 CleanCount = VIEW_CLEAN_COUNT;
    u32 DirtyFlags = DIRTY_ALL;

    x_memset(this, 0, 4);

    m_WorldPos.Zero();
    m_WorldOrient.Identity();

    m_CleanCount  = CleanCount;
    m_ViewL       = 0;
    m_ViewT       = 0;
    m_ViewR       = ViewR;
    m_ViewB       = ViewB;
    m_AspectRatio = 1.0f;
    m_XFOV        = 1.57079637f;
    m_ZNear       = 10.0f;
    m_ZFar        = 10000.0f;
    m_DirtyFlags  = DirtyFlags;
    m_Locked      = 0;
    m_Pad04       = 0;
}

void view::ConvertPoint(system DSTSystem, vector3& Dst,
                        system SRCSystem, const vector3& Src)
{
    vector3 World;
    matrix4 M;

    if (SRCSystem == DSTSystem)
    {
        Dst = Src;
        return;
    }

    if ((SRCSystem == V_WORLD) && (DSTSystem == V_CAMERA))
    {
        f32 WX, WY, WZ;

        GetW2VMatrix(M);

        WX = Src.X;
        WY = Src.Y;
        WZ = Src.Z;

        Dst.X = (M.M[0][0] * WX) + (M.M[1][0] * WY) + (M.M[2][0] * WZ) + M.M[3][0];
        Dst.Y = (M.M[0][1] * WX) + (M.M[1][1] * WY) + (M.M[2][1] * WZ) + M.M[3][1];
        Dst.Z = (M.M[0][2] * WX) + (M.M[1][2] * WY) + (M.M[2][2] * WZ) + M.M[3][2];

        return;
    }

    if ((SRCSystem == V_CAMERA) && (DSTSystem == V_WORLD))
    {
        f32 WX, WY, WZ;

        GetV2WMatrix(M);

        WX = Src.X;
        WY = Src.Y;
        WZ = Src.Z;

        Dst.X = (M.M[0][0] * WX) + (M.M[1][0] * WY) + (M.M[2][0] * WZ) + M.M[3][0];
        Dst.Y = (M.M[0][1] * WX) + (M.M[1][1] * WY) + (M.M[2][1] * WZ) + M.M[3][1];
        Dst.Z = (M.M[0][2] * WX) + (M.M[1][2] * WY) + (M.M[2][2] * WZ) + M.M[3][2];

        return;
    }

    switch (SRCSystem)
    {
        case V_WORLD:
            World = Src;
            break;

        case V_CAMERA:
            GetV2WMatrix(M);
            M.Transform(&World, &Src, 1);
            break;
    }

    switch (DSTSystem)
    {
        case V_WORLD:
            Dst = World;
            break;

        case V_CAMERA:
            GetW2VMatrix(M);
            M.Transform(&Dst, &World, 1);
            break;
    }
}

#ifdef TARGET_GC
extern "C" void fn_802213BC(matrix4* dest, const matrix4* a, const matrix4* b);  // the product of two matrices
extern "C" void x_sincos__FfRfRf(f32, f32&, f32&);
#else
static inline void fn_802213BC(matrix4* dest, const matrix4* a, const matrix4* b)
{
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            float sum = 0.0f;
            for (int k = 0; k < 4; k++) sum += a->M[k][j] * b->M[i][k];
            dest->M[i][j] = sum;
        }
    }
}
static inline void x_sincos__FfRfRf(f32 angle, f32& sine, f32& cosine) { x_sincos(angle, sine, cosine); }
#endif
static inline void ViewMathSinCos(f32 angle, f32& sine, f32& cosine) {
    x_sincos__FfRfRf(angle,sine,cosine);
}
// Explicit rotation matrices avoid an identity pass followed by overwritten
// entries and the extra aggregate-return copies in the early scaffold.
inline matrix4& matrix4::operator*=(const matrix4& M1)
{
    matrix4 result;
    fn_802213BC(&result, this, &M1);
    *this = result;
    return *this;
}

inline void matrix4::RotateX(radian angle)
{
    if (angle == 0.0f) return;
    matrix4 t, result;
    f32 sine,cosine;
    ViewMathSinCos(angle, sine, cosine);
    t.M[0][1]=t.M[0][2]=t.M[0][3]=t.M[1][0]=t.M[1][3]=t.M[2][0]=t.M[2][3]=t.M[3][0]=t.M[3][1]=t.M[3][2]=0.0f;
    t.M[3][3]=1.0f;
    t.M[0][0]=1.0f;
    t.M[1][1]=cosine;
    t.M[2][1]=-sine;
    t.M[1][2]=sine;
    t.M[2][2]=cosine;
    fn_802213BC(&result,&t,this);
    *this=result;
}
inline void matrix4::RotateY(radian angle)
{
    if (angle == 0.0f) return;
    matrix4 t, result;
    f32 sine, cosine;
    ViewMathSinCos(angle, sine, cosine);
    t.M[0][1]=t.M[0][3]=t.M[1][0]=t.M[1][2]=t.M[1][3]=t.M[2][1]=t.M[2][3]=t.M[3][0]=t.M[3][1]=t.M[3][2]=0.0f;
    t.M[3][3]=1.0f;
    t.M[0][0]=cosine;
    t.M[2][0]=sine;
    t.M[1][1]=1.0f;
    t.M[0][2]=-sine;
    t.M[2][2]=cosine;
    fn_802213BC(&result,&t,this);
    *this=result;
}
inline void matrix4::RotateZ(radian angle)
{
    if (angle == 0.0f) return;
    matrix4 t, result;
    f32 sine, cosine;
    ViewMathSinCos(angle, sine, cosine);
    t.M[0][2]=t.M[0][3]=t.M[1][2]=t.M[1][3]=t.M[2][0]=t.M[2][1]=t.M[2][3]=t.M[3][0]=t.M[3][1]=t.M[3][2]=0.0f;
    t.M[3][3]=1.0f;
    t.M[2][2]=1.0f;
    t.M[0][0]=cosine;
    t.M[1][0]=-sine;
    t.M[0][1]=sine;
    t.M[1][1]=cosine;
    fn_802213BC(&result,&t,this);
    *this=result;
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
        }
        m_WorldOrient *= M;
    }

    Clean();
    m_DirtyFlags |= (DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES | DIRTY_EDGES);
}

static inline void ViewLookAtAxes(matrix4& m,const vector3& x,const vector3& y,const vector3& z) {
m.M[0][0]=x.X;
m.M[0][1]=x.Y;
m.M[0][2]=x.Z;
m.M[1][0]=y.X;
m.M[1][1]=y.Y;
m.M[1][2]=y.Z;
m.M[2][0]=z.X;
m.M[2][1]=z.Y;
m.M[2][2]=z.Z;
}
void view::LookAt(const vector3& From,const vector3& To,const vector3& Up,int Flag) {
    vector3 ZAxis=To-From;
    ZAxis.Normalize();
    vector3 XAxis=ZAxis.Cross(Up);
    vector3 YAxis=XAxis.Cross(ZAxis);
    m_WorldOrient.Identity();
    ViewLookAtAxes(m_WorldOrient,XAxis,YAxis,ZAxis);
    m_WorldPos=From;
    if(Flag)Clean();
    m_DirtyFlags|=DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES | DIRTY_EDGES;
}

static inline vector3 ViewSetMatrixTranslation(const matrix4& m) { return vector3(m.M[3][0],m.M[3][1],m.M[3][2]); }
void view::SetMatrix(const matrix4& Orient) {
    m_WorldOrient.Identity();
    {
        matrix4 result;
        fn_802213BC(&result,&Orient,&m_WorldOrient);
        m_WorldOrient = result;
    }
    m_WorldPos=ViewSetMatrixTranslation(Orient);
    Clean();
    m_DirtyFlags |= DIRTY_ALL;
}

extern "C" const float lbl_802589C4[] = {0.0f, 1.0f};  // nothing reads it: of a function that the linker removed

inline void matrix4::Transpose(void)
{
    f32 t;
    t = M[1][0]; M[1][0] = M[0][1]; M[0][1] = t;
    t = M[2][0]; M[2][0] = M[0][2]; M[0][2] = t;
    t = M[3][0]; M[3][0] = M[0][3]; M[0][3] = t;
    t = M[2][1]; M[2][1] = M[1][2]; M[1][2] = t;
    t = M[3][1]; M[3][1] = M[1][3]; M[1][3] = t;
    t = M[3][2]; M[3][2] = M[2][3]; M[2][3] = t;
}

void view::GetW2VMatrix(matrix4& W2V)
{
    if (m_DirtyFlags & DIRTY_W2V)
    {
        matrix4 M;
        vector3 T;
        T = m_WorldPos;
        T = -T;

        m_WorldOrient.M[3][0] = 0.0f;
        m_WorldOrient.M[3][1] = 0.0f;
        m_WorldOrient.M[3][2] = 0.0f;
        m_WorldOrient.M[0][3] = 0.0f;
        m_WorldOrient.M[3][3] = 1.0f;
        m_WorldOrient.M[1][3] = 0.0f;
        m_WorldOrient.M[2][3] = 0.0f;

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
        m_WorldOrient.M[3][0] = 0.0f;
        m_WorldOrient.M[3][1] = 0.0f;
        m_WorldOrient.M[3][2] = 0.0f;
        m_WorldOrient.M[3][3] = 1.0f;
        m_WorldOrient.M[0][3] = 0.0f;
        m_WorldOrient.M[1][3] = 0.0f;
        m_WorldOrient.M[2][3] = 0.0f;

        m_V2W = m_WorldOrient;
        vector3* position = &m_WorldPos;
        matrix4* matrix = &m_V2W;
        matrix->M[3][0] += position->X;
        matrix->M[3][1] += position->Y;
        matrix->M[3][2] += position->Z;

        m_DirtyFlags &= ~(DIRTY_V2W);
    }
    V2W = m_V2W;
}

inline void view::GetFrustum(f32& FrustumSX, f32& FrustumSY)
{
    if (m_DirtyFlags & DIRTY_FRUSTUM)
    {
        radian YFOV;
        GetYFOV(YFOV);
        f32 half = 0.5f;
        f32 tangent = x_tan(m_XFOV * half);
        f32 one = 1.0f;
        m_FrustumSX = one / tangent;
        m_FrustumSY = one / x_tan(YFOV * half);
        m_DirtyFlags &= ~DIRTY_FRUSTUM;
    }
    FrustumSX = m_FrustumSX;
    FrustumSY = m_FrustumSY;
}

void view::GetProjection(f32& ProjectXC0,f32& ProjectXC1,f32& ProjectYC0,f32& ProjectYC1)
{
    if (m_DirtyFlags & DIRTY_PROJECT) {
        f32 FSX,FSY;
        GetFrustum(FSX,FSY);
        m_ProjectXC0=(m_ViewR+m_ViewL)*0.5f;
        m_ProjectYC0=(m_ViewT+m_ViewB)*0.5f;
        m_ProjectXC1=-FSX*((m_ViewR-m_ViewL)*0.5f);
        m_ProjectYC1=-FSY*((m_ViewB-m_ViewT)*0.5f);
        m_DirtyFlags &= ~DIRTY_PROJECT;
    }
    ProjectXC0=m_ProjectXC0;
    ProjectYC0=m_ProjectYC0;
    ProjectXC1=m_ProjectXC1;
    ProjectYC1=m_ProjectYC1;
}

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
        vector3 FarPt,NearPt;
FarPt.Set(0.0f,0.0f,0.0f);
        NearPt.Set(0.0f,0.0f,0.0f);
        GetFrustum(FX,FY);

        XLen = 1.0f/x_sqrt(FX*FX+1.0f);
        YLen = 1.0f/x_sqrt(FY*FY+1.0f);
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

    TopN=m_TopN;BotN=m_BotN;LftN=m_LftN;RgtN=m_RgtN;NearN=m_NearN;FarN=m_FarN;
    TopD=m_TopD;BotD=m_BotD;LftD=m_LftD;RgtD=m_RgtD;NearD=m_NearD;FarD=m_FarD;
}

void view::GetScreenRay(system System,f32 SX,f32 SY,vector3& Dir)
{
    vector3 Eye(0.0f,0.0f,0.0f);
    f32 XC0, XC1, YC0, YC1;
    GetProjection(XC0,XC1,YC0,YC1);
    Dir.Z=1000.0f;
    Dir.X=(SX-XC0)*(Dir.Z/XC1);
    Dir.Y=(SY-YC0)*(Dir.Z/YC1);
    ConvertPoint(System,Dir,V_CAMERA,Dir);
    ConvertPoint(System,Eye,V_CAMERA,Eye);
    Dir -= Eye;
    Dir.Normalize();
}

void view::GetViewEdges(system System,
                         vector3& TLEdge,
                         vector3& TREdge,
                         vector3& BLEdge,
                         vector3& BREdge)
{
    if ((m_DirtyFlags & DIRTY_EDGES) || (m_VESystem != System))
    {
        f32 FSX, FSY, DX, DY, DZ, L;
        // Its lifetime spans the frustum call; initialization follows sqrt.
        vector3 EY;

        GetFrustum(FSX,FSY);

        DZ  = 1.0f;
        DY  = DZ / FSY;
        DX  = DZ / FSX;
        L   = DZ/x_sqrt(DX*DX+DY*DY+DZ);
        DZ = L;
        DX *= L;
        DY *= L;

        EY.X=EY.Y=EY.Z=0.0f;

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

extern "C" const float lbl_80258A1C[] = {0.5f, 1.0f};  // nothing reads it: of a function that the linker removed

xbool view::SphereInView(system System,const vector3& P,f32 Radius) {
    f32 FX,FY,Offset;
    vector3 V;
    ConvertPoint(V_CAMERA,V,System,P);
    GetFrustum(FX,FY);
    if(V.Z+Radius<m_ZNear)return FALSE;
    if(V.Z-Radius>m_ZFar)return FALSE;
    f32 half=0.5f;
    f32 rightAngle=1.57079637f;
    Offset=Radius/x_cos(rightAngle-m_XFOV*half);
    if(V.X*FX>V.Z+Offset)return FALSE;
    if(-V.X*FX>V.Z+Offset)return FALSE;
    float YFOV;
    GetYFOV(YFOV);
    Offset=Radius/x_cos(rightAngle-YFOV*half);
    if(V.Y*FY>V.Z+Offset)return FALSE;
    if(-V.Y*FY>V.Z+Offset)return FALSE;
    return TRUE;
}

// Retail oriented-box clipping and external scratch storage.
extern "C" {
extern vector3 lbl_802E79C0[24];
extern int lbl_802E7AE0;
void* memset(void*,int,int,...);
xbool PolyInView__4viewFP7vector3iR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3RfR7vector3Rf(vector3*,int&,const vector3*,int,float,float,float,float);
}
extern "C" const float lbl_80258A30[] = {0.5f, 1.0f};  // nothing reads it: of a function that the linker removed

inline void* operator new[](__SIZE_TYPE__,vector3* where) { return where; }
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

extern "C" const int lbl_80258A38[24] = {3, 1, 5, 7, 7, 5, 4, 6, 6, 4, 0, 2, 2, 0, 1, 3, 2, 3, 7, 6, 5, 1, 0, 4};  // the corners of the six sides of a box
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

        GetFrustum(FX,FY);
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
        memset(VertInCount,0,32);
        s32 planeOutCount[6];
        memset(planeOutCount,0,24);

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
                    planeOutCount[i]++;
                }
            }

            if (planeOutCount[i] == 8)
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

static inline vector3 ViewBBoxDivide(const vector3& v,float divisor) {
    float inverse=1.0f/divisor;
    return vector3(v.X*inverse,v.Y*inverse,v.Z*inverse);
}
xbool view::BBoxInView(const vector3& MN,const vector3& MX) {
    {
        vector3 Eye,Dir;
        float XC0,XC1,YC0,YC1;
        GetPosition(Eye);
        GetProjection(XC0,XC1,YC0,YC1);
        GetScreenRay(V_WORLD,XC0,YC0,Dir);
        Eye=Eye+ViewBBoxDivide(Dir*(m_ZNear+m_ZFar),2.0f);
        if(Eye.X>=MN.X && Eye.X<=MX.X && Eye.Y>=MN.Y && Eye.Y<=MX.Y && Eye.Z>=MN.Z && Eye.Z<=MX.Z)
            return TRUE;
    }
    vector3 Corner;
    vector3 Axis[3];
    Corner=MN;
    Axis[0].X=MX.X-MN.X; Axis[0].Y=0.0f;Axis[0].Z=0.0f;
    Axis[1].X=0.0f;Axis[1].Y=MX.Y-MN.Y;Axis[1].Z=0.0f;
    Axis[2].X=0.0f;Axis[2].Y=0.0f;Axis[2].Z=MX.Z-MN.Z;
    return OrientedBBoxInView(Corner,Axis);
}

xbool view::SphereOnViewFrustum(system System,const vector3& P,f32 Radius) {
    f32 FX,FY,Offset;
    vector3 V;
    ConvertPoint(V_CAMERA,V,System,P);
    GetFrustum(FX,FY);
    if(V.Z-Radius<=m_ZNear)return TRUE;
    if(V.Z+Radius>=m_ZFar)return TRUE;
    f32 half=0.5f;
    f32 rightAngle=1.57079637f;
    Offset=Radius/x_cos(rightAngle-m_XFOV*half);
    if(V.X*FX>V.Z-Offset)return TRUE;
    if(-V.X*FX>V.Z-Offset)return TRUE;
    float YFOV;
    GetYFOV(YFOV);
    Offset=Radius/x_cos(rightAngle-YFOV*half);
    if(V.Y*FY>V.Z-Offset)return TRUE;
    return -V.Y*FY>V.Z-Offset;
}

extern "C" const float lbl_80258ABC[] = {0.5f, 1.0f, 1.57079637f};  // nothing reads it: of a function that the linker removed

inline radian vector3::Pitch(void) const
{
    f32 L = (f32)x_sqrt((X * X) + (Z * Z));
    return -x_atan2(Y, L);
}

inline radian vector3::Yaw(void) const
{
    return x_atan2(X, Z);
}

inline void vector3::PitchYaw(radian& aPitch, radian& aYaw) const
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

extern "C" const float lbl_80258AD0[] = {0.0f, 1.0f};  // nothing reads it: of a function that the linker removed

view::~view()
{
    x_memset(this, 0, 4);
}

void view::SetMatrixLocked(xbool locked)
{
    m_Pad04 = locked;
}

void view::SetViewport(s32 Left, s32 Top, s32 Right, s32 Bottom)
{
    m_ViewL = Left;
    m_ViewT = Top;
    m_ViewR = Right;
    m_ViewB = Bottom;
    m_DirtyFlags |= (DIRTY_PROJECT | DIRTY_FRUSTUM | DIRTY_YFOV);
}

void view::SetPixelSize(f32 pixelSize)
{
    m_AspectRatio = pixelSize;
    m_DirtyFlags |= (DIRTY_PROJECT | DIRTY_FRUSTUM | DIRTY_YFOV);
}

void view::SetXFOV(radian XFOV)
{
    m_XFOV = XFOV;
    if (m_XFOV < 0.01745329238474369f)
        m_XFOV = 0.01745329238474369f;
    m_DirtyFlags |= (DIRTY_PROJECT | DIRTY_FRUSTUM | DIRTY_PLANES | DIRTY_EDGES | DIRTY_YFOV);
}

extern "C" const float lbl_80258ADC[] = {0.0f, 1.0f, 0.5f, 1.0f};  // nothing reads it: of a function that the linker removed

void view::SetZLimits(float param_1, float param_2)
{
    m_ZNear = param_1;
    m_ZFar = param_2;
}

void view::SetPosition(system source, const vector3& position)
{
    if (!m_Pad04) {
        ConvertPoint(V_WORLD, m_WorldPos, source, position);
        m_DirtyFlags |= DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES | DIRTY_EDGES;
    }
}

void view::GetMatrix(matrix4* matrix) const
{
    *matrix = m_WorldOrient;
}

void view::PointToScreen(system System, const vector3& P, vector3& ScreenP)
{
    f32 PXC0, PXC1, PYC0, PYC1;
    vector3 V;

    ConvertPoint(V_CAMERA, V, System, P);
    GetProjection(PXC0, PXC1, PYC0, PYC1);

    if (V.Z >= 0.01f)
    {
        ScreenP.X = PXC0 + PXC1 * (V.X / V.Z);
        ScreenP.Y = PYC0 + PYC1 * (V.Y / V.Z);
        ScreenP.Z = V.Z;
    }
    else
    {
        f32 SZ = V.Z;

        if (SZ > -0.01f)
            SZ = 0.01f;

        if (SZ < 0.0f)
            SZ = -SZ;

        ScreenP.X = PXC0 + PXC1 * (V.X / SZ);
        ScreenP.Y = PYC0 + PYC1 * (V.Y / SZ);
        ScreenP.Z = SZ;
    }
}

// Constants of functions that the original linker removed, two conversions of int to float among them
extern "C" const float lbl_80258AF8[] = {0.5f, 1.57079637f, 1.0f, 0.0f, 10.0f, 0.0f, 176.0f, -0.0f, 100.0f, 10.0f, 176.0f, -0.0f, 100.0f, 0.0f};  // nothing reads it: of a function that the linker removed

void view::GetViewport(s32& left, s32& top, s32& right, s32& bottom) const
{
    left = m_ViewL;
    top = m_ViewT;
    bottom = m_ViewB;
    right = m_ViewR;
}

void view::GetPosition(vector3& position) const
{
    position = m_WorldPos;
}

void view::GetXFOV(f32& fov) const
{
    fov = m_XFOV;
}

void view::GetYFOV(f32& fov) const
{
    const f32 width = (f32)(m_ViewR - m_ViewL);
    const f32 height = (f32)(m_ViewB - m_ViewT);
    const f32 scaledHeight = height * m_AspectRatio;
    fov = 2.0f * x_atan(x_tan(m_XFOV * 0.5f) * (scaledHeight / width));
}

f32 view::CalculatePixelSizeForYFOV(f32 fov) const
{
    f32 result = fov / m_XFOV;
    result *= (f32)(m_ViewR - m_ViewL);
    result /= (f32)(m_ViewB - m_ViewT);
    return result;
}

void view::GetZLimits(f32& nearZ, f32& farZ) const
{
    nearZ = m_ZNear;
    farZ = m_ZFar;
}
