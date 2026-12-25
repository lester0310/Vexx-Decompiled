// Vexx (GJXP51) - Span Area 1: fn_80171cb0
// Address: 0x80171CB0 - 0x80172058 (size 0x3A8)

#include "game/player.hpp"

// Zeroing through a reference keeps retail's register order for the
// copy into +3384 just before it.
static inline void Zero(vector3& v) {
    v.x = v.y = v.z = 0.0f;
}

static inline radian3 Rotations(const CActor* actor) { return actor->m_rotation.Angles(); }

static inline float Speed(CPlayerObject* self) {
    CActorMode* p = self->m_mode.Get();
    return p ? p->m_time : 0.0f;
}

extern "C" {
int FollowBehavior__13CJinxedCameraCFv(void*);
vector3 LinearVector3Blend__FRC7vector3RC7vector3fi(void*, const vector3&, float, int);
float x_ModAngle2__Ff(float);
void GetHotPoint__6CActorCFiR7matrix4(void*, int, matrix4*);
}

void CPlayerObject::LiftActorAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->ReduceVelocity(dt);

    float speed = Speed(self);
    radian3 angles = Rotations(self->m_carried);

    if ((FollowBehavior__13CJinxedCameraCFv(self->m_level) & 16) == 0) {
        if (Speed(self) > 0.35f) {
            vector3 offset(0.0f, -0.05f, 0.21f);
            offset *= speed;
            vector3 target = self->GetLiftActorPositionForTime(Speed(self)) + offset;
            vector3 pos = LinearVector3Blend__FRC7vector3RC7vector3fi(&self->m_carried->m_position, self->WorldPosition(target), 0.3f, 1);
            self->m_carried->SetPosition(pos);
            angles.x = self->GetLiftActorRotationForTime(Speed(self)) - speed * -0.20943951606750488f;
        }
    }

    if (Speed(self) > 0.35f) {
        float diff = x_ModAngle2__Ff(angles.y - Rotations(self).y);
        if (diff < 0.0f) {
            diff = -diff;
        }
        if (diff > 0.01f) {
            float m = x_ModAngle2__Ff(Rotations(self).y);
            float d = self->m_liftYaw - m;
            float absD = (d < 0.0f) ? -d : d;
            float step = absD * 1.5384615659713745f * dt;
            if (d > 0.0f) {
                step = -step;
            }
            angles.y += step;
        }
    }

    self->m_carried->SetRotations(angles);

    if (self->unknown2612 != 0) {
        // The trailing pad reproduces retail's 200-byte frame.
        struct {
            matrix4 hot;
            float pad[4];
        } fr;
        GetHotPoint__6CActorCFiR7matrix4(self, self->m_carryPoint, &fr.hot);
        self->m_liftPosition = self->LocalPosition(vector3(fr.hot.M[3][0], fr.hot.M[3][1], fr.hot.M[3][2]));
        Zero(self->unknown3396);

        self->SetMode(8);
    }
}
