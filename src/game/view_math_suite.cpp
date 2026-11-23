// Combined view math suite: view_rotations through view_lookat
// Address range: 0x8000EAD0 - 0x800116B4
// NONMATCHING: eight functions pass strict verification; see
// analysis-notes/evidence/view-math-suite-checkpoint-2026-11-23.md for residuals.

// --- Begin src/game/view_rotations.cpp ---
#include "game/view.hpp"

// These operations are inlined in the retail suite. Keep their definitions in
// this translation unit so the reconstruction does not call absent helpers.
static inline void ViewMathIdentity(matrix4& m)
{
    m.M[0][1] = m.M[0][2] = m.M[0][3] =
    m.M[1][0] = m.M[1][2] = m.M[1][3] =
    m.M[2][0] = m.M[2][1] = m.M[2][3] =
    m.M[3][0] = m.M[3][1] = m.M[3][2] = 0.0f;
    m.M[0][0] = m.M[1][1] = m.M[2][2] = m.M[3][3] = 1.0f;
}

static inline void ViewMathNormalize(vector3& v)
{
    f32 length = v.X*v.X + v.Y*v.Y + v.Z*v.Z;
    if (length >= 1.0e-7f) {
        f32 inverse = x_1oversqrt(length);
        v.X *= inverse; v.Y *= inverse; v.Z *= inverse;
    } else {
        f32 x = v.X*1000000.0f, y = v.Y*1000000.0f, z = v.Z*1000000.0f;
        length = x*x + y*y + z*z;
        if (length >= 1.0e-7f) {
            f32 inverse = x_1oversqrt(length);
            v.X = x*inverse; v.Y = y*inverse; v.Z = z*inverse;
        }
    }
}

#ifdef TARGET_GC
extern "C" void fn_802213BC(matrix4* dest, const matrix4* a, const matrix4* b);
inline matrix4 operator*(const matrix4& a, const matrix4& b)
{
    matrix4 res;
    fn_802213BC(&res, &a, &b);
    return res;
}
#else
inline matrix4 operator*(const matrix4& a, const matrix4& b)
{
    matrix4 res;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            float sum = 0.0f;
            for (int k = 0; k < 4; k++) sum += a.M[k][j] * b.M[i][k];
            res.M[i][j] = sum;
        }
    }
    return res;
}
#endif

inline matrix4& matrix4::operator*=(const matrix4& M1)
{
    *this = *this * M1;
    return *this;
}

