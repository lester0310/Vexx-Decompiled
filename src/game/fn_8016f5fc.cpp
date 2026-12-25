// Vexx (GJXP51) - Span Area 1: fn_8016f5fc
// Address: 0x8016F5FC - 0x8016F868 (size 0x26C)
// Symbol: WaterSurfaceSwimAdvance__13CPlayerObjectFR6CActorf

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A204; // 0.0174533f
extern const float lbl_8027A208; // 0.0f

float x_ModAngle2__Ff(float);
int fn_80196C74(CPlayerObject*);

static inline void applyTurn(CPlayerObject* self, float turnStep) {
    float maxTurn = turnStep;
    if (self->m_yawStep != lbl_8027A208) {
        radian3 rot = self->m_rotation.Angles();
        float yaw = rot.y;
        float& step = self->m_yawStep;
        float diff = x_ModAngle2__Ff(step);
        step = diff;
        if (maxTurn != lbl_8027A208) {
            float absDiff = (diff < lbl_8027A208) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < lbl_8027A208) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                self->m_yawStep = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                self->m_yawStep = lbl_8027A208;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        self->SetRotations(rot);
    }
}

}

void CPlayerObject::WaterSurfaceSwimAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->CalculateDesiredChangeInYawScreenRelative();

    float turnStep = self->m_parameters.fSurfaceTurnSpeed * lbl_8027A204 * dt;
    applyTurn(self, turnStep);
    self->UpdateSwimStrokes(dt);

    float zero = lbl_8027A208;
    if (self->m_swimForce != zero) {
        CBasicPhysics* phys = self->m_physics;
        vector3 delta;
        vector3 fwd = self->ForwardInWorld();
        float speed = self->m_swimForce;
        vector3* accel = &phys->m_force;
        vector3* d = &delta;
        delta.x = fwd.x * speed;
        delta.y = fwd.y * speed;
        delta.z = fwd.z * speed;
        accel->x += delta.x;
        accel->y += d->y;
        accel->z += d->z;
    }

    if (self->m_swimForce == zero) {
        typedef void (*Virt)(void*, int);
        self->SetMode(63);
    }

    if (self->GoFromSwimmingToStanding() != 0) {
        return;
    }

    if (fn_80196C74(self) == 0) {
        int state = (self->m_powerup == 3) ? 219 : 65;
        typedef void (*Virt)(void*, int);
        self->SetMode(state);
    } else {
        self->EnsureMinimumDistanceBelowWaterSurface();
        if (self->PointIsInFluidRegion(self->m_position) == 0) {
            typedef void (*Virt)(void*, int);
            self->SetMode(1);
        }
        self->AdvanceSwimBob(dt);
    }
}
