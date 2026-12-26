#ifndef GAME_FOLLOW_CONE_PROBE_TYPES_HPP
#define GAME_FOLLOW_CONE_PROBE_TYPES_HPP
// Declarations that FreeFollowCameraBehaviorB.cpp, TerrainAvoidanceCone.cpp, SpaceProbe.cpp, ShadowLight.cpp, ShadowManager.cpp share.
// Vexx (GJXP51) - follow camera behavior, terrain avoidance cone, space probe and shadow camera
// Range: 0x80213BB0 - 0x80218608
#include "game/x_vector.hpp"
#include "game/follow_camera_parameters.hpp"

extern "C" {
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
float x_cos__Ff(float);
float x_tan__Ff(float);
float x_atan__Ff(float);
float x_acos__Ff(float);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
float x_ModAngle__Ff(float);
int x_strcmp__FPCcT0(const char*, const char*);
int x_sprintf__FPcPCce(char* out, const char* format, ...);
void __builtin_delete(void*);
}


inline float Absolute(float value) { return value < 0.0f ? -value : value; }

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void SetZero() { x = y = z = 0.0f; }
    vector3& operator+=(const vector3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    vector3& operator-=(const vector3& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }
    vector3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    vector3& operator/=(float divisor) { return *this *= 1.0f / divisor; }
    float Dot(const vector3& other) const { return x * other.x + y * other.y + z * other.z; }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    vector3 Cross(const vector3& other) const {
        return vector3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }
    // Scales to a given length; a zero vector stays zero.
    void SetLength(float length) {
        float current = Length();
        *this *= current > 0.0f ? length / current : 0.0f;
    }
    // Scales a very short vector up before the second try. Returns 0 when there is no direction.
    int Normalize() {
        float square = LengthSquared();
        float scale;
        if (square >= 1e-7f) {
            scale = x_1oversqrt__Ff(square);
            *this *= scale;
            return 1;
        }
        float bigX = x * 1e6f;
        float bigY = y * 1e6f;
        float bigZ = z * 1e6f;
        square = bigX * bigX + bigY * bigY + bigZ * bigZ;
        if (square >= 1e-7f) {
            scale = x_1oversqrt__Ff(square);
            Set(bigX * scale, bigY * scale, bigZ * scale);
            return 1;
        }
        return 0;
    }
};
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator-(const vector3& a) { return vector3(-a.x, -a.y, -a.z); }
inline void Reverse(vector3& out, const vector3& a) { out = -a; }
inline vector3 operator*(const vector3& a, float scale) { return vector3(a.x * scale, a.y * scale, a.z * scale); }
inline vector3 operator/(const vector3& a, float divisor) { return a * (1.0f / divisor); }

struct quaternion {
    float x, y, z, w;
    quaternion() {}
    quaternion(const vector3& axis, float angle) {
        float sine, cosine;
        x_sincos__FfRfRf(angle * 0.5f, sine, cosine);
        w = cosine;
        x = axis.x * sine;
        y = axis.y * sine;
        z = axis.z * sine;
    }
    void Set(const vector3& axis, float angle) {
        float sine, cosine;
        x_sincos__FfRfRf(angle * 0.5f, sine, cosine);
        w = cosine;
        x = axis.x * sine;
        y = axis.y * sine;
        z = axis.z * sine;
    }
};
inline vector3 operator*(const quaternion& q, const vector3& v) {
    vector3 axis(q.x, q.y, q.z);
    vector3 once, twice;
    once = axis.Cross(v);
    twice = axis.Cross(once);
    once *= 2.0f * q.w;
    twice *= 2.0f;
    axis = v + once;
    axis += twice;
    return axis;
}

struct matrix4 {
    float m[4][4];
};

class view {
public:
    int unknown0[110];
    view();
    ~view();
};

struct xcolor {
    unsigned char r, g, b, a;
    void Set(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_ = 255) {
        a = a_;
        r = r_;
        g = g_;
        b = b_;
    }
    xcolor(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_ = 255) {
        a = a_;
        r = r_;
        g = g_;
        b = b_;
    }
};
// The debug branches below still build their colours, points and text, but the drawing itself is not in this version.

struct bbox {
    vector3 low, high;
    void Set(const vector3& center, float radius) {
        low.x = center.x - radius;
        low.y = center.y - radius;
        low.z = center.z - radius;
        high.x = center.x + radius;
        high.y = center.y + radius;
        high.z = center.z + radius;
    }
};
class CActor;
class CLevel;
// Array with room for a fixed number of items.
template <class T, int kSize> struct FixedVector {
    T* first;
    T* last;
    T* capacity;
    T items[kSize];
    FixedVector() {
        first = items;
        last = first;
        capacity = first + kSize;
    }
};
struct CCollisionSubspace {
    bbox box;
    FixedVector<CActor*, 1000> actors;      // 24
    bbox& Box() { return box; }
};
#include "game/collision_record.hpp"

