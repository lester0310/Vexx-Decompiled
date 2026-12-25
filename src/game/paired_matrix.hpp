#ifndef GAME_PAIRED_MATRIX_HPP
#define GAME_PAIRED_MATRIX_HPP

// matrix4 with the paired-single product and the inline functions of the engine's math library. Only for files that are built with
// -mps-float; actor_math.hpp has the plain type for the others. Include this header before any other. The function names are from the PS2 build.
// The library has a second form of InvertSRT that copies the translation first; FootTrackingBoneCallBack has its own copy.
#include "game/actor_math.hpp"

typedef float ps_pair __attribute__((mode(PS)));

extern "C" {
float x_1oversqrt__Ff(float);
float x_cos__Ff(float);
float x_sin__Ff(float);
void x_sincos__FfRfRf(float angle, float& s, float& c);
}

inline float x_abs(float a) { return (a < 0 ? (float)-a : a); }

struct matrix4 {
    union {
        float M[4][4];
        ps_pair ps[8];
    };

    matrix4() {}
    matrix4(ps_pair p0, ps_pair p1, ps_pair p2, ps_pair p3, ps_pair p4, ps_pair p5, ps_pair p6, ps_pair p7) {
        ps[0] = p0;
        ps[1] = p1;
        ps[2] = p2;
        ps[3] = p3;
        ps[4] = p4;
        ps[5] = p5;
        ps[6] = p6;
        ps[7] = p7;
    }

    void Identity() {
        M[0][1] = M[0][2] = M[0][3] =
        M[1][0] = M[1][2] = M[1][3] =
        M[2][0] = M[2][1] = M[2][3] =
        M[3][0] = M[3][1] = M[3][2] = 0.0f;

        M[0][0] =
        M[1][1] =
        M[2][2] =
        M[3][3] = 1.0f;
    }

    void ClearTranslation() {
        M[3][0] = 0.0f;
        M[3][1] = 0.0f;
        M[3][2] = 0.0f;
    }

    void SetTranslation(const vector3& T) {
        M[3][0] = T.x;
        M[3][1] = T.y;
        M[3][2] = T.z;
    }

    void AddTranslate(const vector3& T) {
        M[3][0] += T.x;
        M[3][1] += T.y;
        M[3][2] += T.z;
    }

    vector3 GetTranslation() const {
        return vector3(M[3][0], M[3][1], M[3][2]);
    }

    vector3 RotateVector(const vector3& P) const {
        float px = P.x, py = P.y, pz = P.z;
        return vector3((M[0][0] * px) + (M[1][0] * py) + (M[2][0] * pz),
                       (M[0][1] * px) + (M[1][1] * py) + (M[2][1] * pz),
                       (M[0][2] * px) + (M[1][2] * py) + (M[2][2] * pz));
    }

    vector3 TransformNoTranslate(const vector3& V) const {
        return vector3(M[0][0] * V.x + M[1][0] * V.y + M[2][0] * V.z,
                       M[0][1] * V.x + M[1][1] * V.y + M[2][1] * V.z,
                       M[0][2] * V.x + M[1][2] * V.y + M[2][2] * V.z);
    }

    vector3 operator*(const vector3& V) const {
        return vector3(M[0][0] * V.x + M[1][0] * V.y + M[2][0] * V.z + M[3][0],
                       M[0][1] * V.x + M[1][1] * V.y + M[2][1] * V.z + M[3][1],
                       M[0][2] * V.x + M[1][2] * V.y + M[2][2] * V.z + M[3][2]);
    }

