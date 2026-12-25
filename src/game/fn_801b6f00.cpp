// Vexx (GJXP51) - Bosses: where the normal Yabu comes back
// Address: 0x801B6F00
#include "game/creature_bosses.hpp"

static inline int WrapPoint(int point) {
    if (point < 0) {
        point = 6 - point;
    }
    if (point > 5) {
        point -= 6;
    }
    return point;
}

namespace Bosses {

// The point that is farthest from the player, or one next to it, but not the point where Yabu is.
void CBaseNormalYabu::GetReappearPoint(vector3& point) {
    CActor* player = Player__6CLevelCFi(m_level, 0);

    vector3* points = m_points;
    const vector3* position = &m_position;
    const vector3* playerPosition = &player->m_position;

    float dy0 = points[0].y - playerPosition->y;
    float dx0 = points[0].x - playerPosition->x;
    float dz0 = points[0].z - playerPosition->z;
    float farthest = x_sqrt__Ff(dx0 * dx0 + dy0 * dy0 + dz0 * dz0);
    int target = 0;

    float by0 = points[0].y - position->y;
    float bx0 = points[0].x - position->x;
    float bz0 = points[0].z - position->z;
    float nearest = x_sqrt__Ff(bx0 * bx0 + by0 * by0 + bz0 * bz0);
    int own = 0;

    for (int i = 1; i <= 5; ++i) {
        const vector3* playerNow = &Player__6CLevelCFi(m_level, 0)->m_position;
        float distance = x_sqrt__Ff(
            (points[i].x - playerNow->x) * (points[i].x - playerNow->x) +
            (points[i].y - playerNow->y) * (points[i].y - playerNow->y) +
            (points[i].z - playerNow->z) * (points[i].z - playerNow->z));
        if (distance > farthest) {
            farthest = distance;
            target = i;
        }

        const vector3* positionNow = &m_position;
        float by = points[i].y - positionNow->y;
        float bx = points[i].x - m_position.x;
        float bz = points[i].z - positionNow->z;
        float ownDistance = x_sqrt__Ff(bx * bx + by * by + bz * bz);
        if (ownDistance < nearest) {
            nearest = ownDistance;
            own = i;
        }
    }

    target = target + x_rand2__Fii(-1, 1);
    target = WrapPoint(target);

    if (target == own) {
        target += (x_rand2__Fii(0, 1) == 0) ? -1 : 1;
        target = WrapPoint(target);
    }

    if (target == m_point) {
        if (unknown1512 <= 0 && unknown1520 == unknown1524 - 1) {
            int sign = (x_rand2__Fii(0, 1) == 0) ? 1 : -1;
            target += sign;
            target = WrapPoint(target);
            if (target == own) {
                if (sign > 0) {
                    target -= 2;
                } else {
                    target += 2;
                }
                target = WrapPoint(target);
            }
        }
    }

    vector3* found = m_points + target;
    point = *found;
}

}
