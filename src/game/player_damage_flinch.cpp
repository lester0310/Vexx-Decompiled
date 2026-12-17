typedef float ps_pair __attribute__((mode(PS)));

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

    inline void ZeroTranslation() {
        M[3][0] = 0.0f;
        M[3][1] = 0.0f;
        M[3][2] = 0.0f;
    }

    inline void Invert() {
        matrix4 src = *this;
        float c0 = M[1][0] * M[2][2] - M[1][2] * M[2][0];
        float c1 = M[1][1] * M[2][2] - M[1][2] * M[2][1];
        float c2 = M[1][0] * M[2][1] - M[1][1] * M[2][0];
        float det = M[0][2] * c2 + (M[0][0] * c1 - M[0][1] * c0);
        float absDet = det;
        if (absDet < 0.0f) absDet = -absDet;
        if (absDet >= 0.0001f) {
            float invDet = 1.0f / det;
            float negInvDet = -invDet;
            M[0][0] = invDet * c1;
            M[0][1] = negInvDet * (src.M[0][1] * src.M[2][2] - src.M[0][2] * src.M[2][1]);
            M[0][2] = invDet * (src.M[0][1] * src.M[1][2] - src.M[0][2] * src.M[1][1]);
            M[0][3] = 0.0f;
            M[1][0] = negInvDet * c0;
            M[1][1] = invDet * (src.M[0][0] * src.M[2][2] - src.M[0][2] * src.M[2][0]);
            M[1][2] = negInvDet * (src.M[0][0] * src.M[1][2] - src.M[0][2] * src.M[1][0]);
            M[1][3] = 0.0f;
            M[2][0] = invDet * c2;
            M[2][1] = negInvDet * (src.M[0][0] * src.M[2][1] - src.M[0][1] * src.M[2][0]);
            M[2][2] = invDet * (src.M[0][0] * src.M[1][1] - src.M[0][1] * src.M[1][0]);
            M[2][3] = 0.0f;
            M[3][0] = -(src.M[3][0] * M[0][0] + src.M[3][1] * M[1][0] + src.M[3][2] * M[2][0]);
            M[3][1] = -(src.M[3][0] * M[0][1] + src.M[3][1] * M[1][1] + src.M[3][2] * M[2][1]);
            M[3][2] = -(src.M[3][0] * M[0][2] + src.M[3][1] * M[1][2] + src.M[3][2] * M[2][2]);
            M[3][3] = 1.0f;
        }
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

struct VSlot {
    short delta;
    short pad;
    void (*fn)(void*, int, matrix4*);
};

// Near match: 90/273, exact 1092/1092 bytes
extern "C" void fn_80185E04(void* a, void* b, void* c, int mode, char* d) {
    matrix4 m1;
    matrix4 m2;
    char* p = *(char**)(d + 144);
    VSlot* s1 = (VSlot*)(*(char**)(p + 52) + 56);
    s1->fn(p + s1->delta, mode, &m1);
    char* p2 = *(char**)(d + 144);
    VSlot* s2 = (VSlot*)(*(char**)(p2 + 52) + 56);
    s2->fn(p2 + s2->delta, 4, &m2);
    m1.ZeroTranslation();
    m2.ZeroTranslation();
    m2.Invert();
    m1 = MulAffinePS(m2, m1);
    *(matrix4*)(d + 3768) = m1;
}
