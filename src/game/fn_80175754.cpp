// Vexx (GJXP51) - Span Area 1: GrabCliff__13CPlayerObjectFP6CActorRC10CCollision
// Address: 0x80175754 - 0x80175974 (size 0x220)
// Symbol: GrabCliff__13CPlayerObjectFP6CActorRC10CCollision
// PS2 counterpart (suggested): CPlayerObject::GrabCliff(CActor*, const CCollision&, float)
//   at 0x00170FE0 (tools/ref/vexx_ps2). The GC build ignores its CActor* arg.

#include "game/player.hpp"

static inline int StateOf(const CPlayerObject* player) { return player->m_mode.Get() ? player->m_mode->m_current : 0; }

extern "C" {
extern const float lbl_802A7A7C;   // 0.5f (.data)
extern const vector3 lbl_8031ECF4; // zeroed vector (.bss)

int CanIGrabAWall__12CPlayerClimbFv(void*);                                // CanIGrabAWall
int Start__12CWallClimberFRC10CCollision(void*, const void*);                   // CWallClimber::Start
int Move__12CWallClimberFffRC7vector3(void*, float, float, const vector3&);  // CWallClimber::Move
void OrientPlayerOnCliff__13CPlayerObjectFv(void*);

}

int CPlayerObject::GrabCliff(CActor* actor, const CCollision& collision, float) {
    if (unknown2196 > 0.0f) {
        return 0;
    }

    if (StateOf(this) == 42 || unknown2124 != 0) {
        return 0;
    }

    if (JinxCanStandHere() != 0) {
        return 0;
    }

    SetCollides(0);

    // Is this &collision grabbable?
    CMaterial* material = collision.m_material;
    if (material != 0 &&
        ((material->m_flags & 4) != 0 ||
         (collision.m_face != 0 &&
          collision.m_face->m_flags & 8) != 0)) {
        if (CanIGrabAWall__12CPlayerClimbFv(m_climb) != 0) {
            SetMode(52);
        }
        SetCollides(1);
        return 1;
    }

    if (Start__12CWallClimberFRC10CCollision(m_leftClimber, &collision) == 0 ||
        Start__12CWallClimberFRC10CCollision(m_rightClimber, &collision) == 0) {
        SetCollides(1);
        return 0;
    }

    int grabbed = 1;
    float spread = lbl_802A7A7C * 0.5f;
    Move__12CWallClimberFffRC7vector3(m_leftClimber, -spread, 0.0f, lbl_8031ECF4);
    Move__12CWallClimberFffRC7vector3(m_rightClimber, spread, 0.0f, lbl_8031ECF4);

    unknown2660 = 2;
    OrientPlayerOnCliff__13CPlayerObjectFv(this);

    SetMode(49);

    vector3 climberPos = GetPositionBetweenClimbers();
    const vector3& grabPos = climberPos;
    const vector3& playerPos = m_position;
    vector3 delta = grabPos - playerPos;
    Move(delta, 0, 0);

    SetCollides(1);
    unknown2832 = grabbed;
    unknown2836 = grabbed;
    return 1;
}
