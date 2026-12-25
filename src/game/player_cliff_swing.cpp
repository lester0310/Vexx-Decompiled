

#include "game/player.hpp"

extern "C" {
extern const float lbl_80279FAC;
extern const float lbl_80279FB0;
extern const float lbl_80279FB4;
extern const float lbl_80279FB8;
float x_1oversqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_ModAngle2__Ff(float);

static inline void CopyNormalizedDirection(vector3* dst, CActor* parent) {
    vector3* d = dst;
    const vector3* src = (vector3*)(reinterpret_cast<char*>(parent) + 648);
    int xx = *(const int*)&src->x;
    int yy = *(int*)&src->y;
    int zz = *(int*)&src->z;
    *(int*)&dst->x = xx;
    *(int*)&d->y = yy;
    *(int*)&d->z = zz;
    float inv = 0.0f;
    float x = dst->x;
    float y = d->y;
    float z = d->z;
    d = 0;
    vector3* normal = dst;
    float sq = x*x + y*y + z*z;
    float eps = lbl_80279FAC;
    if (sq >= eps) {
        inv = x_1oversqrt__Ff(sq);
        dst->x *= inv;
        float ny = normal->y * inv;
        float nz = normal->z * inv;
        normal->y = ny;
        normal->z = nz;
    } else {
        float scale = lbl_80279FB0;
        float sx = x * scale;
        float sy = y * scale;
        float sz = z * scale;
        float sq2 = sx*sx + sy*sy + sz*sz;
        if (sq2 >= eps) {
            inv = x_1oversqrt__Ff(sq2);
            dst->x = sx * inv;
            normal->y = sy * inv;
            normal->z = sz * inv;
        }
    }
}

static inline float ReadYaw(CPlayerObject* self) {
    radian3 angles = self->m_rotation.Angles();
    return angles.y;
}

}

void CPlayerObject::CalculateDesiredChangeInYawScreenRelative() {
    CActor* parent = m_miniGameAI;
    int active = 1;
    if (!parent) active = 0;
    float target, yaw;
    if (active) {
        vector3 dir;
        CopyNormalizedDirection(&dir, parent);
        vector3* normal = &dir;
        target = x_atan2__Fff(dir.x, normal->z) + lbl_80279FB4;
        yaw = ReadYaw(this);
    } else {
        float zero = lbl_80279FB8;
        int idle = 0;
        if (m_stickX == zero) idle = m_stickY == zero;
        if (idle) return;
        int ok = 0;
        if (m_joystick && JoystickIsActive()) ok = 1;
        if (!ok) return;
        target = m_stickAngle;
        yaw = ReadYaw(this);
    }
    m_yawStep = target - yaw;
    m_yawStep = x_ModAngle2__Ff(m_yawStep);
}
