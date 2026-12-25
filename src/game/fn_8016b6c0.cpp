// IdleAdvance__13CPlayerObjectFR6CActorf — CPlayerObject::IdleAdvance(CActor&, float) (PS2 name match, high).
// Built with -mps-float: retail reserves the paired-single halves of f28-f31.

#include "game/player.hpp"

class CAnimData {
public:
    int f00;
    int f04;
    int f08;
    float f0c;
    int f10;
    float f14;
    int f18;
};

extern "C" {
extern const float lbl_8027A05C; // 0.0f
extern const float lbl_8027A060; // 0.174533f
extern const float lbl_8027A064; // 0.0174533f
extern const float lbl_8027A068; // 0.25f
extern const float lbl_8027A06C; // 0.5f
extern const float lbl_8027A070; // 3.14159f
extern const float lbl_8027A074; // 1.0f
extern const float lbl_8027A078; // 1.91986f
extern const float lbl_8027A07C; // 2.0f
extern const float lbl_8027A080; // 0.15f

float x_ModAngle2__Ff(float angle);
char* GetModeAnimation__6CActorCFPC14CActorModeInfo(void* self, const CActorModeInfo* info);

static inline int GetMode(CPlayerObject* self) {
    CActorMode* p = self->m_mode.Get();
    int mode = 0;
    if (p != 0) mode = p->m_current;
    return mode;
}

static inline void Reset680(CPlayerObject* self) {
    self->PlayAnyModeAnimation();
}

static inline void TurnTowards(CPlayerObject* self, float step) {
    float maxStep = step;
    if (self->m_yawStep != lbl_8027A05C) {
        radian3 rot = self->m_rotation.Angles();
        float y = rot.y;
        float& pending = self->m_yawStep;
        float d = x_ModAngle2__Ff(pending);
        pending = d;
        if (maxStep != lbl_8027A05C) {
            float a = d;
            do {
                if (d < lbl_8027A05C) a = -d;
                if (a > maxStep) {
                    if (d < lbl_8027A05C) step = -maxStep;
                    self->m_yawStep = d - step;
                    y += step;
                } else {
                    y += d;
                    self->m_yawStep = lbl_8027A05C;
                }
            } while (0);
        } else {
            y += d;
        }
        rot.y = y;
        self->SetRotations(rot);
    }
}

}

void CPlayerObject::IdleAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2124 == 0) {
        self->Fall(1);
        return;
    }
    if ((self->unknown105 & 32) != 0) {
        if (self->EnterWater() != 0) {
            return;
        }
    }
    int r = self->BeginIdleTwitchAnim(dt);
    if (r != 0) {
        return;
    }

    if (self->m_yawStep == lbl_8027A05C) {
        self->CalculateDesiredChangeInYawScreenRelative();
    }

    float diff = self->m_yawStep;
    if (diff != lbl_8027A05C) {
        float a = diff;
        if (diff < lbl_8027A05C) a = -diff;
        if (a < lbl_8027A060) {
            TurnTowards(self, self->m_parameters.fTurnSpeed * lbl_8027A064 * dt);
        } else {
            int target = 228;
            if (x_ModAngle2__Ff(diff) < lbl_8027A05C) target = 227;
            TurnTowards(self, self->m_parameters.fTurnSpeed * lbl_8027A064 * dt);
            const float* pq = &lbl_8027A068;
            int cur = self->m_animationMode;
            if (cur != target && cur != 225) {
                float d = self->m_yawStep;
                if (d < lbl_8027A05C) d = -d;
                struct {
                    CAnimData params;
                } loc;
                float blend = (lbl_8027A074 - d / lbl_8027A070) * *pq + *pq;
                self->m_animationMode = target;
                const CActorModeInfo* animId = self->ModeInfo(target);
                int mode = 4;
                CAnimData* p = &loc.params;
                char* info = GetModeAnimation__6CActorCFPC14CActorModeInfo(self, animId);

                int f00 = *(int*)(info + 4);
                int f04 = *(int*)(info + 8);
                loc.params.f00 = f00;
                loc.params.f04 = f04;
                p->f08 = 0;
                loc.params.f0c = lbl_8027A074;
                p->f10 = mode;
                loc.params.f14 = blend;
                p->f18 = 2;

                CMesh* mgr = self->Mesh();
                mgr->SetAnimation(*p);
                self->unknown2624 = 1;
            }
        }
    } else {
        int anim = self->m_animationMode;
        if ((unsigned int)(anim - 227) <= 1 || anim == 225) {
            self->m_animationMode = 226;
            self->PlayAnyModeAnimationFrom(226);
            self->unknown2624 = r;
        }
    }

    int anim = self->m_animationMode;
    if ((unsigned int)(anim - 227) <= 1 && self->m_desiredSpeed == lbl_8027A05C && anim != 225) {
        float d = self->m_yawStep;
        if (d < lbl_8027A05C) d = -d;
        if (d < lbl_8027A078) {
            struct {
                CAnimData params;
            } loc;
            self->m_animationMode = 225;
            float blend = lbl_8027A06C;
            const CActorModeInfo* animId = self->ModeInfo(225);
            int mode = 4;
            CAnimData* p = &loc.params;
            char* info = GetModeAnimation__6CActorCFPC14CActorModeInfo(self, animId);

            int f00 = *(int*)(info + 4);
            int f04 = *(int*)(info + 8);
            loc.params.f00 = f00;
            loc.params.f04 = f04;
            p->f08 = 0;
            loc.params.f0c = lbl_8027A074;
            p->f10 = mode;
            p->f14 = blend;
            p->f18 = 2;

            CMesh* mgr = self->Mesh();
            mgr->SetAnimation(*p);
            self->unknown2624 = 1;
        }
    }

    int busy = self->unknown2624;
    if (busy == 0 && self->m_animationHasEnded != 0) {
        Reset680(self);
        self->m_animationMode = busy;
        self->m_interests.m_isActive = 1;
    }

    if (self->m_animationMode == 113) {
        CActorMode* p324 = self->m_mode.Get();
        float t;
        if (p324 != 0) t = p324->m_time;
        else t = lbl_8027A05C;
        if (t >= lbl_8027A07C) {
            self->m_animationMode = 0;
            Reset680(self);
            self->m_interests.m_isActive = 1;
        }
    }

    if (self->unknown3360 != 0) {
        return;
    }

    float f30 = self->ReduceVelocity(dt);
    self->m_desiredSpeed = self->CalculateDesiredHorizontalVelocityScale();
    self->m_desiredSpeed *= self->CurrentRateOfDeceleration();

    if (self->m_desiredSpeed == lbl_8027A05C) {
        self->AccelerateToDesiredHorizontalVelocity(dt, f30);
        self->unknown2628 = lbl_8027A05C;
        return;
    }

    self->unknown2628 += dt;
    if (self->unknown2628 > lbl_8027A080) {
        goto change;
    } else {
        float d = self->m_yawStep;
        if (d < lbl_8027A05C) d = -d;
        if (d < lbl_8027A060) {
            goto change;
        }
    }
    return;
change:
    int next = self->DetermineCurrentWalkMode();
    if (next != GetMode(self)) {
        self->SetMode(next);
    }
}
