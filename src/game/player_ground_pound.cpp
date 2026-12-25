// AttemptToHandleJumpButtonPress__13CPlayerObjectFv (0x80180F88): what the jump button does in each state of the player.
// PS2 name suggestion (high): CPlayerObject::AttemptToHandleJumpButtonPress.

#include "game/player.hpp"

extern "C" {
void x_sincos__FfRfRf(float, float&, float&);
float x_sqrt__Ff(float);
}

static inline radian3& Angles(CPlayerObject* self) {
    self->m_oldParts |= 2;
    if (self->m_rotation.m_isQuaternion) {
        self->m_rotation.m_isQuaternion = 0;
        self->m_rotation.m_angles = CSchizoRotation::BuildAngles(self->m_rotation.m_quaternion);
    }
    return self->m_rotation.m_angles;
}

static inline void Face(CPlayerObject* self, const vector3& direction) { Angles(self).y = self->WallJumpFacing(direction); }

static inline bool IsCarrying(const CPlayerObject* self) { return self->m_carried != 0; }

static inline void Jump(CPlayerObject* self) {
    if (IsCarrying(self)) self->SetMode(10);
    else if (self->unknown14404) self->SetMode(31);
    else if (self->m_timeSinceLanding < self->m_parameters.fDoubleJumpTimeThresholdTime && self->m_powerup != 2) self->SetMode(29);
    else self->SetMode(28);
}

static inline const vector3& Velocity(const CPlayerObject* self) { return self->m_physics ? self->m_physics->m_velocity : CActor::m_ZeroVector; }

static inline int AnimationId(const CPlayerObject* self) {
    bool none = self->m_mode.Get() == 0;
    return none ? 0 : self->m_mode->m_current;
}

static inline float AnimationPhase(const CPlayerObject* self) { return self->m_mode.Get() ? self->m_mode->m_time : 0.0f; }

static inline void Clear(vector3& v) { v.x = v.y = v.z = 0.0f; }

static inline void Clear(CSwing* part) { Clear(part->unknown4); part->m_isUsed = 0; part->unknown4.x = 0.0f; }

extern "C" {

int FollowBehavior__13CJinxedCameraCFv(const CLevel*);
void fn_8017A3E4(CPlayerObject*);
void fn_8017A524(CPlayerObject*);
void fn_8017F78C(CPlayerObject*);
int fn_8017F34C(CPlayerObject*);
}

// Returns 1 when the press started another animation.
int CPlayerObject::AttemptToHandleJumpButtonPress() {
    int before = AnimationId(this);
    int changed = 0;
    switch (AnimationId(this)) {
        case 1: case 2: case 3: case 4: case 5: case 6:
        case 36: case 224: case 230: case 231: case 232: case 233: case 234:
            Jump(this);
            break;
        case 25: case 89: case 90:
            fn_8017A3E4(this);
            break;
        case 102: case 112: case 114:
            if (!(FollowBehavior__13CJinxedCameraCFv(m_level) & 16) || AnimationPhase(this) > 0.45f) SetMode(98);
            break;
        case 103:
            if (!(FollowBehavior__13CJinxedCameraCFv(m_level) & 16)) SetMode(98);
            break;
        case 104:
            if (!(FollowBehavior__13CJinxedCameraCFv(m_level) & 16) || AnimationPhase(this) < 0.45f) SetMode(98);
            break;
        case 236: case 237:
            SetMode(85);
            break;
        case 220: case 223:
            SetMode(28);
            break;
        case 61: case 191:
            if (unknown2136.y < m_parameters.fMaxYVelToCancelUppercut && AnimationPhase(this) > 0.5f) SetMode(98);
            break;
        case 70:
            SetMode(98);
            break;
        case 92:
            SetMode(98);
            break;
        case 30:
            fn_8017A524(this);
            break;
        case 38: case 39: case 40:
            if (m_stickY > 0.3f) fn_8017F78C(this);
            else if (fn_8017F34C(this)) SetMode(41);
            break;
        case 63: case 64: {
            float height;
            unknown3144 = 1;
            if (ApproximateNearbyWaterSurface(height, 2.0f)) {
                vector3 position = m_position;
                position.y = height;
                SetPosition(position);
            }
            Jump(this);
            break;
        }
        case 73: case 77: case 78:
            SetMode(79);
            break;
        case 76: case 80:
            SetMode(81);
            break;
        case 86: {
            Jump(this);
            vector3 velocity = Velocity(this);
            velocity.y = 0.0f;
            unknown2808 = velocity.Length();
            break;
        }
        case 8: case 9:
            SetMode(10);
            break;
        case 82:
            Face(this, unknown2596);
            SetMode(83);
            break;
    }
    int now = m_mode.Get() ? m_mode->m_current : 0;
    if (now != before) changed = 1;
    return changed;
}
