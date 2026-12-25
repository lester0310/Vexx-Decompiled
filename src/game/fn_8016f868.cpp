

#include "game/player.hpp"

extern "C" {
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
extern const float lbl_8026D6B8;
extern const float lbl_8027A20C;
extern const float lbl_8027A210;
extern const float lbl_8027A214;
extern const float lbl_8027A218;
extern const float lbl_8027A21C;
extern const float lbl_8027A220;
extern const float lbl_8027A224;
extern const float lbl_8027A228;
extern const float lbl_8027A22C;
extern const float lbl_8027A230;

void fn_80117474(float*, int, float, float, float);
float x_ModAngle2__Ff(float);
int fn_80196C74(CPlayerObject*);
float x_sqrt__Ff(float);

static inline void BuildPitchAngles(radian3* rot, const quaternion& q) {
    BuildAngles__15CSchizoRotationFRC10quaternion(rot, q);
}

static inline void ChangeMode(CPlayerObject* self, int state) {
    self->SetMode(state);
}

}

void CPlayerObject::UnderwaterIdleAdvance(CActor& actor, float dt) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    radian3 rot;
    radian3 rot2;
    struct {
        float val;
        int pad[10]; // Preserve the retail stack frame.
    } angleParam;
    CActorMode* pState = player->m_mode.Get();
    int missing = pState == 0;
    int state = 0;
    if (!missing) state = pState->m_previous;
    if (state == 92) {
        float elapsed = !missing ? pState->m_time : lbl_8027A20C;
        if (elapsed < lbl_8027A210) {
            if (player->m_rotation.m_isQuaternion != 0) {
                BuildAngles__15CSchizoRotationFRC10quaternion(&rot, player->m_rotation.m_quaternion);
            } else {
                const int* src = reinterpret_cast<const int*>(&player->m_rotation.m_angles);
                *(int*)&rot.x = src[0];
                *(int*)&rot.y = src[1];
                *(int*)&rot.z = src[2];
            }
            rot.x = lbl_8027A214;
            player->SetRotations(rot);
        }
    }

    {
        float min = lbl_8027A218;
        float one = lbl_8027A220;
        float y = player->m_stickY;
        float max = lbl_8027A21C;
        float half = lbl_8027A224;
        float span = max - min;
        float radians = lbl_8027A228;
        float input = y + one;
        float norm = input * half;
        float pitch = (norm * span + min) * radians;
        if (player->m_rotation.m_isQuaternion != 0) {
            BuildPitchAngles(&rot2, player->m_rotation.m_quaternion);
        } else {
            const int* src = reinterpret_cast<const int*>(&player->m_rotation.m_angles);
            *(int*)&rot2.x = src[0];
            *(int*)&rot2.y = src[1];
            *(int*)&rot2.z = src[2];
        }

        float currentPitch = rot2.x;
        angleParam.val = currentPitch;
        float targetX;
        int isMode3 = (player->m_powerup == 3);
        float low = player->m_parameters.fUnderwaterPitchBlend;
        if (isMode3) low = player->m_parameters.fPowerupUnderwaterPitchBlend;
        float high = player->m_parameters.fUnderwaterMaxPitchBlend;
        if (isMode3) high = player->m_parameters.fPowerupUnderwaterMaxPitchBlend;
        do { high -= low; } while (0);
        high = low + high * player->SwimForceScale();
        targetX = high;

        fn_80117474(&angleParam.val, (int)(dt / lbl_8026D6B8), currentPitch, pitch, targetX);
        rot2.x = angleParam.val;
        player->SetRotations(rot2);

    }
    float rate = player->SwimmingTurnRate();
    float turnStep;
    if (player->m_stickX != lbl_8027A20C) {
        player->m_yawStep = rate * lbl_8027A228 * -player->m_stickX * dt;
        turnStep = lbl_8027A20C;
    } else {
        do {} while (0);
        turnStep = lbl_8027A20C;
        player->m_yawStep = turnStep;
    }
    // Reload the turn limit after storing the new turn value on both paths.
    turnStep = lbl_8027A20C;
    float maxTurn = turnStep;
    if (player->m_yawStep != lbl_8027A20C) {
        if (player->m_rotation.m_isQuaternion != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, player->m_rotation.m_quaternion);
        } else {
            const int* src = reinterpret_cast<const int*>(&player->m_rotation.m_angles);
            *(int*)&rot.x = src[0];
            *(int*)&rot.y = src[1];
            *(int*)&rot.z = src[2];
        }
        float yaw = rot.y;
        float& step = player->m_yawStep;
        float diff = x_ModAngle2__Ff(step);
        step = diff;
        do {} while (0);
        if (maxTurn != lbl_8027A20C) {
            float absDiff = (diff < lbl_8027A20C) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < lbl_8027A20C) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                player->m_yawStep = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                player->m_yawStep = lbl_8027A20C;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        player->SetRotations(rot);
    }
    player->Bank(player->m_parameters.fUnderwaterTurnMaxBank, lbl_8027A22C, dt);

    if (fn_80196C74(player) != 0) {
        float elapsed = (player->m_mode.Get() != 0) ? player->m_mode.Get()->m_time : lbl_8027A20C;
        if (elapsed > lbl_8027A224) {
            if (player->m_rotation.m_isQuaternion != 0) {
                BuildAngles__15CSchizoRotationFRC10quaternion(&rot, player->m_rotation.m_quaternion);
            } else {
                const int* src = reinterpret_cast<const int*>(&player->m_rotation.m_angles);
                *(int*)&rot.x = src[0];
                *(int*)&rot.y = src[1];
                *(int*)&rot.z = src[2];
            }
            rot.x = lbl_8027A20C;
            player->SetRotations(rot);
            ChangeMode(player, 63);
            return;
        }
    }
    player->UpdateSwimForce();
    if (player->m_swimForce != lbl_8027A20C) {
        int state = (player->m_powerup == 3) ? 216 : 66;
        ChangeMode(player, state);
        return;
    }

    if (player->GoFromSwimmingToStanding() == 0) {
        CBasicPhysics* phys = player->m_physics;
        const vector3* v = phys ? &phys->m_velocity : &CActor::m_ZeroVector;
        float speed = x_sqrt__Ff(v->x * v->x + v->y * v->y + v->z * v->z);
        float mult = speed / player->m_parameters.fMaxHVelocityUnderwaterSwim + lbl_8027A230;
        float maxVal = lbl_8027A220;
        float animMult = (mult <= maxVal) ? mult : maxVal;
        player->SetAnimationMultiplier(animMult, 1);
    }
}
