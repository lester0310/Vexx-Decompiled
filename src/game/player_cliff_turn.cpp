#include "game/player.hpp"

extern "C" {
extern const float lbl_80279F78;
extern const float lbl_80279F7C;
extern const float lbl_80279F80;
extern const float lbl_802A7A50;
extern const float lbl_802A7A54;
extern const float lbl_802A7B0C;

int FollowBehavior__13CJinxedCameraCFv(void*);

// 0x80169F58: Determine ledge corner turning and facing direction
}

float CPlayerObject::CurrentMaxHorizontalVelocity() const {
    int behavior = FollowBehavior__13CJinxedCameraCFv(
        m_level);
    if ((behavior & 0x10) != 0)
    {
        CActorMode* region = m_mode.Get();
        int regionId = 0;
        if (region != 0)
            regionId = *reinterpret_cast<int*>(region);
        if (regionId == 224)
        {
            bool active = m_miniGameAI != 0;
            if (active)
                return lbl_80279F78;
        }
    }

    float result = m_parameters.fDecelerateFromFullRunTime;
    if (m_timeSinceLanding < lbl_802A7A50)
    {
        bool bothZero =
            m_stickX == lbl_80279F7C
            && m_stickY == lbl_80279F7C;
        if (!bothZero)
            result = lbl_802A7A54;
    }

    CActorMode* region2 = m_mode.Get();
    int regionId2 = 0;
    if (region2 != 0)
        regionId2 = *reinterpret_cast<int*>(region2);
    if (regionId2 == 25)
    {
        float limit = m_horizontalSpeed;
        result = lbl_802A7B0C;
        float speed = m_parameters.fMaxHVelocityRun;
        if (limit > speed)
            result = result * lbl_80279F80;
    }

    return result;
}