extern "C" void x_sincos__FfRfRf(f32, f32&, f32&);
static inline void ViewMathSinCos(f32 angle, f32& sine, f32& cosine) {
#ifdef TARGET_GC
    x_sincos__FfRfRf(angle,sine,cosine);
#else
    x_sincos(angle,sine,cosine);
#endif
}
// Explicit rotation matrices avoid an identity pass followed by overwritten
// entries and the extra aggregate-return copies in the early scaffold.
static inline void ViewMathRotateX(matrix4& self, radian angle, f32 zero, const f32& one)
{
    if (angle == zero) return;
    matrix4 t, result;
    f32 sine, cosine;
    ViewMathSinCos(angle, sine, cosine);
    *(f32*)((char*)&t+4)=*(f32*)((char*)&t+8)=*(f32*)((char*)&t+12)=*(f32*)((char*)&t+16)=*(f32*)((char*)&t+28)=*(f32*)((char*)&t+32)=*(f32*)((char*)&t+44)=*(f32*)((char*)&t+48)=*(f32*)((char*)&t+52)=*(f32*)((char*)&t+56)=zero;
    *(f32*)((char*)&t+60)=one;
    *(f32*)((char*)&t+40)=cosine;
    *(f32*)((char*)&t+36)=-sine;
    *(f32*)((char*)&t+24)=sine;
    *(f32*)((char*)&t+20)=cosine;
    *(f32*)((char*)&t+0)=one;
#ifdef TARGET_GC
    fn_802213BC(&result,&t,&self);
#else
    result=t*self;
#endif
    self=result;
}
static inline void ViewMathRotateY(matrix4& self, radian angle, f32 zero, const f32& one)
{
    if (angle == zero) return;
    matrix4 t, result;
    f32 sine, cosine;
    ViewMathSinCos(angle, sine, cosine);
    *(f32*)((char*)&t+4)=*(f32*)((char*)&t+12)=*(f32*)((char*)&t+16)=*(f32*)((char*)&t+24)=*(f32*)((char*)&t+28)=*(f32*)((char*)&t+36)=*(f32*)((char*)&t+44)=*(f32*)((char*)&t+48)=*(f32*)((char*)&t+52)=*(f32*)((char*)&t+56)=zero;
    *(f32*)((char*)&t+60)=one;
    *(f32*)((char*)&t+40)=cosine;
    *(f32*)((char*)&t+32)=sine;
    *(f32*)((char*)&t+20)=one;
    *(f32*)((char*)&t+8)=-sine;
    *(f32*)((char*)&t+0)=cosine;
#ifdef TARGET_GC
    fn_802213BC(&result,&t,&self);
#else
    result=t*self;
#endif
    self=result;
}
static inline void ViewMathRotateZ(matrix4& self, radian angle, f32 zero, const f32& one)
{
    if (angle == zero) return;
    matrix4 t, result;
    f32 sine, cosine;
    ViewMathSinCos(angle, sine, cosine);
    *(f32*)((char*)&t+8)=*(f32*)((char*)&t+12)=*(f32*)((char*)&t+24)=*(f32*)((char*)&t+28)=*(f32*)((char*)&t+32)=*(f32*)((char*)&t+36)=*(f32*)((char*)&t+44)=*(f32*)((char*)&t+48)=*(f32*)((char*)&t+52)=*(f32*)((char*)&t+56)=zero;
    *(f32*)((char*)&t+60)=one;
    *(f32*)((char*)&t+40)=one;
    *(f32*)((char*)&t+20)=cosine;
    *(f32*)((char*)&t+16)=-sine;
    *(f32*)((char*)&t+4)=sine;
    *(f32*)((char*)&t+0)=cosine;
#ifdef TARGET_GC
    fn_802213BC(&result,&t,&self);
#else
    result=t*self;
#endif
    self=result;
}
extern "C" const float lbl_802589A4, lbl_802589A8, lbl_80258AC8, lbl_80258ACC;
inline void matrix4::RotateX(radian angle) { ViewMathRotateX(*this,angle,0.0f,1.0f); }
inline void matrix4::RotateY(radian angle) { ViewMathRotateY(*this,angle,0.0f,1.0f); }
inline void matrix4::RotateZ(radian angle) { ViewMathRotateZ(*this,angle,0.0f,1.0f); }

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

