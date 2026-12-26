// Vexx (GJXP51): installs the managers of the GameCube
// INFERRED: the file name, from the class.
// Range: 0x80201EE8 - 0x802020CC. Owns .rodata 0x80288F54-0x80288FF0.
// A source file of its own in the original: its constants begin with the strings of the shared headers. The file name is INFERRED.
#include "game/enemies_world_combat_tail_types.hpp"

// Strings of the inline functions in the shared headers. The code that used them is gone, but retail keeps one copy for each source file.
extern "C" {
extern const char lbl_80288F54[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80288F80[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80288F9C[] = "Filename not saved in release builds.";
extern const char lbl_80288FC4[] = "Blocking on an async load for CRC=%x.\n";

extern CAlphaManager* g_pAlphaManager;
extern CStreamingVideoManager* g_pStreamingVideoManager;
CMaterialManager* CreateMaterialManager__7CSystemFv();
CAlphaManager* CreateAlphaManager__7CSystemFv();
CFogManager* CreateFogManager__7CSystemFv();
CStreamingVideoManager* CreateStreamingVideoManager__7CSystemFv();
void InstallSkinFifo__12CDynamicMeshFUiUi(uint, uint);
void RemoveSkinFifo__12CDynamicMeshFv();

// 0x80201EE8 (88 bytes)
void sym_CSystem_Install() {
    CMaterialManager* materials = CreateMaterialManager__7CSystemFv();
    _g_pMaterialManager = materials;
    CAlphaManager* faces = CreateAlphaManager__7CSystemFv();
    g_pAlphaManager = faces;
    CFogManager* fog = CreateFogManager__7CSystemFv();
    _g_pFogManager = fog;
    CStreamingVideoManager* movies = CreateStreamingVideoManager__7CSystemFv();
    g_pStreamingVideoManager = movies;
    InstallSkinFifo__12CDynamicMeshFUiUi(0, 0);
}

// 0x80201F40 (92 bytes)
void Remove__7CSystemFv() {
    delete _g_pFogManager;
    _g_pFogManager = 0;
    RemoveSkinFifo__12CDynamicMeshFv();
}

// 0x80201F9C (60 bytes)
void Update__7CSystemFv() {
    GC_DRAW_Clear(lbl_8030AA38.clearColor);
    ENG_SetGlobalAlpha(lbl_8030AA38.globalAlpha);
}

// 0x80201FD8 (40 bytes): CreateMaterialManager
CMaterialManager* CreateMaterialManager__7CSystemFv() { return new CPS2MaterialManager; }

// 0x80202000 (76 bytes): CreateAlphaManager
CAlphaManager* CreateAlphaManager__7CSystemFv() { return new CPS2AlphaManager; }

// 0x8020204C (40 bytes): CreateFogManager
CFogManager* CreateFogManager__7CSystemFv() { return new CPS2FogManager; }

// 0x80202074 (88 bytes): CreateStreamingVideoManager
CStreamingVideoManager* CreateStreamingVideoManager__7CSystemFv() {
    CStreamingVideoManager* manager = new CPS2StreamingVideoManager;
    if (manager)
        manager->SetPresentMode(0);
    return manager;
}
}
