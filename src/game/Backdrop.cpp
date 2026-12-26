// Vexx (GJXP51) - Backdrop
// Range: 0x80208A08 - 0x80208C54.
#include "game/blend_backdrop_hud_types.hpp"

extern "C" {
extern void* __vt__9CBackdrop[];
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void Render__6CActorFv(CActor*);
void SetGlobalRenderFlags__5CGameFUi(CGame*, unsigned int);
void Initialize__9CBackdropFv(CActor*);

// 0x80208A08: constructor of CBackdrop
CActor* __ct__9CBackdropFPCcPCcPCc(CActor* self, const char* name, const char* type, const char* path) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, type, path);
    SetTable(self, __vt__9CBackdrop);
    Initialize__9CBackdropFv(self);
    return self;
}

// 0x80208A4C: destructor
void __dt__9CBackdropFv(CActor* self, int flags) {
    SetTable(self, __vt__9CBackdrop);
    Initialize__9CBackdropFv(self);
    __dt__6CActorFv(self, flags);
}

// 0x80208A94: Initialize
void Initialize__9CBackdropFv(CActor* self) {
    SetRenderOrder__6CActorFSc(self, -100);
    self->renderFlags |= 0x2000;
}

// 0x80208AD0: GetCurrentCameraPosition
void GetCurrentCameraPosition__9CBackdropFR7vector3(const CActor* self, vector3& out) { CameraPosition<EarlierZero>(self, out); }

// 0x80208B54: keeps the backdrop around the camera
void fn_80208B54(CActor* self) {
    vector3 position;
    CameraPosition<Zero>(self, position);
    SetPosition__6CActorFRC7vector3(self, position);
}

// 0x80208BE8: Render
void Render__9CBackdropFv(CActor* self) {
    self->PlaceAtCamera();
    unsigned int flags = _g_Game->renderFlags;
    SetGlobalRenderFlags__5CGameFUi(_g_Game, 0x35000000);
    Render__6CActorFv(self);
    SetGlobalRenderFlags__5CGameFUi(_g_Game, flags);
}
}
