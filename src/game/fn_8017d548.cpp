

#include "game/player.hpp"

struct block104 {
    int words[26];
};

extern "C" {
extern const float lbl_8027A700;
extern const float lbl_8027A704;

float x_atan2__Fff(float y, float x);

static inline void Zero(vector3& v, float f) {
    v.z = f;
    v.y = f;
    v.x = f;
}

}

void CPlayerObject::GoToWallSneak(const CCollision& arg) {
    radian3 v = m_rotation.Angles();
    v.y = x_atan2__Fff(arg.m_contact.m_normal.x, arg.m_contact.m_normal.z) + lbl_8027A700;
    SetRotations(v);
    if (m_physics == 0) {
        AddPhysics();
    }
    Zero(*(&m_physics->m_velocity), lbl_8027A704);
    *(block104*)(&m_wall) = *(block104*)&arg;

    SetMode(230);
}
