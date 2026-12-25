// CActor: transparency.
#include "game/actor.hpp"

extern const float lbl_80267CC0;  // 1.0

void CActor::SetAlpha(float alpha) {
    short pad;  // retail reserves 8 more bytes of the stack; what used them left no instructions
    (void)&pad;
    if (!m_drawInfo.Get()) {
        if (alpha != lbl_80267CC0) {
            m_drawInfo.Set(new CActorDrawInfo);
            m_drawInfo->m_alpha = alpha;
        }
    } else {
        m_drawInfo->m_alpha = alpha;
    }
}
