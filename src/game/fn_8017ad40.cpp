

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A66C;
extern const float lbl_8027A670;
float x_sqrt__Ff(float x);

}

static inline void Subtract(vector3& a, const vector3& b) {
    float y = b.y;
    float z = b.z;
    a.x -= b.x;
    a.y -= y;
    a.z -= z;
}

static inline void Add(vector3& a, const vector3& b) {
    float y = b.y;
    float z = b.z;
    a.x += b.x;
    a.y += y;
    a.z += z;
}

void CPlayerObject::HandleFeetHangingOverEdge(const CCollision& col) {
    int mode = 0;
    CActorMode* pMode = m_mode.Get();
    if (pMode != 0)
        mode = pMode->m_current;

    switch (mode) {
    case 1:
    case 109:
    case 112: {
        vector3 v = col.m_contact.m_touchPoint;
        vector3* pv = &v;
        float zero = lbl_8027A66C;
        float targetLen = lbl_8027A670;
        Subtract(*pv, m_position);
        v.y = zero;
        v.x = -v.x;
        pv->y = -pv->y;
        pv->z = -pv->z;

        float len = x_sqrt__Ff(pv->x * pv->x + pv->y * pv->y + pv->z * pv->z);
        if (len > zero) {
            len = targetLen / len;
        } else {
            len = zero;
        }
        pv->x *= len;
        pv->y *= len;
        pv->z *= len;
        Add(m_movement, v);
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
}
