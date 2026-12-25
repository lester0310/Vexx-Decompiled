#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A498; // 0.0f
float x_sqrt__Ff(float x);
}

class CWallClimber {
public:
    vector3 Position();
};

static inline void Zero(vector3& v) {
    float zero = lbl_8027A498;
    v.x = v.y = v.z = zero;
}

void CPlayerObject::GetClimbState() {
    unknown2496 = m_leftClimber->Position();
    unknown2508 = m_rightClimber->Position();

    if (m_movingHand != 2) {
        CWallClimber** climbers = &m_leftClimber;
        unknown2520 = climbers[m_movingHand]->Position();

        int other;
        switch (m_movingHand) {
        case 0:
            other = 1;
            break;
        case 1:
            other = 0;
            break;
        default:
            other = 2;
            break;
        }
        unknown2532 = climbers[other]->Position();
    } else {
        Zero(unknown2520);
        Zero(unknown2532);
    }

    float y0 = unknown2496.y;
    float y1 = unknown2508.y;
    unknown2544 = 2;
    unknown2548 = 2;
    unknown2552 = 0;
    if (y0 > y1) {
        unknown2548 = 0;
        unknown2544 = 1;
    } else if (y0 < y1) {
        unknown2544 = 0;
        unknown2548 = 1;
    } else {
        unknown2552 = 1;
    }

    unknown2560 = unknown2520.y - unknown2532.y;

    vector3 diff = unknown2496;
    diff -= unknown2508;
    unknown2556 = diff.Length();

    diff.y = lbl_8027A498;
    unknown2564 = diff.Length();
}
