// Vexx (GJXP51) - Span Area 1: fn_8016c218
// Address: 0x8016C218 - 0x8016C50C (size 0x2F4)
// Symbol: RunAdvance__13CPlayerObjectFR6CActorf (RunAdvance__13CPlayerObjectFR6CActorf)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A0B8; // 0.0f
extern const float lbl_8027A0BC; // 1.0f
extern const float lbl_8027A0C0; // 2.35619f
extern const float lbl_8027A0C4; // 3.0f
extern const float lbl_8027A0C8; // 0.0174533f
extern const float lbl_8027A0CC; // 0.001f

float x_ModAngle2__Ff(float);

static inline void applyTurn(CPlayerObject* self, float turnStep, float turnAngle) {
    float maxTurn = turnStep;
    if (turnAngle != lbl_8027A0B8) {
        radian3 rot = self->m_rotation.Angles();
        float yaw = rot.y;
        float& step = self->m_yawStep;
        float diff = x_ModAngle2__Ff(step);
        step = diff;
        if (maxTurn != lbl_8027A0B8) {
            float absDiff = (diff < lbl_8027A0B8) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < lbl_8027A0B8) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                self->m_yawStep = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                self->m_yawStep = lbl_8027A0B8;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        self->SetRotations(rot);
    }
}

// Shared caller tmp keeps the two-insn then-arm intact across cse/jump passes.
static inline float getSp(CPlayerObject* actor, float& tmp) {
    CActorMode* p = actor->m_mode.Get();
    float sp;
    if (p != 0) {
        tmp = p->m_time;
        sp = tmp;
    } else {
        sp = lbl_8027A0B8;
    }
    return sp;
}

}

void CPlayerObject::RunAdvance(CActor& owner, float dt) {
    CPlayerObject* actor = static_cast<CPlayerObject*>(&owner);
    float tmp;
    CActorMode* p324 = actor->m_mode.Get();
    float speed = (p324 != 0) ? p324->m_time : lbl_8027A0B8;

    float threshold = lbl_8027A0BC;
    do {} while (0);
    int ready = speed < threshold ? 0 : 1;
    actor->m_interests.m_isActive = ready;

    do {} while (0);
    if (actor->unknown2124 == 0) {
        actor->Fall(1);
        return;
    }

    if (actor->unknown2632 == 0) {
        actor->CalculateDesiredChangeInYawScreenRelative();
    }

    tmp = actor->m_yawStep;
    float turnAngle = tmp;
    if (turnAngle > lbl_8027A0C0) {
        if (actor->m_horizontalSpeed > lbl_8027A0C4) {
            actor->SetMode(224);
            return;
        } else {
            actor->SetMode(1);
            return;
        }
    } else {
        float turnStep = actor->m_parameters.fTurnSpeed * lbl_8027A0C8 * dt;
        applyTurn(actor, turnStep, turnAngle);

        if (actor->unknown2632 == 0) {
            actor->CalculateUnitForwardAlongGround(0, actor->m_groundForward);
        }

        float diffTurn = actor->m_yawStep;
        if (diffTurn < lbl_8027A0B8) diffTurn = -diffTurn;
        if (diffTurn < lbl_8027A0CC || getSp(actor, tmp) > lbl_8027A0BC) {
            actor->unknown2632 = 0;
        }

        float f31 = actor->ReduceVelocity(dt);
        actor->m_desiredSpeed = actor->CalculateDesiredHorizontalVelocityScale();
        actor->m_desiredSpeed *= actor->CurrentRateOfDeceleration();
        actor->AccelerateToDesiredHorizontalVelocity(dt, f31);

        if (actor->m_desiredSpeed == lbl_8027A0B8 && actor->m_horizontalSpeed > lbl_8027A0C4) {
            actor->SetMode(224);
            return;
        } else {
            int state = actor->DetermineCurrentWalkMode();
            CActorMode* p = actor->m_mode.Get();
            int targetState = (p != 0) ? p->m_current : 0;
            if (state != targetState) {
                actor->SetMode(state);
            }
            return;
        }
    }
}
