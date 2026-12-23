#ifndef GAME_ACTOR_MOTION_MATH_HPP
#define GAME_ACTOR_MOTION_MATH_HPP

// Small math helpers and the actor members that the movement units of span 5 share. Member names are descriptive.

extern "C" {
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_sin__Ff(float);
float x_cos__Ff(float);
float x_ModAngle__Ff(float);
float x_ModAngle2__Ff(float);
float x_MinAngleDiff__Fff(float to, float from);
}

// A vector without constructors, for members of plain structures.
struct Triple {
    float x, y, z;

    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void SetAll(float value) { x = y = z = value; }
    float Heading() const { return x_atan2__Fff(x, z); }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    Triple& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    Triple& operator*=(const Triple& v) {
        x *= v.x;
        y *= v.y;
        z *= v.z;
        return *this;
    }
    Triple& operator+=(const Triple& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    Triple& operator-=(const Triple& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    void Reverse() {
        x = -x;
        y = -y;
        z = -z;
    }
    // Returns false for a vector without a length.
    bool Normalize() {
        float lengthSquared = LengthSquared();
        bool valid = lengthSquared >= 1e-25f;
        if (valid)
            *this *= x_1oversqrt__Ff(lengthSquared);
        return valid;
    }
};
struct vector3 : Triple {
    vector3() {}
    vector3(float x_, float y_, float z_) { Set(x_, y_, z_); }
    vector3(const Triple& v) : Triple(v) {}
};

inline vector3 operator+(const Triple& a, const Triple& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const Triple& a, const Triple& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator*(const Triple& v, float s) { return vector3(v.x * s, v.y * s, v.z * s); }
inline float Dot(const Triple& a, const Triple& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline vector3 Cross(const Triple& a, const Triple& b) {
    return vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

inline float Absolute(float value) { return value < 0.0f ? -value : value; }
inline float Square(float value) { return value * value; }
inline float Clamp(float value, float low, float high) { return value <= low ? low : value >= high ? high : value; }

// Moves from one value to another, by a limited step.
inline float Approach(float from, float to, float step) {
    float difference = to - from;
    if (difference < -step)
        return from - step;
    if (difference > step)
        return step + from;
    return to;
}

struct quaternion {
    float x, y, z, w;
};
struct radian3 {
    float x, y, z;
    radian3() {}
    radian3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

class CActor;
class CCollision;
class CCollisionSubspace;

// A rotation that is a quaternion or three angles.
class CSchizoRotation {
public:
    static radian3 BuildAngles(const quaternion& rotation) __asm__("BuildAngles__15CSchizoRotationFRC10quaternion");
    radian3 Angles() const { return m_isQuaternion ? BuildAngles(m_quaternion) : m_angles; }

    int m_isQuaternion;
    quaternion m_quaternion; // 4
    radian3 m_angles;        // 20
};

#endif
