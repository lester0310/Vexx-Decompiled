// Vexx (GJXP51) - 0x80166940 - 0x80166F18 (size 0x5D8)
// CVexxFireBallMode::LaunchFireBall() (name suggested by the PS2 build)
//
// Built with -mps-float. Owns .rodata 0x80276FF4-0x80277028 ("Fireball" and the
// float literals), so those constants must stay literals.

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

struct vector3 {
    float x, y, z;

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
};

static inline vector3 Scale(const vector3& v, float s) {
    vector3 r;
    r.x = v.x * s;
    r.y = v.y * s;
    r.z = v.z * s;
    return r;
}

struct quaternion {
    float x, y, z, w;
};

struct CLevel;
struct CActor;

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

struct CHealth {
    char pad0[4];
    float m_health; // 4
};

extern "C" {
void AddPhysics__6CActorFv(CActor*);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
}

struct CActor {
    char pad0[72];
    vector3 m_position;      // 72
    char pad54[88 - 84];
    CLevel* m_level;         // 88
    char pad5C[244 - 92];
    int m_useQuaternion;     // 244
    quaternion m_quaternion; // 248
    vector3 m_angles;        // 264
    CPhysics* m_physics;     // 276
    char pad118[512 - 280];
    CHealth* m_health;       // 512
    char pad204[14388 - 516];
    vector3 m_aimPoint;      // 14388 (player only)
    int m_isAiming;          // 14400

