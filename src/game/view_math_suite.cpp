#include "game/view_math_rotation_inlines.hpp"
extern "C" float lbl_802589A8;
extern "C" const float lbl_802589A4, lbl_80258AC8, lbl_80258ACC;
static inline void LocalRotateX(matrix4& self, radian angle, f32 zero)
{
    if (angle == zero) return;
    matrix4 t, result;
    f32 sine, cosine;
    ViewMathSinCos(angle, sine, cosine);
    *(f32*)((char*)&t+4)=*(f32*)((char*)&t+8)=*(f32*)((char*)&t+12)=*(f32*)((char*)&t+16)=*(f32*)((char*)&t+28)=*(f32*)((char*)&t+32)=*(f32*)((char*)&t+44)=*(f32*)((char*)&t+48)=*(f32*)((char*)&t+52)=*(f32*)((char*)&t+56)=zero;
    *(f32*)((char*)&t+60)=lbl_802589A8;
    *(f32*)((char*)&t+0)=lbl_802589A8;
    *(f32*)((char*)&t+20)=cosine;
    *(f32*)((char*)&t+36)=-sine;
    *(f32*)((char*)&t+24)=sine;
    *(f32*)((char*)&t+40)=cosine;
#ifdef TARGET_GC
    fn_802213BC(&result,&t,&self);
#else
    result=t*self;
#endif
    self=result;
}
static inline void LocalRotateY(matrix4& self, radian angle, f32 zero)
{
    if (angle == zero) return;
    matrix4 t, result;
    f32 sine, cosine;
    ViewMathSinCos(angle, sine, cosine);
    *(f32*)((char*)&t+4)=*(f32*)((char*)&t+12)=*(f32*)((char*)&t+16)=*(f32*)((char*)&t+24)=*(f32*)((char*)&t+28)=*(f32*)((char*)&t+36)=*(f32*)((char*)&t+44)=*(f32*)((char*)&t+48)=*(f32*)((char*)&t+52)=*(f32*)((char*)&t+56)=zero;
    *(f32*)((char*)&t+60)=lbl_802589A8;
    *(f32*)((char*)&t+0)=cosine;
    *(f32*)((char*)&t+32)=sine;
    *(f32*)((char*)&t+20)=lbl_802589A8;
    *(f32*)((char*)&t+8)=-sine;
    *(f32*)((char*)&t+40)=cosine;
#ifdef TARGET_GC
    fn_802213BC(&result,&t,&self);
#else
    result=t*self;
#endif
    self=result;
}
static inline void LocalRotateZ(matrix4& self, radian angle, f32 zero)
{
    if (angle == zero) return;
    matrix4 t, result;
    f32 sine, cosine;
    ViewMathSinCos(angle, sine, cosine);
    *(f32*)((char*)&t+8)=*(f32*)((char*)&t+12)=*(f32*)((char*)&t+24)=*(f32*)((char*)&t+28)=*(f32*)((char*)&t+32)=*(f32*)((char*)&t+36)=*(f32*)((char*)&t+44)=*(f32*)((char*)&t+48)=*(f32*)((char*)&t+52)=*(f32*)((char*)&t+56)=zero;
    *(f32*)((char*)&t+60)=lbl_802589A8;
    *(f32*)((char*)&t+40)=lbl_802589A8;
    *(f32*)((char*)&t+0)=cosine;
    *(f32*)((char*)&t+16)=-sine;
    *(f32*)((char*)&t+4)=sine;
    *(f32*)((char*)&t+20)=cosine;
#ifdef TARGET_GC
    fn_802213BC(&result,&t,&self);
#else
    result=t*self;
#endif
    self=result;
}

