// Vexx (GJXP51) - 0x80175974 - 0x80175A7C (size 0x108)

#include "game/player.hpp"

extern "C" {
extern const vector3 m_Upward__6CActor;
extern const float lbl_8027A4B0;

void* Move__12CWallClimberFffRC7vector3(void*, vector3*, float, float);

class CWallClimber {
public:
    vector3 Normal();
};

void* MoveActiveHandClimbing__13CPlayerObject(CPlayerObject* self, const vector3* pos) {
    CWallClimber** climbers = &self->m_leftClimber;
    CWallClimber* climber = climbers[self->m_movingHand];
    self->SetCollides(0);
    vector3 n = climber->Normal();
    vector3 c = m_Upward__6CActor.Cross(n);
    vector3 b = n.Cross(c);
    float len = b.LengthSquared();
    if (len < lbl_8027A4B0) {
        return 0;
    }
    void* result = Move__12CWallClimberFffRC7vector3(climber, &b, pos->x, pos->y);
    self->SetCollides(1);
    return result;
}
}
