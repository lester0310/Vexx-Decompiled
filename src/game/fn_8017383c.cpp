// Vexx (GJXP51) - 0x8017383C - 0x80173F94 (size 0x758)
//
// Moves the player along a wall it sneaks against: checks that the wall goes on in the direction of movement,
// switches to the peek state at a corner and to the idle state at an inner corner, and turns the player to the wall.
// PS2 name: CPlayerObject::WallSneakMoveAdvance(CActor&, float)
// Owns .rodata 0x8027A420-0x8027A440, so the float constants must stay literals. Member names are descriptive.

#include "game/player.hpp"

extern "C" float x_sqrt__Ff(float);

extern "C" {
extern vector3 lbl_8031E3C0; // eye offset

int fn_80197160(const CPlayerObject*, vector3 start, const vector3& direction, CCollision&); // WallToSneakAgainst
int fn_801733D8(const CPlayerObject*, const CCollision&);                                     // WallSneakMode
float x_acos__Ff(float);
float x_atan2__Fff(float, float);
float x_ModAngle2__Ff(float);
}

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

static inline float Yaw(const vector3& v) { return x_atan2__Fff(v.x, v.z); }

static inline vector3 Cross(const vector3& v_, const vector3& v) { return vector3(v_.y * v.z - v_.z * v.y, v_.z * v.x - v_.x * v.z, v_.x * v.y - v_.y * v.x); }

static inline bool SetLength(vector3& v, float newLength) {
    float length = v.Length();
    v *= length > 0.0f ? newLength / length : 0.0f;
    return length > 0.0f;
}

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

static inline int ModeOf(const CActor* actor) { return actor->m_mode.Get() != 0 ? actor->m_mode->m_current : 0; }

static inline radian3 Rotations(const CActor* actor) {
    if (actor->m_rotation.m_isQuaternion) {
        return CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    }
    return actor->m_rotation.m_angles;
}

static inline void TurnToDesiredYaw(CPlayerObject* player, float maxTurn) {
    float turn = maxTurn;
    if (player->m_yawStep != 0.0f) {
        radian3 rotations = Rotations(player);
        float yaw = rotations.y;
        float change = x_ModAngle2__Ff(player->m_yawStep);
        player->m_yawStep = change;
        if (maxTurn != 0.0f) {
            if (Abs(change) > maxTurn) {
                if (change < 0.0f) {
                    turn = -maxTurn;
                }
                player->m_yawStep = change - turn;
                yaw += turn;
            } else {
                yaw += change;
                player->m_yawStep = 0.0f;
            }
        } else {
            yaw += change;
        }
        rotations.y = yaw;
        player->SetRotations(rotations);
    }
}

extern "C" void WallSneakMoveAdvance__13CPlayerObjectFR6CActorf(CPlayerObject* self, float elapsed) {
    if (!self->unknown2124) {
        self->Fall(1);
        return;
    }
    vector3 direction(0.0f, 0.0f, 0.0f);
    vector3 up(0.0f, 1.0f, 0.0f);
    vector3 normal = self->m_wall.m_contact.m_normal;
    normal.y = 0.0f;
    if (ModeOf(self) == 231) {
        direction = Cross(up, normal);
    } else {
        direction = Cross(normal, up);
    }
    vector3 start = PositionOf(self);
    start.y += lbl_8031E3C0.y;
    vector3 backward = self->BackwardInWorld();
    SetLength(backward, 2.0f);
    vector3 step = direction;
    SetLength(step, 0.1f);
    start += step;
    if (!fn_80197160(self, start, backward, self->m_wall)) {
        self->SetMode(1);
        return;
    }
    vector3 ahead = PositionOf(self);
    ahead.y += lbl_8031E3C0.y;
    backward = direction;
    SetLength(backward, 0.5f);
    CCollision hit;
    if (fn_80197160(self, ahead, backward, hit)) {
        const vector3& aheadNormal = hit.m_contact.m_normal;
        const float limit = 0.7853982f;
        if (x_acos__Ff(self->m_wall.m_contact.m_normal.Dot(aheadNormal)) > limit) {
            self->SetMode(230);
            return;
        }
    } else {
        vector3 offset = direction;
        SetLength(offset, 0.5f);
        vector3 corner = ahead;
        corner += offset;
        vector3 toWall = self->BackwardInWorld();
        SetLength(toWall, 1.0f);
        if (!fn_80197160(self, corner, toWall, hit)) {
            int mode = 233;
            if (ModeOf(self) == 232) {
                mode = 234;
            }
            self->SetMode(mode);
            return;
        }
    }
    float yaw = Yaw(self->m_wall.m_contact.m_normal) + 3.1415927f;
    self->m_yawStep = x_ModAngle2__Ff(yaw - Rotations(self).y);
    TurnToDesiredYaw(self, self->m_parameters.fTurnSpeed * 0.017453292f * elapsed);
    int mode = fn_801733D8(self, self->m_wall);
    if (mode != ModeOf(self)) {
        self->SetMode(mode);
    }
}
