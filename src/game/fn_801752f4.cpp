

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A48C;
extern const float lbl_8027A490;
extern const float lbl_8027A494;
extern vector3 m_Downward__6CActor;

void Normal__12CWallClimber(vector3*, void*);
void Position__12CWallClimber(vector3*, void*);
float x_1oversqrt__Ff(float);

}

void CPlayerObject::GetTrue2DDistanceBetweenHandsIntoClimbState() {
    int idx = m_movingHand;
    vector3 n1;
    void** climberArray = (void**)(&m_leftClimber);
    Normal__12CWallClimber(&n1, climberArray[idx]);
    idx = m_movingHand;

    vector3 n2;
    vector3* dst = &n2;
    int idx2;
    switch (idx) {
    case 0: idx2 = 1; break;
    case 1: idx2 = 0; break;
    default: idx2 = 2; break;
    }

    void** hands = (void**)(&m_leftClimber);
    Normal__12CWallClimber(dst, hands[idx2]);
    vector3* p = &n1;
    n1.x += n2.x;
    p->y += n2.y;
    p->z += n2.z;
    float half = lbl_8027A48C;
    n1.x *= half;
    float y = p->y * half;
    float z = p->z * half;
    p->y = y;
    p->z = z;
    const vector3* ref = &m_Downward__6CActor;
    float x = n1.x;
    float rx = m_Downward__6CActor.x;
    float ry = ref->y;
    float rz = ref->z;
    float ax = ry * z - rz * y;
    float ay = rz * x - rx * z;
    float az = rx * y - ry * x;
    n2.x = ax;
    n2.y = ay;
    n2.z = az;
    float inv = 0.0f;
    // Keep the threshold load after both vector operands.
    float eps = *(const volatile float*)&lbl_8027A490;
    float lenSq = ax * ax + ay * ay + az * az;
    if (lenSq >= eps) {
        inv = x_1oversqrt__Ff(lenSq);
        n2.x *= inv;
        n2.y *= inv;
        n2.z *= inv;
    } else {
        float sc = lbl_8027A494;
        float fx = ax * sc;
        float fy = ay * sc;
        float fz = az * sc;
        float scSq = fx * fx + fy * fy + fz * fz;
        if (scSq >= eps) {
            inv = x_1oversqrt__Ff(scSq);
            n2.x = fx * inv;
            n2.y = fy * inv;
            n2.z = fz * inv;
        }
    }

    vector3 pos1, pos2;
    Position__12CWallClimber(&pos1, m_leftClimber);
    Position__12CWallClimber(&pos2, m_rightClimber);

    pos1.x = pos1.x - pos2.x;
    pos1.y = pos1.y - pos2.y;
    pos1.z = pos1.z - pos2.z;

    float dot = n2.x * pos1.x + n2.y * pos1.y + n2.z * pos1.z;
    unknown2580 = dot;
}
