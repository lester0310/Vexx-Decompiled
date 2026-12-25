// ActualLeaningSpineBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4i (3024 B), bone callback in the CPlayerObject family
// (PS2 name suggestion: CPlayerObject::ActualLeaningSpineBoneCallBack, low).
// Inverts the orientation (translation cleared) into the matrix at
// this+0xEB8, builds a roll about the bone's forward axis (angle this+0x3868)
// and a tilt about the horizontal axis of the smoothed normal at this+0x3858
// (angle -this+0x3864), both in that local frame, and stores
// base * (tilt * roll) at this+0xEB8. Twin of ActualLeaningRootBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4i (same inlines).
//
// Matching levers: the InvertSRT result is kept in a local. That adds RTL
// insns that later vanish, which grows GCSE's expression table from 437 to 439
// buckets. The hoisted this+0xEC0..0xEF0 pointers are numbered in bucket
// order, which decides which one is spilled. The second axis is written with
// vector3::Set, and the normal copy comes before tilt.Identity().
// Owns .rodata 0x8027C458..0x8027C46C.

typedef float ps_pair __attribute__((mode(PS)));

extern "C" {
float x_1oversqrt__Ff(float);
float x_cos__Ff(float);
float x_sin__Ff(float);
}

inline float x_abs(float a) { return (a < 0 ? (float)-a : a); }

struct vector3 {
    float X, Y, Z;
    inline vector3() {}
    inline vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    inline void Set(float aX, float aY, float aZ) { X = aX; Y = aY; Z = aZ; }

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

#define OUT (*(matrix4*)(d + 0xEB8))

extern "C" matrix4* ActualLeaningSpineBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4i(char* d, const matrix4& orient, const matrix4& base, void* e) {
    matrix4 rotation = orient;
    rotation.ClearTranslation();
    OUT = rotation;
    bool inverted = OUT.InvertSRT();

    matrix4 roll;
    roll.Identity();
    vector3 v(0.0f, 0.0f, 1.0f);
    v = GetBone(d).TransformNoTranslate(v);
    v = OUT * v;
    v.Normalize();
    roll.SetupAxisRotate(*(float*)(d + 0x3868), v);

    vector3 n = *(vector3*)(d + 0x3858);
    matrix4 tilt;
    tilt.Identity();
    v.Set(-n.Z, 0.0f, n.X);
    v = OUT * v;
    v.Normalize();
    tilt.SetupAxisRotate(-*(float*)(d + 0x3864), v);

    tilt = tilt * roll;
    OUT = base;
    OUT = OUT * tilt;
    return &OUT;
}
