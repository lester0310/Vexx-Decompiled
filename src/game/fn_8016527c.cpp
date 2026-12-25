// Vexx (GJXP51) - 0x8016527C - 0x80165618 (size 0x39C)
//
// Applies one melee attack to a victim: damage, hit events, death handling and
// the hit effects. Sibling of ApplyCreatureAttack__13CPlayerAttackCFRC7vector3P6CActorR13CPlayerObject.
// Built with -mps-float. Owns .rodata 0x80276F88-0x80276F8C (0.0), so that
// constant must stay a literal.

struct vector3 {
    float x, y, z;
};

struct CActor;

struct CCollision;
extern "C" void Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(CCollision*, int, int);

struct CCollision {
    char pad0[24];
    vector3 m_position; // 24
    char pad24[52 - 36];
    CActor* m_actor;    // 52
    char pad38[100 - 56];
    int m_bone;         // 100
    CCollision() { Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(this, 0, 0); }
    void SetHit(CActor* actor, const vector3& position, int bone) {
        m_actor = actor;
        m_bone = bone;
        m_position = position;
    }
};

struct CLevel {
    char pad0[436];
    CCollision* m_collision; // 436
};

struct CHealth {
    char pad0[4];
    float m_health;       // 4
    char pad8[24 - 8];
    float m_invulnerable; // 24
};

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

struct TypeInfo {
    const TypeInfo* m_base; // 0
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

struct CActor {
    char pad0[88];
    CLevel* m_level;    // 88
    char pad5C[468 - 92];
    int m_spawner;      // 468
    char pad1D8[512 - 472];
    CHealth* m_health;  // 512
    char pad204[608 - 516];

    float Health() const { return m_health ? m_health->m_health : 0.0f; }
    bool IsDead() const { return !m_health || m_health->m_health <= 0.0f; }
    virtual const TypeInfo* GetType() const; // +8
    SLOTS10(2_)
    virtual void slot12();
    virtual void OnEvent(int code, CActor* other, HitEvent* e); // +104
    SLOTS10(14_)
    SLOTS10(24_)
    SLOTS10(34_)
    SLOTS10(44_)
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void TakeDamage(CDamageInfo* info, int a); // +472
};

struct CCreature : CActor {
    char pad264[1292 - 612];
    int m_lastAttack; // 1292
};

struct CRecentPlayerAttacks {
    int m_0;
};

struct SafeActorPtr {
    int m_0;
    int m_4;
    void* m_link; // 8
    void* Link() const { return m_link; }
    CActor* Get() const;
};

struct CPlayerObject : CActor {
    char pad264[1400 - 612];
    SafeActorPtr m_target;         // 1400
    char pad584[1984 - 1412];
    int m_attackNumber;            // 1984
    int m_7C4;
    CRecentPlayerAttacks m_recent; // 1992
};

struct CActorInstanceValues;
struct CJinxedGame {
    char pad0[160];
    CActorInstanceValues* m_values; // 160
};
extern CJinxedGame* _g_JinxedGame;

struct CPlayerAttack {
    float m_damage; // 0
    char pad4[28];
    int m_id;       // 32
};

extern "C" {
extern const TypeInfo lbl_802A7D00;

int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const TypeInfo*, const TypeInfo*);
int HasRecentVictim__20CRecentPlayerAttacksP6CActor(CRecentPlayerAttacks*, CActor*);
void AddRecentVictim__20CRecentPlayerAttacksP6CActor(CRecentPlayerAttacks*, CActor*);
void Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(CCollision*, int, int);
CActor* Next__6CActorCFv(const CActor*);
void SetValue__20CActorInstanceValuesFUiRC6CLevelUc(CActorInstanceValues*, CActor*, CLevel*, int);
void CActorInstanceValues_SetValue(CActorInstanceValues*, CActor*, int);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const SafeActorPtr*);
void BounceVictimBack__13CPlayerAttackCFR6CActorP6CActorRC7vector3(CPlayerAttack*, CActor*, CActor*, const vector3*);
void BouncePlayerBack__13CPlayerAttackCFR13CPlayerObjectRC7vector3(CPlayerAttack*, CPlayerObject*, const vector3*);
}

template <const TypeInfo* Type>
static inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const TypeInfo* info = actor->GetType();
    const TypeInfo* type = Type;
    if (type == info ||
        (info != 0 &&
         dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
             type, info->m_base) != 0)) {
        result = true;
    }
    return result;
}
inline CActor* SafeActorPtr::Get() const { return __opP6CActor__Ct8safe_ptr1Z6CActor(this); }

extern "C" void ApplyPlayerAttack__13CPlayerAttackCFR6CActorRC7vector3iR13CPlayerObject(CPlayerAttack* self, CActor* victim, const vector3* position, int bone, CPlayerObject* player) {
    CCreature* creature = victim && IsKindOf<&lbl_802A7D00>(victim) ? (CCreature*)victim : 0;
    CRecentPlayerAttacks* recent = &player->m_recent;
    bool isNew = !HasRecentVictim__20CRecentPlayerAttacksP6CActor(recent, victim)
        && (!creature || creature->m_lastAttack != player->m_attackNumber);
    float before = victim->Health();
    if (!isNew) {
        return;
    }
    AddRecentVictim__20CRecentPlayerAttacksP6CActor(recent, victim);
    CLevel* level = player->m_level;
    bool isCreature = creature != 0;
    CCollision* previous = level->m_collision;
    CCollision collision;
    collision.SetHit(victim, *position, bone);
    level->m_collision = &collision;

    CDamageInfo info(self->m_damage, 0);
    info.SetCollision(&collision);
    info.m_attacker = player;
    victim->TakeDamage(&info, 1);

    float after = victim->Health();
    bool damaged = false;
    if (after < before || (isCreature && victim->IsDead())) {
        damaged = true;
    }
    if (!isCreature && victim->Health() > 0.0f) {
        damaged = true;
    }
    HitEvent event(self->m_id, damaged, isCreature);
    player->OnEvent(47, victim, &event);
    victim->OnEvent(47, player, &event);
    if (isCreature) {
        if (creature->IsDead()) {
            if (creature->m_spawner == 0) {
                SetValue__20CActorInstanceValuesFUiRC6CLevelUc(_g_JinxedGame->m_values, Next__6CActorCFv(creature), level, 1);
            } else {
                CActorInstanceValues_SetValue(_g_JinxedGame->m_values, creature, 1);
            }
        }
        if (isCreature && isNew) {
            if (!player->m_target.Link() || creature == player->m_target.Get()) {
                BounceVictimBack__13CPlayerAttackCFR6CActorP6CActorRC7vector3(self, creature, player, position);
            }
            if (!damaged) {
                BouncePlayerBack__13CPlayerAttackCFR13CPlayerObjectRC7vector3(self, player, position);
            }
        }
    }
    level->m_collision = previous;
}
