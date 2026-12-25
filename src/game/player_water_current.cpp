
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

float Measure__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);
int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);
float FloatCosBlend__Fffff(float, float, float, float);

struct WaterCurrent {
    int state;
    float timer;
    float value;
    float value2;
};

// Byte-offset field accesses preserve the retail alias dependencies.
void fn_80178398(void* self, WaterCurrent* current, float amount)
{
    char* p = static_cast<char*>(self);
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
        float coef = Measure__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(p + 0x530, 11);
        if (coef > *threshold)
        {
            coef -= *threshold;
            coef *= lbl_8027A570;
            coef = coef * coef;
        }
        float v = base * coef;
        *(float*)((char*)current+8) = *(float*)((char*)current+8) >= v ? *(float*)((char*)current+8) : v;
        *(float*)((char*)current+12) = FloatCosBlend__Fffff(lbl_8027A574, *(float*)((char*)current+8),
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
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(p + 0x530, 11) == 0)
            scale = lbl_8027A580;
        *(float*)((char*)current+12) = FloatCosBlend__Fffff(*(float*)((char*)current+8), lbl_8027A574,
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
