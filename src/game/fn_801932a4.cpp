// Vexx (GJXP51) - Span Area 1: fn_801932a4
// Address: 0x801932A4 - 0x8019331C (size 0x78)
// Symbol: HandleAllResourcesLoaded__13CPlayerObjectFP9CGeometry (HandleAllResourcesLoaded__13CPlayerObjectFP9CGeometry)

#include "game/player.hpp"

extern "C" {
extern void* _g_pMaterialManager;

void* GetBaseRenderStageFromMaterial__16CMaterialManagerCFii(void*, int, int);

}

void CPlayerObject::HandleAllResourcesLoaded(CGeometry* geometry) {
    CActor::HandleAllResourcesLoaded(geometry);
    InitializeBoneOverrides();
    CMesh* res = Mesh();

    int material = res->fn_800FB8F4(0);
    m_flashTexture = (*(short*)((char*)(GetBaseRenderStageFromMaterial__16CMaterialManagerCFii(_g_pMaterialManager, material, 0)) + 8)) - 1;
}
