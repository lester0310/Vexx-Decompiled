// ActualLeaningRootBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4i (5760 B), bone callback in the CPlayerObject family
// (PS2 name suggestion: CPlayerObject::ActualLeaningRootBoneCallBack, medium).
// Smooths the ground normal at this+0x3858 toward the collision/ground
// normal, then builds the lean: tilt about the horizontal axis (plus an
// optional roll about the bone's forward axis), compensates the 0.35 pivot,
// and writes rotation * base to the matrix at this+0xEB8.
//
// Matrix inlines follow the engine math library (Identity, SetupAxisRotate, InvertSRT,
// operator*(vector3)); the matrix product is the paired-single affine product.
// Matching levers: vector3::Normalize keeps one scale variable S for both
// branches (a global pseudo, so the scaled results are not tied to f1); one
// function-scope vector `v` serves the axis copies and forward vectors (stack
// layout); the output matrix is addressed as d + 0xEB8 (hoisted psq_l bases);
// transforms return vector3(...) directly. Owns .rodata 0x8027C42C..0x8027C454.

typedef float ps_pair __attribute__((mode(PS)));

extern "C" {
float x_1oversqrt__Ff(float);
float x_sqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_cos__Ff(float);
float x_sin__Ff(float);
float x_MinAngleDiff__Fff(float, float);
}

inline float x_abs(float a) { return (a < 0 ? (float)-a : a); }

struct vector3 {
    float X, Y, Z;
    inline vector3() {}
    inline vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}

    inline bool Normalize() {
        float S;
        float L = X * X + Y * Y + Z * Z;
        if (L >= 1e-7f) {
            S = x_1oversqrt__Ff(L);
            X *= S; Y *= S; Z *= S;
            return true;
        }
        float x = X * 1000000.0f;
        float y = Y * 1000000.0f;
        float z = Z * 1000000.0f;
        L = x * x + y * y + z * z;
        if (L >= 1e-7f) {
            S = x_1oversqrt__Ff(L);
            X = x * S; Y = y * S; Z = z * S;
            return true;
        }
        return false;
    }
};

inline vector3 Cross(const vector3& V1, const vector3& V2) {
    return vector3(V1.Y * V2.Z - V1.Z * V2.Y,
                   V1.Z * V2.X - V1.X * V2.Z,
                   V1.X * V2.Y - V1.Y * V2.X);
}

struct matrix4 {
    union {
        float M[4][4];
        ps_pair ps[8];
    };

    inline matrix4() {}
    inline matrix4(ps_pair p0, ps_pair p1, ps_pair p2, ps_pair p3,
                   ps_pair p4, ps_pair p5, ps_pair p6, ps_pair p7) {
        ps[0] = p0; ps[1] = p1; ps[2] = p2; ps[3] = p3;
        ps[4] = p4; ps[5] = p5; ps[6] = p6; ps[7] = p7;
    }

    inline void Identity() {
        M[0][1] = M[0][2] = M[0][3] =
        M[1][0] = M[1][2] = M[1][3] =
        M[2][0] = M[2][1] = M[2][3] =
        M[3][0] = M[3][1] = M[3][2] = 0.0f;

        M[0][0] =
        M[1][1] =
        M[2][2] =
        M[3][3] = 1.0f;
    }

    inline void ClearTranslation() {
        M[3][0] = 0.0f;
        M[3][1] = 0.0f;
        M[3][2] = 0.0f;
    }

    inline void SetTranslation(const vector3& T) {
        M[3][0] = T.X;
        M[3][1] = T.Y;
        M[3][2] = T.Z;
    }

