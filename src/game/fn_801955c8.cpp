#include "game/player.hpp"

extern "C" {

static inline float GetModeTime(CPlayerObject* self) {
    CActorMode* mode = self->m_mode.Get();
    if (mode != 0)
        return mode->m_time;
    return 0.0f;
}

}

void CPlayerObject::WallKnockbackAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2124 == 0) {
        self->Fall(1);
        return;
    }

    if (self->GetVelocityOverrideRemaining() <= 0.0f || GetModeTime(self) > self->m_parameters.fWallKnockbackTimeToDecelerate) {
        self->SetMode(1);
    }
}

extern "C" {

// Retail owns the 12-byte constant block at 0x8027CDA4 as {0.0f, 0.0f, 1.0f}.
// The literal pool above supplies the first float; this tail fills the rest of
// the symbol so the split .rodata range is complete.  Keep it declared after
// WallKnockbackAdvance__13CPlayerObjectFR6CActorf so the pool lands at offset 0.
extern const float modeTail[2] = { 0.0f, 1.0f };
}
