#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF0C;

int FollowBehavior__13CJinxedCameraCFv(void*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);

}

void CPlayerObject::UpdateCrushResponse(float dt) {
    if (!(m_crushTimer > lbl_8027CF0C)) {
        return;
    }
    float rem = m_crushTimer - dt;
    m_crushTimer = rem;
    if (!(rem <= lbl_8027CF0C)) {
        return;
    }
    if ((FollowBehavior__13CJinxedCameraCFv(m_level) & 0x10) != 0) {
        return;
    }
    link__t8safe_ptr1Z6CActorP6CActor(&unknown3472, 0);
    m_privateSettings &= ~2;
}
