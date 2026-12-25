typedef float ps_pair __attribute__((mode(PS)));

struct vector3 {
    float X;
    float Y;
    float Z;
    inline vector3() {}
    inline vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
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

    inline vector3 RotateVector(const vector3& P) const {
        float px = P.X, py = P.Y, pz = P.Z;
        return vector3((M[0][0] * px) + (M[1][0] * py) + (M[2][0] * pz),
                       (M[0][1] * px) + (M[1][1] * py) + (M[2][1] * pz),
                       (M[0][2] * px) + (M[1][2] * py) + (M[2][2] * pz));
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

static inline void AddTranslate(matrix4& m, const vector3& t) {
    m.M[3][0] += t.X;
    m.M[3][1] += t.Y;
    m.M[3][2] += t.Z;
}

extern "C" {
matrix4* ActualArmTrackEnemyCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3i26ePlayerCurrentlyMovingHand(void* d, const matrix4& a, const matrix4& b, void* c, void* e, int flag);
matrix4* ClimbingArmIKResolve__12CPlayerClimbFPC7matrix4i26ePlayerCurrentlyMovingHand(void* p, const matrix4& m, void* e, int flag);

matrix4* ClimbingRightHandBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv(const matrix4& a, const matrix4& b, void* c, void* e, char* d) {
    if (*(int*)(d + 14400) != 0) {
        return ActualArmTrackEnemyCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3i26ePlayerCurrentlyMovingHand(d, a, b, c, e, 1);
    } else {
        matrix4 m = MulAffinePS(*(const matrix4*)(d + 328), a);
        AddTranslate(m, (*(const matrix4*)(d + 328)).RotateVector(vector3(0.0f, *(float*)(d + 192), 0.0f)));
        int* ptr = *(int**)(d + 324);
        int type = ptr ? *ptr : 0;
        if (type == 52) {
            return &(*(matrix4*)(d + 3768) = b);
        } else {
            return ClimbingArmIKResolve__12CPlayerClimbFPC7matrix4i26ePlayerCurrentlyMovingHand(d + 3944, m, e, 1);
        }
    }
}
}