extern "C" float lbl_802589AC,lbl_802589B0,lbl_802589B4,lbl_802589B8;
static inline void ViewLookAtIdentity(matrix4& m) {
    *(float*)((char*)&m+4) = *(float*)((char*)&m+8) = *(float*)((char*)&m+12) =
    *(float*)((char*)&m+16) = *(float*)((char*)&m+24) = *(float*)((char*)&m+28) =
    *(float*)((char*)&m+32) = *(float*)((char*)&m+36) = *(float*)((char*)&m+44) =
    *(float*)((char*)&m+48) = *(float*)((char*)&m+52) = *(float*)((char*)&m+56) = lbl_802589B4;
    *(float*)((char*)&m+0) = *(float*)((char*)&m+20) = *(float*)((char*)&m+40) = *(float*)((char*)&m+60) = lbl_802589B8;
}
static inline float ViewLookAtNormalize(vector3& v) {
    float r=0.0f;
    float length=*(float*)((char*)&v+0)**(float*)((char*)&v+0)+*(float*)((char*)&v+4)**(float*)((char*)&v+4)+*(float*)((char*)&v+8)**(float*)((char*)&v+8);
    if(length>=lbl_802589AC) {
        r=x_1oversqrt(length); *(float*)((char*)&v+0)*=r; *(float*)((char*)&v+4)*=r; *(float*)((char*)&v+8)*=r;
    } else {
        float x=*(float*)((char*)&v+0)*lbl_802589B0,y=*(float*)((char*)&v+4)*lbl_802589B0,z=*(float*)((char*)&v+8)*lbl_802589B0;
        length=x*x+y*y+z*z;
        if(length>=lbl_802589AC) {
            r=x_1oversqrt(length);*(float*)((char*)&v+0)=x*r;*(float*)((char*)&v+4)=y*r;*(float*)((char*)&v+8)=z*r;
        }
    }
    return r;
}
static inline void ViewLookAtAxes(matrix4& m,const vector3& x,const vector3& y,const vector3& z) {
*(float*)((char*)&m+0)=*(float*)((char*)&x+0);
*(float*)((char*)&m+4)=*(float*)((char*)&x+4);
*(float*)((char*)&m+8)=*(float*)((char*)&x+8);
*(float*)((char*)&m+16)=*(float*)((char*)&y+0);
*(float*)((char*)&m+20)=*(float*)((char*)&y+4);
*(float*)((char*)&m+24)=*(float*)((char*)&y+8);
*(float*)((char*)&m+32)=*(float*)((char*)&z+0);
*(float*)((char*)&m+36)=*(float*)((char*)&z+4);
*(float*)((char*)&m+40)=*(float*)((char*)&z+8);
}
void view::LookAt(const vector3& From,const vector3& To,const vector3& Up,int Flag) {
    view* self=this;
    vector3 ZAxis=To-From;
    ViewLookAtNormalize(ZAxis);
    vector3 XAxis=ZAxis.Cross(Up);
    vector3 YAxis=XAxis.Cross(ZAxis);
    char pad[24];
    ViewLookAtIdentity(self->m_WorldOrient);
    ViewLookAtAxes(self->m_WorldOrient,XAxis,YAxis,ZAxis);
    self->m_WorldPos=From;
    if(Flag)self->Clean();
    self->m_DirtyFlags|=0x3C;
}


extern "C" float lbl_802589BC, lbl_802589C0;
extern "C" void fn_802213BC(matrix4*, const matrix4*, const matrix4*);
static inline void ViewSetMatrixIdentity(matrix4& m) {
    *(float*)((char*)&m+4) = *(float*)((char*)&m+8) = *(float*)((char*)&m+12) =
    *(float*)((char*)&m+16) = *(float*)((char*)&m+24) = *(float*)((char*)&m+28) =
    *(float*)((char*)&m+32) = *(float*)((char*)&m+36) = *(float*)((char*)&m+44) =
    *(float*)((char*)&m+48) = *(float*)((char*)&m+52) = *(float*)((char*)&m+56) = lbl_802589BC;
    *(float*)((char*)&m+0) = *(float*)((char*)&m+20) = *(float*)((char*)&m+40) = *(float*)((char*)&m+60) = lbl_802589C0;
}
static inline vector3 ViewSetMatrixTranslation(const matrix4& m) { return vector3(*(float*)((char*)&m+48),*(float*)((char*)&m+52),*(float*)((char*)&m+56)); }
void view::SetMatrix(const matrix4& Orient) {
    view* self=this;
    ViewSetMatrixIdentity(self->m_WorldOrient);
    {
        matrix4 tmp;
        fn_802213BC(&tmp,&Orient,&self->m_WorldOrient);
        self->m_WorldOrient = tmp;
    }
    self->m_WorldPos=ViewSetMatrixTranslation(Orient);
    self->Clean();
    self->m_DirtyFlags |= DIRTY_ALL;
}


// --- End src/game/view_rotations.cpp ---

// --- Begin src/game/view_matrix.cpp ---
#include "game/view.hpp"

inline void matrix4::Translate(const vector3& T)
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

extern "C" const float lbl_802589CC, lbl_802589D0;
extern "C" void fn_802213BC(matrix4*, const matrix4*, const matrix4*);
static inline void ViewW2VIdentity(matrix4& m)
{
    const float* zero = &lbl_802589CC;
    m.M[0][1] = m.M[0][2] = m.M[0][3] =
    m.M[1][0] = m.M[1][2] = m.M[1][3] =
    m.M[2][0] = m.M[2][1] = m.M[2][3] =
    m.M[3][0] = m.M[3][1] = m.M[3][2] = *zero;
    m.M[0][0] = m.M[1][1] = m.M[2][2] = m.M[3][3] = lbl_802589D0;
}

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

