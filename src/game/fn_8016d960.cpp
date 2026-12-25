

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A158;
extern const float lbl_8027A15C;
extern const float lbl_8027A160;
extern const float lbl_8027A164;
extern const float lbl_8027A168;
extern const float lbl_8027A16C;

float x_1oversqrt__Ff(float);
void fn_8017A108(CPlayerObject*, float);
int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);

static inline void ChangeMode(CPlayerObject* self, int code) {
    self->SetMode(code);
}

static inline void CopyNormalizedDirection(vector3* dst, CPlayerObject* parent) {
    vector3* d = dst;
    *dst = parent->m_heading;
    float inv = 0.0f;
    float x = dst->x;
    float y = d->y;
    float z = d->z;
    d = 0;
    vector3* normal = dst;
    float sq = x*x + y*y + z*z;
    float eps = lbl_8027A160;
    if (sq >= eps) {
        inv = x_1oversqrt__Ff(sq);
        dst->x *= inv;
        float ny = normal->y * inv;
        float nz = normal->z * inv;
        normal->y = ny;
        normal->z = nz;
    } else {
        float scale = lbl_8027A164;
        float sx = x * scale;
        float sy = y * scale;
        float sz = z * scale;
        float sq2 = sx*sx + sy*sy + sz*sz;
        if (sq2 >= eps) {
            inv = x_1oversqrt__Ff(sq2);
            dst->x = sx * inv;
            normal->y = sy * inv;
            normal->z = sz * inv;
        }
    }
}

}

void CPlayerObject::JumpAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);

    // Reuse these temporaries after guarded reads to preserve the branch layout.
    int tmp;
    float threshold;
    if ((self->unknown2668 & 1) != 0) {
        if (self->m_airControlLockoutTime <= lbl_8027A158) {
            self->CalculateAirborneMovement(dt, 0);
        }
    }

    if ((self->unknown2668 & 32) != 0) {
        self->CalculateDesiredChangeInYawScreenRelative();

        float turnStep = self->m_parameters.fTurnRateWhileJumping * lbl_8027A15C * dt;
        CActorMode* modeData = self->m_mode.Get();
        int initialMode = modeData ? modeData->m_current : 0;

        if (initialMode == 83) {
            int idle = 0;
            if (self->m_stickX == lbl_8027A158) idle = self->m_stickY == lbl_8027A158;
            if (!idle) {
                vector3 v;
                CopyNormalizedDirection(&v, self);
                vector3* n = &v;
                vector3* reference = &self->unknown2596;
                float dot = self->unknown2596.x * v.x + reference->y * n->y + reference->z * n->z;
                if (dot < lbl_8027A158) {
                    dot = -dot;
                    turnStep *= lbl_8027A168 - dot;
                }
            }
        }

        fn_8017A108(self, turnStep);
    }

    {
        if ((self->unknown2668 & 2) != 0) {
            if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self->unknown1328, 0) == 0) {
                if (self->m_physics == 0) {
                    self->AddPhysics();
                }
                CBasicPhysics* phys = self->m_physics;
                vector3* velocity = &phys->m_velocity;
                velocity->y *= self->m_parameters.fYVelocityScaleJumpButtReleased;
            }
        }

        CActorMode* obj324 = self->m_mode.Get();
        int code = obj324 ? obj324->m_current : 0;
        if (code != 10) {
            CBasicPhysics* phys = self->m_physics;
            const vector3* vel = phys ? &phys->m_velocity : &CActor::m_ZeroVector;
            if (vel->y < self->m_parameters.fUpwardSpeedToStartSlowingTransition) {
                if (self->m_animationMode != 172) {
                    CActorMode* mode = self->m_mode.Get();
                    int next;
                    if (mode) {
                        tmp = mode->m_current;
                        next = tmp;
                    } else {
                        next = 0;
                    }
                    if (next != 85) {
                        self->m_animationMode = 172;
                        self->PlayAnyModeAnimationFrom(172);
                    }
                }
            }
        }

        CBasicPhysics* phys2 = self->m_physics;
        const vector3* vel2 = phys2 ? &phys2->m_velocity : &CActor::m_ZeroVector;
        if (vel2->y <= lbl_8027A158) {
            self->m_cliffGrabDelay = lbl_8027A158;
            if (self->AttemptCliffGrab() == 0) {
                CActorMode* o324 = self->m_mode.Get();
                int c = o324 ? o324->m_current : 0;
                if (c == 31) goto switch32;
                if (c != 83) goto otherMode;
                ChangeMode(self, 84);
                return;
            switch32:
                ChangeMode(self, 32);
                return;
            otherMode:
                {
                    self->Fall(1);
                    CActorMode* o324_2 = self->m_mode.Get();
                    int c2 = o324_2 ? o324_2->m_current : 0;
                    if (c2 == 37) {
                        self->m_airControl = lbl_8027A158;
                        self->m_airControlLockoutTime = lbl_8027A16C;
                        self->m_touchFrame = self->m_level->m_frame;
                    }
                    return;
                }
            }
        } else {
            tmp = self->unknown2668;
            if ((tmp & 4) == 0) {
                self->m_cliffGrabDelay = lbl_8027A168;
            }
            CActorMode* o324 = self->m_mode.Get();
            float elapsed;
            if (o324) {
                threshold = o324->m_time;
                elapsed = threshold;
            } else {
                elapsed = lbl_8027A158;
            }
            threshold = lbl_8027A16C;
            if (elapsed > threshold) {
                if ((self->unknown105 & 32) != 0) {
                    self->EnterWater();
                }
            }
        }
    }
}
