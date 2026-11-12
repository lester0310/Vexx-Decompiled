// NONMATCHING: 416/412 instructions (-16 bytes)
// BLOCKER: register-matrix
// NOTES: player_water_current | BLOCKED | 104/103 | register matrix (constant caching in FPRs)

#include "game/actor_internal.hpp"

// 0x80178398: Water current vector accumulation onto player position
extern "C" {
extern const float lbl_8027A568;
extern const float lbl_8027A56C;
extern const float lbl_8027A570;
extern const float lbl_8027A574;
extern const float lbl_8027A578;
extern const float lbl_8027A57C;
extern const float lbl_8027A580;

float fn_80251A60(void*, int);
int fn_80251790(void*, int);
float fn_8011750C(float, float, float, float);

struct WaterCurrent {
    int state;
    float timer;
    float value;
    float value2;
};

void fn_80178398(void* self, WaterCurrent* current, float amount)
{
    char* p = static_cast<char*>(self);
    if (current->state == 0)
        return;

    current->timer += amount;

    switch (current->state)
    {
    case 1:
    {
        float base = *reinterpret_cast<float*>(p + 0x3B0);
        float coef = fn_80251A60(p + 0x530, 11);
        if (coef > lbl_8027A56C)
        {
            coef = (coef - lbl_8027A56C) * lbl_8027A570;
            coef = coef * coef;
        }
        float v = base * coef;
        current->value = current->value < v ? v : current->value;
        current->value2 = fn_8011750C(lbl_8027A574, current->value,
                                      current->timer, lbl_8027A568);
        if (current->timer > lbl_8027A568)
        {
            current->state = 2;
            current->value2 = current->value;
            current->timer = lbl_8027A574;
        }
        break;
    }
    case 2:
        if (current->timer > lbl_8027A578)
        {
            current->state = 3;
            current->timer = lbl_8027A574;
        }
        break;
    case 3:
    {
        float scale = lbl_8027A57C;
        if (fn_80251790(p + 0x530, 11) == 0)
            scale = lbl_8027A580;
        current->value2 = fn_8011750C(current->value, lbl_8027A574,
                                      current->timer, scale);
        if (current->timer < scale)
            break;
        current->state = 0;
        current->value = lbl_8027A574;
        current->timer = lbl_8027A574;
        current->value2 = lbl_8027A574;
        break;
    }
    }
}
}