    const vector3& Position() const { return m_position; }
    bool IsDead() const { return m_health == 0 || m_health->m_health <= 0.0f; }
    vector3 Rotations() const {
        if (m_useQuaternion) {
            return BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
    vector3& Velocity() {
        if (m_physics == 0) {
            AddPhysics__6CActorFv(this);
        }
        return m_physics->m_velocity;
    }
};

struct CTarget {
    CActor* m_actor;    // 0
    float m_angle;      // 4
    float m_distanceSq; // 8
    vector3 m_offset;   // 12

    void Reset() {
        m_actor = 0;
        m_distanceSq = 9999999.0f;
    }
};

struct CCollisionSubspace {
    vector3 m_min;           // 0
    vector3 m_max;           // 12
    CActor** m_begin;        // 24
    CActor** m_end;          // 28
    CActor** m_limit;        // 32
    CActor* m_storage[1000]; // 36

    CCollisionSubspace() {
        m_begin = m_storage;
        m_end = m_storage;
        m_limit = m_begin + 1000;
    }
    void SetBox(const vector3& c, float r) {
        m_min.x = c.x - r;
        m_min.y = c.y - r;
        m_min.z = c.z - r;
        m_max.x = c.x + r;
        m_max.y = c.y + r;
        m_max.z = c.z + r;
    }
};

struct CTargeter;

extern "C" {
float x_atan2__Fff(float, float);
float x_MinAngleDiff__Fff(float, float);
int fn_80167510(CTargeter*, CActor*, const CTarget*, const CTarget*);
}

struct CTargeter {
    CTarget m_locked;      // 0
    int m_18;
    CActor* m_player;      // 28
    float m_maxAngle;      // 32
    float m_maxDistanceSq; // 36
    CTarget m_best;        // 40

    void Reset() {
        m_best.Reset();
        m_locked.Reset();
    }
    void Search(CActor** begin, CActor** end) {
        m_best.Reset();
        for (CActor** it = begin; it != end; ++it) {
            CActor* actor = *it;
            if (actor && !actor->IsDead()) {
                vector3 offset = actor->Position();
                offset -= m_player->Position();
                float distanceSq = offset.LengthSquared();
                if (distanceSq < m_maxDistanceSq) {
                    float heading = x_atan2__Fff(offset.x, offset.z) + 3.1415927f;
                    float angle = x_MinAngleDiff__Fff(heading, m_player->Rotations().y);
                    if (Abs(angle) < m_maxAngle) {
                        CTarget target;
                        target.m_actor = actor;
                        target.m_angle = angle;
                        target.m_distanceSq = distanceSq;
                        target.m_offset = offset;
                        if (fn_80167510(this, m_player, &m_best, &target)) {
                            m_best = target;
                        }
                    }
                }
            }
        }
    }
    CActor* Target() const { return m_best.m_actor ? m_best.m_actor : (m_locked.m_actor ? m_locked.m_actor : 0); }
};

struct CGame;
struct CSafeActorPtr;

struct CActorAssociates {
    char pad0[36];
    int m_owner[3]; // 36
};

extern CGame* _g_JinxedGame;

extern "C" {
extern const char lbl_802740E4[];

int fn_8015664C(CGame*);
void fn_80156708(CGame*, int);
void SetActors__18CCollisionSubspaceFRC6CLeveli(CCollisionSubspace*, const CLevel*, int);
CActor* CreateActor__6CLevelCFPCcPCc(CLevel*, const char*, const char*);
vector3 ForwardInWorld__6CActorCFv(const CActor*);
vector3 RightwardInWorld__6CActorCFv(const CActor*);
void x_memcpy__FPvPCvi(void*, const void*, int);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void SpawnActor__6CLevelFP6CActorP6CActor(CLevel*, CActor*, CActor*);
CActorAssociates* AddAssociatesIntermediate(CActor*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, CActor*);
}

struct CFireBallMode {
    int m_0;
    float m_cooldown;     // 4
    float m_aimTime;      // 8
    CActor* m_history[10];// 12
    int m_historyCount;   // 52
    int m_leftHand;       // 56
    CActor* m_player;     // 60
    CTargeter m_targeter; // 64

    void AddHistory(CActor* actor) {
        if (m_historyCount > 9) {
            m_historyCount--;
            x_memcpy__FPvPCvi(m_history, m_history + 1, m_historyCount * 4);
        }
        m_history[m_historyCount] = actor;
        m_historyCount++;
    }
};

extern "C" void fn_80166940(CFireBallMode* self) {
    CGame* game = _g_JinxedGame;
    CLevel* level = self->m_player->m_level;
    int power = fn_8015664C(game);
    if (self->m_cooldown <= 0.0f && power > 24) {
        fn_80156708(game, power - 25);
        CCollisionSubspace space;
        space.SetBox(self->m_player->Position(), 40.0f);
        SetActors__18CCollisionSubspaceFRC6CLeveli(&space, level, 32);
        self->m_targeter.Reset();
        self->m_targeter.Search(space.m_begin, space.m_end);
        CActor* fireball = CreateActor__6CLevelCFPCcPCc(level, "Fireball", lbl_802740E4);
        if (fireball) {
            vector3 forward = ForwardInWorld__6CActorCFv(self->m_player);
            vector3 right = RightwardInWorld__6CActorCFv(self->m_player);
            fireball->Velocity() = forward;
            fireball->Velocity() *= 20.0f;
            CActor* target = self->m_targeter.Target();
            vector3 aim;
            if (target) {
                aim = target->Position();
                if (target == self->m_targeter.m_best.m_actor) {
                    self->AddHistory(target);
                }
            } else {
                aim = forward;
                aim *= 10.0f;
                aim += self->m_player->Position();
            }
            self->m_leftHand = 1;
            self->m_player->m_isAiming = 1;
            self->m_aimTime = 0.5f;
            self->m_player->m_aimPoint = aim;
            vector3 position = self->m_player->Position();
            position.y += 0.3f;
            position += Scale(right, self->m_leftHand ? -0.3f : 0.3f);
            SetPosition__6CActorFRC7vector3(fireball, position);
            SpawnActor__6CLevelFP6CActorP6CActor(level, fireball, 0);
            link__t8safe_ptr1Z6CActorP6CActor(AddAssociatesIntermediate(fireball)->m_owner, target);
        }
        self->m_cooldown = 0.25f;
    }
}
