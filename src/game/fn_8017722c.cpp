

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A518;
extern const float lbl_8027A51C;

float x_sqrt__Ff(float x);
float x_atan2__Fff(float x, float z);
float InputRotationAdjust__18CThirdPersonCameraCFv(void* target);
float x_ModAngle2__Ff(float angle);
void x_sincos__FfRfRf(float angle, float& s, float& c);

static inline void Zero(vector3& v, float f) {
    v.z = f;
    v.y = f;
    v.x = f;
}

}

void CPlayerObject::HandleJoystickMovementAxes(float, float) {
    float zero = lbl_8027A51C;
    vector3 v;
    struct { float s, c; int pad[4]; } sc;
    float inZ0 = m_stickY;
    v.Set(m_stickX, zero, inZ0);
    const float& minLen = lbl_8027A518;
    float len = x_sqrt__Ff(v.x * v.x + zero + inZ0 * inZ0);
    if (len < minLen) {
        m_stickX = zero;
        m_stickY = zero;
        Zero(*(&m_heading), zero);
        m_stickAngle = zero;
        return;
    }

    vector3* dir = &m_heading;
    float inX = m_stickX;
    float inZ = -m_stickY;
    m_heading.y = zero;
    m_heading.z = inZ;
    dir->x = inX;
    m_stickAngle = -x_atan2__Fff(inX, dir->z);

    if (GetJinxedCamera() != 0) {
        m_stickAngle += InputRotationAdjust__18CThirdPersonCameraCFv(GetJinxedCamera());
    }
    m_stickAngle = x_ModAngle2__Ff(m_stickAngle);

    dir->x = zero;
    dir->y = zero;
    dir->z = -len;

    if (unknown3616 != 0) {
        m_stickAngle = -m_stickAngle;
    }

    x_sincos__FfRfRf(m_stickAngle, sc.s, sc.c);

    float oldX = dir->x;
    float oldZ = dir->z;
    dir->x = sc.c * oldX + sc.s * oldZ;
    dir->z = sc.c * oldZ - sc.s * oldX;
}
