// player_cliff_climb_up (`UpdateDrowningTimersAndApplyAnyDamage__13CPlayerObjectFf`)
// The clamp helper is inlined while initializing `damage`, so `damage` gets
// the first frame slot (+8) and the helper's explicit max-argument frame
// (a, b, pad) follows it at +32..+56, which reproduces the retail 80-byte frame.

#include "game/CDamageInfo.hpp"

#include "game/player.hpp"

namespace x_std {
template <class T>
const T& max(const T& x, const T& y);
}

extern "C" {
extern const float lbl_80279F5C;
extern const float lbl_80279F60;
extern const float lbl_80279F64;
extern const float lbl_80279F68;

void* fn_80178218(CPlayerObject*);
void* fn_800D231C(void*);

static inline float ApplyClimbClamp(CPlayerObject* p, float current, float k) {
    struct
    {
        float a;
        float b;
        float pad[4];
    } fr;
    fr.a = current * lbl_80279F68;
    fr.b = k;
    float clamped = x_std::max(fr.a, fr.b);
    p->m_drowningTimer = clamped;
    p->unknown2096 = clamped;

    *reinterpret_cast<float*>(static_cast<char*>(fn_800D231C(p)) + 0x18) =
        lbl_80279F60;
    return k;
}

// 0x80169B70
}

void CPlayerObject::UpdateDrowningTimersAndApplyAnyDamage(float progress) {
    const float* pk = &lbl_80279F5C;
    void* result = fn_80178218(this);

    if (result == 0 || m_powerup == 3 ||
        m_powerup == 2)
    {
        m_drowningTimer = lbl_80279F60;
        unknown2096 = lbl_80279F60;
    }
    else
    {
        float current = m_drowningTimer;
        if (current == lbl_80279F60)
        {
            m_drowningRate = *pk;
            m_drowningTimer = lbl_80279F64;
            unknown2096 = lbl_80279F64;
        }
        else
        {
            float rate = m_drowningRate;
            float value =
                unknown2096 - progress * rate;
            unknown2096 = value;

            if (value <= lbl_80279F60)
            {
                float k = *pk;
                CDamageInfo damage(ApplyClimbClamp(this, current, k), 4);
                HandleDamage(damage, 1);
            }
        }
    }
}
