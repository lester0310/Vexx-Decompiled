// Vexx (GJXP51) - Motion blur effect: drawing
// Range: 0x801F10D4 - 0x801F16C8 (1524 bytes, 1 function)
// Built with -mps-float.
#include "game/minigame_decls.hpp"

extern "C" {
// 0x801F10D4 (1524 bytes)
void fn_801F10D4(MotionBlurEffect* self) {
    if (!self->IsActive())
        return;
    beginMaterials();
    updateFog();
    fn_80011F2C(0x05555333);
    beginMaterials();
    fn_8002E6E8(1);
    if (ScreenCopies::Get()->Screen()) {
        fn_8002CE7C(ScreenCopies::Get()->Screen(), 0);
        fn_8002A56C(1);
        fn_8002A29C(0, 1, 4, 60, 0, 125);
        fn_8002E50C(0, 0, 0, 4);
        fn_8002DCE4(0, 0);
        ENG_SetAlphaBlendEnable__Fi(1);
        fn_8002EB50(1, 7, 1);
        fn_8002E9CC(1, 4, 5, 3);
        fn_8002AED4(0);
        ScreenBitmap* target = getRenderTarget();
        float u0, v0, u1, v1;
        if (!self->cameras.empty()) {
            for (ScreenCamera** item = self->cameras.begin(); item != self->cameras.end(); ++item) {
                ScreenCamera* camera = *item;
                if (!self->user || self->user->Uses(camera)) {
                    view seen;
                    seen = camera->View();
                    int left, top, right, bottom;
                    seen.GetViewport(left, top, right, bottom);
                    float x0 = left;
                    float y0 = top;
                    float x1 = right;
                    float y1 = bottom;
                    float width = x1 - x0;
                    float height = y1 - y0;
                    float scaleX = 1.0f / target->Width();
                    float scaleY = 1.0f / target->Height();
                    u0 = x0;
                    v0 = y0;
                    u1 = x1;
                    v1 = y1;
                    fn_801F16C8(self, u0 * scaleX, v0 * scaleY, u1 * scaleX, v1 * scaleY, width, height, x0, y0);
                }
            }
        } else {
            float width = target->Width();
            float height = target->Height();
            u0 = v0 = 0.0f;
            u1 = v1 = 1.0f;
            fn_801F16C8(self, u0, v0, u1, v1, width, height, 0.0f, 0.0f);
        }
        fn_8002EB50(1, 3, 1);
        fn_8002E9CC(1, 4, 5, 0);
        ENG_SetAlphaBlendEnable__Fi(0);
        beginMaterials();
        ScreenCopies::Get()->isCurrent = 0;
        fn_801F6988(ScreenCopies::Get(), 1, 0, 0, 0, 0);
        ScreenCopies::Get()->isCurrent = 1;
    }
}
}
