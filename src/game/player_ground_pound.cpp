// AttemptToHandleJumpButtonPress__13CPlayerObjectFv (0x80180F88): what the jump button does in each state of the player.
// PS2 name suggestion (high): CPlayerObject::AttemptToHandleJumpButtonPress.

#include "game/player_types.hpp"

extern "C" {
extern const vector3 m_ZeroVector__6CActor;

int FollowBehavior__13CJinxedCameraCFv(const CLevel*);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void fn_8017A3E4(CPlayerObject*);
void fn_8017A524(CPlayerObject*);
void fn_8017F78C(CPlayerObject*);
int fn_8017F34C(CPlayerObject*);
int ApproximateNearbyWaterSurface__13CPlayerObjectCFRfRCf(CPlayerObject*, float& height, const float& range);
float WallJumpFacing__13CPlayerObjectCF7vector3(CPlayerObject*, vector3 direction);
}

static inline bool IsCarrying(const CPlayerObject* self) { return self->carried != 0; }
static inline float AnimationPhase(const CPlayerObject* self) { return self->animation ? self->animation->phase : 0.0f; }
static inline int AnimationId(const CPlayerObject* self) {
    bool none = self->animation == 0;
    return none ? 0 : self->animation->id;
}
static inline const vector3& Velocity(const CPlayerObject* self) { return self->physics ? self->physics->velocity : m_ZeroVector__6CActor; }

static inline void Jump(CPlayerObject* self) {
    if (IsCarrying(self)) self->SetState(10);
    else if (self->field14404) self->SetState(31);
    else if (self->field2116 < self->lateJumpTime && self->field2220 != 2) self->SetState(29);
    else self->SetState(28);
}

static inline vector3& Angles(CPlayerObject* self) {
    self->dirty |= 2;
    if (self->isQuaternion) {
        self->isQuaternion = 0;
        self->angles = BuildAngles__15CSchizoRotationFRC10quaternion(self->rotation);
    }
    return self->angles;
}

static inline void Face(CPlayerObject* self, const vector3& direction) { Angles(self).y = WallJumpFacing__13CPlayerObjectCF7vector3(self, direction); }

// Returns 1 when the press started another animation.
extern "C" int AttemptToHandleJumpButtonPress__13CPlayerObjectFv(CPlayerObject* self) {
    int before = AnimationId(self);
    int changed = 0;
    switch (AnimationId(self)) {
        case 1: case 2: case 3: case 4: case 5: case 6:
        case 36: case 224: case 230: case 231: case 232: case 233: case 234:
            Jump(self);
            break;
        case 25: case 89: case 90:
            fn_8017A3E4(self);
            break;
        case 102: case 112: case 114:
            if (!(FollowBehavior__13CJinxedCameraCFv(self->level) & 16) || AnimationPhase(self) > 0.45f) self->SetState(98);
            break;
        case 103:
            if (!(FollowBehavior__13CJinxedCameraCFv(self->level) & 16)) self->SetState(98);
            break;
        case 104:
            if (!(FollowBehavior__13CJinxedCameraCFv(self->level) & 16) || AnimationPhase(self) < 0.45f) self->SetState(98);
            break;
        case 236: case 237:
            self->SetState(85);
            break;
        case 220: case 223:
            self->SetState(28);
            break;
        case 61: case 191:
            if (self->field2136.y < self->field868 && AnimationPhase(self) > 0.5f) self->SetState(98);
            break;
        case 70:
            self->SetState(98);
            break;
        case 92:
            self->SetState(98);
            break;
        case 30:
            fn_8017A524(self);
            break;
        case 38: case 39: case 40:
            if (self->field1448 > 0.3f) fn_8017F78C(self);
            else if (fn_8017F34C(self)) self->SetState(41);
            break;
        case 63: case 64: {
            float height;
            self->field3144 = 1;
            if (ApproximateNearbyWaterSurface__13CPlayerObjectCFRfRCf(self, height, 2.0f)) {
                vector3 position = self->position;
                position.y = height;
                SetPosition__6CActorFRC7vector3(self, position);
            }
            Jump(self);
            break;
        }
        case 73: case 77: case 78:
            self->SetState(79);
            break;
        case 76: case 80:
            self->SetState(81);
            break;
        case 86: {
            Jump(self);
            vector3 velocity = Velocity(self);
            velocity.y = 0.0f;
            self->jumpSpeed = velocity.Length();
            break;
        }
        case 8: case 9:
            self->SetState(10);
            break;
        case 82:
            Face(self, self->field2596);
            self->SetState(83);
            break;
    }
    int now = self->animation ? self->animation->id : 0;
    if (now != before) changed = 1;
    return changed;
}
