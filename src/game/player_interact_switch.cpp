// fn_80184CA8 (4444 B, -mps-float)
// PS2 name suggestion (high): CPlayerObject::HeadTrackCallBack(
//   const matrix4*, const matrix4*, const vector3&, int, void*)
//
// NonMatching: 970/1111 insns equal, exact size (2026-12-18). Blocked on
// .rodata alignment: retail pads 4 bytes before the doubles at 0x8027C230
// because the original TU's .rodata starts with player_carry_align's
// floats (0x8027C200..0x8027C208). A standalone object 8-aligns them at
// +0x20. See analysis-notes/units/player_interact_switch/index.md.

typedef float ps_pair __attribute__((mode(PS)));

float x_sqrt(float);
float x_atan2(float, float);
float x_sin(float);
float x_cos(float);
float x_ModAngle2(float);
float x_MinAngleDiff(float, float);

inline float x_abs(float a) { return (a < 0 ? (float)-a : a); }

inline float x_clamp(float v, float lo, float hi) {
    if (v <= lo) return lo;
    if (v >= hi) return hi;
    return v;
}

struct vector3 {
    float X, Y, Z;
    inline vector3() {}
    inline vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    inline vector3 operator+(const vector3& V) const { return vector3(X + V.X, Y + V.Y, Z + V.Z); }
    inline vector3 operator-(const vector3& V) const { return vector3(X - V.X, Y - V.Y, Z - V.Z); }
};

struct radian3 {
    float Pitch, Yaw, Roll;
    inline radian3() {}
    inline radian3(float P, float Y, float R) { Pitch = P; Yaw = Y; Roll = R; }
};

struct matrix4;

struct quaternion {
    float X, Y, Z, W;
    inline quaternion() {}
    inline void BuildMatrix(matrix4& M) const;
};

