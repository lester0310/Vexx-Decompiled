// Vexx (GJXP51) - BounceVictimBack__13CPlayerAttackCFR6CActorP6CActorRC7vector3
// Address: 0x80165884 - 0x80165FB0 (size 0x72C)
// Symbol: BounceVictimBack__13CPlayerAttackCFR6CActorP6CActorRC7vector3
//
// PS2 name: CPlayerAttack::BounceVictimBack (high). Built with -mps-float.
// Owns .rodata 0x80276FA8-0x80276FB0, the int-to-float bias. The other constants stay external: owning 0.5,
// 3.0 and 1e-25 too would leave 0.0 at 0x80276F94 alone in a gap, which the splitter drops as padding.
// Member names are descriptive.

struct CActor;
struct CCreature;

extern "C" {
extern const float lbl_80276F94; // 0.0
extern const float lbl_80276F98; // 0.5
extern const float lbl_80276F9C; // 3.0
extern const float lbl_80276FA0; // 1e-25
extern const float lbl_80276FB0; // 1e-07
extern const float lbl_80276FB4; // 1e+06
extern const float lbl_80276FB8; // 1.0
float x_1oversqrt__Ff(float);
}

struct TypeInfo {
    const TypeInfo* m_base; // 0
};

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3 operator-(const vector3& v) const { return vector3(x - v.x, y - v.y, z - v.z); }
    float LengthSquared() const { return x * x + y * y + z * z; }
    vector3 operator*(float s) const { return vector3(x * s, y * s, z * s); }
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    void Negate() {
        x = -x;
        y = -y;
        z = -z;
    }
    // Normalises in the ground plane; y must be zero.
    void NormalizeFlat() {
        y = lbl_80276F94;
        float lengthSquared = x * x + z * z;
        bool valid = lengthSquared >= lbl_80276FA0;
        if (valid) {
            float scale = x_1oversqrt__Ff(lengthSquared);
            x *= scale;
            z *= scale;
        }
    }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    void Clear() { x = y = z = lbl_80276F94; }
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    // Falls back to a scaled copy when the vector is too short to normalise directly.
    bool Normalize() {
        float lengthSquared = LengthSquared();
        if (lengthSquared >= lbl_80276FB0) {
            lengthSquared = x_1oversqrt__Ff(lengthSquared); // same variable, now the scale
            *this *= lengthSquared;
            return true;
        }
        float bigX = x * lbl_80276FB4;
        float bigY = y * lbl_80276FB4;
        float bigZ = z * lbl_80276FB4;
        lengthSquared = bigX * bigX + bigY * bigY + bigZ * bigZ;
        if (lengthSquared >= lbl_80276FB0) {
            lengthSquared = x_1oversqrt__Ff(lengthSquared);
            Set(bigX * lengthSquared, bigY * lengthSquared, bigZ * lengthSquared);
            return true;
        }
        return false;
    }
};

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

struct CState {
    int m_id; // 0
};

extern "C" {
extern const TypeInfo lbl_802A7D00; // CCreature
extern const vector3 lbl_8031D0CC;  // default direction
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const TypeInfo*, const TypeInfo*);
void AddPhysics__6CActorFv(CActor*);
const vector3& YAxis__6CLevelFv();
vector3 ForwardInWorld__6CActorCFv(const CActor*);
int IsFacing__6CActorCFRC7vector3(const CActor*, const vector3&);    // IsFacing
void HandleKnocked__13CPlayerObjectFv(CActor*);                         // HandleKnocked
float NudgeBackMultiplier__9CCreatureCFQ213CPlayerAttack16PlayerAttackType(const CCreature*, int attack);   // push factor
float NudgeUpMultiplier__9CCreatureCFQ213CPlayerAttack16PlayerAttackType(const CCreature*, int attack);   // lift factor
const float& fn_0x8022DBB4(const float&, const float&); // min
}

struct CActor {
    char pad0[52];
    int m_flags;         // 52
    char pad38[72 - 56];
    vector3 m_position;  // 72
    char pad54[110 - 84];
    char m_110;          // 110
    char pad6F[276 - 111];
    CPhysics* m_physics; // 276
    char pad118[324 - 280];
    CState* m_state;     // 324
    char pad148[608 - 328];

    virtual const TypeInfo* GetType() const; // +8

