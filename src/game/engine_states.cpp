#include "game/view.hpp"

extern "C" {
    view* ENG_GetActiveView(void);
    void fn_80012200(float, float, float);
    void fn_80012624(float, float, float);
    void fn_80012AD8(float, float, float);
}

static int s_bENG_FogLocked = 0;

void fn_80013D28(void)
{
}

void fn_80013D2C(int mode)
{
}

void ENG_SetFogLocked(int bLocked)
{
    s_bENG_FogLocked = bLocked;
}

void fn_80013D48(float x, float y)
{
    fn_80012200(x, y, 1.0f);
}

void fn_80013D7C(float x, float y)
{
    fn_80012624(x, y, 1.0f);
}

void fn_80013DC0(float x, float y, float z)
{
    fn_80012624(x, y, z);
}

void fn_80013E24(float a)
{
    fn_80012AD8(0.0f, 0.0f, a);
}

void fn_80013E6C(void)
{
    fn_80013D28();
}

void fn_80013E98(void)
{
    view* v = ENG_GetActiveView();
    if (v) {
        float nearZ, farZ;
        v->GetZLimits(nearZ, farZ);
    }
}

void fn_80013FC4(void)
{
}

void fn_800142B8(void)
{
}
