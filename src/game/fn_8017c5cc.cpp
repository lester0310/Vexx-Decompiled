

#include "game/player.hpp"

struct CCollisionSubspace { char header[24]; char* cur; char* begin; char* end; char buf[4000]; };
struct Collision104 { int words[26]; };
extern "C" {
extern const float lbl_8027A6C4;
extern const float fPLAYER_MIN_WALL_SLOPE_NORMAL_Y;
}

int CPlayerObject::HandleFootSphereWALLCollision(CCollision& col, float dt) {
    int ret = 0;
    if (InGroundWalkingMode() != 0) {
        SetPosition(unknown2204);
        vector3 step = CalculateRedirectedStepParallelToWall(col, dt);
        vector3* s = &step;
        vector3* vel = &m_movement;
        vel->x += step.x;
        vel->y += s->y;
        vel->z += s->z;
        CCollisionSubspace sub;
        sub.cur = sub.buf;
        sub.begin = sub.buf;
        sub.end = sub.buf + 4000;
        m_groundHits = 0;
        Move(sub);
        if (m_groundHits != 0) {
            const Collision104* src = (const Collision104*)(&m_footCollision);
            vector3 norm = m_footCollision.m_contact.m_normal;
            float ny = norm.y;
            if (ny < lbl_8027A6C4) ny = -ny;
            int steep = 0;
            if (ny < fPLAYER_MIN_WALL_SLOPE_NORMAL_Y) steep = 1;
            if (steep != 0) {
                return CheckForGroundJustBelowFeet(col);
            } else {
                *(Collision104*)&col = *src;
                ret = 1;
            }
        }
    }
    return ret;
}