#include "game/level.hpp"
struct CLightManager {
    int unknown0[2];
    x_std::vector<void*> lights;            // 8
};

extern "C" {
const void* Refresh__6CActorCFv(const CActor*);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionRC18CCollisionSubspacePC6CActoriRC7vector3RC7vector3f(const CLevel*, CCollision&, const CCollisionSubspace&, const CActor*, int mask, const vector3& from, const vector3& move, float radius);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int mask, const vector3& from, const vector3& move, float radius);
void SetActors__18CCollisionSubspaceFRC6CLeveli(CCollisionSubspace&, const CLevel&, int mask);
vector3 SourcePosition__10CCollisionCFv(const CCollision*);
}


class CActor {
public:
    char unknown0[41];
    unsigned char unknown41;
    char unknown42[4];
    unsigned char visible;                  // 46
    char unknown47;
    unsigned char deleted;                  // 48
    char unknown49;
    unsigned char viewDirty;                // 50
    char unknown51[21];
    vector3 position;                       // 72
    char unknown84[4];
    CLevel* level;                          // 88
    char unknown92[32];
    CActor* parent;                         // 124
    char unknown128[480];
    // 608: table of virtual functions
#define SLOT(n) virtual void Slot##n();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4)
    virtual void PreRender();               // 5
    SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49)
    SLOT(50) SLOT(51) SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56) SLOT(57) SLOT(58) SLOT(59)
    SLOT(60) SLOT(61) SLOT(62) SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67) SLOT(68) SLOT(69)
    SLOT(70) SLOT(71) SLOT(72) SLOT(73) SLOT(74) SLOT(75) SLOT(76) SLOT(77) SLOT(78) SLOT(79)
    SLOT(80) SLOT(81) SLOT(82) SLOT(83) SLOT(84) SLOT(85) SLOT(86) SLOT(87) SLOT(88) SLOT(89)
    SLOT(90) SLOT(91)
    virtual vector3 FollowPosition();       // 92
    SLOT(93) SLOT(94) SLOT(95) SLOT(96)
    virtual void PlaceView(const void* parent);     // 97
};
class CCamera : public CActor {
public:
    int unknown612;
    view world;                             // 616
    view& View() {
        if (viewDirty) {
            PlaceView(parent ? Refresh__6CActorCFv(parent) : 0);
            viewDirty = 0;
        }
        return world;
    }
};

// Rays from a camera to a ring of points around what it looks at.
class CTerrainAvoidanceCone {
public:
    const CLevel* level;
    vector3 apex;                           // 4
    vector3 base;                           // 16
    float baseRadius;                       // 28
    float apexRadius;                       // 32
    int againstTerrain;                     // 36
    int unshifted;                          // 40
    int count;                              // 44
    vector3 points[32];                     // 48
    int debug;                              // 432
    int mask;                               // 436
    CTerrainAvoidanceCone();
};

struct BlockPool {
    int words[5];
};

extern "C" {
void FloatBlend__FffRffi(float current, float target, float& result, float rate, int ticks);    // FloatBlend__FffRffi

void fn_8020860C(BlockPool*, int size, int count);
}


inline void SetFunctionTable(CActor* self, const char* table) { *reinterpret_cast<const char**>(reinterpret_cast<char*>(self) + 608) = table; }

inline void Place(CActor* actor, const vector3& position) { SetPosition__6CActorFRC7vector3(actor, position); }

extern "C" {
void fn_802153F8(CActor* self, const vector3& position);

void fn_802164CC(CTerrainAvoidanceCone* self, float radius, int unshifted, int count, int againstTerrain);

struct GameSettings {
    int unknown0[5];
    int terrainMask;                        // 20
};
class CGame {
public:
    char unknown0[156];
    GameSettings* settings;                 // 156
    char unknown160[100];
    // 260: table of virtual functions
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual const char* Name();
};
extern CGame* _g_Game;
void LookAt__4viewFRC7vector3RC7vector3RC7vector3i(view*, const vector3& from, const vector3& to, const vector3& up, int);
void GetPrimaryLightNearPoint__13CLightManagerFiR7vector3fR7vector3R7vector3R7vector3(CLightManager*, int, const vector3& point, vector3& position, vector3&, vector3&, float radius);    // GetPrimaryLightNearPoint
}
#undef SLOT

#endif
