// ClimbingLegsBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv (1440 B), bone callback in the CPlayerObject family
// (PS2 name suggestion: CPlayerObject::ClimbingLegsBoneCallBack, low).
// Probes forward from the bone with a 0.2 radius sphere; on a hit, yaws the
// bone matrix at this+3768 by (0.7 - distance) * 100 degrees, then returns
// b * bone. Matrix inlines follow the engine math library (RotateY, RADIAN); the
// reach/radius constants are const locals declared first, which puts them
// first in the .rodata pool (owned: 0x8027C268..0x8027C288).

typedef float ps_pair __attribute__((mode(PS)));

struct vector3 {
    float X, Y, Z;
    inline vector3() {}
    inline vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    inline vector3 operator+(const vector3& o) const { return vector3(X + o.X, Y + o.Y, Z + o.Z); }
    inline vector3 operator-(const vector3& o) const { return vector3(X - o.X, Y - o.Y, Z - o.Z); }
    inline float LengthSq() const { return X * X + Y * Y + Z * Z; }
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

    inline void RotateY(float Ry);

    inline vector3 RotateVector(const vector3& P) const {
        return vector3((M[0][0] * P.X) + (M[1][0] * P.Y) + (M[2][0] * P.Z),
                       (M[0][1] * P.X) + (M[1][1] * P.Y) + (M[2][1] * P.Z),
                       (M[0][2] * P.X) + (M[1][2] * P.Y) + (M[2][2] * P.Z));
    }
};

static inline matrix4 MulAffinePS(const matrix4& a, const matrix4& b) {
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

#define PI (3.141592653589793238462643f)
#define RADIAN(A) ((float)(((A) * (PI / 180.0f))))

struct CActor {
    void* Refresh() const;
};
struct CCollision {
    char pad[0x68];
    vector3 SourcePosition() const;
};
struct CLevel {
    int FindClosestBlockingCollisionFromSphere(CCollision&, const CActor*, int, const vector3&, const vector3&, float) const;
};

struct VSlot {
    short delta;
    short pad;
    void (*fn)(void*, void*);
};

extern "C" {
float x_sqrt__Ff(float);
void x_sincos__FfRfRf(float, float&, float&);
void fn_802213BC(matrix4*, const matrix4*, const matrix4*);
}

inline matrix4 operator*(const matrix4& M1, const matrix4& M2)
{
    matrix4 Result;
    fn_802213BC(&Result, &M1, &M2);
    return Result;
}

inline void matrix4::RotateY(float Ry)
{
    matrix4 T;
    float S, C;

    if (Ry == 0.0f) return;

    x_sincos__FfRfRf(Ry, S, C);

    T.Identity();

    T.M[0][0] =  C;
    T.M[2][0] =  S;
    T.M[0][2] = -S;
    T.M[2][2] =  C;

    matrix4 Result;
    fn_802213BC(&Result, &T, this);
    *this = Result;
}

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

extern "C" matrix4* ClimbingLegsBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv(void* a, const matrix4& b, void* c, void* e, char* d) {
    const float radius = 0.2f;
    const float reach = 0.7f;
    CCollision col;
    ((matrix4*)(d + 3768))->Identity();
    vector3 v1(0.0f, -0.3f, reach);
    vector3 v2(0.0f, 0.0f, -0.7f);
    v1 = GetBone(d).RotateVector(v1);
    v2 = GetBone(d).RotateVector(v2);
    const vector3& pos = *(const vector3*)(d + 72);
    vector3 p = pos + v1;
    if ((*(CLevel**)(d + 88))->FindClosestBlockingCollisionFromSphere(col, (const CActor*)d, 3, p, v2, radius)) {
        vector3 src = col.SourcePosition();
        vector3 delta = src - p;
        float dist = x_sqrt__Ff(delta.LengthSq());
        ((matrix4*)(d + 3768))->RotateY(RADIAN((reach - dist) * 100.0f));
    }
    *(matrix4*)(d + 3768) = MulAffinePS(b, *(matrix4*)(d + 3768));
    return (matrix4*)(d + 3768);
}
