// NONMATCHING: 300/304 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: ## player_cliff_climb_up (`fn_80169B70`)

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

// 0x80169B70
void fn_80169B70(void* player, float progress)
{
    char* p = static_cast<char*>(player);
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
            *reinterpret_cast<float*>(p + 0x82C) = lbl_80279F5C;
            *reinterpret_cast<float*>(p + 0x830) = lbl_80279F64;
            *reinterpret_cast<float*>(p + 0x828) = lbl_80279F64;
        }
        else
        {
            float rate = *reinterpret_cast<float*>(p + 0x82C);
            float value =
                *reinterpret_cast<float*>(p + 0x830) - progress * rate;
            *reinterpret_cast<float*>(p + 0x830) = value;

            if (value <= lbl_80279F60)
            {
                float clamped =
                    x_std::max(current * lbl_80279F68, lbl_80279F5C);
                *reinterpret_cast<float*>(p + 0x828) = clamped;
                *reinterpret_cast<float*>(p + 0x830) = clamped;

                *reinterpret_cast<float*>(
                    static_cast<char*>(fn_800D231C(p)) + 0x18) =
                    lbl_80279F60;

                CDamageInfo damage(lbl_80279F5C, 4);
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
