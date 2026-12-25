// Vexx (GJXP51) - fn_8019b070
// Address: 0x8019B070 - 0x8019B570 (size 0x500)
// Symbol: fn_8019B070
//
// Built with -mps-float. Owns .rodata 0x8027D538-0x8027D550 and .bss 0x8031E758-0x8031E760, so the float
// constants must stay literals and arrivalDistance must stay a function static. Member names are descriptive.

#include "game/player.hpp"

extern "C" float x_1oversqrt__Ff(float);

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
float fn_800D55A0(CActor*, const vector3&); // angle to turn to face a point
void fn_801936B4(CPlayerObject*, int);
int fn_80198354(CPlayerObject*);
void Update__Q28MiniGame17CJinxedMiniGameAIFf(CActor*, float);
void fn_802524F0(CTimerList*, const CTimer&);
CActor* __cl__Ct8safe_ptr1Z6CActor(const ActorRef*);
}

struct CPlayerMover : public CActor {
        CPlayerObject* m_player; // 616
    char pad26C[648 - 620];
    vector3 m_direction;     // 648
    char pad294[672 - 660];
    float m_speed;           // 672
    ActorRef m_goal;         // 676
    CTimerList m_timers;     // 688
    char pad2C0[744 - 704];
    float m_arrivedTime;     // 744
    float m_timeLimit;       // 748
    float m_time;            // 752
    vector3 m_lookAt;        // 756

    CPlayerObject* Player() const { return m_player; }
};

static inline float Square(float v) { return v * v; }

static inline float FlatDistanceSquared(const CActor* a, const CActor* b) {
    return Square(a->m_position.x - b->m_position.x) + Square(a->m_position.z - b->m_position.z);
}

static inline bool Normalize(vector3& v) {
    float lengthSquared = v.LengthSquared();
    bool valid = lengthSquared >= 1e-25f;
    if (valid) {
        v *= x_1oversqrt__Ff(lengthSquared);
    }
    return valid;
}

static inline void SetFlat(vector3& v, const vector3& to, const vector3& from) {
    v.Set(to.x - from.x, 0.0f, to.z - from.z);
    Normalize(v);
}

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

static inline int ModeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_current : 0; }

static inline bool IsDead(const CActor* actor) { return actor->m_health.Get() == 0 || actor->m_health->m_health <= 0.0f; }

static inline radian3& Angles(CActor* actor) {
    actor->m_oldParts |= 2;
    if (actor->m_rotation.m_isQuaternion) {
        actor->m_rotation.m_isQuaternion = 0;
        actor->m_rotation.m_angles = CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    }
    return actor->m_rotation.m_angles;
}

// Per-frame update of a script that walks the player to a goal: steers towards it, turns them to look at a
// point on arrival, and ends when the wait or the time limit is over.
extern "C" void fn_8019B070(CPlayerMover* self, float dt) {
    CPlayerObject* player = self->m_player;
    self->SetPosition(PositionOf(player));
    Update__Q28MiniGame17CJinxedMiniGameAIFf(self, dt);
    if (self->m_timeLimit >= 0.0f && (self->m_time += dt) > self->m_timeLimit) {
        Angles(player).y += fn_800D55A0(player, self->m_lookAt);
        player->SetPosition(vector3(0.0f, PositionOf(player).y, 0.0f));
        self->SetMode(0);
        self->SetMode(1);
        fn_801936B4(player, 0);
        self->End();
    } else if (self->m_arrivedTime >= 0.0f) {
        self->m_arrivedTime += dt;
        if (self->m_arrivedTime > 18.5f) {
            fn_801936B4(player, 0);
            player->SetPosition(vector3(0.0f, PositionOf(player).y, 0.0f));
            Angles(player).y += fn_800D55A0(player, self->m_lookAt);
            self->End();
        }
    } else if (!self->m_timers.HasTimers() && !IsDead(player) && ModeOf(player) != 30) {
        if (fn_80198354(player)) {
            fn_802524F0(&self->m_timers, CTimer(0, 0.25f));
        } else {
            static const float arrivalDistance = Square(0.2f);
            if (FlatDistanceSquared(self->Player(), __cl__Ct8safe_ptr1Z6CActor(&self->m_goal)) < arrivalDistance) {
                self->m_arrivedTime = 0.0f;
                self->m_speed = 0.0f;
                SetFlat(self->m_direction, self->m_lookAt, PositionOf(self->m_player));
                Angles(player).y += fn_800D55A0(player, self->m_lookAt);
                self->SetMode(0);
                self->SetMode(1);
            } else {
                SetFlat(self->m_direction, vector3(0.0f, 0.0f, 0.0f), PositionOf(self->m_player));
                self->m_speed = 0.95f;
            }
        }
    }
}
