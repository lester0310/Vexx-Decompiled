// Vexx (GJXP51): HeadTrackCallBack__Q26Bosses12CMonsterYabuFPC7matrix4PC7matrix4RC7vector3iPv, 0x801B8FD4..0x801B99A4 (2512 bytes).
// PS2 name: Bosses::CMonsterYabu::HeadTrackCallBack.
//
// Bone callback that turns Yabu's head toward the player. It builds the head bone's world matrix without
// the animated translation, measures the yaw and pitch from its forward axis to the player, clamps them to
// the look limits, moves the current look angles by a tenth of the way and returns the turned bone matrix.
// Member names are descriptive. Owns .rodata 0x80282944..0x8028295C.

typedef float radian;

const radian R_180 = 3.1415927f;

extern "C" {
float x_sqrt__Ff(float);
float x_atan2__Fff(float, float);
radian x_ModAngle2__Ff(radian);
radian x_MinAngleDiff__Fff(radian, radian);
void x_sincos__FfRfRf(radian, float&, float&);
}

inline float x_abs(float a) { return (a < 0 ? (float)-a : a); }

struct vector3 {
    float X, Y, Z;

    inline vector3() {}
    inline vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}

    inline radian Pitch() const {
        float L = x_sqrt__Ff(X * X + Z * Z);
        return -x_atan2__Fff(Y, L);
    }
    inline radian Yaw() const { return x_atan2__Fff(X, Z); }
    inline vector3& operator-=(const vector3& V) {
        X -= V.X; Y -= V.Y; Z -= V.Z;
        return *this;
    }
};

struct matrix4;
extern "C" matrix4 fn_802213BC(const matrix4&, const matrix4&);  // operator*
extern "C" matrix4& fn_80244798(matrix4*, const matrix4&);       // operator*=

struct matrix4 {
    float M[4][4];

    inline matrix4() {}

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

    inline void Translate(const vector3& T) {
        M[3][0] += T.X;
        M[3][1] += T.Y;
        M[3][2] += T.Z;
    }

    inline vector3 GetTranslation() const { return vector3(M[3][0], M[3][1], M[3][2]); }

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

    inline void RotateY(radian Ry) {
        matrix4 T;
        float S, C;

        if (Ry == 0.0f) return;

        x_sincos__FfRfRf(Ry, S, C);

        T.Identity();

        T.M[0][0] =  C;
        T.M[2][0] =  S;
        T.M[0][2] = -S;
        T.M[2][2] =  C;

        *this = fn_802213BC(T, *this);
    }

    inline void PreRotateZ(radian Rz) {
        matrix4 T;
        float S, C;

        if (Rz == 0.0f) return;

        x_sincos__FfRfRf(Rz, S, C);

        T.Identity();

        T.M[0][0] =  C;
        T.M[1][0] = -S;
        T.M[0][1] =  S;
        T.M[1][1] =  C;

        fn_80244798(this, T);
    }
};

inline matrix4 operator*(const matrix4& M1, const matrix4& M2) { return fn_802213BC(M1, M2); }

struct CHealth {
    int m_0;
    float m_value; // 4
};

struct CActor;
struct CLevel;
extern "C" CActor* Player__6CLevelCFi(const CLevel*, int);

// Animated skeleton of an actor.
struct CSkeleton {
    char pad0[52];

    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void GetBoneMatrix(int bone, matrix4& out); // +56
};

struct CActor {
    char pad0[72];
    vector3 m_position;     // 72
    char pad54[88 - 84];
    CLevel* m_level;        // 88
    char pad5C[144 - 92];
    CSkeleton* m_skeleton;  // 144
    char pad94[192 - 148];
    float m_height;         // 192
    char padC4[328 - 196];
    matrix4 m_objectToWorld; // 328
    char pad188[512 - 392];
    CHealth* m_health;      // 512

    bool IsDead() const { return m_health == 0 || m_health->m_value <= 0.0f; }
};

struct CLookAngles {
    radian m_pitch;
    radian m_yaw;
    radian m_roll;
};

struct CLook {
    CLookAngles m_min;     // 0
    CLookAngles m_max;     // 12
    CLookAngles m_current; // 24
};

struct CMonsterYabu : CActor {
    char pad204[1488 - 516];
    matrix4 m_headMatrix;   // 1488
    CLook m_look;           // 1552
    vector3 m_headPosition; // 1588
};

inline float Clamp(float value, float low, float high) {
    return value <= low ? low : (value >= high ? high : value);
}

extern "C" const matrix4* HeadTrackCallBack__Q26Bosses12CMonsterYabuFPC7matrix4PC7matrix4RC7vector3iPv(const matrix4* m1, const matrix4* m2, const vector3& unused, int bone, void* data) {
    CMonsterYabu* self = (CMonsterYabu*)data;
    if (Player__6CLevelCFi(self->m_level, 0)->IsDead())
        return m2;

    matrix4 world = self->m_objectToWorld;
    world = world * *m1;
    world.Translate(self->m_objectToWorld.TransformNoTranslate(vector3(0.0f, self->m_height, 0.0f)));
    self->m_headPosition = world.GetTranslation();
    CLook& look = self->m_look;

    matrix4 parent;
    self->m_skeleton->GetBoneMatrix(bone - 1, parent);
    parent.ClearTranslation();
    parent.InvertSRT();
    world.ClearTranslation();
    world = world * parent;

    vector3 target = Player__6CLevelCFi(self->m_level, 0)->m_position;
    target -= self->m_headPosition;

    vector3 forward(0.0f, 0.0f, -1.0f);
    forward = world * forward;

    radian pitch = -forward.Pitch();
    radian yaw = forward.Yaw() + R_180;
    radian targetPitch = -target.Pitch();
    radian targetYaw = target.Yaw() + R_180;

    yaw = Clamp(x_ModAngle2__Ff(targetYaw - yaw), look.m_min.m_yaw, look.m_max.m_yaw);
    pitch = Clamp(x_ModAngle2__Ff(targetPitch - pitch), look.m_min.m_pitch, look.m_max.m_pitch);

    const float turnRate = 0.1f;
    look.m_current.m_pitch += turnRate * x_MinAngleDiff__Fff(pitch, look.m_current.m_pitch);
    look.m_current.m_yaw += turnRate * x_MinAngleDiff__Fff(yaw, look.m_current.m_yaw);

    matrix4 local;
    self->m_skeleton->GetBoneMatrix(bone, local);
    local.ClearTranslation();
    self->m_headMatrix = parent;
    self->m_headMatrix = self->m_headMatrix * local;
    self->m_headMatrix.RotateY(-look.m_current.m_pitch);
    self->m_headMatrix.PreRotateZ(-look.m_current.m_yaw);
    return &self->m_headMatrix;
}
