// AttemptToHandleActionButtonPress__13CPlayerObjectFv (0x80180660): what the action button does in each state of the player.
// PS2 name suggestion (high): CPlayerObject::AttemptToHandleActionButtonPress. The unit name is historical.

#include "game/player.hpp"

// The method table of CMiniGameReferee goes on after the one of CActor.
class CMiniGameReferee : public CActor {
public:
    virtual void Slot98();
    virtual void Slot99();
    virtual void PlayerTouched(CActor* player, CActor* other);  // 100. INFERRED: the name
    virtual int HandleActionButton(CPlayerObject* player);      // 101. INFERRED: the name
};

extern "C" {
void x_sincos__FfRfRf(float, float&, float&);
float x_sqrt__Ff(float);
}

struct CGame;
extern "C" {
extern CGame* _g_JinxedGame;
int FollowBehavior__13CJinxedCameraCFv(const CLevel*);
int VexxPowerIsOn__11CJinxedGameCFv(CGame*);
CActor* __rf__17safe_ptrCFv(const ActorRef*);
}

static inline void ClawAttack(CPlayerObject* self) {
    int state = VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame) ? 211 : 91;
    self->SetMode(state);
}

static inline CSwing* FreeSwing(CPlayerObject* self) {
    CSwing* free = 0;
    for (int i = 0; i < 5; i++) {
        if (!self->m_swings[i].m_isUsed) {
            free = &self->m_swings[i];
            break;
        }
    }
    return free;
}

static inline void Start(CSwing* part) { part->unknown4.x = part->unknown4.y = part->unknown4.z = 0.0f; part->m_isUsed = 1; }

static inline void AddSwing(CPlayerObject* self) {
    CSwing* swing = FreeSwing(self);
    if (swing) {
        Start(swing);
        self->m_swingTime = 0.0f;
    }
}

static inline bool IsDead(const CActor* actor) {
    CActorHealth* health = actor->m_health.Get();
    return !health || health->m_health <= 0.0f;
}

static inline bool IsSet(const ActorRef* part) { return part->m_target != 0; }

static inline bool HasLivingTarget(const CPlayerObject* self) {
    bool result = false;
    if (self->unknown1380 && IsSet(&self->m_target) && !IsDead(__rf__17safe_ptrCFv(&self->m_target)) &&
        !(FollowBehavior__13CJinxedCameraCFv(self->m_level) & 16))
        result = true;
    return result;
}

static inline float AnimationPhase(const CPlayerObject* self) {
    bool none = self->m_mode.Get() == 0;
    return !none ? self->m_mode->m_time : 0.0f;
}

static inline int AnimationId(const CPlayerObject* self) {
    bool none = self->m_mode.Get() == 0;
    return none ? 0 : self->m_mode->m_current;
}

static inline float Abs(float x) { return x < 0.0f ? -x : x; }

static inline float Square(float x) { return x * x; }

static inline void Clear(vector3& v) { v.x = v.y = v.z = 0.0f; }

static inline void Clear(CSwing* part) { Clear(part->unknown4); part->m_isUsed = 0; part->unknown4.x = 0.0f; }

static inline float DistanceSquared(const vector3& v_, const vector3& v) { return (v - v_).LengthSquared(); }

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

struct CGame;

extern "C" {

void LaunchFireBall__17CVexxFireBallModeFv(void*);
void fn_8017F78C(CPlayerObject*);
CActor* __cl__Ct8safe_ptr1Z6CActor(const ActorRef*);
float fn_800D5650(CActor*, CActor*);
}

