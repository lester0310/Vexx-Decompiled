// AttemptToHandleActionButtonPress__13CPlayerObjectFv (0x80180660): what the action button does in each state of the player.
// PS2 name suggestion (high): CPlayerObject::AttemptToHandleActionButtonPress. The unit name is historical.

#include "game/player_types.hpp"


struct CGame;

extern "C" {
extern CGame* _g_JinxedGame;

int FollowBehavior__13CJinxedCameraCFv(const CLevel*);
int VexxPowerIsOn__11CJinxedGameCFv(CGame*);
void LaunchFireBall__17CVexxFireBallModeFv(void*);
int PickUpNearbyCarryableActor__13CPlayerObjectFv(CPlayerObject*);
int ActivateNearbyInteractiveActor__13CPlayerObjectFv(CPlayerObject*);
void fn_8017F78C(CPlayerObject*);
void GrabPole__13CPlayerObjectFP6CActor(CPlayerObject*, CActor*);
CActor* __rf__17safe_ptrCFv(const safe_ptr*);
CActor* __cl__Ct8safe_ptr1Z6CActor(const safe_ptr*);
float fn_800D5650(CActor*, CActor*);
vector3 WorldDirection__6CActorCFRC7vector3(const CActor*, const vector3&);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
}

static inline float Square(float x) { return x * x; }
static inline float Abs(float x) { return x < 0.0f ? -x : x; }

static inline int AnimationId(const CPlayerObject* self) {
    bool none = self->animation == 0;
    return none ? 0 : self->animation->id;
}
static inline float AnimationPhase(const CPlayerObject* self) {
    bool none = self->animation == 0;
    return !none ? self->animation->phase : 0.0f;
}

static inline bool IsDead(const CActor* actor) {
    CHealth* health = actor->health;
    return !health || health->amount <= 0.0f;
}

static inline bool HasLivingTarget(const CPlayerObject* self) {
    bool result = false;
    if (self->field1380 && self->target.IsSet() && !IsDead(__rf__17safe_ptrCFv(&self->target)) &&
        !(FollowBehavior__13CJinxedCameraCFv(self->level) & 16))
        result = true;
    return result;
}

static inline CSwing* FreeSwing(CPlayerObject* self) {
    CSwing* free = 0;
    for (int i = 0; i < 5; i++) {
        if (!self->swings[i].used) {
            free = &self->swings[i];
            break;
        }
    }
    return free;
}

static inline void AddSwing(CPlayerObject* self) {
    CSwing* swing = FreeSwing(self);
    if (swing) {
        swing->Start();
        self->swingTime = 0.0f;
    }
}

static inline void ClawAttack(CPlayerObject* self) {
    int state = VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame) ? 211 : 91;
    self->SetState(state);
}

// Returns 1 when the press started another animation.
extern "C" int AttemptToHandleActionButtonPress__13CPlayerObjectFv(CPlayerObject* self) {
    int before = self->animation ? self->animation->id : 0;
    int changed = 0;
    if ((FollowBehavior__13CJinxedCameraCFv(self->level) & 16) && self->level->field940->HandleActionButton(self)) {

        int now = self->animation ? self->animation->id : 0;
        return before == now;
    }
    switch (AnimationId(self)) {
        case 1: case 2: case 3: case 4: case 5:
        case 36: case 224: case 230: case 231: case 232: case 233: case 234:
            if (!PickUpNearbyCarryableActor__13CPlayerObjectFv(self) && !ActivateNearbyInteractiveActor__13CPlayerObjectFv(self) && self->field2220 != 2) {
                if (VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame)) {
                    LaunchFireBall__17CVexxFireBallModeFv(self->recentAttacks);
                    self->SetState(210);
                } else {
                    self->SetState(57);
                }
            }
            break;
        case 57:
            if (AnimationPhase(self) > self->field840) {
                self->SetState(58);
            } else if (HasLivingTarget(self) && self->target.IsSet()) {
                static const float rangeSquared = Square(1.75f);
                if (__cl__Ct8safe_ptr1Z6CActor(&self->target)->Position().DistanceSquared(self->Position()) < rangeSquared) {
                    float angle = Abs(fn_800D5650(self, __cl__Ct8safe_ptr1Z6CActor(&self->target)));
                    if (angle < 1.3089969f) self->SetState(220);
                }
            }
            break;
        case 58:
            if (AnimationPhase(self) > self->field844) {
                if (AnimationPhase(self) < self->field852) self->SetState(59);
                else self->SetState(212);
            }
            break;
        case 59:
            if (AnimationPhase(self) > self->field848) self->SetState(57);
            break;
        case 213:
            if (AnimationPhase(self) > self->field856) self->SetState(61);
            break;
        case 60:
            if (AnimationPhase(self) > self->field856) self->SetState(62);
            break;
        case 8: case 9:
            self->SetState(12);
            break;
        case 10: case 11:
            self->SetState(13);
            break;
        case 28: case 29: case 30: case 33: case 34: case 35:
        case 48: case 70: case 83: case 84: case 100: {
            int state = 0;
            if (self->field14336 > 0.0f) break;
            if (self->field644 >= self->field792) {
                state = 92;
            } else if (self->hasClaws && self->field2220 != 2) {
                if (VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame)) {
                    LaunchFireBall__17CVexxFireBallModeFv(self->recentAttacks);
                    state = 211;
                } else {
                    state = 91;
                }
            }
            if (state) self->SetState(state);
            break;
        }
        case 72:
            if (AnimationPhase(self) > 0.6f) self->SetState(91);
            break;
        case 85:
            if (self->hasClaws && AnimationPhase(self) > 0.15f) {
                // INFERRED, approved exception (see AGENTS.md): nothing reads this value, and a port can drop it. Retail shows a second
                // read of the animation here that left no instructions, but not what it was for.
                float phase = AnimationPhase(self);
                ClawAttack(self);
            }
            break;
        case 92:
            if (self->hasClaws) ClawAttack(self);
            break;
        case 25:
            if (self->field2220 != 2) self->SetState(191);
            break;
        case 38: case 39: case 40:
            if (AnimationPhase(self) > 0.75f) fn_8017F78C(self);
            break;
        case 64:
            if (self->swingTime > 0.6f) AddSwing(self);
            break;
        case 63:
            if (self->swingTime > 0.6f) {
                CSwing* swing = FreeSwing(self);
                if (swing) {
                    swing->Start();
                    self->swingTime = 0.0f;
                    changed = 1;
                    self->SetState(64);
                }
            }
            break;
        case 80:
            SetPosition__6CActorFRC7vector3(self, self->Position() + WorldDirection__6CActorCFRC7vector3(self, vector3(0.0f, -1.75f, 0.25f)));
            GrabPole__13CPlayerObjectFP6CActor(self, self->field2704);
            break;
    }
    int now = self->animation ? self->animation->id : 0;
    if (now != before) changed = 1;
    return changed;
}