extern "C" {
void __ct__10quaternionFRC7radian3(quaternion*, const radian3&);
void fn_802455A8(quaternion*, const matrix4&);
radian3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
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

    inline void ClearTranslation() {
        M[3][0] = 0.0f;
        M[3][1] = 0.0f;
        M[3][2] = 0.0f;
    }

    inline bool Invert() {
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

    inline vector3 TransformNoTranslate(const vector3& V) const {
        return vector3(M[0][0] * V.X + M[1][0] * V.Y + M[2][0] * V.Z,
                       M[0][1] * V.X + M[1][1] * V.Y + M[2][1] * V.Z,
                       M[0][2] * V.X + M[1][2] * V.Y + M[2][2] * V.Z);
    }
};

inline void quaternion::BuildMatrix(matrix4& M) const {
    float tx  = 2.0f * X;
    float ty  = 2.0f * Y;
    float tz  = 2.0f * Z;
    float twx = tx * W;
    float twy = ty * W;
    float twz = tz * W;
    float txx = tx * X;
    float txy = ty * X;
    float txz = tz * X;
    float tyy = ty * Y;
    float tyz = tz * Y;
    float tzz = tz * Z;

    M.M[0][0] = 1.0f - (tyy + tzz);
    M.M[1][0] = txy - twz;
    M.M[2][0] = txz + twy;
    M.M[0][1] = txy + twz;
    M.M[1][1] = 1.0f - (txx + tzz);
    M.M[2][1] = tyz - twx;
    M.M[0][2] = txz - twy;
    M.M[1][2] = tyz + twx;
    M.M[2][2] = 1.0f - (txx + tyy);

    M.M[3][0] = M.M[3][1] = M.M[3][2] =
    M.M[0][3] = M.M[1][3] = M.M[2][3] = 0.0f;
    M.M[3][3] = 1.0f;
}

inline quaternion BlendSpherical(const quaternion& Qa, const quaternion& Qb, float T) {
    quaternion Q;
    quaternion QT0;
    quaternion QT1;
    float Cs, Sn;
    float Angle, InvSn, TAngle;
    float C0, C1;

    QT0 = Qa;
    QT1 = Qb;

    Cs = (QT0.X * QT1.X) + (QT0.Y * QT1.Y) + (QT0.Z * QT1.Z) + (QT0.W * QT1.W);

    if (Cs <= 0.0f) {
        QT1.X = -QT1.X;
        QT1.Y = -QT1.Y;
        QT1.Z = -QT1.Z;
        QT1.W = -QT1.W;
        Cs = (QT0.X * QT1.X) + (QT0.Y * QT1.Y) + (QT0.Z * QT1.Z) + (QT0.W * QT1.W);
    }

    Sn = 1.0f - Cs * Cs;
    if (Sn < 0.0f) Sn = -Sn;
    Sn = x_sqrt(Sn);

    if ((Sn < 1e-3) && (Sn > -1e-3)) {
        return QT0;
    }

    Angle  = x_atan2(Sn, Cs);
    InvSn  = 1.0f / Sn;
    TAngle = T * Angle;

    C0 = x_sin(Angle - TAngle) * InvSn;
    C1 = x_sin(TAngle) * InvSn;

    Q.X = C0 * QT0.X + C1 * QT1.X;
    Q.Y = C0 * QT0.Y + C1 * QT1.Y;
    Q.Z = C0 * QT0.Z + C1 * QT1.Z;
    Q.W = C0 * QT0.W + C1 * QT1.W;

    return Q;
}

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

struct HeadLook {
    char pad[24];
    vector3 Target;
    int HasTarget;
};

struct CSchizoRotation {
    int IsQuat;
    quaternion Quat;
    radian3 Angles;
    inline radian3 GetAngles() const {
        if (IsQuat)
            return BuildAngles__15CSchizoRotationFRC10quaternion(Quat);
        return Angles;
    }
};

struct HeadTrack {
    radian3 Max;
    radian3 Min;
    float Pitch;
    float Yaw;
};

struct CHandle {
    char* m_p;
    inline bool IsNull() const { return m_p == 0; }
    inline char* Get() const { return IsNull() ? 0 : *(char**)(m_p + 12); }
};

static inline char* GetLockTarget(char* d) {
    return ((CHandle*)(d + 324))->Get();
}

static inline bool HasFlags(char* o, int f) {
    return (*(int*)(o + 12) & f) != 0;
}

static inline bool HasModeFlags(char* d, int f) {
    return (*(int*)(d + 64) & f) != 0;
}

static inline HeadLook* GetLook(char* d) {
    return (HeadLook*)(d + 0xEF8);
}

#define OUT (*(matrix4*)(d + 0xEB8))

extern "C" matrix4* fn_80184CA8(const matrix4* parent, const matrix4* local, const vector3&,
                                int bone, void* player) {
    const float blendSpeed = 0.045f;
    const float turnRate = 0.04f;
    const float eyeHeight = 0.3f;
    char* d = (char*)player;

    bool tracking = GetLockTarget(d) && HasFlags(GetLockTarget(d), 8) && *(int*)(d + 0xF54) &&
                    HasModeFlags(d, 0x2000000) && GetLook(d)->HasTarget;
    if (!tracking) {
        if (*(float*)(d + 0xF58) > 0.0f)
            *(float*)(d + 0xF58) -= blendSpeed;
    } else {
        if (*(float*)(d + 0xF58) < 1.0f)
            *(float*)(d + 0xF58) += blendSpeed;
    }

    vector3 target;
    vector3 eye = *(vector3*)(d + 0x48);
    eye.Y += eyeHeight;
    if (GetLook(d)->HasTarget)
        target = *(vector3*)(d + 0xF10);
    else
        target = eye + GetBone(d).TransformNoTranslate(vector3(0.0f, 0.0f, -1.0f));

    HeadTrack* ht = 0;
    switch (bone) {
    case 2: ht = (HeadTrack*)(d + 0xE6C); break;
    case 3: ht = (HeadTrack*)(d + 0xE48); break;
    case 4: ht = (HeadTrack*)(d + 0xE24); break;
    }

    vector3 delta = target - *(vector3*)(d + 0x48);
    radian3 aim;
    float dist = x_sqrt(delta.X * delta.X + delta.Z * delta.Z);
    aim.Pitch = -x_atan2(delta.Y, dist);
    aim.Yaw = x_atan2(delta.X, delta.Z);

    radian3 lo = ht->Min;
    radian3 hi = ht->Max;
    {
        radian3 rot = ((const CSchizoRotation*)(d + 0xF4))->GetAngles();

        aim.Yaw = aim.Yaw - rot.Yaw + 3.1415927f;
        aim.Pitch -= rot.Pitch;
        aim.Roll -= rot.Roll;
    }
    aim.Yaw = x_ModAngle2(aim.Yaw);

    ht->Pitch += x_MinAngleDiff(aim.Pitch, ht->Pitch) * turnRate;
    ht->Yaw += x_MinAngleDiff(aim.Yaw, ht->Yaw) * turnRate;
    ht->Pitch = x_ModAngle2(ht->Pitch);
    ht->Yaw = x_ModAngle2(ht->Yaw);

    aim.Pitch = x_clamp(ht->Pitch, lo.Pitch, hi.Pitch);
    aim.Yaw = x_clamp(ht->Yaw, lo.Yaw, hi.Yaw);

    radian3 rot(3.1415927f - aim.Pitch, aim.Yaw, 1.5707964f);
    quaternion goal;
    goal.X = 0.0f;
    goal.Y = 0.0f;
    goal.Z = 0.0f;
    goal.W = 1.0f;
    __ct__10quaternionFRC7radian3(&goal, rot);

    matrix4 m = *parent;
    m.ClearTranslation();
    matrix4 inv = m;
    inv.Invert();

    matrix4 cur;
    cur = MulPS(m, *local);
    quaternion q;
    fn_802455A8(&q, cur);
    float t = 1.0f - x_cos(*(float*)(d + 0xF58) * 1.5707964f);
    quaternion qn;
    qn = BlendSpherical(q, goal, t);
    qn.BuildMatrix(cur);
    cur = MulPS(inv, cur);
    OUT = cur;
    return &OUT;
}
