

#include "game/player.hpp"

extern "C" {

extern const float lbl_8027A02C;
extern const float lbl_8027A030;
extern const float lbl_8027A034;
extern const float lbl_8027A038;
extern const float lbl_8027A03C;

float x_ModAngle2__Ff(float);

static inline void ChangeMode(CPlayerObject* self, int mode) { self->SetMode(mode); }
}

void CPlayerObject::LandFromGlide() {
    float pitch = x_ModAngle2__Ff(m_rotation.Angles().x) * lbl_8027A02C;
    ZeroPitchAndRoll();
    m_powerup = 0;
    if (pitch >= lbl_8027A030)
    {
        ChangeMode(this, 1);
    }
    else if (pitch < -(m_parameters.fGlidingMaxPitch * lbl_8027A034))
    {
        if(m_glideSpeed>m_parameters.fGlidingMaximumForwardSpeed*lbl_8027A038)ChangeMode(this,0x73);else ChangeMode(this,0x59);
    }
    else
    {
        CBasicPhysics* physics = m_physics;
        volatile float padA, padB;  // Retail has 8 more bytes of stack here
        vector3 velocity = physics != 0 ? physics->m_velocity : CActor::m_ZeroVector;
        velocity.y = lbl_8027A030;
        float threshold = m_parameters.fGlidingMaximumForwardSpeed * lbl_8027A03C;
        float speed = velocity.Length();
        if(speed>threshold) ChangeMode(this,0x59); else ChangeMode(this,1);
    }
}
