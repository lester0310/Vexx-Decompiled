// Vexx (GJXP51) - Span Area 1: fn_8017a918
// Address: 0x8017A918 - 0x8017AC60 (size 0x348)

#include "game/player.hpp"

struct FlagHelper {
    int val;
    bool IsNonZero() const { return val != 0; }
};

extern "C" {
extern const float lbl_8027A65C;
extern const float lbl_8027A660;
int FollowBehavior__13CJinxedCameraCFv(void*);
int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);
void PlayerLanded__13CJinxedCameraFv(void*);

static inline void set114(int& st, double a, float b) { if (a >= b) st = 114; else st = 112; }

}

void CPlayerObject::LandFromFallMode() {
    vector3 stack_add;
    m_timeSinceLanding = lbl_8027A65C;
    unknown2808 = lbl_8027A660;
    int state = 1;

    m_averageGroundNormal = m_groundForward;

    int cond = 0;
    if (m_stickX == lbl_8027A65C) {
        cond = (m_stickY == lbl_8027A65C);
    }
    if (!cond) {
        float f1_1 = CalculateDesiredHorizontalVelocityScale();
        m_desiredSpeed = f1_1;
        float f1_2 = CurrentRateOfDeceleration();
        m_desiredSpeed *= f1_2;

        if (m_physics == 0) {
            AddPhysics();
        }
        CBasicPhysics* sub = m_physics;
        const vector3* pDir = &m_moveDirection;
        vector3* pTarget = (vector3*)(reinterpret_cast<char*>(sub) + 28);
        float dot = pTarget->Dot(*pDir);
        float diff = m_desiredSpeed - dot;
        stack_add.x = pDir->x * diff;
        stack_add.y = pDir->y * diff;
        stack_add.z = pDir->z * diff;
        pTarget->x += stack_add.x;
        pTarget->y += stack_add.y;
        pTarget->z += stack_add.z;
    }

    CLevel* cam = m_level;
    if ((FollowBehavior__13CJinxedCameraCFv(cam) & 16) == 0) {
        float v644 = unknown644;
        double v644_d = v644;
        float v800 = m_parameters.fTimeToProduceHardLanding;
        if (v644 >= v800) {
            CActorMode* obj324 = m_mode.Get();
            int code324 = obj324 ? obj324->m_current : 0;
            if (code324 != 92) {
                set114(state, v644_d, m_parameters.fTimeToProduceSplatLanding);
            } else {
                state = 115;
            }
        } else {
            int cond2 = 0;
            if (m_stickX == lbl_8027A65C) {
                cond2 = (m_stickY == lbl_8027A65C);
            }
            if (cond2) {
                unknown2616 = 109;
            }
        }
    }

    if (state == 1) {
        if (((FlagHelper*)(&m_carried))->IsNonZero()) {
            state = 8;
        } else if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(unknown1328, 7) != 0) {
            CActorMode* obj = m_mode.Get();
            int val = obj ? *(int*)(reinterpret_cast<char*>(obj) + 4) : 0;
            if (val == 37) {
                unknown2828 = 1;
            }
            state = 25;
        } else {
            float spd = CalculateDesiredHorizontalVelocityScale() * CurrentRateOfDeceleration();
            if (!(spd < m_parameters.unknown656)) {
                if (spd < m_parameters.fMaxHVelocitySneak) {
                    state = 2;
                } else if (spd < m_parameters.fMaxHVelocityWalk) {
                    state = 3;
                } else if (spd < m_parameters.fMaxHVelocityJog) {
                    state = 4;
                } else if (m_powerup == 2) {
                    if (spd > m_parameters.fMaxHVelocityRun) {
                        state = 36;
                    }
                } else {
                    state = 5;
                }
            }
        }
    }

    cam = m_level;
    if ((FollowBehavior__13CJinxedCameraCFv(cam) & 16) == 0) {
        CActorMode* obj = m_mode.Get();
        int code = obj ? obj->m_current : 0;
        if (code != 92) {
            if (code == 110) {
                state = 114;
            }
        } else {
            state = 115;
        }
    }

    SetMode(state);

    if (GetJinxedCamera() != 0) {
        PlayerLanded__13CJinxedCameraFv(GetJinxedCamera());
    }
}
