#ifndef GAME_ACTOR_MATH_HPP
#define GAME_ACTOR_MATH_HPP

// The math types in the interface of CActor. The type names are from the PS2 build (vector3, radian3, quaternion, matrix4).

extern "C" float x_sqrt__Ff(float);
extern "C" void x_sincos__FfRfRf(float angle, float& s, float& c);

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float newX, float newY, float newZ) : x(newX), y(newY), z(newZ) {}
    void Set(float newX, float newY, float newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }
    void SetAll(float value) { x = y = z = value; }
    vector3 operator+(const vector3& v) const { return vector3(x + v.x, y + v.y, z + v.z); }
    int operator==(const vector3& v) const { return x == v.x && y == v.y && z == v.z; }
    int operator!=(const vector3& v) const { return !(*this == v); }
    vector3 operator-() const { return vector3(-x, -y, -z); }
    vector3 operator-(const vector3& v) const { return vector3(x - v.x, y - v.y, z - v.z); }
    vector3 operator*(float s) const { return vector3(x * s, y * s, z * s); }
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    vector3 Cross(const vector3& v) const { return vector3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x); }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
};

// Angles around the three axes, in radians
struct radian3 {
    float x, y, z;

    radian3() {}
    radian3(float newX, float newY, float newZ) : x(newX), y(newY), z(newZ) {}
    void Set(float newX, float newY, float newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }
};

struct quaternion {
    float x, y, z, w;

    quaternion() {}
    quaternion(float newX, float newY, float newZ, float newW) : x(newX), y(newY), z(newZ), w(newW) {}
    quaternion(const radian3& angles) : x(0.0f), y(0.0f), z(0.0f), w(1.0f) { SetAngles(angles); }
    // A turn around an axis, given by half its angle
    quaternion(const vector3& axis, float halfAngle) {
        float sine, cosine;
        x_sincos__FfRfRf(halfAngle, sine, cosine);
        w = cosine;
        x = axis.x * sine;
        y = axis.y * sine;
        z = axis.z * sine;
    }
    void SetAngles(const radian3& angles) __asm__("__ct__10quaternionFRC7radian3");  // the constructor of the PS2 build
};

#ifndef GAME_PAIRED_MATRIX_HPP  // it has matrix4 with the paired-single product
struct matrix4 {
    float M[4][4];
};
#endif

// A rotation, kept as angles or as a quaternion
class CSchizoRotation {
public:
    CSchizoRotation() : m_isQuaternion(0) { m_angles.Set(0.0f, 0.0f, 0.0f); }
    static radian3 BuildAngles(const quaternion& rotation);

    radian3 Angles() const {
        if (m_isQuaternion) return BuildAngles(m_quaternion);
        return m_angles;
    }
    // Changes a quaternion to angles first.
    radian3& EditAngles() {
        if (m_isQuaternion) {
            m_isQuaternion = 0;
            m_angles = BuildAngles(m_quaternion);
        }
        return m_angles;
    }
    void Set(const quaternion& rotation) {
        m_isQuaternion = 1;
        m_quaternion = rotation;
    }

    int m_isQuaternion;       // 0
    quaternion m_quaternion;  // 4
    radian3 m_angles;         // 20
};

#endif
