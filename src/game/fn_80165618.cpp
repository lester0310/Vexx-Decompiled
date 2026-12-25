// Vexx (GJXP51) - 0x80165618 - 0x80165884 (size 0x26C)
//
// Melee hit test: applies one swing segment to a target and notifies both actors.
// Built with -mps-float. Owns .rodata 0x80276F8C-0x80276F94 (0, 0.5), so those
// constants must stay literals.

struct vector3 {
    float x, y, z;
};

struct Color {
    unsigned char r, g, b, a;
    Color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) { a = a_; r = r_; g = g_; b = b_; }
};

struct CActor;

struct CCollision {
    char pad0[24];
    vector3 m_position; // 24
    char pad24[52 - 36];
    CActor* m_actor;    // 52
    char pad38[100 - 56];
    int m_bone;         // 100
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
    int unused8;
    int unusedC;
    HitEvent(int id_, int damaged_) {
        id = id_;
        damaged = damaged_;
        unused8 = 0;
        unusedC = 0;
    }
};

struct DebugFlag {
    int m_on;
    int m_4;
    int m_enabled;
    bool IsOn() const { return m_enabled && m_on; }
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
    char pad0[64];
    unsigned int m_flags; // 64
    char pad44[88 - 68];
    CLevel* m_level;      // 88
    char pad5C[512 - 92];
    CHealth* m_health;    // 512
    char pad204[608 - 516];

    bool HasFlag(unsigned int f) const { return (m_flags & f) != 0; }
    float Invulnerable() const { return m_health ? m_health->m_invulnerable : 0.0f; }
    float Health() const { return m_health ? m_health->m_health : 0.0f; }

    SLOTS10(1_)
    virtual void slot11();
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

struct CMelee {
    float m_damage; // 0
    float m_radius; // 4
    char pad8[24];
    int m_id;       // 32
};

extern "C" {
extern DebugFlag lbl_8030A908;

int ClosestPartWhichIntersectsSphere__6CActorCFR7vector3RC7vector3fUi(CActor*, vector3*, void*, float, int);
void Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(CCollision*, int, int);
void BounceVictimBack__13CPlayerAttackCFR6CActorP6CActorRC7vector3(CMelee*, CActor*, CActor*, void*);

void ApplyCreatureAttack__13CPlayerAttackCFRC7vector3P6CActorR13CPlayerObject(CMelee* self, void* segment, CActor* attacker, CActor* target) {
    CLevel* level = target->m_level;
    float radius = self->m_radius == 0.0f ? 0.5f : self->m_radius;
    if (lbl_8030A908.IsOn()) {
        Color c(255, 255, 255, 255);
    }
    if (target->Invulnerable() > 0.0f) {
        return;
    }
    if (attacker && !attacker->HasFlag(2)) {
        return;
    }
    vector3 position;
    int bone = ClosestPartWhichIntersectsSphere__6CActorCFR7vector3RC7vector3fUi(target, &position, segment, radius, 64);
    if (bone < 0) {
        return;
    }
    float before = target->Health();
    CCollision* previous = level->m_collision;
    CCollision collision;
    Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(&collision, 0, 0);
    collision.m_bone = bone;
    collision.m_actor = target;
    collision.m_position = position;
    level->m_collision = &collision;

    CDamageInfo info(self->m_damage, 0);
    info.SetCollision(&collision);
    info.m_attacker = attacker;
    target->TakeDamage(&info, 1);

    bool damaged = target->Health() < before;
    HitEvent event(self->m_id, damaged);
    target->OnEvent(48, attacker, &event);
    if (attacker) {
        attacker->OnEvent(48, target, &event);
    }
    if (damaged) {
        BounceVictimBack__13CPlayerAttackCFR6CActorP6CActorRC7vector3(self, target, attacker, segment);
    }
    level->m_collision = previous;
}
}
