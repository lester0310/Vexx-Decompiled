#ifndef GAME_ENEMIES_HEAD_TURN_HPP
#define GAME_ENEMIES_HEAD_TURN_HPP
// Matrices and bone callbacks of the enemies that turn their head to a target.
//
// INFERRED: the names of the types and fields come from what the code does with them.
#include "game/enemies_flymbee.hpp"

const float R_180 = 3.1415927f;

inline float Magnitude(float a) { return (a < 0 ? (float)-a : a); }

struct Matrix4 {
    float M[4][4];
    Matrix4() {}
    void Identity() {
        M[0][1] = M[0][2] = M[0][3] =
        M[1][0] = M[1][2] = M[1][3] =
        M[2][0] = M[2][1] = M[2][3] =
        M[3][0] = M[3][1] = M[3][2] = 0.0f;
        M[0][0] = M[1][1] = M[2][2] = M[3][3] = 1.0f;
    }
    void ClearTranslation() {
        M[3][0] = 0.0f;
        M[3][1] = 0.0f;
        M[3][2] = 0.0f;
    }
    void Translate(const Vec3& T) {
        M[3][0] += T.x;
        M[3][1] += T.y;
        M[3][2] += T.z;
    }
    Vec3 GetTranslation() const { return Vec3(M[3][0], M[3][1], M[3][2]); }
    // Inverse of a matrix with rotation, scale and translation.
    bool InvertSRT() {
        Matrix4 Src(*this);
        float Determinant;
        float c1 = M[1][1] * M[2][2] - M[1][2] * M[2][1];
        float c0 = M[1][0] * M[2][2] - M[1][2] * M[2][0];
        float c2 = M[1][0] * M[2][1] - M[1][1] * M[2][0];
        Determinant = M[0][0] * c1 - M[0][1] * c0 + M[0][2] * c2;
        if (Magnitude(Determinant) < 0.0001f)
            return false;
        Determinant = 1.0f / Determinant;
        M[0][0] = Determinant * c1;
        M[0][1] = -Determinant * (Src.M[0][1] * Src.M[2][2] - Src.M[0][2] * Src.M[2][1]);
        M[0][2] = Determinant * (Src.M[0][1] * Src.M[1][2] - Src.M[0][2] * Src.M[1][1]);
        M[0][3] = 0.0f;
        M[1][0] = -Determinant * c0;
        M[1][1] = Determinant * (Src.M[0][0] * Src.M[2][2] - Src.M[0][2] * Src.M[2][0]);
        M[1][2] = -Determinant * (Src.M[0][0] * Src.M[1][2] - Src.M[0][2] * Src.M[1][0]);
        M[1][3] = 0.0f;
        M[2][0] = Determinant * c2;
        M[2][1] = -Determinant * (Src.M[0][0] * Src.M[2][1] - Src.M[0][1] * Src.M[2][0]);
        M[2][2] = Determinant * (Src.M[0][0] * Src.M[1][1] - Src.M[0][1] * Src.M[1][0]);
        M[2][3] = 0.0f;
        M[3][0] = -(Src.M[3][0] * M[0][0] + Src.M[3][1] * M[1][0] + Src.M[3][2] * M[2][0]);
        M[3][1] = -(Src.M[3][0] * M[0][1] + Src.M[3][1] * M[1][1] + Src.M[3][2] * M[2][1]);
        M[3][2] = -(Src.M[3][0] * M[0][2] + Src.M[3][1] * M[1][2] + Src.M[3][2] * M[2][2]);
        M[3][3] = 1.0f;
        return true;
    }
    Vec3 operator*(const Vec3& V) const {
        return Vec3(M[0][0] * V.x + M[1][0] * V.y + M[2][0] * V.z + M[3][0],
                    M[0][1] * V.x + M[1][1] * V.y + M[2][1] * V.z + M[3][1],
                    M[0][2] * V.x + M[1][2] * V.y + M[2][2] * V.z + M[3][2]);
    }
    Vec3 TransformNoTranslate(const Vec3& V) const {
        return Vec3(M[0][0] * V.x + M[1][0] * V.y + M[2][0] * V.z,
                    M[0][1] * V.x + M[1][1] * V.y + M[2][1] * V.z,
                    M[0][2] * V.x + M[1][2] * V.y + M[2][2] * V.z);
    }
    void RotateY(float Ry);
    void PreRotateZ(float Rz);
    void PreRotateX(float Rx);
};

struct BoneAnimations;
typedef const Matrix4* (*BoneCallback)(const Matrix4*, const Matrix4*, const Vec3&, int bone, void* actor);

extern "C" {
Matrix4 multiply(const Matrix4&, const Matrix4&) __asm__("__ml__FRC7matrix4RC7matrix4");
Matrix4& multiplyBy(Matrix4*, const Matrix4&) __asm__("__amu__7matrix4FRC7matrix4");
}
inline Matrix4 operator*(const Matrix4& a, const Matrix4& b) { return multiply(a, b); }

inline void Matrix4::RotateY(float Ry) {
    Matrix4 T;
    float S, C;
    if (Ry == 0.0f)
        return;
    x_sincos__FfRfRf(Ry, S, C);
    T.Identity();
    T.M[0][0] = C;
    T.M[2][0] = S;
    T.M[0][2] = -S;
    T.M[2][2] = C;
    *this = multiply(T, *this);
}
inline void Matrix4::PreRotateZ(float Rz) {
    Matrix4 T;
    float S, C;
    if (Rz == 0.0f)
        return;
    x_sincos__FfRfRf(Rz, S, C);
    T.Identity();
    T.M[0][0] = C;
    T.M[1][0] = -S;
    T.M[0][1] = S;
    T.M[1][1] = C;
    multiplyBy(this, T);
}
inline void Matrix4::PreRotateX(float Rx) {
    Matrix4 T;
    float S, C;
    if (Rx == 0.0f)
        return;
    x_sincos__FfRfRf(Rx, S, C);
    T.Identity();
    T.M[1][1] = C;
    T.M[2][1] = -S;
    T.M[1][2] = S;
    T.M[2][2] = C;
    multiplyBy(this, T);
}

// Animated skeleton of an actor.
struct Skeleton {
    char pad0[52];
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void GetBoneMatrix(int bone, Matrix4& out);     // 56
};
// The fields of an actor that turn a bone of its body.
struct Posed {
    char pad0[144];
    Skeleton* skeleton;             // 144
    char pad148[44];
    float height;                   // 192
    char pad196[132];
    Matrix4 objectToWorld;          // 328
};
inline const Posed* Pose(const Creature* self) { return reinterpret_cast<const Posed*>(self); }

struct LookAngles {
    float pitch, yaw, roll;
    LookAngles() {}
    LookAngles(float p, float y, float r) : pitch(p), yaw(y), roll(r) {}
    void Set(float p, float y, float r) { pitch = p; yaw = y; roll = r; }
};
struct Look { LookAngles lowest, highest, current; };

struct Collision { int words[26]; };

extern "C" {
void InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(Creature*, int bone, BoneCallback, void*, int);
void ActivateOverrideBone__6CActorCFi(Creature*, int bone);
void HandleAllResourcesLoaded__9CCreatureFP9CGeometry(Creature*, int);
}

#endif
