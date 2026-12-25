

#include "game/player.hpp"

extern "C" {
extern const float lbl_8031E3AC;
extern const float lbl_8027A664;
extern const float lbl_8027A668;
float x_sqrt__Ff(float);

}

int CPlayerObject::CheckForFeetHangingOverEdge(const CCollision& arg) const {
    const float* selfPos = &m_position.x;
    const float* argPos;
    float height;
    // This single-pass loop keeps height in f11 and preserves the address order.
    do {
        argPos = &arg.m_contact.m_touchPoint.x;
        height = selfPos[1];
    } while (0);

    float dy = height - argPos[1];
    if (arg.m_targetEdge >= 0) {
        float threshold = lbl_8031E3AC;
        float zero = lbl_8027A664;
        if (threshold < zero)
            threshold = -threshold;

        if (dy > threshold) {
            vector3 diff = *(const vector3*)argPos;
            vector3* d = &diff;
            d->x -= selfPos[0];
            d->y -= height;
            d->z -= selfPos[2];
            diff.y = zero;

            float dist = x_sqrt__Ff(d->x * d->x + d->y * d->y + d->z * d->z);
            if (dist > lbl_8027A668)
                return 1;
        }
    }
    return 0;
}
