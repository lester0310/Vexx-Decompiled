#include "game/player.hpp"

extern "C" {
void EndAttack__13CPlayerObject(void* self);
extern void* _g_JinxedGame;
void Clear__20CRecentPlayerAttacks(void*);
void fn_800CCCBC(void*, int);

}

int CPlayerObject::SetMode(int attackId) {
    EndAttack__13CPlayerObject(this);
    m_animationMode = 0;
    if (attackId == 0x81) {
        switch (m_powerup) {
        case 3:
            attackId = 0xCF;
            break;
        case 2:
            attackId = 0xD0;
            break;
        case 1:
            attackId = 0xCE;
            break;
        default:
            return 0;
        }
    }

    if (CActor::SetMode(attackId)) {
        unknown2612 = 0;
        Clear__20CRecentPlayerAttacks(m_recentAttacks);
        SetModeData(GetModeData(static_cast<eMascotAIMode>(attackId)));
        SetCollisionForMode();

        char* game = *(char**)&_g_JinxedGame;
        if (*(int*)(game + 0x110) != 0) {
            CActorMode* actor = m_mode.Get();
            int actorKind = 0;
            if (actor != 0) {
                actorKind = actor->m_current;
            }
            fn_800CCCBC(this, actorKind);
        }
        return 1;
    }
    return 0;
}
