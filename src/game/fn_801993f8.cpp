#include "game/player.hpp"

extern "C" {
void fn_800D6328(void*, int);
void fn_800D62F0(void*, int);
}

void CPlayerObject::UpdateFootTracking(float) {
    if (unknown14412 != 0) {
        fn_800D6328(this, 0x33);
        fn_800D6328(this, 0x2f);
    } else {
        fn_800D62F0(this, 0x33);
        fn_800D62F0(this, 0x2f);
    }
}
