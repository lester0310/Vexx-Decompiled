// Vexx (GJXP51) - 0x801AD234 - 0x801AD570 (size 0x33C)
// CMiniGameCameraBehavior::UpdateVelocity() (name suggested by the PS2 build)
//
// Pushes the camera away from, or toward, the point it follows depending on how
// large the subject is on screen.
// Built with -mps-float. Owns .rodata 0x802810BC-0x802810D8, so the float
// constants must stay literals.

extern "C" float x_sqrt__Ff(float);

struct vector3 {
    float x, y, z;

    float Length() const { return x_sqrt__Ff(x * x + y * y + z * z); }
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
    vector3& SetLength(float target) {
        float length = Length();
        float scale = length > 0.0f ? target / length : 0.0f;
        return *this *= scale;
    }
};

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

struct CMiniGameCamera {
    char pad0[1356];
    vector3 m_focus; // 1356
    vector3 Focus() const { return m_focus; }
};

struct CCameraActor;

extern "C" {
extern const vector3 m_ZeroVector__6CActor;

CMiniGameCamera* Camera__15CCameraBehaviorCFv(CCameraActor*);
float MaxActorScreenCoord__23CMiniGameCameraBehaviorFv(CCameraActor*);
void AddPhysics__6CActorFv(CCameraActor*);
}

struct CCameraActor {
    char pad0[72];
    vector3 m_position;  // 72
    char pad54[276 - 84];
    CPhysics* m_physics; // 276
    char pad118[720 - 280];
    float m_maxSize;     // 720
    float m_minSize;     // 724

    const vector3& Position() const { return m_position; }
    const vector3& Velocity() const { return m_physics ? m_physics->m_velocity : m_ZeroVector__6CActor; }
    void SetVelocity(const vector3& v) {
        if (m_physics == 0) {
            AddPhysics__6CActorFv(this);
        }
        m_physics->m_velocity = v;
    }
    vector3& EditVelocity() {
        if (m_physics == 0) {
            AddPhysics__6CActorFv(this);
        }
        return m_physics->m_velocity;
    }
};

extern "C" void UpdateVelocity__23CMiniGameCameraBehaviorFf(CCameraActor* self) {
    vector3 offset = self->Position();
    offset -= Camera__15CCameraBehaviorCFv(self)->Focus();
    vector3 flat = offset;
    flat.y = 0.0f;
    vector3 move = self->Velocity();
    float size = MaxActorScreenCoord__23CMiniGameCameraBehaviorFv(self);
    float distance = flat.Length();
    float speed = 0.0f;
    if (size > self->m_maxSize) {
        speed = (size - self->m_maxSize) / (1.0f - self->m_maxSize) * 50.0f;
    } else if (size < self->m_minSize) {
        speed = (1.0f - size / self->m_minSize) * -50.0f;
    }
    move = offset;
    move.SetLength(speed);
    // Never read, but the compiler reuses its register for the 0.0f in SetLength.
    float blend = 0.0f;
    if (size < self->m_minSize && distance < 8.0f) {
        float scale = 1.0f;
        if (distance < 5.0f) {
            move = offset;
            move.SetLength(3.0f);
        } else {
            scale = (distance - 5.0f) / 3.0f;
        }
        move *= scale;
        blend = scale;
    }
    self->SetVelocity(move);
}
