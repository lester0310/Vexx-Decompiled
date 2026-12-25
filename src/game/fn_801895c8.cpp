

#include "game/player.hpp"

extern "C" {
extern const float lbl_802A7AA4;

}

void CPlayerObject::BlendRelativeHandMidpoint() {
    unknown14316 = unknown14316 + (unknown14304 - unknown14316) * lbl_802A7AA4;
}
