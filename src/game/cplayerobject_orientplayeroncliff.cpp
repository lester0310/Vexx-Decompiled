

#include "game/player.hpp"

extern "C" {
float x_atan2__Fff(float, float);
extern const float lbl_8027A45C; // 2.0f
extern const float lbl_8027A460; // 1.0f

class CWallClimber {
public:
    vector3 FaceNormal();
};

void OrientPlayerOnCliff__13CPlayerObject(CPlayerObject* self) {
    CWallClimber** climbers = &self->m_leftClimber;

    vector3 n0 = climbers[0]->FaceNormal();
    vector3* pn0 = &n0;
    vector3 n1 = climbers[1]->FaceNormal();

    float factor = lbl_8027A460 / lbl_8027A45C;
    self->m_oldParts |= 2;

    n0 += n1;
    n0 *= factor;

    self->m_rotation.EditAngles().y = x_atan2__Fff(n0.x, pn0->z);
}
}
