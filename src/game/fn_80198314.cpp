// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
int FollowBehavior__13CJinxedCameraCFv(void*);

}

CActor* CPlayerObject::GetMiniGameAI() const {
    if (FollowBehavior__13CJinxedCameraCFv(m_level) & 0x10) {
        return static_cast<CActor*>(m_miniGameAI);
    }
    return 0;
}