// Returns 1 when the press started another animation.
int CPlayerObject::AttemptToHandleActionButtonPress() {
    int before = m_mode.Get() ? m_mode->m_current : 0;
    int changed = 0;
    if ((FollowBehavior__13CJinxedCameraCFv(m_level) & 16) && static_cast<CMiniGameReferee*>(static_cast<CJinxedLevel*>(m_level)->m_referee)->HandleActionButton(this)) {

        int now = m_mode.Get() ? m_mode->m_current : 0;
        return before == now;
    }
    switch (AnimationId(this)) {
        case 1: case 2: case 3: case 4: case 5:
        case 36: case 224: case 230: case 231: case 232: case 233: case 234:
            if (!PickUpNearbyCarryableActor() && !ActivateNearbyInteractiveActor() && m_powerup != 2) {
                if (VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame)) {
                    LaunchFireBall__17CVexxFireBallModeFv(m_gauntlets);
                    SetMode(210);
                } else {
                    SetMode(57);
                }
            }
            break;
        case 57:
            if (AnimationPhase(this) > m_parameters.fSlash1NoCancelTime) {
                SetMode(58);
            } else if (HasLivingTarget(this) && IsSet(&m_target)) {
                static const float rangeSquared = Square(1.75f);
                if (DistanceSquared(PositionOf(__cl__Ct8safe_ptr1Z6CActor(&m_target)), PositionOf(this)) < rangeSquared) {
                    float angle = Abs(fn_800D5650(*__cl__Ct8safe_ptr1Z6CActor(&m_target)));
                    if (angle < 1.3089969f) SetMode(220);
                }
            }
            break;
        case 58:
            if (AnimationPhase(this) > m_parameters.fSlash2NoCancelTime) {
                if (AnimationPhase(this) < m_parameters.fSlash2ToRegularSlash3Window) SetMode(59);
                else SetMode(212);
            }
            break;
        case 59:
            if (AnimationPhase(this) > m_parameters.fSlash3NoCancelTime) SetMode(57);
            break;
        case 213:
            if (AnimationPhase(this) > m_parameters.fSlash3AltNoCancelTime) SetMode(61);
            break;
        case 60:
            if (AnimationPhase(this) > m_parameters.fSlash3AltNoCancelTime) SetMode(62);
            break;
        case 8: case 9:
            SetMode(12);
            break;
        case 10: case 11:
            SetMode(13);
            break;
        case 28: case 29: case 30: case 33: case 34: case 35:
        case 48: case 70: case 83: case 84: case 100: {
            int state = 0;
            if (unknown14336 > 0.0f) break;
            if (unknown644 >= m_parameters.fMinTimeBeforeSwanDiveAllowed) {
                state = 92;
            } else if (unknown2836 && m_powerup != 2) {
                if (VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame)) {
                    LaunchFireBall__17CVexxFireBallModeFv(m_gauntlets);
                    state = 211;
                } else {
                    state = 91;
                }
            }
            if (state) SetMode(state);
            break;
        }
        case 72:
            if (AnimationPhase(this) > 0.6f) SetMode(91);
            break;
        case 85:
            if (unknown2836 && AnimationPhase(this) > 0.15f) {
                // INFERRED, approved exception (see AGENTS.md): nothing reads this value, and a port can drop it. Retail shows a second
                // read of the animation here that left no instructions, but not what it was for.
                float phase = AnimationPhase(this);
                ClawAttack(this);
            }
            break;
        case 92:
            if (unknown2836) ClawAttack(this);
            break;
        case 25:
            if (m_powerup != 2) SetMode(191);
            break;
        case 38: case 39: case 40:
            if (AnimationPhase(this) > 0.75f) fn_8017F78C(this);
            break;
        case 64:
            if (m_swingTime > 0.6f) AddSwing(this);
            break;
        case 63:
            if (m_swingTime > 0.6f) {
                CSwing* swing = FreeSwing(this);
                if (swing) {
                    Start(swing);
                    m_swingTime = 0.0f;
                    changed = 1;
                    SetMode(64);
                }
            }
            break;
        case 80:
            SetPosition(PositionOf(this) + WorldDirection(vector3(0.0f, -1.75f, 0.25f)));
            GrabPole(m_pole);
            break;
    }
    int now = m_mode.Get() ? m_mode->m_current : 0;
    if (now != before) changed = 1;
    return changed;
}