static inline matrix4& ViewW2VMultiply(matrix4& self, const matrix4& rhs) { matrix4 result; fn_802213BC(&result,&self,&rhs); self=result; return self; }
void view::GetW2VMatrix(matrix4& W2V)
{
    if (m_DirtyFlags & DIRTY_W2V)
    {
        matrix4 M;
        vector3 T;
        T = m_WorldPos;
        T = -T;

        m_WorldOrient.M[3][0] = lbl_802589CC;
        m_WorldOrient.M[3][1] = lbl_802589CC;
        m_WorldOrient.M[3][2] = lbl_802589CC;
        m_WorldOrient.M[0][3] = lbl_802589CC;
        m_WorldOrient.M[3][3] = lbl_802589D0;
        m_WorldOrient.M[1][3] = lbl_802589CC;
        m_WorldOrient.M[2][3] = lbl_802589CC;

        m_W2V = m_WorldOrient;
        m_W2V.Transpose();

        ViewW2VIdentity(M);
        M.SetTranslation(T);
        ViewW2VMultiply(m_W2V, M);

        m_DirtyFlags &= ~(DIRTY_W2V);
    }
    W2V = m_W2V;
}



extern "C" float lbl_802589D4, lbl_802589D8;

void view::GetV2WMatrix(matrix4& V2W)
{
    if (m_DirtyFlags & DIRTY_V2W)
    {
        m_WorldOrient.M[3][0] = lbl_802589D4;
        m_WorldOrient.M[3][1] = lbl_802589D4;
        m_WorldOrient.M[3][2] = lbl_802589D4;
        m_WorldOrient.M[3][3] = lbl_802589D8;
        m_WorldOrient.M[0][3] = lbl_802589D4;
        m_WorldOrient.M[1][3] = lbl_802589D4;
        m_WorldOrient.M[2][3] = lbl_802589D4;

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



// --- End src/game/view_matrix.cpp ---

// --- Begin src/game/view_projection.cpp ---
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

extern "C" const float lbl_802589DC, lbl_802589E0;
static inline void ViewProjectionFrustum(view* self, f32& FrustumSX, f32& FrustumSY)
{
    if (self->m_DirtyFlags & DIRTY_FRUSTUM) {
        radian YFOV[5];
        self->GetYFOV(YFOV[0]);
        f32 half = lbl_802589DC;
        f32 tx = x_tan(self->m_XFOV * half);
        f32 one = lbl_802589E0;
        self->m_FrustumSX = one / tx;
        self->m_FrustumSY = one / x_tan(YFOV[0] * half);
        self->m_DirtyFlags &= ~DIRTY_FRUSTUM;
    }
    FrustumSX=self->m_FrustumSX;
    FrustumSY=self->m_FrustumSY;
}
void view::GetProjection(f32& ProjectXC0,f32& ProjectXC1,f32& ProjectYC0,f32& ProjectYC1)
{
    if (m_DirtyFlags & DIRTY_PROJECT) {
        f32 FSX,FSY;
        ViewProjectionFrustum(this,FSX,FSY);
        m_ProjectXC0=(m_ViewR+m_ViewL)*lbl_802589DC;
        m_ProjectYC0=(m_ViewT+m_ViewB)*lbl_802589DC;
        m_ProjectXC1=-FSX*((m_ViewR-m_ViewL)*lbl_802589DC);
        m_ProjectYC1=-FSY*((m_ViewB-m_ViewT)*lbl_802589DC);
        m_DirtyFlags &= ~DIRTY_PROJECT;
    }
    ProjectXC0=m_ProjectXC0;
    ProjectYC0=m_ProjectYC0;
    ProjectXC1=m_ProjectXC1;
    ProjectYC1=m_ProjectYC1;
}


// --- End src/game/view_projection.cpp ---

// --- Begin src/game/view_planes.cpp ---
#include "game/view.hpp"

extern "C" const float lbl_802589F0,lbl_802589F4,lbl_802589F8,lbl_802589FC;
static inline void ViewPlanesFrustum(view* self,f32& sx,f32& sy) {
    if(self->m_DirtyFlags&DIRTY_FRUSTUM) {
        radian yfov;
        self->GetYFOV(yfov);
        f32 half=lbl_802589F4;
        f32 tx=x_tan(self->m_XFOV*half);
        f32 one=lbl_802589F8;
        self->m_FrustumSX=one/tx;
        self->m_FrustumSY=one/x_tan(yfov*half);
        self->m_DirtyFlags&=~DIRTY_FRUSTUM;
    }
    sx=self->m_FrustumSX;sy=self->m_FrustumSY;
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
        vector3 Eye(lbl_802589F0, lbl_802589F0, lbl_802589F0);
        vector3 FarPt(lbl_802589F0, lbl_802589F0, lbl_802589F0);
        vector3 NearPt(lbl_802589F0, lbl_802589F0, lbl_802589F0);

        // Keep both point addresses live through conversion and plane dots.
        vector3* nearPoint=&NearPt; vector3* farPoint=&FarPt;
        ViewPlanesFrustum(this,FX,FY);

        XLen = lbl_802589F8/x_sqrt(FX*FX+lbl_802589F8);
        YLen = lbl_802589F8/x_sqrt(FY*FY+lbl_802589F8);
        m_TopN.X  = lbl_802589F0;         m_TopN.Y  = (-FY) * YLen; m_TopN.Z  = YLen;
        m_BotN.X  = lbl_802589F0;         m_BotN.Y  = ( FY) * YLen; m_BotN.Z  = YLen;
        m_LftN.X  = (-FX) * XLen; m_LftN.Y  = lbl_802589F0;         m_LftN.Z  = XLen;
        m_RgtN.X  = ( FX) * XLen; m_RgtN.Y  = lbl_802589F0;         m_RgtN.Z  = XLen;
        m_NearN.X = lbl_802589F0;         m_NearN.Y = lbl_802589F0;         m_NearN.Z = lbl_802589F8;
        m_FarN.X  = lbl_802589F0;         m_FarN.Y  = lbl_802589F0;         m_FarN.Z  = lbl_802589FC;
        nearPoint->Z  = m_ZNear;
        farPoint->Z   = m_ZFar;

        ConvertPoint(System, m_TopN,  V_CAMERA, m_TopN);
        ConvertPoint(System, m_BotN,  V_CAMERA, m_BotN);
        ConvertPoint(System, m_LftN,  V_CAMERA, m_LftN);
        ConvertPoint(System, m_RgtN,  V_CAMERA, m_RgtN);
        ConvertPoint(System, m_NearN, V_CAMERA, m_NearN);
        ConvertPoint(System, m_FarN,  V_CAMERA, m_FarN);
        ConvertPoint(System, Eye,     V_CAMERA, Eye);
        ConvertPoint(System, *nearPoint,  V_CAMERA, *nearPoint);
        ConvertPoint(System, *farPoint,   V_CAMERA, *farPoint);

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
        m_NearD = -(m_NearN.X * nearPoint->X + m_NearN.Y * nearPoint->Y + m_NearN.Z * nearPoint->Z);
        m_FarD  = -(m_FarN.X * farPoint->X + m_FarN.Y * farPoint->Y + m_FarN.Z * farPoint->Z);

        m_DirtyFlags &= ~(DIRTY_PLANES);
        m_VPSystem = System;
    }

    TopN=m_TopN;BotN=m_BotN;LftN=m_LftN;RgtN=m_RgtN;NearN=m_NearN;FarN=m_FarN;
    TopD=m_TopD;BotD=m_BotD;LftD=m_LftD;RgtD=m_RgtD;NearD=m_NearD;FarD=m_FarD;
}


// --- End src/game/view_planes.cpp ---

// --- Begin src/game/view_ray.cpp ---
#include "game/view.hpp"

extern "C" const float lbl_80258A00,lbl_80258A04,lbl_80258A08,lbl_80258A0C;
static inline void RaySubtract(vector3& d,const vector3& e) { *(float*)((char*)&d+0)-=e.X;*(float*)((char*)&d+4)-=e.Y;*(float*)((char*)&d+8)-=e.Z; }
static inline f32 RayNormalize(vector3& d)
{
    f32 inverse=0.0f;
    f32 length=d.X*d.X+d.Y*d.Y+d.Z*d.Z;
    if(length>=lbl_80258A08) {
        inverse=x_1oversqrt(length);
        d.X*=inverse;d.Y*=inverse;d.Z*=inverse;
    } else {
        f32 x=d.X*lbl_80258A0C,y=d.Y*lbl_80258A0C,z=d.Z*lbl_80258A0C;
        length=x*x+y*y+z*z;
        if(length>=lbl_80258A08) {
            inverse=x_1oversqrt(length);
            d.X=x*inverse;d.Y=y*inverse;d.Z=z*inverse;
        }
    }
    return inverse;
}
void view::GetScreenRay(system System,f32 SX,f32 SY,vector3& Dir)
{
    vector3 Eye(lbl_80258A00,lbl_80258A00,lbl_80258A00);
    struct ProjectLocals { f32 XC0,XC1,YC0,YC1; f32 pad[6]; } coeff;
    GetProjection(coeff.XC0,coeff.XC1,coeff.YC0,coeff.YC1);
    Dir.Z=lbl_80258A04;
    Dir.X=(SX-coeff.XC0)*(Dir.Z/coeff.XC1);
    Dir.Y=(SY-coeff.YC0)*(Dir.Z/coeff.YC1);
    ConvertPoint(System,Dir,V_CAMERA,Dir);
    ConvertPoint(System,Eye,V_CAMERA,Eye);
    RaySubtract(Dir,Eye);
    RayNormalize(Dir);
}


extern "C" const float lbl_80258A10,lbl_80258A14,lbl_80258A18;
static inline void ViewEdgesFrustum(view* self,f32& sx,f32& sy) {
    if(self->m_DirtyFlags&DIRTY_FRUSTUM) {
        // Retain the retail inline-frustum local extent (YFOV at stack+24).
        radian yfov[7];
        self->GetYFOV(yfov[0]);
        f32 half=lbl_80258A10;
        f32 tx=x_tan(self->m_XFOV*half);
        f32 one=lbl_80258A14;
        self->m_FrustumSX=one/tx;
        self->m_FrustumSY=one/x_tan(yfov[0]*half);
        self->m_DirtyFlags&=~DIRTY_FRUSTUM;
    }
    sx=self->m_FrustumSX;sy=self->m_FrustumSY;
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

        ViewEdgesFrustum(this,FSX,FSY);

        DZ  = lbl_80258A14;
        DY  = DZ / FSY;
        DX  = DZ / FSX;
        L   = DZ/x_sqrt(DX*DX+DY*DY+DZ);
        DZ = L;
        DX *= L;
        DY *= L;

        EY.X=EY.Y=EY.Z=lbl_80258A18;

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



// --- End src/game/view_edges.cpp ---

// --- Begin src/game/view_culling.cpp ---
#include "game/view.hpp"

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

extern "C" const float lbl_80258A24,lbl_80258A28,lbl_80258A2C;
static inline void SphereIntersectionFrustum(view* self,f32& FX,f32& FY,f32& YFOV) {
    if(self->m_DirtyFlags & DIRTY_FRUSTUM) {
        self->GetYFOV(YFOV);
        f32 half=lbl_80258A24;
        f32 tangent=x_tan(self->m_XFOV*half);
        f32 one=lbl_80258A28;
        self->m_FrustumSX=one/tangent;
        self->m_FrustumSY=one/x_tan(YFOV*half);
        self->m_DirtyFlags&=~DIRTY_FRUSTUM;
    }
    FX=self->m_FrustumSX; FY=self->m_FrustumSY;
}
xbool view::SphereInView(system System,const vector3& P,f32 Radius) {
    f32 FX,FY,Offset;
    vector3 V;
    struct Frame { float frustumY; float YFOV; float pad[10]; } frame;
    ConvertPoint(V_CAMERA,V,System,P);
    SphereIntersectionFrustum(this,FX,FY,frame.frustumY);
    if(V.Z+Radius<m_ZNear)return FALSE;
    if(V.Z-Radius>m_ZFar)return FALSE;
    f32 half=lbl_80258A24;
    f32 rightAngle=lbl_80258A2C;
    Offset=Radius/x_cos(rightAngle-m_XFOV*half);
    if(V.X*FX>V.Z+Offset)return FALSE;
    if(-V.X*FX>V.Z+Offset)return FALSE;
    GetYFOV(frame.YFOV);
    Offset=Radius/x_cos(rightAngle-frame.YFOV*half);
    if(V.Y*FY>V.Z+Offset)return FALSE;
    if(-V.Y*FY>V.Z+Offset)return FALSE;
    return TRUE;
}


// --- End src/game/view_culling.cpp ---

// Retail oriented-box clipping and external scratch storage.
extern "C" {
extern const float lbl_80258A98,lbl_80258A9C,lbl_80258AA0;
extern const int lbl_80258A38[24];
extern vector3 lbl_802E79C0[24];
extern int lbl_802E7AE0;
void* fn_8003C3E8(void*,int,int,...);
xbool fn_80136078(vector3*,int&,const vector3*,int,float,float,float,float);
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
    vector3* DstV0=lbl_802E79C0;
    if(!lbl_802E7AE0) { new(DstV0) vector3[24]; lbl_802E7AE0=1; }
    vector3* DstV1;

    DstV1 = DstV0 + NVerts * 3;

    fn_80136078(DstV0, NVerts, pVert, NVerts, NearN.X, NearN.Y, NearN.Z, NearD);
    if (NVerts == 0) return FALSE;

    fn_80136078(DstV1, NVerts, DstV0, NVerts, LftN.X, LftN.Y, LftN.Z, LftD);
    if (NVerts == 0) return FALSE;

    fn_80136078(DstV0, NVerts, DstV1, NVerts, BotN.X, BotN.Y, BotN.Z, BotD);
    if (NVerts == 0) return FALSE;

    fn_80136078(DstV1, NVerts, DstV0, NVerts, RgtN.X, RgtN.Y, RgtN.Z, RgtD);
    if (NVerts == 0) return FALSE;

    fn_80136078(DstV0, NVerts, DstV1, NVerts, TopN.X, TopN.Y, TopN.Z, TopD);
    if (NVerts == 0) return FALSE;

    fn_80136078(DstV1, NVerts, DstV0, NVerts, FarN.X, FarN.Y, FarN.Z, FarD);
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
                if (Dot(pAxis[j], PlaneN[i]) > lbl_80258AA0)
                    BestPt += pAxis[j];
                else
                    WorstPt += pAxis[j];
            }

            if ((Dot(PlaneN[i], BestPt) + PlaneD[i]) < lbl_80258AA0)
            {
                return FALSE;
            }

            if ((Dot(PlaneN[i], WorstPt) + PlaneD[i]) >= lbl_80258AA0)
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
        s32 PlaneOutCount[6];
        fn_8003C3E8(PlaneOutCount,0,24);

        for (i = 0; i < 6; i++)
        {
            for (j = 0; j < 8; j++)
            {
                if ((PlaneN[i].X * BD[j].X + PlaneN[i].Y * BD[j].Y + PlaneN[i].Z * BD[j].Z + PlaneD[i]) >= lbl_80258AA0)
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


extern "C" const float lbl_80258AA4,lbl_80258AA8,lbl_80258AAC;
static inline vector3 ViewBBoxDivide(const vector3& v,float divisor) {
    float inverse=lbl_80258AA8/divisor;
    return vector3(v.X*inverse,v.Y*inverse,v.Z*inverse);
}
xbool view::BBoxInView(const vector3& MN,const vector3& MX) {
    {
        vector3 Eye,Dir;
        float XC0,XC1,YC0,YC1;
        GetPosition(Eye);
        GetProjection(XC0,XC1,YC0,YC1);
        GetScreenRay(V_WORLD,XC0,YC0,Dir);
        Eye=Eye+ViewBBoxDivide(Dir*(m_ZNear+m_ZFar),lbl_80258AA4);
        if(Eye.X>=MN.X && Eye.X<=MX.X && Eye.Y>=MN.Y && Eye.Y<=MX.Y && Eye.Z>=MN.Z && Eye.Z<=MX.Z)
            return TRUE;
    }
    vector3 Corner;
    vector3 Axis[3];
    Corner=MN;
    Axis[0].X=MX.X-MN.X; Axis[0].Y=lbl_80258AAC;Axis[0].Z=lbl_80258AAC;
    Axis[1].X=lbl_80258AAC;Axis[1].Y=MX.Y-MN.Y;Axis[1].Z=lbl_80258AAC;
    Axis[2].X=lbl_80258AAC;Axis[2].Y=lbl_80258AAC;Axis[2].Z=MX.Z-MN.Z;
    return OrientedBBoxInView(Corner,Axis);
}


extern "C" const float lbl_80258AB0,lbl_80258AB4,lbl_80258AB8;
static inline void SphereContainmentFrustum(view* self,f32& FX,f32& FY,f32& YFOV) {
    if(self->m_DirtyFlags & DIRTY_FRUSTUM) {
        self->GetYFOV(YFOV);
        f32 half=lbl_80258AB0;
        f32 tangent=x_tan(self->m_XFOV*half);
        f32 one=lbl_80258AB4;
        self->m_FrustumSX=one/tangent;
        self->m_FrustumSY=one/x_tan(YFOV*half);
        self->m_DirtyFlags&=~DIRTY_FRUSTUM;
    }
    FX=self->m_FrustumSX; FY=self->m_FrustumSY;
}
extern "C" xbool fn_800111B4(view* self,view::system System,const vector3& P,f32 Radius) {
    f32 FX,FY,Offset;
    vector3 V;
    struct Frame { float frustumY; float YFOV; float pad[10]; } frame;
    self->ConvertPoint(view::V_CAMERA,V,System,P);
    SphereContainmentFrustum(self,FX,FY,frame.frustumY);
    if(V.Z-Radius<=self->m_ZNear)return TRUE;
    if(V.Z+Radius>=self->m_ZFar)return TRUE;
    f32 half=lbl_80258AB0;
    f32 rightAngle=lbl_80258AB8;
    Offset=Radius/x_cos(rightAngle-self->m_XFOV*half);
    if(V.X*FX>V.Z-Offset)return TRUE;
    if(-V.X*FX>V.Z-Offset)return TRUE;
    self->GetYFOV(frame.YFOV);
    Offset=Radius/x_cos(rightAngle-frame.YFOV*half);
    if(V.Y*FY>V.Z-Offset)return TRUE;
    return -V.Y*FY>V.Z-Offset;
}


// --- End src/game/view_bbox_culling.cpp ---

// --- Begin src/game/view_lookat.cpp ---
#include "game/view.hpp"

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

    ViewMathIdentity(m_WorldOrient);
    m_WorldOrient.RotateX(RX);
    m_WorldOrient.RotateY(RY);

    m_CleanCount = VIEW_CLEAN_COUNT;
    m_DirtyFlags |= (DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES | DIRTY_EDGES);
}

inline void view::OrbitPoint(const vector3& Point, f32 Dist, radian Pitch, radian Yaw)
{
    vector3 Pos(0.0f, 0.0f, Dist);

    SetPosition(V_WORLD, Pos);
    Rotate     (V_WORLD, V_AXIS_X, Pitch);
    Rotate     (V_WORLD, V_AXIS_Y, Yaw);
    Translate  (V_WORLD, Point);
    HorizLookAt(V_WORLD, Point);
}

inline void view::GetPitchYaw(radian& Pitch, radian& Yaw)
{
    matrix4 V2W;
    GetV2WMatrix(V2W);

    vector3 V;
    V.Set(V2W.M[2][0], V2W.M[2][1], V2W.M[2][2]);
    V.PitchYaw(Pitch, Yaw);
}

inline void view::GetYaw(radian& Yaw)
{
    matrix4 V2W;
    GetV2WMatrix(V2W);

    vector3 V;
    V.Set(V2W.M[2][0], V2W.M[2][1], V2W.M[2][2]);
    Yaw = V.Yaw();
}

extern "C" void* x_memset__FPvii(void*, int, int);
extern "C" void __builtin_delete(void*);

extern "C" void fn_8001166C(view* self, s32 flag)
{
    x_memset__FPvii(self, 0, 4);
    if (flag & 1)
        __builtin_delete(self);
}

// --- End src/game/view_lookat.cpp ---