static inline void CameraRotateX(matrix4& self, radian angle, f32 zero, f32 one)
{
    if (angle == zero) return;
    matrix4 t, result;
    f32 sine, cosine;
    ViewMathSinCos(angle, sine, cosine);
    *(f32*)((char*)&t+4)=*(f32*)((char*)&t+8)=*(f32*)((char*)&t+12)=*(f32*)((char*)&t+16)=*(f32*)((char*)&t+28)=*(f32*)((char*)&t+32)=*(f32*)((char*)&t+44)=*(f32*)((char*)&t+48)=*(f32*)((char*)&t+52)=*(f32*)((char*)&t+56)=zero;
    *(f32*)((char*)&t+60)=one;
    *(f32*)((char*)&t+0)=one;
    *(f32*)((char*)&t+20)=cosine;
    *(f32*)((char*)&t+36)=-sine;
    *(f32*)((char*)&t+24)=sine;
    *(f32*)((char*)&t+40)=cosine;
#ifdef TARGET_GC
    fn_802213BC(&result,&t,&self);
#else
    result=t*self;
#endif
    self=result;
}
static inline void CameraRotateY(matrix4& self, radian angle, f32 zero, f32 one)
{
    if (angle == zero) return;
    matrix4 t, result;
    f32 sine, cosine;
    ViewMathSinCos(angle, sine, cosine);
    *(f32*)((char*)&t+4)=*(f32*)((char*)&t+12)=*(f32*)((char*)&t+16)=*(f32*)((char*)&t+24)=*(f32*)((char*)&t+28)=*(f32*)((char*)&t+36)=*(f32*)((char*)&t+44)=*(f32*)((char*)&t+48)=*(f32*)((char*)&t+52)=*(f32*)((char*)&t+56)=zero;
    *(f32*)((char*)&t+60)=one;
    *(f32*)((char*)&t+0)=cosine;
    *(f32*)((char*)&t+32)=sine;
    *(f32*)((char*)&t+20)=one;
    *(f32*)((char*)&t+8)=-sine;
    *(f32*)((char*)&t+40)=cosine;
#ifdef TARGET_GC
    fn_802213BC(&result,&t,&self);
#else
    result=t*self;
#endif
    self=result;
}
static inline void CameraRotateZ(matrix4& self, radian angle, f32 zero, f32 one)
{
    if (angle == zero) return;
    matrix4 t, result;
    f32 sine, cosine;
    ViewMathSinCos(angle, sine, cosine);
    *(f32*)((char*)&t+8)=*(f32*)((char*)&t+12)=*(f32*)((char*)&t+24)=*(f32*)((char*)&t+28)=*(f32*)((char*)&t+32)=*(f32*)((char*)&t+36)=*(f32*)((char*)&t+44)=*(f32*)((char*)&t+48)=*(f32*)((char*)&t+52)=*(f32*)((char*)&t+56)=zero;
    *(f32*)((char*)&t+60)=one;
    *(f32*)((char*)&t+40)=one;
    *(f32*)((char*)&t+0)=cosine;
    *(f32*)((char*)&t+16)=-sine;
    *(f32*)((char*)&t+4)=sine;
    *(f32*)((char*)&t+20)=cosine;
#ifdef TARGET_GC
    fn_802213BC(&result,&t,&self);
#else
    result=t*self;
#endif
    self=result;
}

static inline matrix4& ViewCamMulAssign(matrix4& self, const matrix4& rhs) { matrix4 result; fn_802213BC(&result,&self,&rhs); self=result; return self; }
static inline void NeonIdentity(matrix4& m, f32 zero, f32 one) {
 m.M[3][3]=one;
 m.M[0][1]=m.M[0][2]=m.M[0][3]=m.M[1][0]=m.M[1][2]=m.M[1][3]=m.M[2][0]=m.M[2][1]=m.M[2][3]=m.M[3][0]=m.M[3][1]=m.M[3][2]=zero;
 m.M[0][0]=m.M[1][1]=m.M[2][2]=one;
}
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
            case V_AXIS_X: LocalRotateX(m_WorldOrient,Angle,lbl_802589A4); break;
            case V_AXIS_Y: LocalRotateY(m_WorldOrient,Angle,lbl_802589A4); break;
            case V_AXIS_Z: LocalRotateZ(m_WorldOrient,Angle,lbl_802589A4); break;
            default: break;
        }
    }
    else if (System == V_CAMERA)
    {
        f32 zero=lbl_802589A4; f32 one=lbl_802589A8; matrix4 M; NeonIdentity(M,zero,one);
        switch (Axis)
        {
            case V_AXIS_X: CameraRotateX(M,Angle,zero,one); break;
            case V_AXIS_Y: CameraRotateY(M,Angle,zero,one); break;
            case V_AXIS_Z: CameraRotateZ(M,Angle,zero,one); break;
            default: break;
        }
        ViewCamMulAssign(m_WorldOrient,M);
    }

    Clean();
    m_DirtyFlags |= (DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES | DIRTY_EDGES);
}
