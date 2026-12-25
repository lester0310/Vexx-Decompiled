#include "game/player.hpp"

extern "C" {
extern const float fPLAYER_POLE_CLIMB_HAND_SPEED_PER_SECOND;
extern const float lbl_8027A2CC;
extern const float lbl_8027A2D0;
extern const float lbl_8027A2D4;
extern const float lbl_8027A2D8;
extern const float lbl_8027A2DC;
extern const float lbl_8027A2E0;

}

void CPlayerObject::MoveActiveHandPoleClimbing(float dt) {
    float f31 = fPLAYER_POLE_CLIMB_HAND_SPEED_PER_SECOND * dt;
    float f1 = Mesh()->GetCurrentAnimationTime();

    CActorMode* pMode = m_mode.Get();
    int mode = 0;
    if (pMode != 0)
        mode = pMode->m_current;

    if (mode == 73) {
        if (f1 > lbl_8027A2CC && f1 < lbl_8027A2D0)
            return;
        if (f1 > lbl_8027A2D4 && f1 < lbl_8027A2D8)
            return;
    }

    if (m_stickY > lbl_8027A2DC) {
        f31 = -f31;
    }

    if (f31 < lbl_8027A2DC) {
        int idx = m_movingHand;
        CActor* p2704 = m_pole;
                float limit = p2704->m_scale.y * lbl_8027A2E0;
        float cur = unknown2712[idx].y;
        float neg_limit = -limit;
        if (cur + f31 < neg_limit) {
            f31 = neg_limit - cur;
        }
    } else {
        int idx = m_movingHand;
        CActor* p2704 = m_pole;
                float limit = p2704->m_scale.y * lbl_8027A2E0;
        float cur = unknown2712[idx].y;
        if (cur + f31 > limit) {
            f31 = limit - cur;
        }
    }

    unknown2712[0].y += f31;
    unknown2712[1].y += f31;
}
