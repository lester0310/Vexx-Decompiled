#ifndef GAME_ACTOR_MOVEMENT_MATH_HPP
#define GAME_ACTOR_MOVEMENT_MATH_HPP
// Math of the movement and collision functions of CActor, in the spelling of their file. Include it after paired_matrix.hpp and actor.hpp.
// INFERRED: the names. The compiled code tells the spellings apart, so some functions stand here twice.
extern "C" {
float x_ModAngle__Ff(float angle);
float Length__10quaternionCFv(const quaternion* q);
void __ml__FRC7matrix4RC7matrix4(matrix4* result, const matrix4* a, const matrix4* b);
quaternion __ml__FRC10quaternionRC10quaternion(const quaternion& a, const quaternion& b);
}

static inline float Absolute(float value) { return value < 0.0f ? (float)-value : value; }
static inline float Dot(const vector3& a, const vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline int Differs(const radian3& a, const radian3& b) {
    int isDifferent = 1;
    if (a.x == b.x && a.y == b.y) isDifferent = a.z != b.z;
    return isDifferent;
}
static inline bool IsSame(const vector3& a, const vector3& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
static inline int SetLengthTo1(vector3& v) {
    float square = v.LengthSquared();
    float scale;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v *= scale;
        return 1;
    }
    float bigX = v.x * 1e6f;
    float bigY = v.y * 1e6f;
    float bigZ = v.z * 1e6f;
    square = bigX * bigX + bigY * bigY + bigZ * bigZ;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v.Set(bigX * scale, bigY * scale, bigZ * scale);
        return 1;
    }
    return 0;
}
static inline quaternion Product(const quaternion& p, const quaternion& q) {
    quaternion result;
    result.w = p.w * q.w - p.x * q.x - p.y * q.y - p.z * q.z;
    result.x = p.w * q.x + p.x * q.w + p.y * q.z - p.z * q.y;
    result.y = p.w * q.y + p.y * q.w + p.z * q.x - p.x * q.z;
    result.z = p.w * q.z + p.z * q.w + p.x * q.y - p.y * q.x;
    return result;
}
static inline void SetLengthTo1(quaternion& q) {
    float scale = 1.0f / Length__10quaternionCFv(&q);
    q.x *= scale;
    q.y *= scale;
    q.z *= scale;
    q.w *= scale;
}
static inline quaternion QuaternionOf(const CSchizoRotation& rotation) {
    if (rotation.m_isQuaternion) return rotation.m_quaternion;
    return quaternion(rotation.m_angles);
}
static inline void CopyAngles(const CSchizoRotation& rotation, radian3& angles) { angles = rotation.m_angles; }
static inline void SetAngles(CSchizoRotation& rotation, float x, float y, float z) { rotation.EditAngles().Set(x, y, z); }
static inline quaternion CopyOfQuaternion(const CSchizoRotation& rotation) { return rotation.m_quaternion; }
static inline vector3 CopyOfZeroVector() { return CActor::m_ZeroVector; }

static inline void ClearTranslation(matrix4& m) {
    m.M[0][3] = m.M[1][3] = m.M[2][3] = m.M[3][0] = m.M[3][1] = m.M[3][2] = 0.0f;
    m.M[3][3] = 1.0f;
}
static inline void ScaleColumns(matrix4& m, const vector3& scale) {
    m.M[0][0] *= scale.x;
    m.M[0][1] *= scale.y;
    m.M[0][2] *= scale.z;
    m.M[1][0] *= scale.x;
    m.M[1][1] *= scale.y;
    m.M[1][2] *= scale.z;
    m.M[2][0] *= scale.x;
    m.M[2][1] *= scale.y;
    m.M[2][2] *= scale.z;
    m.M[3][0] *= scale.x;
    m.M[3][1] *= scale.y;
    m.M[3][2] *= scale.z;
}
static inline void SetAngles(matrix4& m, const radian3& angles) {
    float sx, cx, sy, cy, sz, cz;
    x_sincos__FfRfRf(angles.x, sx, cx);
    x_sincos__FfRfRf(angles.y, sy, cy);
    x_sincos__FfRfRf(angles.z, sz, cz);
    float sxsz = sx * sz;
    float sxcz = sx * cz;
    m.M[0][0] = cy * cz + sy * sxsz;
    m.M[0][1] = cx * sz;
    m.M[0][2] = cy * sxsz - sy * cz;
    m.M[1][0] = sy * sxcz - sz * cy;
    m.M[1][1] = cx * cz;
    m.M[1][2] = sy * sz + sxcz * cy;
    m.M[2][0] = cx * sy;
    m.M[2][1] = -sx;
    m.M[2][2] = cx * cy;
    ClearTranslation(m);
}
static inline void SetRotation(matrix4& m, const quaternion& q) {
    float x2 = 2.0f * q.x, y2 = 2.0f * q.y, z2 = 2.0f * q.z;
    float xw = x2 * q.w, yw = y2 * q.w, zw = z2 * q.w;
    float xx = x2 * q.x, xy = y2 * q.x, xz = z2 * q.x;
    float yy = y2 * q.y, yz = z2 * q.y, zz = z2 * q.z;
    m.M[0][0] = 1.0f - (yy + zz);
    m.M[1][0] = xy - zw;
    m.M[2][0] = xz + yw;
    m.M[0][1] = xy + zw;
    m.M[1][1] = 1.0f - (xx + zz);
    m.M[2][1] = yz - xw;
    m.M[0][2] = xz - yw;
    m.M[1][2] = yz + xw;
    m.M[2][2] = 1.0f - (xx + yy);
    m.M[3][0] = m.M[3][1] = m.M[3][2] = m.M[0][3] = m.M[1][3] = m.M[2][3] = 0.0f;
    m.M[3][3] = 1.0f;
}
static inline void Multiply(matrix4& m, const matrix4& other) {
    matrix4 product;
    __ml__FRC7matrix4RC7matrix4(&product, &m, &other);
    m = product;
}
static inline void PreMultiply(matrix4& m, const matrix4& other) {
    matrix4 product;
    __ml__FRC7matrix4RC7matrix4(&product, &other, &m);
    m = product;
}
static inline void Rotate(const matrix4& m, const vector3& v, vector3& out) {
    float x = v.x, y = v.y, z = v.z;
    out.x = m.M[0][0] * x + m.M[1][0] * y + m.M[2][0] * z;
    out.y = m.M[0][1] * x + m.M[1][1] * y + m.M[2][1] * z;
    out.z = m.M[0][2] * x + m.M[1][2] * y + m.M[2][2] * z;
}
static inline void Transform(const matrix4& m, const vector3& v, vector3& out) {
    float x = v.x, y = v.y, z = v.z;
    out.x = m.M[0][0] * x + m.M[1][0] * y + m.M[2][0] * z + m.M[3][0];
    out.y = m.M[0][1] * x + m.M[1][1] * y + m.M[2][1] * z + m.M[3][1];
    out.z = m.M[0][2] * x + m.M[1][2] * y + m.M[2][2] * z + m.M[3][2];
}

