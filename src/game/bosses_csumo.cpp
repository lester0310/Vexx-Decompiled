// Vexx (GJXP51) - 0x801B22DC - 0x801B2574 (size 0x298)
// Bosses::CSumo::EnterStunnedMode()
//
// Built with -mps-float. Owns .rodata 0x80281A38-0x80281A4C, so the float
// constants must stay literals.

extern "C" float x_1oversqrt__Ff(float);

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float LengthSquared() const { return x * x + y * y + z * z; }
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    void Zero() { x = y = z = 0.0f; }
    bool Normalize() {
        float lengthSquared = LengthSquared();
        bool valid = lengthSquared >= 1e-25f;
        if (valid) {
            *this *= x_1oversqrt__Ff(lengthSquared);
        }
        return valid;
    }
};

extern "C" {
float x_frand__Fff(float, float);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
}

struct CRandomFloat {
    float m_value;  // 0
    float m_spread; // 4

    float Get() const {
        float value = m_value;
        if (value > 0.0f && m_spread > 0.0f) {
            value += x_frand__Fff(-m_spread, m_spread);
            value = max__H1Zf_5x_stdRCX01T1_RCX01(value, 0.01f);
        }
        return value;
    }
};

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

struct CAnimation {
    char pad0[36];
    int m_loop; // 36
};

struct safe_ptr {
    int m_links[3];
};

struct CTracker {
    char pad0[40];
};

struct CSumo {
    char pad0[72];
    vector3 m_position;       // 72
    char pad54[276 - 84];
    CPhysics* m_physics;      // 276
    char pad118[324 - 280];
    CAnimation* m_animation;  // 324
    char pad148[736 - 328];
    CRandomFloat m_stunTime;  // 736
    char pad2E8[900 - 744];
    float m_turnRate;         // 900
    char pad388[1168 - 904];
    vector3 m_move;           // 1168
    vector3 m_push;           // 1180
    char pad4A8[1300 - 1192];
    float m_stunTimer;        // 1300
    int m_stunCount;          // 1304
    char pad51C[1368 - 1308];
    CTracker m_tracker;       // 1368
    safe_ptr m_target;        // 1408

    const vector3& Position() const { return m_position; }
    bool HasAnimation() const { return m_animation != 0; }
    vector3& Velocity();
};

extern "C" {
void ResetTargets__10CGeneralAiFv(CSumo*);
CSumo* __rf__17safe_ptrCFv(const safe_ptr*);
void Set__Q210CGeneralAi7CTargetFRC7vector3(CTracker*, const vector3&);
void AddPhysics__6CActorFv(CSumo*);
void SetGravityEffect__6CActorf(CSumo*, float);
}

inline vector3& CSumo::Velocity() {
    if (m_physics == 0) {
        AddPhysics__6CActorFv(this);
    }
    return m_physics->m_velocity;
}

extern "C" void EnterStunnedMode(CSumo* self) {
    self->m_move.Zero();
    self->m_stunTimer = max__H1Zf_5x_stdRCX01T1_RCX01(self->m_stunTime.Get(), 0.0f);
    self->m_stunCount = 0;
    ResetTargets__10CGeneralAiFv(self);
    if (self->HasAnimation()) {
        self->m_animation->m_loop = 1;
    }
    vector3 goal = self->Position();
    goal -= __rf__17safe_ptrCFv(&self->m_target)->Position();
    goal.y = 0.0f;
    const float distance = 10000.0f;
    goal.Normalize();
    goal *= distance;
    const float turnRate = 10.0f;
    goal += __rf__17safe_ptrCFv(&self->m_target)->Position();
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->m_tracker, goal);
    self->m_turnRate = turnRate;
    self->Velocity().Zero();
    self->m_move.Zero();
    self->m_push.Zero();
    SetGravityEffect__6CActorf(self, 0.0f);
}