    inline bool InvertSRT() {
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

    inline void SetupAxisRotate(float Angle, const vector3& Axis) {
        float cosq = x_cos__Ff(Angle);
        float sinq = x_sin__Ff(Angle);

        float cosq1 = 1.0f - cosq;
        float xsinq = Axis.X * sinq;
        float ysinq = Axis.Y * sinq;
        float zsinq = Axis.Z * sinq;

        float xx = Axis.X * Axis.X;
        float yy = Axis.Y * Axis.Y;
        float zz = Axis.Z * Axis.Z;

        float xy = Axis.X * Axis.Y;
        float yz = Axis.Y * Axis.Z;
        float xz = Axis.X * Axis.Z;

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

    inline vector3 operator*(const vector3& V) const {
        return vector3(M[0][0] * V.X + M[1][0] * V.Y + M[2][0] * V.Z + M[3][0],
                       M[0][1] * V.X + M[1][1] * V.Y + M[2][1] * V.Z + M[3][1],
                       M[0][2] * V.X + M[1][2] * V.Y + M[2][2] * V.Z + M[3][2]);
    }

    inline vector3 TransformNoTranslate(const vector3& V) const {
        return vector3(M[0][0] * V.X + M[1][0] * V.Y + M[2][0] * V.Z,
                       M[0][1] * V.X + M[1][1] * V.Y + M[2][1] * V.Z,
                       M[0][2] * V.X + M[1][2] * V.Y + M[2][2] * V.Z);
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
        __builtin_ps_madds0(a.ps[5], b.ps[7], __builtin_ps_madds1(a.ps[3], b.ps[6], __builtin_ps_madds0(a.ps[1], b.ps[6], a.ps[7])))
    );
}

struct CActor {
    void* Refresh() const;
    int HasAnyModeFlags(int) const;
};
struct CCollision {
    char pad[0x68];
    vector3 FaceNormal() const;
};
struct CLevel {
    int FindClosestBlockingCollisionFromSphere(CCollision&, const CActor*, int, const vector3&, const vector3&, float) const;
};

struct VSlot {
    short delta;
    short pad;
    void (*fn)(void*, void*);
};

static inline void EnsureBone(char* d) {
    if (d[50]) {
        char* vtbl = *(char**)(d + 608);
        VSlot* slot = (VSlot*)(vtbl + 776);
        CActor* act = *(CActor**)(d + 124);
        slot->fn(d + slot->delta, act ? act->Refresh() : 0);
        d[50] = 0;
    }
}

static inline const matrix4& GetBone(char* d) {
    EnsureBone(d);
    return *(const matrix4*)(d + 328);
}

static inline vector3 GetGroundNormal(char* d) {
    return *(vector3*)(d + 0x98C);
}

#define OUT (*(matrix4*)(d + 0xEB8))

extern "C" matrix4* ActualLeaningRootBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4i(char* d, const matrix4& orient, const matrix4& base, void* e) {
    vector3 normal(0.0f, 1.0f, 0.0f);
    float blend = 0.26f;

    if (!((CActor*)d)->HasAnyModeFlags(0x400000)) {
        if (*(int*)(d + 0x3844)) {
            CCollision col;
            blend = 0.13f;
            const float radius = 0.07f;
            vector3 down(0.0f, -1.5f, 0.0f);
            if ((*(CLevel**)(d + 0x58))->FindClosestBlockingCollisionFromSphere(
                    col, (const CActor*)d, 3, *(vector3*)(d + 0x48), down, radius))
                normal = col.FaceNormal();
        } else {
            normal = GetGroundNormal(d);
        }
    }

    vector3 smoothed = *(vector3*)(d + 0x3858);
    smoothed.X += x_MinAngleDiff__Fff(normal.X, smoothed.X) * blend;
    smoothed.Y += x_MinAngleDiff__Fff(normal.Y, smoothed.Y) * blend;
    smoothed.Z += x_MinAngleDiff__Fff(normal.Z, smoothed.Z) * blend;
    smoothed.Normalize();
    *(vector3*)(d + 0x3858) = smoothed;

    matrix4 inverse = orient;
    inverse.ClearTranslation();
    *(float*)(d + 0x3864) = 0.0f;

    vector3 axis(-smoothed.Z, 0.0f, smoothed.X);
    if (!axis.Normalize()) {
        OUT = base;
        return &OUT;
    }

    vector3 tangent = Cross(axis, smoothed);
    tangent.Normalize();

    OUT = inverse;
    OUT.InvertSRT();

    float horiz = x_sqrt__Ff(tangent.X * tangent.X + tangent.Z * tangent.Z);
    float tilt = -x_atan2__Fff(tangent.Y, horiz);
    *(float*)(d + 0x3864) = tilt;

    matrix4 rotation;
    rotation.Identity();
    vector3 v = axis;
    rotation.SetupAxisRotate(tilt, v);
    if (*(float*)(d + 0x3878) != 0.0f) {
        matrix4 roll;
        roll.Identity();
        v.X = GetBone(d).M[2][0];
        v.Y = GetBone(d).M[2][1];
        v.Z = GetBone(d).M[2][2];
        v.Normalize();
        roll.SetupAxisRotate(*(float*)(d + 0x3878), v);
        rotation = rotation * roll;
    }

    vector3 pivot(0.0f, 0.35f, 0.0f);
    pivot = rotation * pivot;
    pivot.Y -= 0.35f;
    pivot = OUT.TransformNoTranslate(pivot);

    rotation.Identity();
    v = axis;
    v = OUT * v;
    v.Normalize();
    rotation.SetupAxisRotate(*(float*)(d + 0x3864), v);
    if (*(float*)(d + 0x3878) != 0.0f) {
        matrix4 roll;
        roll.Identity();
        v.X = GetBone(d).M[2][0];
        v.Y = GetBone(d).M[2][1];
        v.Z = GetBone(d).M[2][2];
        v = OUT * v;
        v.Normalize();
        roll.SetupAxisRotate(*(float*)(d + 0x3878), v);
        rotation = rotation * roll;
    }

    rotation.SetTranslation(pivot);
    OUT = base;
    OUT = rotation * OUT;
    return &OUT;
}
