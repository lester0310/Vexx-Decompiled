#ifndef VIEW_MATH_ROTATION_INLINES_HPP
#define VIEW_MATH_ROTATION_INLINES_HPP
#include "game/view.hpp"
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
    f32 sine,cosine;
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
static inline void ViewMathRotateY(matrix4& self, radian angle, f32 zero)
{
    if (angle == zero) return;
    matrix4 t, result;
    f32 sine, cosine;
    ViewMathSinCos(angle, sine, cosine);
    *(f32*)((char*)&t+4)=*(f32*)((char*)&t+12)=*(f32*)((char*)&t+16)=*(f32*)((char*)&t+24)=*(f32*)((char*)&t+28)=*(f32*)((char*)&t+36)=*(f32*)((char*)&t+44)=*(f32*)((char*)&t+48)=*(f32*)((char*)&t+52)=*(f32*)((char*)&t+56)=zero;
    *(f32*)((char*)&t+60)=1.0f;
    *(f32*)((char*)&t+0)=cosine;
    *(f32*)((char*)&t+32)=sine;
    *(f32*)((char*)&t+20)=1.0f;
    *(f32*)((char*)&t+8)=-sine;
    *(f32*)((char*)&t+40)=cosine;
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
inline void matrix4::RotateX(radian angle) { ViewMathRotateX(*this,angle,0.0f,1.0f); }
inline void matrix4::RotateY(radian angle) { ViewMathRotateY(*this,angle,0.0f); }
inline void matrix4::RotateZ(radian angle) { ViewMathRotateZ(*this,angle,0.0f,1.0f); }

#endif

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
