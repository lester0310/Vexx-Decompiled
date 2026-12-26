// Vexx (GJXP51) - BounceVictimBack__13CPlayerAttackCFR6CActorP6CActorRC7vector3
// Address: 0x80165884 - 0x80165FB0 (size 0x72C)
// Symbol: BounceVictimBack__13CPlayerAttackCFR6CActorP6CActorRC7vector3
//
// PS2 name: CPlayerAttack::BounceVictimBack (high). Built with -mps-float.
// Owns .rodata 0x80276FA8-0x80276FB0, the int-to-float bias. The other constants stay external: owning 0.5,
// 3.0 and 1e-25 too would leave 0.0 at 0x80276F94 alone in a gap, which the splitter drops as padding.
// Member names are descriptive.

#include "game/actor.hpp"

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

typedef CActor::dynamic_cast_info_type TypeInfo;

// Normalises in the ground plane.
static inline void NormalizeFlat(vector3& v) {
    v.y = lbl_80276F94;
    float lengthSquared = v.x * v.x + v.z * v.z;
    bool valid = lengthSquared >= lbl_80276FA0;
    if (valid) {
        float scale = x_1oversqrt__Ff(lengthSquared);
        v.x *= scale;
        v.z *= scale;
    }
}
// Falls back to a scaled copy when the vector is too short to normalise directly.
static inline bool Normalize(vector3& v) {
    float lengthSquared = v.LengthSquared();
    if (lengthSquared >= lbl_80276FB0) {
        lengthSquared = x_1oversqrt__Ff(lengthSquared); // same variable, now the scale
        v *= lengthSquared;
        return true;
    }
    float bigX = v.x * lbl_80276FB4;
    float bigY = v.y * lbl_80276FB4;
    float bigZ = v.z * lbl_80276FB4;
    lengthSquared = bigX * bigX + bigY * bigY + bigZ * bigZ;
    if (lengthSquared >= lbl_80276FB0) {
        lengthSquared = x_1oversqrt__Ff(lengthSquared);
        v.Set(bigX * lengthSquared, bigY * lengthSquared, bigZ * lengthSquared);
        return true;
    }
    return false;
}
static inline void Clear(vector3& v) { v.x = v.y = v.z = lbl_80276F94; }
static inline void Negate(vector3& v) {
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
}

extern "C" {
class CCreature;
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__9CCreature; // CCreature
extern const vector3 ArbitraryHorizontalUnitVector__26_unnamed_PlayerAttack_cpp_;  // default direction
const vector3& YAxis__6CLevelFv();
void HandleKnocked__13CPlayerObjectFv(CActor*);                         // HandleKnocked
float NudgeBackMultiplier__9CCreatureCFQ213CPlayerAttack16PlayerAttackType(const CCreature*, int attack);   // push factor
float NudgeUpMultiplier__9CCreatureCFQ213CPlayerAttack16PlayerAttackType(const CCreature*, int attack);   // lift factor
const float& fn_0x8022DBB4(const float&, const float&); // min
}

class CCreature : public CActor {
public:
    char unknown616[1140 - 616];
    int m_hits; // 1140
};

static inline CBasicPhysics& PhysicsOf(CActor* actor) {
    if (actor->m_physics == 0) actor->AddPhysics();
    return *actor->m_physics;
}
static inline void SetNudged(CActor* actor, bool isNudged) { actor->m_isNudged = isNudged; }
static inline bool IsPlayer(const CActor* actor) {
    bool result = true;
    if (!(actor->m_kinds & 8)) {
        result = false;
    }
    return result;
}
static inline void SetVelocity(CActor* actor, const vector3& v) { PhysicsOf(actor).m_velocity = v; }
static inline int ModeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_current : 0; }

class CPlayerAttack {
public:
    void BounceVictimBack(CActor& victim, CActor* attacker, const vector3& from) const;

    char pad0[12];
    float m_push;     // 12
    float m_lift;     // 16
    int m_direction;  // 20
    char pad18[32 - 24];
    int m_type;       // 32: PlayerAttackType
};

template <const TypeInfo* Type>
static inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const TypeInfo* type = actor->dynamic_cast_info();
    const TypeInfo* wanted = Type;
    if (wanted == type || (type != 0 && CActor::dynamic_cast_type_is_in_hierarchy(wanted, type->m_parent))) {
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
void CPlayerAttack::BounceVictimBack(CActor& victimRef, CActor* attacker, const vector3& from) const {
    CActor* victim = &victimRef;
    CCreature* creature = ActorCast<CCreature, &m_dynamic_cast_info__9CCreature>(victim);
    bool isCreature = creature != 0;
    float push;
    if (m_push == lbl_80276F94) {
        push = lbl_80276F94;
    } else {
        push = m_push;
    }
    float lift;
    if (m_lift == lbl_80276F94) {
        lift = lbl_80276F94;
    } else {
        lift = m_lift;
    }
    if (isCreature) {
        push *= NudgeBackMultiplier__9CCreatureCFQ213CPlayerAttack16PlayerAttackType(creature, m_type);
        lift *= NudgeUpMultiplier__9CCreatureCFQ213CPlayerAttack16PlayerAttackType(creature, m_type);
        if (ModeOf(creature) == 10) {
            int hits = creature->m_hits + 1;
            const float& factor = lbl_80276F98;
            const float& limit = lbl_80276F9C;
            vector3 direction = attacker->ForwardInWorld();
            NormalizeFlat(direction);
            direction *= Min(hits * factor, limit);
            SetVelocity(victim, direction);
            PhysicsOf(victim).m_velocity += YAxis__6CLevelFv() * lift;
            SetNudged(victim, true);
            return;
        }
    }
    if (push != lbl_80276F94 || lift != lbl_80276F94) {
        Clear(PhysicsOf(victim).m_velocity);
        if (push != lbl_80276F94) {
            int mode = m_direction;
            if (attacker == 0 && mode <= 3 && mode >= 0) {
                mode = 3;
            }
            vector3 direction;
            switch (mode) {
            case 0:
                direction = attacker->ForwardInWorld();
                break;
            case 1:
                direction = attacker->ForwardInWorld();
                if (!attacker->IsFacing(victim->m_position)) {
                    Negate(direction);
                }
                break;
            case 2:
                direction = victim->m_position - attacker->m_position;
                if (!Normalize(direction)) {
                    direction = ArbitraryHorizontalUnitVector__26_unnamed_PlayerAttack_cpp_;
                }
                break;
            case 3:
                direction = victim->m_position - from;
                if (!Normalize(direction)) {
                    direction = ArbitraryHorizontalUnitVector__26_unnamed_PlayerAttack_cpp_;
                }
                break;
            default:
                direction.Set(lbl_80276FB8, lbl_80276F94, lbl_80276F94);
                break;
            }
            PhysicsOf(victim).m_velocity += direction * push;
        }
        if (lift != lbl_80276F94) {
            PhysicsOf(victim).m_velocity += YAxis__6CLevelFv() * lift;
        }
        SetNudged(victim, true);
        if (IsPlayer(victim)) {
            HandleKnocked__13CPlayerObjectFv(victim);
        }
    }
}
