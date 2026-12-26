// Vexx (GJXP51) - CBackdrop: an actor that stays around the camera, such as the sky
// Range: 0x80208A08 - 0x80208C54 (588 bytes, 6 functions). Owns .rodata 0x80289CCC-0x80289CD4 (two zeros), so they must stay literals.
#include "game/backdrop_actor.hpp"
#include "game/camera.hpp"

class CGame {
public:
    void SetGlobalRenderFlags(unsigned int flags);

    char unknown0[184];
    unsigned int m_globalRenderFlags;  // 184
};
extern CGame* _g_Game;

// The place of the camera that renders now. Through a portal the view stands somewhere else.
inline void GetViewPosition(const CCamera& camera, vector3& position) {
    if (camera.m_renderKind)
        position = camera.m_level->m_renderCamera->m_portalPosition;
    else
        position = camera.m_position;
}
inline void GetCameraPosition(const CBackdrop& backdrop, vector3& position) {
    if (backdrop.m_level && backdrop.m_level->m_renderCamera)
        GetViewPosition(*backdrop.m_level->m_renderCamera, position);
    else
        position.x = position.y = position.z = 0.0f;
}

// 0x80208A08
CBackdrop::CBackdrop(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) {
    Initialize();
}

// 0x80208A4C
CBackdrop::~CBackdrop() { Initialize(); }

// 0x80208A94
void CBackdrop::Initialize() {
    SetRenderOrder(-100);
    m_privateSettings |= 0x2000;
}

// 0x80208AD0
void CBackdrop::GetCurrentCameraPosition(vector3& position) { GetCameraPosition(*this, position); }

// 0x80208B54
void CBackdrop::UpdatePosition() {
    vector3 position;
    GetCameraPosition(*this, position);
    SetPosition(position);
}

// 0x80208BE8
void CBackdrop::Render() {
    UpdatePosition();
    unsigned int flags = _g_Game->m_globalRenderFlags;
    _g_Game->SetGlobalRenderFlags(0x35000000);
    CActor::Render();
    _g_Game->SetGlobalRenderFlags(flags);
}
