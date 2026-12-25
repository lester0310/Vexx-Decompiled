// Vexx (GJXP51) - 0x80166940 - 0x80166F18 (size 0x5D8)
// CVexxFireBallMode::LaunchFireBall() (name suggested by the PS2 build)
//
// Built with -mps-float. Owns .rodata 0x80276FF4-0x80277028 ("Fireball" and the
// float literals), so those constants must stay literals.

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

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
};

inline vector3 operator*(const vector3& a, float scale) { return vector3(a.x * scale, a.y * scale, a.z * scale); }

struct quaternion {
    float x, y, z, w;
};

struct bbox {
    vector3 low, high;
    void Set(const vector3& center, float radius) {
        low.x = center.x - radius;
        low.y = center.y - radius;
        low.z = center.z - radius;
        high.x = center.x + radius;
        high.y = center.y + radius;
        high.z = center.z + radius;
    }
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

    void SetAimPoint(const vector3& point) { m_aimPoint = point; }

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

// Array with room for a fixed number of items.
template <class T, int kSize> struct FixedVector {
    T* first;
    T* last;
    T* capacity;
    T items[kSize];
    FixedVector() {
        first = items;
        last = first;
        capacity = first + kSize;
    }
    T* begin() { return first; }
    T* end() { return last; }
};

typedef FixedVector<CActor*, 1000> ActorArray;

struct CCollisionSubspace {
    bbox box;          // 0
    ActorArray actors; // 24
    bbox& Box() { return box; }
};

struct CTargetData {
    CActor* m_actor;    // 0
    float m_angle;      // 4
    float m_distanceSq; // 8
    vector3 m_offset;   // 12

    void Reset() {
        m_actor = 0;
        m_distanceSq = 9999999.0f;
    }
};

struct CVexxFireBallMode;

struct CFireballTargetSearchPolicy {
    CTargetData m_recent;      // 0: best target among the recent ones
    CVexxFireBallMode* m_mode; // 24

    void Reset() { m_recent.Reset(); }
    CActor* Target() const { return m_recent.m_actor; }
};

extern "C" {
float x_atan2__Fff(float, float);
float x_MinAngleDiff__Fff(float, float);
// CFireballTargetSearchPolicy::EvaluateTarget
int EvaluateTarget__Q217CVexxFireBallMode27CFireballTargetSearchPolicyFPC6CActorRC11CTargetDataRC11CTargetData(CFireballTargetSearchPolicy*, CActor*, const CTargetData*, const CTargetData*);
}

struct CTargetSearch : public CFireballTargetSearchPolicy {
    CActor* m_player;      // 28
    float m_maxAngle;      // 32
    float m_maxDistanceSq; // 36
    CTargetData m_best;    // 40

    void Reset() {
        m_best.Reset();
        CFireballTargetSearchPolicy::Reset();
    }
    void Search(ActorArray& actors) {
        CActor** begin = actors.begin();
        CActor** end = actors.end();
        Reset();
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
                        CTargetData target;
                        target.m_actor = actor;
                        target.m_angle = angle;
                        target.m_distanceSq = distanceSq;
                        target.m_offset = offset;
                        if (EvaluateTarget__Q217CVexxFireBallMode27CFireballTargetSearchPolicyFPC6CActorRC11CTargetDataRC11CTargetData(this, m_player, &m_best, &target)) {
                            m_best = target;
                        }
                    }
                }
            }
        }
    }
    CActor* Target() const {
        if (m_best.m_actor) {
            return m_best.m_actor;
        } else {
            return m_recent.m_actor ? m_recent.m_actor : 0;
        }
    }
};

struct CGame;

struct CActorAssociates {
    char pad0[36];
    int m_owner[3]; // 36
};

extern CGame* _g_JinxedGame;

extern "C" {
extern const char lbl_802740E4[];

int VexxPowerLevel__11CJinxedGameCFv(CGame*);
void SetVexxPowerLevel__11CJinxedGameFi(CGame*, int);
void SetActors__18CCollisionSubspaceFRC6CLeveli(CCollisionSubspace*, const CLevel&, int);
CActor* CreateActor__6CLevelCFPCcPCc(CLevel*, const char*, const char*);
vector3 ForwardInWorld__6CActorCFv(const CActor*);
vector3 RightwardInWorld__6CActorCFv(const CActor*);
void x_memcpy__FPvPCvi(void*, const void*, int);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
int SpawnActor__6CLevelFP6CActorP6CActor(CLevel*, CActor*, CActor*);
CActorAssociates* AddAssociatesIntermediate(CActor*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, CActor*);
}

struct CVexxFireBallMode {
    int m_0;
    float m_cooldown;       // 4
    float m_aimTime;        // 8
    CActor* m_history[10];  // 12
    int m_historyCount;     // 52
    int m_leftHand;         // 56
    CActor* m_player;       // 60
    CTargetSearch m_search; // 64

    void AddHistory(CActor* actor) {
        if (m_historyCount > 9) {
            m_historyCount--;
            x_memcpy__FPvPCvi(m_history, m_history + 1, m_historyCount * 4);
        }
        m_history[m_historyCount] = actor;
        m_historyCount++;
    }
};

extern "C" void LaunchFireBall__17CVexxFireBallModeFv(CVexxFireBallMode* self) {
    CGame* game = _g_JinxedGame;
    CLevel* level = self->m_player->m_level;
    int power = VexxPowerLevel__11CJinxedGameCFv(game);
    if (self->m_cooldown <= 0.0f && power > 24) {
        SetVexxPowerLevel__11CJinxedGameFi(game, power - 25);
        CCollisionSubspace space;
        space.Box().Set(self->m_player->Position(), 40.0f);
        SetActors__18CCollisionSubspaceFRC6CLeveli(&space, *level, 32);
        ActorArray& actors = space.actors;
        self->m_search.Search(actors);
        CActor* fireball = CreateActor__6CLevelCFPCcPCc(level, "Fireball", lbl_802740E4);
        if (fireball) {
            const vector3& forward = ForwardInWorld__6CActorCFv(self->m_player);
            const vector3& right = RightwardInWorld__6CActorCFv(self->m_player);
            fireball->Velocity() = forward;
            fireball->Velocity() *= 20.0f;
            CActor* target;
            if (self->m_search.m_best.m_actor) {
                target = self->m_search.m_best.m_actor;
            } else if (self->m_search.m_recent.m_actor) {
                target = self->m_search.m_recent.m_actor;
            } else {
                target = 0;
            }
            vector3 aim;
            if (target) {
                aim = target->Position();
                if (target == self->m_search.m_best.m_actor) {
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
            self->m_player->SetAimPoint(aim);
            vector3 position = self->m_player->Position();
            position.y += 0.3f;
            position += right * (self->m_leftHand ? -0.3f : 0.3f);
            SetPosition__6CActorFRC7vector3(fireball, position);
            SpawnActor__6CLevelFP6CActorP6CActor(level, fireball, 0);
            link__t8safe_ptr1Z6CActorP6CActor(AddAssociatesIntermediate(fireball)->m_owner, target);
        }
        self->m_cooldown = 0.25f;
    }
}
