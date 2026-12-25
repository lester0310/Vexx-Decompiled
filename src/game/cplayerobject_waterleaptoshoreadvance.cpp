#include "game/player.hpp"

void CPlayerObject::WaterLeapToShoreAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2612 != 0) {
        self->Fall(1);
    }
}
