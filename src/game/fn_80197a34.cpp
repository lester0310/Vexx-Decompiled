#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CEF4;

}

void CPlayerObject::ZeroPitchAndRoll() {
    radian3 q = m_rotation.Angles();
    q.x = lbl_8027CEF4;
    q.z = lbl_8027CEF4;
    SetRotations(q);
}
