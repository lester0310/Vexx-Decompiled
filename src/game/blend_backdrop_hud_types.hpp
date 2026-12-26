#ifndef GAME_BLEND_BACKDROP_HUD_TYPES_HPP
#define GAME_BLEND_BACKDROP_HUD_TYPES_HPP
// Declarations that Blending.cpp uses.
// Vexx (GJXP51) - block pool and box transform
// Range: 0x8020860C - 0x80208A08
#include "game/resource_table.hpp"

typedef float ps_pair __attribute__((mode(PS)));

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3(const vector3& other) : x(other.x), y(other.y), z(other.z) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void SetZero() { x = y = z = 0.0f; }
    float& operator[](int index) { return (&x)[index]; }
    float operator[](int index) const { return (&x)[index]; }
    float Length() const;
    vector3& operator+=(const vector3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
};
extern "C" float x_sqrt__Ff(float);
inline float vector3::Length() const { return x_sqrt__Ff(x * x + y * y + z * z); }
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }

struct matrix4 {
    union {
        float m[4][4];
        ps_pair ps[8];
    };
    matrix4() {}
    matrix4(ps_pair p0, ps_pair p1, ps_pair p2, ps_pair p3, ps_pair p4, ps_pair p5, ps_pair p6, ps_pair p7) {
        ps[0] = p0; ps[1] = p1; ps[2] = p2; ps[3] = p3;
        ps[4] = p4; ps[5] = p5; ps[6] = p6; ps[7] = p7;
    }
    void SetIdentity() {
        m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }
    vector3 GetTranslation() const { return vector3(m[3][0], m[3][1], m[3][2]); }
    void SetTranslation(const vector3& v) {
        m[3][0] = v.x;
        m[3][1] = v.y;
        m[3][2] = v.z;
    }
    void AddTranslation(vector3 v) {
        m[3][0] += v.x;
        m[3][1] += v.y;
        m[3][2] += v.z;
    }
    void Translate(const vector3& v) {
        m[3][0] += m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z;
        m[3][1] += m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z;
        m[3][2] += m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z;
        m[3][3] += m[0][3] * v.x + m[1][3] * v.y + m[2][3] * v.z;
    }
    vector3 Rotate(const vector3& v) const {
        return vector3(m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z, m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z,
                       m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z);
    }
    vector3 Transform(const vector3& v) const {
        return vector3(m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z + m[3][0], m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z + m[3][1],
                       m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z + m[3][2]);
    }
};
inline matrix4 operator*(const matrix4& a, const matrix4& b) {
    return matrix4(
        __builtin_ps_madds0(a.ps[4], b.ps[1], __builtin_ps_madds1(a.ps[2], b.ps[0], __builtin_ps_muls0(a.ps[0], b.ps[0]))),
        __builtin_ps_madds0(a.ps[5], b.ps[1], __builtin_ps_madds1(a.ps[3], b.ps[0], __builtin_ps_muls0(a.ps[1], b.ps[0]))),
        __builtin_ps_madds0(a.ps[4], b.ps[3], __builtin_ps_madds1(a.ps[2], b.ps[2], __builtin_ps_muls0(a.ps[0], b.ps[2]))),
        __builtin_ps_madds0(a.ps[5], b.ps[3], __builtin_ps_madds1(a.ps[3], b.ps[2], __builtin_ps_muls0(a.ps[1], b.ps[2]))),
        __builtin_ps_madds0(a.ps[4], b.ps[5], __builtin_ps_madds1(a.ps[2], b.ps[4], __builtin_ps_muls0(a.ps[0], b.ps[4]))),
        __builtin_ps_madds0(a.ps[5], b.ps[5], __builtin_ps_madds1(a.ps[3], b.ps[4], __builtin_ps_muls0(a.ps[1], b.ps[4]))),
        __builtin_ps_madds0(a.ps[4], b.ps[7], __builtin_ps_madds1(a.ps[2], b.ps[6], __builtin_ps_madds0(a.ps[0], b.ps[6], a.ps[6]))),
        __builtin_ps_madds0(a.ps[5], b.ps[7], __builtin_ps_madds1(a.ps[3], b.ps[6], __builtin_ps_madds0(a.ps[1], b.ps[6], a.ps[7]))));
}

extern "C" {
void __builtin_delete(void*);
void* __nwa__FUiPCci(unsigned int size, const char* tag, int detail);
void fill_Pc_i___5x_stdFPcPcRCi(char* first, char* last, const int& value);
}


inline int RoundUp(int value, int unit) { return (value + unit - 1) / unit * unit; }

// Blocks of one size, with a flag for each block that is in use.
struct BlockPool {
    int blockSize;
    int count;                      // 4
    char* blocks;                   // 8
    char* used;                     // 12
    int bytes;                      // 16
    BlockPool(int size, int count);
};

extern "C" {
void* Allocate__9BlockPoolFPCci(BlockPool* self, const char* tag, int detail);
}


inline float StepTowards(float current, float target, float limit) {
    float difference = target - current;
    if (difference < -limit)
        return current - limit;
    if (difference > limit)
        return current + limit;
    return target;
}

#endif
