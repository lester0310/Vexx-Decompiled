// Vexx (GJXP51) - 0x801BB498 - 0x801BB820 (size 0x388)
//
// Boss pursuit update: gives up when it is too far from its anchor, otherwise
// steers its tracker toward the target, or past it once it has come close.
// Built with -mps-float. Owns .rodata 0x80282A88-0x80282A9C, so the float constants must stay literals.

extern "C" float x_1oversqrt__Ff(float);

static inline float Square(float v) { return v * v; }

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
    bool Normalize() {
        float lengthSquared = LengthSquared();
        bool valid = lengthSquared >= 1e-25f;
        if (valid) {
            *this *= x_1oversqrt__Ff(lengthSquared);
        }
        return valid;
    }
};

static inline vector3 operator-(const vector3& a, const vector3& b) {
    return vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct CActor;

struct safe_ptr {
    int m_links[2];
    CActor* m_actor; // 8
    int IsEmpty() const { return m_actor == 0; }
    CActor* Get() const { return m_actor; }
};

struct CAssociates {
    char pad0[36];
    safe_ptr m_owner; // 36
};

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

struct CActorBase {
    char pad0[72];
    vector3 m_position;         // 72
    char pad54[196 - 84];
    vector3 m_velocity;         // 196
    char padD0[520 - 208];
    CAssociates* m_associates;  // 520
    char pad20C[608 - 524];

    SLOTS10(1_)
    virtual void slot11();
    virtual void slot12();
    virtual void OnEvent(int code, CActor* sender, const char* text); // +104

    const vector3& Position() const { return m_position; }
};

struct CTracker {
    char pad0[60];
};

struct CPathQueue {
    int m_0;
    unsigned int m_begin; // 4
    unsigned int m_end;   // 8
    bool IsEmpty() const { return m_end <= m_begin; }
};

struct CActor : CActorBase {
    char pad264[1340 - 612];
    CTracker m_tracker;         // 1340
    CActor* m_target;           // 1400
    vector3 m_goal;             // 1404
    safe_ptr m_leader;          // 1416
    unsigned char m_anchored;   // 1428
    unsigned char m_1429;
    unsigned char m_overshoot;  // 1430
    char pad597[1552 - 1431];
    CPathQueue m_path;          // 1552
};

extern "C" {
extern int lbl_8031EB24;       // set once lbl_8031EB20 is initialised
extern float lbl_8031EB20;     // squared leash distance
extern safe_ptr m_pCitadelRegion__Q26Bosses9CBaseYabu;  // anchor actor
extern const char* EXPLODE_CAUSE_NAME__Q26Bosses18_unnamed_Yabu_cpp_;

CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const safe_ptr*);
void link__t8safe_ptr1Z6CActorP6CActor(safe_ptr*, CActor*);
CActor* __cl__Ct8safe_ptr1Z6CActor(const safe_ptr*);
void Set__Q210CGeneralAi7CTargetFRC7vector3(CTracker*, const vector3&);
void MoveTowardsTarget__9CCreatureFf(CActor*, float);
void Update__9CCreatureFf(CActor*, float);
}

static inline CActor* Owner(const CActor* actor) {
    return actor->m_associates ? __opP6CActor__Ct8safe_ptr1Z6CActor(&actor->m_associates->m_owner) : 0;
}

static inline float DistanceSquared(const CActor* a, const CActor* b) {
    vector3 offset = a->Position() - b->Position();
    return offset.LengthSquared();
}

extern "C" void Update__Q36Bosses12CNormalYabu216CYabuBigFireballFf(CActor* self, float elapsed) {
    if (Owner(self) && self->m_leader.IsEmpty()) {
        link__t8safe_ptr1Z6CActorP6CActor(&self->m_leader, Owner(self));
    }
    if (lbl_8031EB24 == 0) {
        lbl_8031EB20 = Square(30.0f);
        lbl_8031EB24 = 1;
    }
    if ((self->m_anchored || self->m_overshoot) && DistanceSquared(self, __cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu)) > lbl_8031EB20) {
        self->OnEvent(6, self, EXPLODE_CAUSE_NAME__Q26Bosses18_unnamed_Yabu_cpp_);
    } else {
        if (self->m_target) {
            if (self->m_overshoot || DistanceSquared(self, self->m_target) < Square(5.0f)) {
                if (!self->m_overshoot) {
                    self->m_overshoot = 1;
                    self->m_goal = self->Position();
                    self->m_goal -= self->m_velocity;
                    self->m_goal.Normalize();
                    self->m_goal *= 1000.0f;
                    self->m_goal += self->m_target->Position();
                }
                Set__Q210CGeneralAi7CTargetFRC7vector3(&self->m_tracker, self->m_goal);
            } else {
                vector3 goal = self->m_target->Position();
                if (!__cl__Ct8safe_ptr1Z6CActor(&self->m_leader)->m_path.IsEmpty()) {
                    float dy = self->Position().y - self->m_target->Position().y;
                    goal.y = self->Position().y - dy * dy * dy * 0.2f;
                }
                Set__Q210CGeneralAi7CTargetFRC7vector3(&self->m_tracker, goal);
            }
        } else {
            Set__Q210CGeneralAi7CTargetFRC7vector3(&self->m_tracker, self->m_goal);
        }
        MoveTowardsTarget__9CCreatureFf(self, elapsed);
    }
    Update__9CCreatureFf(self, elapsed);
}
