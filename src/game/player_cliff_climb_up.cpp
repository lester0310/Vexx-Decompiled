// player_cliff_climb_up (`UpdateDrowningTimersAndApplyAnyDamage__13CPlayerObjectFf`)
// The clamp helper is inlined while initializing `damage`, so `damage` gets
// the first frame slot (+8) and the helper's explicit max-argument frame
// (a, b, pad) follows it at +32..+56, which reproduces the retail 80-byte frame.

#include "game/CDamageInfo.hpp"

namespace x_std
{
    template<class T>
    const T& max(const T& x, const T& y);
}

extern "C" {
extern const float lbl_80279F5C;
extern const float lbl_80279F60;
extern const float lbl_80279F64;
extern const float lbl_80279F68;

void* fn_80178218(void*);
void* fn_800D231C(void*);

static inline float ApplyClimbClamp(char* p, float current, float k)
{
    struct
    {
        float a;
        float b;
        float pad[4];
    } fr;
    fr.a = current * lbl_80279F68;
    fr.b = k;
    float clamped = x_std::max(fr.a, fr.b);
    *reinterpret_cast<float*>(p + 0x828) = clamped;
    *reinterpret_cast<float*>(p + 0x830) = clamped;

    *reinterpret_cast<float*>(static_cast<char*>(fn_800D231C(p)) + 0x18) =
        lbl_80279F60;
    return k;
}

// 0x80169B70
void UpdateDrowningTimersAndApplyAnyDamage__13CPlayerObjectFf(void* player, float progress)
{
    char* p = static_cast<char*>(player);
    const float* pk = &lbl_80279F5C;
    void* result = fn_80178218(p);

    if (result == 0 || *reinterpret_cast<int*>(p + 0x8AC) == 3 ||
        *reinterpret_cast<int*>(p + 0x8AC) == 2)
    {
        *reinterpret_cast<float*>(p + 0x828) = lbl_80279F60;
        *reinterpret_cast<float*>(p + 0x830) = lbl_80279F60;
    }
    else
    {
        float current = *reinterpret_cast<float*>(p + 0x828);
        if (current == lbl_80279F60)
        {
            *reinterpret_cast<float*>(p + 0x82C) = *pk;
            *reinterpret_cast<float*>(p + 0x828) = lbl_80279F64;
            *reinterpret_cast<float*>(p + 0x830) = lbl_80279F64;
        }
        else
        {
            float rate = *reinterpret_cast<float*>(p + 0x82C);
            float value =
                *reinterpret_cast<float*>(p + 0x830) - progress * rate;
            *reinterpret_cast<float*>(p + 0x830) = value;

            if (value <= lbl_80279F60)
            {
                float k = *pk;
                CDamageInfo damage(ApplyClimbClamp(p, current, k), 4);
                char* vtbl = *reinterpret_cast<char**>(p + 0x260);
                short offset = *reinterpret_cast<short*>(vtbl + 0x1D8);
                void (*handler)(void*, CDamageInfo*, int) =
                    *reinterpret_cast<void (**)(void*, CDamageInfo*, int)>(
                        vtbl + 0x1DC);
                handler(p + offset, &damage, 1);
            }
        }
    }
}
}
