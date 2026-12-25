// CPlayerObject::PositionBetweenHandsOnPole (PositionBetweenHandsOnPole__13CPlayerObjectCFv, 380 B).
// Midpoint of the two hand positions, moved by the pole actor's position and
// the actor's world-space offset direction.
// Declaring `point` before `offset` gives retail's stack layout
// (point at 8(r1), offset at 24(r1), worldDir at 40(r1)).
struct vector3 {
    float x, y, z;

    vector3& operator+=(const vector3& v) { x += v.x; y += v.y; z += v.z; return *this; }
    vector3& operator-=(const vector3& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
    vector3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
};

extern "C" {
extern const float lbl_8027A600;
extern const vector3 lbl_8031E458;
vector3 WorldDirection__6CActorCFRC7vector3(void* actor, const vector3& v);
}

struct CPlayerObject {
    char pad0[2704];
    char* m_Pole;           // 2704 (actor, position at +72)
    char pad2708[4];
    vector3 m_LeftHand;     // 2712
    vector3 m_RightHand;    // 2724
};

extern "C" vector3 PositionBetweenHandsOnPole__13CPlayerObjectCFv(CPlayerObject* self)
{
    vector3 point;
    vector3 offset = self->m_RightHand;
    offset -= self->m_LeftHand;
    offset *= lbl_8027A600; // 0.5f
    point = self->m_LeftHand;
    point += offset;
    vector3 worldDir = WorldDirection__6CActorCFRC7vector3(self, lbl_8031E458);
    point += *(vector3*)(self->m_Pole + 72);
    point += worldDir;
    return point;
}
