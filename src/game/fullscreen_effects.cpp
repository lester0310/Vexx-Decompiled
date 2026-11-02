#include "game/view.hpp"

extern "C" {
    void ENG_GetResolution(int& width, int& height);
    view* ENG_GetActiveView(void);
    void ENG_SetAlphaBlendEnable(int);
    int ENG_GetAlphaBlendEnable(void);
    void ENG_Get2DClipArea(int&, int&, int&, int&);
    void fn_80013FC4(void);
    void fn_800142B8(void);
    void fn_800147E4(void);
}

// 0x80011A48: Fullscreen blur/matrix setup
void fn_80011A48(void)
{
}

// 0x80011B20: Transform / Viewport bounds computation
void fn_80011B20(void* param1, int param2)
{
    view* activeView = ENG_GetActiveView();
    if (activeView) {
        matrix4 v2w;
        activeView->GetV2WMatrix(v2w);
    }
}

// 0x80011F2C: Motion blur display passes
void fn_80011F2C(void)
{
    fn_80013FC4();
    fn_800142B8();
    fn_800147E4();
}

// 0x80012200: Radial blur coordinate projection
void fn_80012200(float x, float y, float radius)
{
    int w, h;
    ENG_GetResolution(w, h);
}

// 0x80012624: Radial blur multi-pass blending
void fn_80012624(float x, float y, float intensity)
{
    int w, h;
    ENG_GetResolution(w, h);
}

// 0x80012AD8: Prism edged blur rasterization
void fn_80012AD8(float x, float y, float amount)
{
    view* activeView = ENG_GetActiveView();
    if (activeView) {
        matrix4 v2w;
        activeView->GetV2WMatrix(v2w);
    }
}

// 0x80013184: Prism blur color channel offset
void fn_80013184(float amount)
{
    view* activeView = ENG_GetActiveView();
    if (activeView) {
        matrix4 v2w;
        activeView->GetV2WMatrix(v2w);
    }
}

// 0x800137F8: Shimmer / water warp fullscreen pass
void fn_800137F8(void)
{
    int w, h;
    ENG_GetResolution(w, h);
    int l, t, r, b;
    ENG_Get2DClipArea(l, t, r, b);
    fn_80011F2C();
    fn_80012624(0.0f, 0.0f, 0.0f);
}
