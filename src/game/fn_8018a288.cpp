

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027C37C;
extern const float lbl_8027C380;
extern const float lbl_8027C384;
extern const float lbl_8027C388;

float x_sqrt__Ff(float x);

static inline float GetSpeed(const CPlayerObject* self) {
    const char* phys = *(const char* const*)(&self->m_physics);
    const vector3* v = (phys != 0) ? (const vector3*)(phys + 0x1C) : &CActor::m_ZeroVector;
    return x_sqrt__Ff(v->x * v->x + v->y * v->y + v->z * v->z);
}

}

void CPlayerObject::SlopeSlideAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    float zero = lbl_8027C37C;
    self->unknown644 = zero;

    if (self->unknown2132 == 0) {
        if (self->unknown14416[1] == zero) {
            float limit = (GetSpeed(self) * lbl_8027C380) / lbl_8027C384;
            self->unknown14416[0] = limit;
            if (limit < self->m_parameters.unknown1164[1]) {
                self->unknown14416[0] = self->m_parameters.unknown1164[1];
            }
        }
        self->unknown14416[1] += dt;
    } else {
        self->unknown14416[1] = zero;
    }

    if (self->unknown14416[1] >= self->unknown14416[0]) {
        if (self->m_blockingTouches == 0) {
            if (self->unknown14460 > self->m_parameters.unknown1164[0]) {
                char* vt = *(char**)(self + 0x260);
                self->SetMode(32);
            }
        } else {
            if (GetSpeed(self) > lbl_8027C388) {
                char* vt = *(char**)(self + 0x260);
                self->SetMode(89);
            } else {
                char* vt = *(char**)(self + 0x260);
                self->SetMode(1);
            }
        }
    } else {
        self->SlopeSlideAdvanceNormal(dt);
    }
}