static inline float Abs(float v) { return v < 0.0f ? -v : v; }
static inline void Clear(vector3& v) { v.x = v.y = v.z = 0.0f; }
static inline void Negate(vector3& v) { v.Set(-v.x, -v.y, -v.z); }
static inline void Negate(quaternion& q) {
    q.x = -q.x;
    q.y = -q.y;
    q.z = -q.z;
    q.w = -q.w;
}
// Returns whether the vector had a length.
static inline int SetLength(vector3& v, float wanted) {
    float length = v.Length();
    v *= length > 0.0f ? wanted / length : 0.0f;
    return length > 0.0f;
}
static inline float Dot(const quaternion& a, const quaternion& b) { return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w; }
static inline void Identity(quaternion& q) {
    q.x = q.y = q.z = 0.0f;
    q.w = 1.0f;
}
static inline void TurnBefore(quaternion& turn, float x, float y, float z, float w) {
    quaternion q(x, y, z, w);
    turn = __ml__FRC10quaternionRC10quaternion(q, turn);
}
// The same as the constructor of a quaternion from three angles, written out.
static inline void SetTurn(quaternion& turn, const radian3& angles) {
    Identity(turn);
    float sine, cosine;
    x_sincos__FfRfRf(angles.z * 0.5f, sine, cosine);
    TurnBefore(turn, 0.0f, 0.0f, sine, cosine);
    float sine2, cosine2;
    x_sincos__FfRfRf(angles.x * 0.5f, sine2, cosine2);
    TurnBefore(turn, sine2, 0.0f, 0.0f, cosine2);
    float sine3, cosine3;
    x_sincos__FfRfRf(angles.y * 0.5f, sine3, cosine3);
    TurnBefore(turn, 0.0f, sine3, 0.0f, cosine3);
    SetLengthTo1(turn);
}
inline quaternion operator*(const quaternion& a, const quaternion& b) {
    float w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    float x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
    float y = a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z;
    float z = a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x;
    quaternion product;
    product.w = w;
    product.x = x;
    product.y = y;
    product.z = z;
    return product;
}
static inline vector3 Cross(const vector3& a, const vector3& b) {
    return vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline vector3 operator*(const quaternion& q, const vector3& v) {
    vector3 axis(q.x, q.y, q.z);
    vector3 once, twice;
    once = Cross(axis, v);
    twice = Cross(axis, once);
    once *= 2.0f * q.w;
    twice *= 2.0f;
    axis = v + once;
    axis += twice;
    return axis;
}
// Retail reads the result of the product through a pointer that the compiler cannot follow, so it was in an object like this. (INFERRED)
struct QuaternionSource {
    QuaternionSource(const quaternion& q) : m_value(&q) {}

    const quaternion* m_value;
};
static inline void Assign(CSchizoRotation& rotation, const QuaternionSource& q) { rotation.m_quaternion = *q.m_value; }
static inline quaternion& EditQuaternion(CSchizoRotation& rotation) {
    if (!rotation.m_isQuaternion) {
        rotation.m_isQuaternion = 1;
        rotation.m_quaternion = quaternion(rotation.m_angles);
    }
    return rotation.m_quaternion;
}
static inline radian3 AnglesOf(const CSchizoRotation& rotation) {
    return rotation.m_isQuaternion ? CSchizoRotation::BuildAngles(rotation.m_quaternion) : rotation.m_angles;
}

#endif