    bool Invert() {
        float work_space[4][8];
        float a;
        int j, jr, k, pivot;
        int i, row[4];

        for (j = 0; j < 4; j++) {
            float* w = work_space[j];
            const float* m = M[j];
            w[0] = m[0];
            w[1] = m[1];
            w[2] = m[2];
            w[3] = m[3];
            w[4] = 0.0f;
            w[5] = 0.0f;
            w[6] = 0.0f;
            w[7] = 0.0f;
            w[4 + j] = 1.0f;
            row[j] = j;
        }

        for (i = 0; i < 4; i++) {
            k = i;
            a = (float)x_abs(work_space[row[k]][k]);
            for (j = i + 1; j < 4; j++) {
                jr = row[j];
                if (a < (float)x_abs(work_space[jr][i])) {
                    k = j;
                    a = (float)x_abs(work_space[jr][i]);
                }
            }

            pivot = row[k];
            row[k] = row[i];
            row[i] = pivot;

            a = work_space[pivot][i];
            if (a == 0.0f)
                return false;

            work_space[pivot][i] = 1.0f;
            switch (i + 1) {
            case 1: work_space[pivot][1] /= a;
            case 2: work_space[pivot][2] /= a;
            case 3: work_space[pivot][3] /= a;
            case 4: work_space[pivot][4] /= a;
            case 5: work_space[pivot][5] /= a;
            case 6: work_space[pivot][6] /= a;
            case 7: work_space[pivot][7] /= a;
            }

            for (j = i + 1; j < 4; j++) {
                jr = row[j];
                a = -work_space[jr][i];
                if (a == 0.0f)
                    continue;
                work_space[jr][i] = 0.0f;
                switch (i + 1) {
                case 1: work_space[jr][1] += (a * work_space[pivot][1]);
                case 2: work_space[jr][2] += (a * work_space[pivot][2]);
                case 3: work_space[jr][3] += (a * work_space[pivot][3]);
                case 4: work_space[jr][4] += (a * work_space[pivot][4]);
                case 5: work_space[jr][5] += (a * work_space[pivot][5]);
                case 6: work_space[jr][6] += (a * work_space[pivot][6]);
                case 7: work_space[jr][7] += (a * work_space[pivot][7]);
                }
            }
        }

        for (i = 3; i > 0; --i) {
            pivot = row[i];
            for (j = i - 1; j >= 0; --j) {
                jr = row[j];
                a = work_space[jr][i];
                switch (i) {
                case 0: work_space[jr][0] -= (a * work_space[pivot][0]);
                case 1: work_space[jr][1] -= (a * work_space[pivot][1]);
                case 2: work_space[jr][2] -= (a * work_space[pivot][2]);
                case 3: work_space[jr][3] -= (a * work_space[pivot][3]);
                case 4: work_space[jr][4] -= (a * work_space[pivot][4]);
                case 5: work_space[jr][5] -= (a * work_space[pivot][5]);
                case 6: work_space[jr][6] -= (a * work_space[pivot][6]);
                case 7: work_space[jr][7] -= (a * work_space[pivot][7]);
                }
            }
        }

        for (j = 0; j < 4; j++) {
            jr = row[j];
            M[j][0] = work_space[jr][4];
            M[j][1] = work_space[jr][5];
            M[j][2] = work_space[jr][6];
            M[j][3] = work_space[jr][7];
        }

        return true;
    }

    bool InvertSRT() {
        matrix4 Src(*this);
        float Determinant;
        float c1 = M[1][1] * M[2][2] - M[1][2] * M[2][1];
        float c0 = M[1][0] * M[2][2] - M[1][2] * M[2][0];
        float c2 = M[1][0] * M[2][1] - M[1][1] * M[2][0];

        Determinant = M[0][0] * c1 - M[0][1] * c0 + M[0][2] * c2;

        if (x_abs(Determinant) < 0.0001f)
            return false;

        Determinant = 1.0f / Determinant;

        M[0][0] =  Determinant * c1;
        M[0][1] = -Determinant * (Src.M[0][1] * Src.M[2][2] - Src.M[0][2] * Src.M[2][1]);
        M[0][2] =  Determinant * (Src.M[0][1] * Src.M[1][2] - Src.M[0][2] * Src.M[1][1]);
        M[0][3] = 0.0f;

        M[1][0] = -Determinant * c0;
        M[1][1] =  Determinant * (Src.M[0][0] * Src.M[2][2] - Src.M[0][2] * Src.M[2][0]);
        M[1][2] = -Determinant * (Src.M[0][0] * Src.M[1][2] - Src.M[0][2] * Src.M[1][0]);
        M[1][3] = 0.0f;

        M[2][0] =  Determinant * c2;
        M[2][1] = -Determinant * (Src.M[0][0] * Src.M[2][1] - Src.M[0][1] * Src.M[2][0]);
        M[2][2] =  Determinant * (Src.M[0][0] * Src.M[1][1] - Src.M[0][1] * Src.M[1][0]);
        M[2][3] = 0.0f;

        M[3][0] = -(Src.M[3][0] * M[0][0] + Src.M[3][1] * M[1][0] + Src.M[3][2] * M[2][0]);
        M[3][1] = -(Src.M[3][0] * M[0][1] + Src.M[3][1] * M[1][1] + Src.M[3][2] * M[2][1]);
        M[3][2] = -(Src.M[3][0] * M[0][2] + Src.M[3][1] * M[1][2] + Src.M[3][2] * M[2][2]);
        M[3][3] = 1.0f;

        return true;
    }

