#include "game/view.hpp"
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
