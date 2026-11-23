// NONMATCHING: 416/412 instructions (-16 bytes)
// BLOCKER: register-matrix
// NOTES: player_water_current | BLOCKED | 104/103 | register matrix (constant caching in FPRs)

#include "game/actor_internal.hpp"

// 0x80178398: Water current vector accumulation onto player position
extern "C" {
extern float lbl_8027A568;
extern float lbl_8027A56C;
extern float lbl_8027A570;
extern float lbl_8027A574;
extern float lbl_8027A578;
extern float lbl_8027A57C;
extern float lbl_8027A580;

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
    char* p = static_cast<char*>(self); volatile char reservation[8];
    if (*(int*)((char*)current) == 0)
        return;

    *(float*)((char*)current+4) += amount;

    switch (*(int*)((char*)current))
    {
    case 1:
    {
        float base = *reinterpret_cast<float*>(p + 0x3B0);
        const float* threshold=&lbl_8027A56C;
        const float* duration=&lbl_8027A568;
        float coef = fn_80251A60(p + 0x530, 11);
        if (coef > *threshold)
        {
            coef -= *threshold;
            coef *= lbl_8027A570;
            coef = coef * coef;
        }
        float v = base * coef;
        *(float*)((char*)current+8) = *(float*)((char*)current+8) >= v ? *(float*)((char*)current+8) : v;
        *(float*)((char*)current+12) = fn_8011750C(lbl_8027A574, *(float*)((char*)current+8),
                                      *(float*)((char*)current+4), *duration);
        if (*(float*)((char*)current+4) > *duration)
        {
            *(int*)((char*)current) = 2;
            *(float*)((char*)current+12) = *(float*)((char*)current+8);
            *(float*)((char*)current+4) = lbl_8027A574;
        }
        break;
    }
    case 2:
        if (*(float*)((char*)current+4) > lbl_8027A578)
        {
            *(int*)((char*)current) = 3;
            *(float*)((char*)current+4) = lbl_8027A574;
        }
        break;
    case 3:
    {
        float scale = lbl_8027A57C;
        if (fn_80251790(p + 0x530, 11) == 0)
            scale = lbl_8027A580;
        *(float*)((char*)current+12) = fn_8011750C(*(float*)((char*)current+8), lbl_8027A574,
                                      *(float*)((char*)current+4), scale);
        if (!(*(float*)((char*)current+4) >= scale))
            break;
        *(int*)((char*)current) = 0;
        float zero=lbl_8027A574;
        *(float*)((char*)current+4)=zero; *(float*)((char*)current+12)=zero; *(float*)((char*)current+8)=zero;
        break;
    }
    }
}
}
