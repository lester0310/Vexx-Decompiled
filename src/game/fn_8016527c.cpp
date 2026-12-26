// Vexx (GJXP51) - 0x8016527C - 0x80165618 (size 0x39C)
//
// Applies one melee attack to a victim: damage, hit events, death handling and
// the hit effects. Sibling of ApplyCreatureAttack__13CPlayerAttackCFRC7vector3P6CActorR13CPlayerObject.
// Built with -mps-float. Owns .rodata 0x80276F88-0x80276F8C (0.0), so that
// constant must stay a literal.

#include "game/player.hpp"

extern "C" void Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(CCollision*, int, int);

struct CDamageInfo {
    char pad0[8];
    CActor* m_attacker;      // 8
    int m_0C;
    CCollision* m_collision; // 16
    int m_14;
    CDamageInfo(float damage, int type);
    void SetCollision(CCollision* c) { m_collision = c; }
};

struct HitEvent {
    int id;
    int damaged;
    int creature;
    int unusedC;
    HitEvent(int id_, int damaged_, int creature_) {
        id = id_;
        damaged = damaged_;
        creature = creature_;
        unusedC = 0;
    }
};

struct CCreature : public CActor {
    char pad264[1292 - 616];
    int m_lastAttack; // 1292
};

struct CRecentPlayerAttacks {
    int m_0;
};

struct CActorInstanceValues;
struct CJinxedGame {
    char pad0[160];
    CActorInstanceValues* m_values; // 160
};
extern CJinxedGame* _g_JinxedGame;

extern "C" {
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__9CCreature;

int HasRecentVictim__20CRecentPlayerAttacksP6CActor(CRecentPlayerAttacks*, CActor*);
void AddRecentVictim__20CRecentPlayerAttacksP6CActor(CRecentPlayerAttacks*, CActor*);
void Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(CCollision*, int, int);
CActor* Next__6CActorCFv(const CActor*);
void SetValue__20CActorInstanceValuesFUiRC6CLevelUc(CActorInstanceValues*, CActor*, CLevel*, int);
void CActorInstanceValues_SetValue(CActorInstanceValues*, CActor*, int);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const ActorRef*);
}

static inline void* Link(const ActorRef* part) { return part->m_target; }

static inline void SetHit(CCollision* part, CActor* actor, const vector3& position, int bone) {
    part->m_target = actor;
    part->m_targetPart = bone;
    part->m_contact.m_touchPoint = position;
}

static inline float HealthOf(const CActor* actor) { return actor->m_health.Get() ? actor->m_health->m_health : 0.0f; }

static inline bool IsDead(const CActor* actor) { return !actor->m_health.Get() || actor->m_health->m_health <= 0.0f; }

template <const CActor::dynamic_cast_info_type* Type>
static inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const CActor::dynamic_cast_info_type* info = actor->dynamic_cast_info();
    const CActor::dynamic_cast_info_type* type = Type;
    if (type == info ||
        (info != 0 &&
         CActor::dynamic_cast_type_is_in_hierarchy(type, info->m_parent))) {
        result = true;
    }
    return result;
}

void CPlayerAttack::ApplyPlayerAttack(CActor& victim, const vector3& position, int bone, CPlayerObject& player) const {
    CCreature* creature = &victim && IsKindOf<&m_dynamic_cast_info__9CCreature>(&victim) ? (CCreature*)&victim : 0;
    CRecentPlayerAttacks* recent = reinterpret_cast<CRecentPlayerAttacks*>(player.m_recentAttacks);
    bool isNew = !HasRecentVictim__20CRecentPlayerAttacksP6CActor(recent, &victim)
        && (!creature || creature->m_lastAttack != player.unknown1984);
    float before = HealthOf(&victim);
    if (!isNew) {
        return;
    }
    AddRecentVictim__20CRecentPlayerAttacksP6CActor(recent, &victim);
    CLevel* level = player.m_level;
    bool isCreature = creature != 0;
    const CCollision* previous = level->m_collision;
    CCollision collision;
    Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(&collision, 0, 0);
    SetHit(&collision, &victim, position, bone);
    level->m_collision = &collision;

    CDamageInfo info(m_damage, 0);
    info.SetCollision(&collision);
    info.m_attacker = &player;
    victim.HandleDamage(info, 1);

    float after = HealthOf(&victim);
    bool damaged = false;
    if (after < before || (isCreature && IsDead(&victim))) {
        damaged = true;
    }
    if (!isCreature && HealthOf(&victim) > 0.0f) {
        damaged = true;
    }
    HitEvent event(m_type, damaged, isCreature);
    player.HandleCause(47, &victim, &event);
    victim.HandleCause(47, &player, &event);
    if (isCreature) {
        if (IsDead(creature)) {
            if (creature->m_id == 0) {
                SetValue__20CActorInstanceValuesFUiRC6CLevelUc(_g_JinxedGame->m_values, Next__6CActorCFv(creature), level, 1);
            } else {
                CActorInstanceValues_SetValue(_g_JinxedGame->m_values, creature, 1);
            }
        }
        if (isCreature && isNew) {
            if (!Link(&player.m_target) || creature == player.m_target.Get()) {
                BounceVictimBack(*creature, &player, position);
            }
            if (!damaged) {
                BouncePlayerBack(player, position);
            }
        }
    }
    level->m_collision = previous;
}
