#include "game/player.hpp"

extern "C" {
float x_ModAngle2__Ff(float);

}

void CPlayerObject::UnderwaterSwimSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    radian3 q = self->m_rotation.Angles();
    self->unknown2684 = x_ModAngle2__Ff(q.x);
}
