

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF40;
extern const float lbl_8027CF44;
extern const float lbl_8027CF48;
extern const float lbl_8027CF4C;
extern const float lbl_8027CF50;
extern const float lbl_8027CF54;

}

int CPlayerObject::DesiredWalkAnimPair(float val, float& outFrac) const {
    (void)this;
    int tier;
    if (val > lbl_8027CF40) {
        tier = 5;
    } else if (val > lbl_8027CF44) {
        tier = 4;
    } else if (val > lbl_8027CF48) {
        tier = 3;
    } else {
        int t = 1;
        if (val > lbl_8027CF4C) {
            t = 2;
        }
        tier = t;
    }

    float low = lbl_8027CF50;
    outFrac = low;
    if (tier >= 2 && tier <= 4) {
        float high = lbl_8027CF54;
        switch (tier) {
        case 2:
            low = lbl_8027CF4C;
            high = lbl_8027CF48;
            break;
        case 3:
            low = lbl_8027CF48;
            high = lbl_8027CF44;
            break;
        case 4:
            low = lbl_8027CF44;
            high = lbl_8027CF40;
            break;
        }
        outFrac = (val - low) / (high - low);
    }
    return tier;
}
