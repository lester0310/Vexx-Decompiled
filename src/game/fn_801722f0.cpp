#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A348;
extern const float lbl_8027A34C;
}

static inline bool IsNull(const CPlayerObject* player) {
    return player->m_mode.Get() == 0;
}

static inline int GetMode(const CPlayerObject* player) {
    return IsNull(player) ? 0 : player->m_mode->m_current;
}

static inline float GetSubFloat(const CPlayerObject* player) {
    return !IsNull(player) ? player->m_mode->m_time : lbl_8027A348;
}

void CPlayerObject::ThrowActorAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2124 != 0)
        self->ReduceVelocity(time);

    if (GetMode(self) == 13)
    {
        int flag = (self->m_carried != 0);
        if (flag != 0)
            self->ThrowCarriedActor();
    }
    else
    {
        if (GetSubFloat(self) >= lbl_8027A34C)
        {
            int flag = (self->m_carried != 0);
            if (flag != 0)
                self->ThrowCarriedActor();
        }
    }

    if (self->m_animationHasEnded != 0)
    {
        self->SetMode(1);
    }
}