    CPhysics& Physics() {
        if (m_physics == 0) {
            AddPhysics__6CActorFv(this);
        }
        return *m_physics;
    }
    void SetVelocity(const vector3& v) { Physics().m_velocity = v; }
    void SetFlag(bool on) { m_110 = on; }
    int State() const { return m_state ? m_state->m_id : 0; }
    bool IsPlayer() const {
        bool result = true;
        if (!(m_flags & 8)) {
            result = false;
        }
        return result;
    }
};

struct CCreature : CActor {
    char pad264[1140 - 612];
    int m_hits; // 1140
};

struct CPlayerAttack {
    char pad0[12];
    float m_push;     // 12
    float m_lift;     // 16
    int m_direction;  // 20
    char pad18[32 - 24];
    int m_attack;     // 32
};

template <const TypeInfo* Type>
static inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const TypeInfo* type = actor->GetType();
    const TypeInfo* wanted = Type;
    if (wanted == type || (type != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(wanted, type->m_base))) {
        result = true;
    }
    return result;
}

template <class T, const TypeInfo* Type>
static inline T* ActorCast(CActor* actor) {
    return actor && IsKindOf<Type>(actor) ? (T*)actor : 0;
}

static inline float Min(float a, float b) { return fn_0x8022DBB4(a, b); }

// Throws the victim of an attack back and up. Directions: 0 where the attacker faces, 1 the same but always
// away from the attacker, 2 from the attacker to the victim, 3 from the given point to the victim.
extern "C" void BounceVictimBack__13CPlayerAttackCFR6CActorP6CActorRC7vector3(const CPlayerAttack* self, CActor* victim, const CActor* attacker, const vector3& from) {
    CCreature* creature = ActorCast<CCreature, &lbl_802A7D00>(victim);
    bool isCreature = creature != 0;
    float push;
    if (self->m_push == lbl_80276F94) {
        push = lbl_80276F94;
    } else {
        push = self->m_push;
    }
    float lift;
    if (self->m_lift == lbl_80276F94) {
        lift = lbl_80276F94;
    } else {
        lift = self->m_lift;
    }
    if (isCreature) {
        push *= NudgeBackMultiplier__9CCreatureCFQ213CPlayerAttack16PlayerAttackType(creature, self->m_attack);
        lift *= NudgeUpMultiplier__9CCreatureCFQ213CPlayerAttack16PlayerAttackType(creature, self->m_attack);
        if (creature->State() == 10) {
            int hits = creature->m_hits + 1;
            const float& factor = lbl_80276F98;
            const float& limit = lbl_80276F9C;
            vector3 direction = ForwardInWorld__6CActorCFv(attacker);
            direction.NormalizeFlat();
            direction *= Min(hits * factor, limit);
            victim->SetVelocity(direction);
            victim->Physics().m_velocity += YAxis__6CLevelFv() * lift;
            victim->SetFlag(true);
            return;
        }
    }
    if (push != lbl_80276F94 || lift != lbl_80276F94) {
        victim->Physics().m_velocity.Clear();
        if (push != lbl_80276F94) {
            int mode = self->m_direction;
            if (attacker == 0 && mode <= 3 && mode >= 0) {
                mode = 3;
            }
            vector3 direction;
            switch (mode) {
            case 0:
                direction = ForwardInWorld__6CActorCFv(attacker);
                break;
            case 1:
                direction = ForwardInWorld__6CActorCFv(attacker);
                if (!IsFacing__6CActorCFRC7vector3(attacker, victim->m_position)) {
                    direction.Negate();
                }
                break;
            case 2:
                direction = victim->m_position - attacker->m_position;
                if (!direction.Normalize()) {
                    direction = lbl_8031D0CC;
                }
                break;
            case 3:
                direction = victim->m_position - from;
                if (!direction.Normalize()) {
                    direction = lbl_8031D0CC;
                }
                break;
            default:
                direction.Set(lbl_80276FB8, lbl_80276F94, lbl_80276F94);
                break;
            }
            victim->Physics().m_velocity += direction * push;
        }
        if (lift != lbl_80276F94) {
            victim->Physics().m_velocity += YAxis__6CLevelFv() * lift;
        }
        victim->SetFlag(true);
        if (victim->IsPlayer()) {
            HandleKnocked__13CPlayerObjectFv(victim);
        }
    }
}
