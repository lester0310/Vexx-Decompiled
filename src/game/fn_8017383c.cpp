// Vexx (GJXP51) - 0x8017383C - 0x80173F94 (size 0x758)
//
// Moves the player along a wall it sneaks against: checks that the wall goes on in the direction of movement,
// switches to the peek state at a corner and to the idle state at an inner corner, and turns the player to the wall.
// PS2 name: CPlayerObject::WallSneakMoveAdvance(CActor&, float)
// Owns .rodata 0x8027A420-0x8027A440, so the float constants must stay literals. Member names are descriptive.

extern "C" float x_sqrt__Ff(float);

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    vector3 Cross(const vector3& v) const { return vector3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x); }
    float Length() const { return x_sqrt__Ff(x * x + y * y + z * z); }
    bool SetLength(float newLength) {
        float length = Length();
        *this *= length > 0.0f ? newLength / length : 0.0f;
        return length > 0.0f;
    }
};

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

struct CActor;
struct CPlayerObject;

struct CCollision {
    char pad0[36];
    vector3 m_normal; // 36
    char pad30[104 - 48];
};

extern "C" {
extern float lbl_8031E3C4; // height of the wall probe

void fn_8017A820(CPlayerObject*, int); // Fall
vector3 BackwardInWorld__6CActorCFv(const CActor*);
int fn_80197160(const CPlayerObject*, vector3 start, const vector3& direction, CCollision&); // WallToSneakAgainst
int fn_801733D8(const CPlayerObject*, const CCollision&);                                     // WallSneakMode
float x_acos__Ff(float);
float x_atan2__Fff(float, float);
float x_ModAngle2__Ff(float);
radian3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
void SetRotations__6CActorFRC7radian3(CActor*, const radian3&);
}

// The angle between two unit vectors is larger than `angle`.
static inline bool IsAngleLarger(const vector3& a, const vector3& b, const float& angle) {
    return x_acos__Ff(a.Dot(b)) > angle;
}
static inline float Yaw(const vector3& v) { return x_atan2__Fff(v.x, v.z); }
static inline float Abs(float v) { return v < 0.0f ? -v : v; }

// Reserves ten vtable slots.
#define SLOTS10(n) \
    virtual void slot##n##0(); \
    virtual void slot##n##1(); \
    virtual void slot##n##2(); \
    virtual void slot##n##3(); \
    virtual void slot##n##4(); \
    virtual void slot##n##5(); \
    virtual void slot##n##6(); \
    virtual void slot##n##7(); \
    virtual void slot##n##8(); \
    virtual void slot##n##9();

struct CActor {
    char pad0[72];
    vector3 m_position;      // 72
    char pad54[244 - 84];
    int m_useQuaternion;     // 244
    quaternion m_quaternion; // 248
    radian3 m_angles;        // 264
    char pad114[324 - 276];
    const int* m_mode;       // 324
    char pad148[608 - 328];

    SLOTS10(0_)
    SLOTS10(1_)
    SLOTS10(2_)
    SLOTS10(3_)
    SLOTS10(4_)
    SLOTS10(5_)
    SLOTS10(6_)
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void SetMode(int mode); // +608

    const vector3& Position() const { return m_position; }
    int Mode() const { return m_mode != 0 ? *m_mode : 0; }
    radian3 Rotations() const {
        if (m_useQuaternion) {
            return BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
};

struct CPlayerObject : CActor {
    char pad264[676 - 612];
    float m_turnRate;        // 676
    char pad2A8[1436 - 680];
    float m_yawChange;       // 1436
    char pad5A0[2124 - 1440];
    int m_onGround;          // 2124
    char pad850[3256 - 2128];
    CCollision m_wall;       // 3256

    void TurnToDesiredYaw(float maxTurn);
    void WallSneakMoveAdvance(float elapsed);
};

inline void CPlayerObject::TurnToDesiredYaw(float maxTurn) {
    float turn = maxTurn;
    if (m_yawChange != 0.0f) {
        radian3 rotations = Rotations();
        float yaw = rotations.y;
        float change = x_ModAngle2__Ff(m_yawChange);
        m_yawChange = change;
        if (turn != 0.0f) {
            if (Abs(change) > turn) {
                if (change < 0.0f) {
                    maxTurn = -turn;
                }
                m_yawChange = change - maxTurn;
                yaw += maxTurn;
            } else {
                yaw += change;
                m_yawChange = 0.0f;
            }
        } else {
            yaw += change;
        }
        rotations.y = yaw;
        SetRotations__6CActorFRC7radian3(this, rotations);
    }
}

extern "C" void fn_8017383C(CPlayerObject* self, float elapsed) {
    if (!self->m_onGround) {
        fn_8017A820(self, 1);
        return;
    }
    vector3 direction(0.0f, 0.0f, 0.0f);
    vector3 up(0.0f, 1.0f, 0.0f);
    vector3 normal = self->m_wall.m_normal;
    normal.y = 0.0f;
    if (self->Mode() == 231) {
        direction = up.Cross(normal);
    } else {
        direction = normal.Cross(up);
    }
    vector3 start = self->Position();
    start.y += lbl_8031E3C4;
    vector3 backward = BackwardInWorld__6CActorCFv(self);
    backward.SetLength(2.0f);
    vector3 step = direction;
    step.SetLength(0.1f);
    start += step;
    if (!fn_80197160(self, start, backward, self->m_wall)) {
        self->SetMode(1);
        return;
    }
    vector3 ahead = self->Position();
    ahead.y += lbl_8031E3C4;
    backward = direction;
    backward.SetLength(0.5f);
    CCollision hit;
    if (fn_80197160(self, ahead, backward, hit)) {
        if (IsAngleLarger(self->m_wall.m_normal, hit.m_normal, 0.7853982f)) {
            self->SetMode(230);
            return;
        }
    } else {
        vector3 offset = direction;
        offset.SetLength(0.5f);
        vector3 corner = ahead;
        corner += offset;
        vector3 toWall = BackwardInWorld__6CActorCFv(self);
        toWall.SetLength(1.0f);
        if (!fn_80197160(self, corner, toWall, hit)) {
            int mode = 233;
            if (self->Mode() == 232) {
                mode = 234;
            }
            self->SetMode(mode);
            return;
        }
    }
    float yaw = Yaw(self->m_wall.m_normal) + 3.1415927f;
    self->m_yawChange = x_ModAngle2__Ff(yaw - self->Rotations().y);
    self->TurnToDesiredYaw(self->m_turnRate * 0.017453292f * elapsed);
    int mode = fn_801733D8(self, self->m_wall);
    if (mode != self->Mode()) {
        self->SetMode(mode);
    }
}
