#include "game/player.hpp"

struct CJinxedGame {
    char unknown0[340];
    int unknown340;
};

extern "C" {
extern const float lbl_80279F10;
extern CJinxedGame* _g_JinxedGame;

int FollowBehavior__13CJinxedCameraCFv(void*);
void fn_80177EDC(CPlayerObject*);

// 0x80168DB8: Check camera behavior relative to cliff/ledge state
}

void CPlayerObject::ManageBattleCam() {
    int behavior = FollowBehavior__13CJinxedCameraCFv(
        m_level);
    if ((behavior & 0x10) != 0)
        return;

    int flags = m_battleCamIsOn;

    if (flags == 0)
    {
        CActorMode* region = m_mode.Get();
        int regionId = 0;
        if (region != 0)
            regionId = region->m_current;
        if (regionId != 27)
            goto afterCamera;
    }

    {
        CActorHealth* pVec = m_health.Get();
        bool skip = pVec == 0 || pVec->m_health <= lbl_80279F10;
        if (!skip)
        {
            if (_g_JinxedGame->unknown340 != 0)
            {
                fn_80177EDC(this);
                return;
            }
        }
    }

afterCamera:
    if (GetJinxedCamera() != 0)
    {
        GetJinxedCamera()->RemoveAllActorsToKeepInView();
    }
}
