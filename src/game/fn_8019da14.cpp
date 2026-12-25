// Vexx (GJXP51) - 0x8019DA14 - 0x8019DE8C (size 0x478)
//
// Built with -mps-float. Owns .rodata 0x8027D8AC-0x8027D8B4 (0.5, 0), so those
// constants must stay here. The local const puts 0.5 first in the pool.
//
// Resolves one player hitting another. Returns nonzero when the contact is fully
// handled here.

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

struct vector3 {
    float x, y, z;
};

struct CStateInfo {
    int m_state;   // 0
    char pad4[12];
    float m_speed; // 16
};

struct CHealth {
    char pad0[4];
    float m_health; // 4
};

// Reserves ten vtable slots.
#define SLOTS10(n)           \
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

struct CActor;

struct CActorBase {
    char pad0[52];
    unsigned int m_type;     // 52
    char pad38[72 - 56];
    vector3 m_position;      // 72
    char pad54[324 - 84];
    CStateInfo* m_stateInfo; // 324
    char pad148[512 - 328];
    CHealth* m_health;       // 512
    char pad204[608 - 516];

    SLOTS10(0) SLOTS10(1) SLOTS10(2) SLOTS10(3) SLOTS10(4)
    SLOTS10(5) SLOTS10(6) SLOTS10(7) SLOTS10(8) SLOTS10(9)
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void OnDamage(CActor* source, float amount, int kind, CActor* target); // +832
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void OnHit(CActor* target, CActor* source, int state); // +864
};

struct CActor : CActorBase {
    char pad264[648 - 612];
    int m_controller;        // 648
    int m_lastAttack;        // 652
    char pad290[1980 - 656];
    int m_team;              // 1980
    int m_attack;            // 1984

    bool IsType(unsigned int type) const { return (m_type & type) != 0; }
    bool IsPlayer() const { return IsType(8); }
    bool IsControlled() const { return m_controller != 0; }
    float Speed() const { return m_stateInfo ? m_stateInfo->m_speed : 0.0f; }
    int State() const { return m_stateInfo ? m_stateInfo->m_state : 0; }
    bool IsDead() const { return m_health == 0 || m_health->m_health <= 0.0f; }
};

static inline int TeamMask(int team) { return 1 << (team - 1); }

static inline CActor* PlayerCast(CActor* actor) { return actor ? (actor->IsPlayer() ? actor : 0) : 0; }

struct CCamera;

extern "C" {
extern int m_LatestPlayerAttack__33CLinkEventToApplyJinxAttackDamage;

int IsPlayerKnockedBack__Q28MiniGame16CMiniGameRefereeCFP6CActor(CActor*, CActor*);
int DetermineAttackResult__Q28MiniGame16CMiniGameRefereeCFP13CPlayerObjectP13CPlayerObject(CActor*, CActor*, CActor*);
void HandleFlinch__13CPlayerObjectFRC7vector3(CActor*, const vector3*);
CCamera* GetMiniGameAI__13CPlayerObjectCFv(CActor*);
void fn_801F0798(CCamera*, CActor*);

int NotifyOfPlayerDamage__Q28MiniGame16CMiniGameRefereeFP13CPlayerObjectfiP6CActor(CActor* self, CActor* target, float amount, int kind, CActor* source) {
    const float kEqualSpeedRange = 0.5f;
    int handled = 0;
    if ((source && source->IsPlayer() && target->IsControlled() && source->IsControlled()) || kind == 8 || kind == 1) {
        return 1;
    }
    CActor* player = PlayerCast(source);
    if (player != target && player) {
        int attack = player->m_attack;
        int same = target->m_lastAttack == attack;
        handled = handled || same || IsPlayerKnockedBack__Q28MiniGame16CMiniGameRefereeCFP6CActor(self, target);
        target->m_lastAttack = attack;
        int team = player->m_team;
        if (team == 0) {
            team = m_LatestPlayerAttack__33CLinkEventToApplyJinxAttackDamage;
        }
        if (team == 0) {
            handled = 1;
        } else {
            if (!same) {
                switch (DetermineAttackResult__Q28MiniGame16CMiniGameRefereeCFP13CPlayerObjectP13CPlayerObject(self, target, player)) {
                case 0:
                    if (Abs(player->Speed() - target->Speed()) < kEqualSpeedRange) {
                        handled = 1;
                        if (TeamMask(team) && TeamMask(target->m_team)) {
                            int state = target->State();
                            self->OnHit(target, player, player->State());
                            self->OnHit(player, target, state);
                        }
                    }
                    break;
                case 1:
                    handled = 1;
                    HandleFlinch__13CPlayerObjectFRC7vector3(player, &target->m_position);
                    break;
                case 2:
                    handled = 0;
                    break;
                }
                if (!handled) {
                    switch (player->State()) {
                    case 57:
                        HandleFlinch__13CPlayerObjectFRC7vector3(target, &player->m_position);
                        break;
                    case 58:
                        HandleFlinch__13CPlayerObjectFRC7vector3(target, &player->m_position);
                        break;
                    case 59:
                        if (TeamMask(team) && !target->IsDead()) {
                            self->OnHit(target, player, player->State());
                        }
                        break;
                    case 61:
                    case 91:
                    case 191:
                        if (TeamMask(team) && !target->IsDead()) {
                            self->OnHit(target, player, player->State());
                        }
                        break;
                    }
                }
            }
            if (!handled) {
                self->OnDamage(player, amount, kind, target);
            }
        }
    }
    if (target->IsControlled() && !handled) {
        fn_801F0798(GetMiniGameAI__13CPlayerObjectCFv(target), source);
    }
    return handled;
}
}