    void SetupEulerRotate(const vector3& Angles) {
        float sx, cx, sy, cy, sz, cz;
        x_sincos__FfRfRf(Angles.x, sx, cx);
        x_sincos__FfRfRf(Angles.y, sy, cy);
        x_sincos__FfRfRf(Angles.z, sz, cz);
        Identity();
        float sxsz = sx * sz;
        float sxcz = sx * cz;
        M[0][0] = cy * cz + sy * sxsz;
        M[0][1] = cx * sz;
        M[0][2] = cy * sxsz - sy * cz;
        M[1][0] = sy * sxcz - sz * cy;
        M[1][1] = cx * cz;
        M[1][2] = sy * sz + sxcz * cy;
        M[2][0] = cx * sy;
        M[2][1] = -sx;
        M[2][2] = cx * cy;
    }

    void SetupAxisRotate(float Angle, const vector3& Axis) {
        float cosq = x_cos__Ff(Angle);
        float sinq = x_sin__Ff(Angle);

        float cosq1 = 1.0f - cosq;
        float xsinq = Axis.x * sinq;
        float ysinq = Axis.y * sinq;
        float zsinq = Axis.z * sinq;

        float xx = Axis.x * Axis.x;
        float yy = Axis.y * Axis.y;
        float zz = Axis.z * Axis.z;

        float xy = Axis.x * Axis.y;
        float yz = Axis.y * Axis.z;
        float xz = Axis.x * Axis.z;

        M[0][0] = xx + ((1.0f - xx) * cosq);
        M[0][1] = xy * cosq1 + zsinq;
        M[0][2] = xz * cosq1 - ysinq;
        M[0][3] = 0.0f;

        M[1][0] = xy * cosq1 - zsinq;
        M[1][1] = yy + ((1.0f - yy) * cosq);
        M[1][2] = yz * cosq1 + xsinq;
        M[1][3] = 0.0f;

        M[2][0] = xz * cosq1 + ysinq;
        M[2][1] = yz * cosq1 - xsinq;
        M[2][2] = zz + ((1.0f - zz) * cosq);
        M[2][3] = 0.0f;

        M[3][0] = 0.0f;
        M[3][1] = 0.0f;
        M[3][2] = 0.0f;
        M[3][3] = 1.0f;
    }
};

// The product of two matrices without a projection: the last column of both is 0, 0, 0, 1.
inline matrix4 MultiplyAffine(const matrix4& a, const matrix4& b) {
    return matrix4(
        __builtin_ps_madds0(a.ps[4], b.ps[1], __builtin_ps_madds1(a.ps[2], b.ps[0], __builtin_ps_muls0(a.ps[0], b.ps[0]))),
        __builtin_ps_madds0(a.ps[5], b.ps[1], __builtin_ps_madds1(a.ps[3], b.ps[0], __builtin_ps_muls0(a.ps[1], b.ps[0]))),
        __builtin_ps_madds0(a.ps[4], b.ps[3], __builtin_ps_madds1(a.ps[2], b.ps[2], __builtin_ps_muls0(a.ps[0], b.ps[2]))),
        __builtin_ps_madds0(a.ps[5], b.ps[3], __builtin_ps_madds1(a.ps[3], b.ps[2], __builtin_ps_muls0(a.ps[1], b.ps[2]))),
        __builtin_ps_madds0(a.ps[4], b.ps[5], __builtin_ps_madds1(a.ps[2], b.ps[4], __builtin_ps_muls0(a.ps[0], b.ps[4]))),
        __builtin_ps_madds0(a.ps[5], b.ps[5], __builtin_ps_madds1(a.ps[3], b.ps[4], __builtin_ps_muls0(a.ps[1], b.ps[4]))),
        __builtin_ps_madds0(a.ps[4], b.ps[7], __builtin_ps_madds1(a.ps[2], b.ps[6], __builtin_ps_madds0(a.ps[0], b.ps[6], a.ps[6]))),
        __builtin_ps_madds0(a.ps[5], b.ps[7], __builtin_ps_madds1(a.ps[3], b.ps[6], __builtin_ps_madds0(a.ps[1], b.ps[6], a.ps[7])))
    );
}

// Changes the length to 1. Very short vectors are scaled up first.
static inline bool Normalize(vector3& v) {
    float S;
    float L = v.x * v.x + v.y * v.y + v.z * v.z;
    if (L >= 1e-7f) {
        S = x_1oversqrt__Ff(L);
        v.x *= S; v.y *= S; v.z *= S;
        return true;
    }
    float x = v.x * 1000000.0f;
    float y = v.y * 1000000.0f;
    float z = v.z * 1000000.0f;
    L = x * x + y * y + z * z;
    if (L >= 1e-7f) {
        S = x_1oversqrt__Ff(L);
        v.x = x * S; v.y = y * S; v.z = z * S;
        return true;
    }
    return false;
}

#endif
