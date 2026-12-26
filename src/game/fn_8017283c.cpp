

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A3C0;
extern const float lbl_8027A3C4;

float x_frand__Fff(float, float);
void x_sincos__FfRfRf(float, float&, float&);

}

void CPlayerObject::SetupFireBounce() {
    const float* p_zero = &lbl_8027A3C0;
    vector3 pos;
    vector3* p_pos = &pos;
    float f30 = x_frand__Fff(m_parameters.fMinInitVerticalSpeed, m_parameters.fMaxInitVerticalSpeed);
    float f31 = x_frand__Fff(m_parameters.fMinInitHorizontalSpeed, m_parameters.fMaxInitHorizontalSpeed);
    float rand_angle = x_frand__Fff(*p_zero, lbl_8027A3C4);
    float zero_val = *p_zero;
    float angles_0, angles_1;
    pos.x = zero_val;
    p_pos->y = zero_val;
    p_pos->z = -f31;
    x_sincos__FfRfRf(rand_angle, angles_0, angles_1);
    float sin_val = angles_0;
    float cos_val = angles_1;
    float z = p_pos->z;
    float x = pos.x;
    float new_x = cos_val * x + sin_val * z;
    float new_z = cos_val * z - sin_val * x;
    CBasicPhysics* phys = m_physics;
    pos.x = new_x;
    p_pos->z = new_z;
    if (phys == 0) {
        AddPhysics();
    }
    *(vector3*)((char*)m_physics + 28) = pos;
    if (m_physics == 0) {
        AddPhysics();
    }
    *(float*)((char*)m_physics + 32) = f30;
}
