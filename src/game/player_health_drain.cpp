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
        M[3][2] = 0.0f; M[3][1] = 0.0f; M[3][0] = 0.0f;
        M[2][3] = 0.0f; M[2][1] = 0.0f; M[2][0] = 0.0f;
        M[1][3] = 0.0f; M[1][2] = 0.0f; M[1][0] = 0.0f;
        M[0][3] = 0.0f; M[0][2] = 0.0f; M[0][1] = 0.0f;
        M[1][1] = 1.0f; M[3][3] = 1.0f; M[2][2] = 1.0f;
        M[0][0] = 1.0f;
    }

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

static inline void EnsureBone(char* d) {
    if (d[50]) {
        char* vtbl = *(char**)(d + 608);
        VSlot* slot = (VSlot*)(vtbl + 776);
        CActor* act = *(CActor**)(d + 124);
        slot->fn(d + slot->delta, act ? act->Refresh() : 0);
        d[50] = 0;
    }
}

// Near match: 186/360, exact 1440/1440 bytes
extern "C" matrix4* fn_80187280(void* a, const matrix4& b, void* c, void* e, char* d) {
    CCollision col;
    ((matrix4*)(d + 3768))->Identity();
    vector3 v1(0.0f, -0.3f, 0.7f);
    vector3 v2(0.0f, 0.0f, -0.7f);
    EnsureBone(d);
    v1 = (*(const matrix4*)(d + 328)).RotateVector(v1);
    EnsureBone(d);
    v2 = (*(const matrix4*)(d + 328)).RotateVector(v2);
    vector3 p = *(const vector3*)(d + 72) + v1;
    if ((*(CLevel**)(d + 88))->FindClosestBlockingCollisionFromSphere(col, (const CActor*)d, 3, p, v2, 0.2f)) {
        vector3 src = col.SourcePosition();
        vector3 delta = src - p;
        float dist = x_sqrt__Ff(delta.LengthSq());
        float angle = (0.7f - dist) * 100.0f * 0.0174533f;
        if (angle != 0.0f) {
            float s, c;
            x_sincos__FfRfRf(angle, s, c);
            matrix4 rot;
            rot.Identity();
            rot.M[0][0] = c;
            rot.M[0][2] = -s;
            rot.M[2][0] = s;
            rot.M[2][2] = c;
            matrix4 tmp;
            fn_802213BC(&tmp, &rot, (matrix4*)(d + 3768));
            *(matrix4*)(d + 3768) = tmp;
        }
    }
    *(matrix4*)(d + 3768) = MulAffinePS(b, *(matrix4*)(d + 3768));
    return (matrix4*)(d + 3768);
}
