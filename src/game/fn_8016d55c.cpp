// Vexx (GJXP51) - Span Area 1: fn_8016d55c
// Address: 0x8016D55C - 0x8016D960 (size 0x404)
// Built with -mps-float: retail saves paired-single halves of f30-f31 (+16 B frame).

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A14C; // 0.0f
extern const float lbl_8027A150; // 4.0f
extern const float lbl_8027A154; // 1.0f

int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);
void AddFollowAdditionalMovement__13CJinxedCameraFRC7vector3(void*, const vector3*);
void fn_801AC6D0(void*, float);

struct Input {
    bool IsZero(CPlayerObject* self) {
        return self->m_stickX == lbl_8027A14C &&
               self->m_stickY == lbl_8027A14C;
    }
};

static inline vector3* EnsureVel(CPlayerObject* self) {
    if (self->m_physics == 0) {
        self->AddPhysics();
    }
    return &self->m_physics->m_velocity;
}

static inline void SubAssign(vector3& a, const vector3& b) {
    float bx = b.x;
    float by = b.y;
    a.x -= bx;
    a.y -= by;
    a.z -= b.z;
}

static inline void SetVec(vector3* v, float x, float y, float z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

}

void CPlayerObject::FlyAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    Input inp;
    if (!inp.IsZero(self)) {
        float yaw = self->m_stickAngle;
        radian3 angles = self->m_rotation.Angles();
        angles.y = yaw;
        self->SetRotations(angles);
    }

    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self->unknown1328, 5) != 0) {
        vector3* vel = EnsureVel(self);
        float speed = self->m_parameters.fFlyVerticalVelocity;
        float vy;
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self->unknown1328, 1) != 0) {
            vy = speed * lbl_8027A150;
        } else {
            vy = speed;
        }
        vel->y = vy;
    } else if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self->unknown1328, 6) != 0) {
        vector3* vel = EnsureVel(self);
        float speed = -self->m_parameters.fFlyVerticalVelocity;
        float vy;
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self->unknown1328, 1) != 0) {
            vy = speed * lbl_8027A150;
        } else {
            vy = speed;
        }
        vel->y = vy;
    } else {
        EnsureVel(self)->y = lbl_8027A14C;
    }

    float f1 = self->CalculateDesiredHorizontalVelocityScale();
    float f31 = f1 * self->m_parameters.fMaxHVelocityFly;
    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self->unknown1328, 1) != 0) {
        f31 *= lbl_8027A150;
    }

    EnsureVel(self)->x = lbl_8027A14C;
    EnsureVel(self)->z = lbl_8027A14C;

    vector3 tmp;
    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self->unknown1328, 0) != 0) {
        self->m_oldParts |= 2;
        self->m_rotation.EditAngles().y = lbl_8027A14C;

        float f0 = self->m_parameters.fMaxHVelocityFly;
        float f13 = self->m_stickX * f0;
        float f12 = self->m_stickY * f0;
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self->unknown1328, 1) != 0) {
            f13 *= lbl_8027A150;
            f12 *= lbl_8027A150;
        }

        CBasicPhysics* phys = self->m_physics;
        const vector3* pVel = phys ? &phys->m_velocity : &CActor::m_ZeroVector;
        SetVec(&tmp, f13, pVel->y, f12);
        *EnsureVel(self) = tmp;
    } else {
        EnsureVel(self);
        CBasicPhysics* pPhys = self->m_physics;
        vector3* vel = &pPhys->m_velocity;
        vector3 fwd = self->ForwardInWorld();
        float x = fwd.x * f31;
        float y = fwd.y * f31;
        float z = fwd.z * f31;
        vector3* pt = &tmp;
        tmp.x = x;
        tmp.y = y;
        tmp.z = z;
        pPhys->m_velocity.x += x;
        vel->y += pt->y;
        vel->z += pt->z;
    }

    tmp = self->m_position;
    SubAssign(tmp, self->m_lastPosition);
    tmp.z = lbl_8027A14C;
    tmp.x = lbl_8027A14C;

    AddFollowAdditionalMovement__13CJinxedCameraFRC7vector3(self->GetJinxedCamera(), &tmp);
    fn_801AC6D0(self->GetJinxedCamera(), lbl_8027A154);
}
