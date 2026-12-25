

#include "game/player.hpp"

extern "C" {
extern const float lbl_80279F9C;
extern const float lbl_80279FA0;
extern const float lbl_80279FA4;
extern const float lbl_80279FA8;

float x_ModAngle2__Ff(float);

}

void CPlayerObject::TurnPlayerWhileMonkeybarClimbing(float dt) {
    float step = m_parameters.fTurnSpeed * lbl_80279F9C * dt;
    radian3 rot = m_rotation.Angles();
    float yaw = rot.y;
    float* remaining = &m_yawStep;
    if (unknown3616) {
        *remaining = lbl_80279FA0;
        return;
    }
    float zero = lbl_80279FA0;
    if (*remaining == zero) return;
    float diff = x_ModAngle2__Ff(*remaining);
    *remaining = diff;
    float magnitude = diff < zero ? -diff : diff;
    if (magnitude <= step) {
        SetRotations(zero, yaw + diff, zero);
        *remaining = zero;
        return;
    }

    float speed = CurrentRateOfDeceleration();
    float ratio = m_horizontalSpeed / speed;
    float factor = ratio <= lbl_80279FA4 ? ratio : lbl_80279FA4;
    float limit = (factor * lbl_80279FA8 + lbl_80279FA8) * lbl_80279F9C;
    float next = *remaining;
    float magnitude2 = next < zero ? -next : next;
    if (magnitude2 > limit) {
        SetRotations(zero, yaw + next, zero);
        *remaining = zero;
    } else if (next < zero) {
        SetRotations(zero, yaw - step, zero);
        *remaining += step;
    } else {
        SetRotations(zero, yaw + step, zero);
        *remaining -= step;
    }
}
