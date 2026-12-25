

#include "game/player.hpp"

extern "C" {
extern const float fPLAYER_RELATIVE_MIDPOINT_BLEND_RATE;

}

void CPlayerObject::BlendRelativeHandMidpoint() {
    unknown14316 = unknown14316 + (unknown14304 - unknown14316) * fPLAYER_RELATIVE_MIDPOINT_BLEND_RATE;
}
