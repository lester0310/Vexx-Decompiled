// ActualArmTrackEnemyCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3i26ePlayerCurrentlyMovingHand (2768 B, -mps-float)
// PS2 name suggestion (high): CPlayerObject::ActualArmTrackEnemyCallBack(
//   const matrix4*, const matrix4*, const vector3&, int, ePlayerCurrentlyMovingHand)
//
// Arm bone callback that aims the arm at the target position at this+0x3834.
// For hand 1 it just copies the parent matrix into this+0xEB8. Otherwise it
// builds the arm matrix (bone this+0x148 times the local matrix, lifted by
// this+0xC0 along the bone's Y), composes it with the parent plus offset, and
// takes pitch and yaw to the target. It inverts the composed rotation, adds a
// fixed (PI, yaw - PI/2, pitch) rotation, and stores
// parent * inverse * rotation at this+0xEB8.
//
// Matching levers:
// - The out-of-line matrix product fn_802213BC is called through inline
//   wrappers (PreTransform, Rotate). That way &arm stays in one register.
// - pos is a named local, and the x_sqrt distance is a local before
//   x_atan2. Both shape the stack slots and the reloads.
// - The aim fields are assigned Roll, Pitch, Yaw, so PI comes before PI/2
//   in the .rodata pool.
// - The hand test goes through bool isLeft, and the InvertSRT result is kept
//   in bool inverted. Each adds 2 RTL insns that later vanish (797 -> 801), which
//   grows GCSE's expression table from 399 to 401 buckets. The
//   hoisted this+0xEE8/0xEF0 pointers and the sincos slot at 0x1B8 are
//   numbered in bucket order, which decides r16..r18.
// - sym_fixups maps gcc's x_sincos__FfRfT1 to retail's x_sincos__FfRfRf.
// Owns .rodata 0x8027C254..0x8027C268 (0, 1e-4, 1, PI, PI/2).

typedef float ps_pair __attribute__((mode(PS)));

float x_sqrt(float);
float x_atan2(float, float);
void x_sincos(float, float&, float&);

inline float x_abs(float a) { return (a < 0 ? (float)-a : a); }

struct vector3 {
    float X, Y, Z;
    inline vector3() {}
    inline vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    inline vector3 operator-(const vector3& V) const { return vector3(X - V.X, Y - V.Y, Z - V.Z); }

};

struct radian3 {
    float Pitch, Yaw, Roll;
    inline radian3() {}
    inline radian3(float p, float y, float r) : Pitch(p), Yaw(y), Roll(r) {}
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

    inline void Translate(const vector3& T) {
        M[3][0] += T.X;
        M[3][1] += T.Y;
        M[3][2] += T.Z;
    }

    inline vector3 GetTranslation() const {
        return vector3(M[3][0], M[3][1], M[3][2]);
    }

    inline void SetRotation(const radian3& R) {
        float sx, cx;
        float sy, cy;
        float sz, cz;
        float sxsz;
        float sxcz;

        x_sincos(R.Pitch, sx, cx);
        x_sincos(R.Yaw, sy, cy);
        x_sincos(R.Roll, sz, cz);
        sxsz = sx * sz;
        sxcz = sx * cz;

        M[0][0] = cy * cz + sy * sxsz;
        M[0][1] = cx * sz;
        M[0][2] = cy * sxsz - sy * cz;

        M[1][0] = sy * sxcz - sz * cy;
        M[1][1] = cx * cz;
        M[1][2] = sy * sz + sxcz * cy;

        M[2][0] = cx * sy;
        M[2][1] = -sx;
        M[2][2] = cx * cy;

        M[3][0] = M[3][1] = M[3][2] = 0.0f;
        M[0][3] = M[1][3] = M[2][3] = 0.0f;
        M[3][3] = 1.0f;
    }

    inline void Rotate(const radian3& R);
    inline void PreTransform(const matrix4& M);

    inline vector3 TransformNoTranslate(const vector3& V) const {
        return vector3(M[0][0] * V.X + M[1][0] * V.Y + M[2][0] * V.Z,
                       M[0][1] * V.X + M[1][1] * V.Y + M[2][1] * V.Z,
                       M[0][2] * V.X + M[1][2] * V.Y + M[2][2] * V.Z);
    }
};

inline matrix4 MulPS(const matrix4& a, const matrix4& b) {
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

extern "C" matrix4 fn_802213BC(const matrix4&, const matrix4&);

inline void matrix4::PreTransform(const matrix4& M) {
    *this = fn_802213BC(M, *this);
}

inline void matrix4::Rotate(const radian3& R) {
    matrix4 aM;
    aM.SetRotation(R);
    *this = fn_802213BC(aM, *this);
}

#define OUT (*(matrix4*)(d + 0xEB8))
#define BONE (*(const matrix4*)(d + 0x148))

extern "C" matrix4* ActualArmTrackEnemyCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3i26ePlayerCurrentlyMovingHand(char* d, const matrix4* local, const matrix4* parent,
                                const vector3& offset, int, int hand) {
    bool isLeft = (hand == 1);
    if (isLeft) {
        OUT = *parent;
        return &OUT;
    }

    matrix4 arm = MulPS(BONE, *local);
    arm.Translate(BONE.TransformNoTranslate(vector3(0.0f, *(float*)(d + 0xC0), 0.0f)));

    matrix4 world = *parent;
    world.Translate(offset);
    world.PreTransform(arm);

    vector3 pos = world.GetTranslation();
    vector3 delta = *(vector3*)(d + 0x3834) - pos;
    radian3 aim;
    float dist = x_sqrt(delta.X * delta.X + delta.Z * delta.Z);
    aim.Pitch = -x_atan2(delta.Y, dist);
    aim.Yaw = x_atan2(delta.X, delta.Z);

    world.ClearTranslation();
    bool inverted = world.InvertSRT();

    aim.Roll = aim.Pitch;
    aim.Pitch = 3.1415927f;
    aim.Yaw -= 1.5707964f;
    matrix4 rot;
    rot.Identity();
    rot.Rotate(aim);

    OUT = *parent;
    OUT = MulPS(OUT, world);
    OUT = MulPS(OUT, rot);
    return &OUT;
}
