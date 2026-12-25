// Vexx (GJXP51) - Span Area 1: OnFireAdvance__13CPlayerObjectFR6CActorf
// Address: 0x80172944 - 0x80172B90 (size 0x24C)
// Symbol: OnFireAdvance__13CPlayerObjectFR6CActorf

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A3C8; // 0.0f
extern const float lbl_8027A3CC; // 0.25f
extern const float lbl_8027A3D0; // 5.0f
extern const float lbl_8027A3D4; // 0.15f

float x_sqrt__Ff(float);
void LinearVector3Blend__FRC7vector3RC7vector3fi(vector3* out, const vector3* current, const vector3* target, float rate, int flag);

}

void CPlayerObject::OnFireAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CActorMode* p324 = self->m_mode.Get();
    float f13 = p324 ? p324->m_time : lbl_8027A3C8;
    if (f13 > lbl_8027A3CC) {
        float zero = lbl_8027A3C8;
        bool bothZero = self->m_stickX == zero && self->m_stickY == zero;
        if (!bothZero) {
            vector3 dir;
            vector3* d = &dir;
            *d = self->m_heading;
            float speed = self->CalculateDesiredHorizontalVelocityScale() * lbl_8027A3D0;
            float len = x_sqrt__Ff(dir.x * dir.x + d->y * d->y + d->z * d->z);
            if (len > zero) {
                // Keep the speed in f31 across the square root call.
                do {
                    len = speed / len;
                } while (0);
            } else {
                len = zero;
            }
            float x = d->x * len;
            float y = d->y * len;
            float z = d->z * len;
            d->x = x;
            d->y = y;
            d->z = z;

            CBasicPhysics* phys = self->m_physics;
            vector3 curVel = *(phys ? &phys->m_velocity : &CActor::m_ZeroVector);
            curVel.y = lbl_8027A3C8;

            vector3 outVel;
            LinearVector3Blend__FRC7vector3RC7vector3fi(&outVel, &curVel, &dir, lbl_8027A3D4, 1);

            CBasicPhysics* phys2 = self->m_physics;
            const vector3* vel = phys2 ? &phys2->m_velocity : &CActor::m_ZeroVector;
            float origY = vel->y;

            if (self->m_physics == 0) {
                self->AddPhysics();
            }
            self->m_physics->m_velocity = outVel;

            if (self->m_physics == 0) {
                self->AddPhysics();
            }
            self->m_physics->m_velocity.y = origY;
        }
    }

    if (self->unknown2124 != 0 && self->unknown2128 == 0) {
        int count = self->m_fireCount - 1;
        self->m_fireCount = count;
        if (count != 0) {
            self->SetupFireBounce();
        } else {
            self->SetMode(1);
        }
    }

    self->m_timeSinceLanding = lbl_8027A3C8;
}
