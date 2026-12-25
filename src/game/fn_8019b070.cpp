// Vexx (GJXP51) - fn_8019b070
// Address: 0x8019B070 - 0x8019B570 (size 0x500)
// Symbol: fn_8019B070
//
// Built with -mps-float. Owns .rodata 0x8027D538-0x8027D550 and .bss 0x8031E758-0x8031E760, so the float
// constants must stay literals and arrivalDistance must stay a function static. Member names are descriptive.

extern "C" float x_1oversqrt__Ff(float);

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    float LengthSquared() const { return x * x + y * y + z * z; }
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
    void SetFlat(const vector3& to, const vector3& from) {
        Set(to.x - from.x, 0.0f, to.z - from.z);
        Normalize();
    }
};

struct quaternion {
    float x, y, z, w;
};

struct CActor;
struct CPlayerObject;

struct safe_ptr {
    CActor* m_actor;
    char pad4[12 - 4];
};

struct CAnimation {
    int m_mode; // 0
};

struct CHealth {
    int m_0;
    float m_value; // 4
};

// Sixteen-byte element.
class CTimer {
public:
    CTimer(int, float) asm("fn_802524CC");

private:
    char pad0[16];
};

struct CTimerList {
    int m_0;
    CTimer* m_begin; // 4
    CTimer* m_end;   // 8
    int m_12;

    unsigned int size() const { return m_end - m_begin; }
    bool HasTimers() const { return size() != 0; }
};

extern "C" {
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
float fn_800D55A0(CActor*, const vector3&); // angle to turn to face a point
void fn_801936B4(CPlayerObject*, int);
int fn_80198354(CPlayerObject*);
void Update__Q28MiniGame17CJinxedMiniGameAIFf(CActor*, float);
void fn_802524F0(CTimerList*, const CTimer&);
CActor* __cl__Ct8safe_ptr1Z6CActor(const safe_ptr*);
}

static inline float Square(float v) { return v * v; }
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
    char pad0[50];
    unsigned char m_flags;   // 50
    char pad33[72 - 51];
    vector3 m_position;      // 72
    char pad54[244 - 84];
    int m_useQuaternion;     // 244
    quaternion m_quaternion; // 248
    vector3 m_angles;        // 264
    char pad114[324 - 276];
    CAnimation* m_animation; // 324
    char pad148[512 - 328];
    CHealth* m_health;       // 512
    char pad204[608 - 516];

    SLOTS10(1_)
    SLOTS10(11_)
    SLOTS10(21_)
    SLOTS10(31_)
    SLOTS10(41_)
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void Finish(); // +440
    SLOTS10(56_)
    SLOTS10(66_)
    virtual void SetMode(int mode); // +608

    const vector3& Position() const { return m_position; }
    int Mode() const { return m_animation ? m_animation->m_mode : 0; }
    bool IsDead() const { return m_health == 0 || m_health->m_value <= 0.0f; }
    vector3& Angles() {
        m_flags |= 2;
        if (m_useQuaternion) {
            m_useQuaternion = 0;
            m_angles = BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
};

struct CPlayerObject : CActor {};

static inline float FlatDistanceSquared(const CActor* a, const CActor* b) {
    return Square(a->m_position.x - b->m_position.x) + Square(a->m_position.z - b->m_position.z);
}

struct CPlayerMover : CActor {
    int m_612;
    CPlayerObject* m_player; // 616
    char pad26C[648 - 620];
    vector3 m_direction;     // 648
    char pad294[672 - 660];
    float m_speed;           // 672
    safe_ptr m_goal;         // 676
    CTimerList m_timers;     // 688
    char pad2C0[744 - 704];
    float m_arrivedTime;     // 744
    float m_timeLimit;       // 748
    float m_time;            // 752
    vector3 m_lookAt;        // 756

    CPlayerObject* Player() const { return m_player; }
};

// Per-frame update of a script that walks the player to a goal: steers towards it, turns them to look at a
// point on arrival, and ends when the wait or the time limit is over.
extern "C" void fn_8019B070(CPlayerMover* self, float dt) {
    CPlayerObject* player = self->m_player;
    SetPosition__6CActorFRC7vector3(self, player->Position());
    Update__Q28MiniGame17CJinxedMiniGameAIFf(self, dt);
    if (self->m_timeLimit >= 0.0f && (self->m_time += dt) > self->m_timeLimit) {
        player->Angles().y += fn_800D55A0(player, self->m_lookAt);
        SetPosition__6CActorFRC7vector3(player, vector3(0.0f, player->Position().y, 0.0f));
        self->SetMode(0);
        self->SetMode(1);
        fn_801936B4(player, 0);
        self->Finish();
    } else if (self->m_arrivedTime >= 0.0f) {
        self->m_arrivedTime += dt;
        if (self->m_arrivedTime > 18.5f) {
            fn_801936B4(player, 0);
            SetPosition__6CActorFRC7vector3(player, vector3(0.0f, player->Position().y, 0.0f));
            player->Angles().y += fn_800D55A0(player, self->m_lookAt);
            self->Finish();
        }
    } else if (!self->m_timers.HasTimers() && !player->IsDead() && player->Mode() != 30) {
        if (fn_80198354(player)) {
            fn_802524F0(&self->m_timers, CTimer(0, 0.25f));
        } else {
            static const float arrivalDistance = Square(0.2f);
            if (FlatDistanceSquared(self->Player(), __cl__Ct8safe_ptr1Z6CActor(&self->m_goal)) < arrivalDistance) {
                self->m_arrivedTime = 0.0f;
                self->m_speed = 0.0f;
                self->m_direction.SetFlat(self->m_lookAt, self->m_player->Position());
                player->Angles().y += fn_800D55A0(player, self->m_lookAt);
                self->SetMode(0);
                self->SetMode(1);
            } else {
                self->m_direction.SetFlat(vector3(0.0f, 0.0f, 0.0f), self->m_player->Position());
                self->m_speed = 0.95f;
            }
        }
    }
}
