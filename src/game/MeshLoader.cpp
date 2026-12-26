// Vexx (GJXP51) - Mesh files: loading by type
// Range: 0x801F787C - 0x801F7DBC (1344 bytes, 5 functions). Owns .rodata 0x802886E0-0x8028874C.
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CacheManager* m_MemoryManager__11CMeshLoader __attribute__((aligned(8))) = 0;

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80288670[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028869C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802886B8[] = "Filename not saved in release builds.";
}

extern "C" {
void* LoadResource__11CMeshLoaderFP3IffiScPUi(Iff* iff, int argument1, int argument2, int* sizeOut) {
    int type = -1;
    CacheManager* manager;
    StaticMeshResource* resource = 0;
    int size = 0;
    void* handle = 0;
    seekChunk__3IffFPCci(iff, "TYPE", 1);
    readS32__3IffFPii(iff, &type, 1);
    exitChunk__3IffFv(iff);
    switch (type) {
        case 1:
            size = 200;
            manager = m_MemoryManager__11CMeshLoader;
            handle = manager->AllocateCounted(200, "C:/Projects/NewTech/Shared/System/GC/Render/MeshLoader.cpp", 67);
            __ct__19CStaticMeshResourceFv(static_cast<Argument0_fn_801FA5A4*>(manager->Resolve(handle)));
            resource = static_cast<StaticMeshResource*>(m_MemoryManager__11CMeshLoader->Resolve(handle));
            resource->Slot2(iff, argument1, argument2);
            break;
        case 2:
            size = 164;
            manager = m_MemoryManager__11CMeshLoader;
            handle = manager->AllocateCounted(164, "C:/Projects/NewTech/Shared/System/GC/Render/MeshLoader.cpp", 75);
            __ct__20CDynamicMeshResourceFv(manager->Resolve(handle));
            resource = static_cast<StaticMeshResource*>(m_MemoryManager__11CMeshLoader->Resolve(handle));
            resource->Slot2(iff, argument1, argument2);
            break;
        case 3:
            break;
    }
    resource->type = type;
    if (sizeOut) *sizeOut = size;
    return handle;
}

void CreateWater__11CMeshLoaderFv() {
    *reinterpret_cast<int*>(__ct__10CWaterMeshFv(operator new(360))) = 3;
}

void Unload__11CMeshLoaderFP5CMesh(Argument0_fn_801F7AD8* argument0) {
    if (argument0 != 0) {
        argument0->Slot1(3);
    }
}

int CreateFromResource__11CMeshLoaderFP13CMeshResource(Argument0_fn_801F7B18* argument0) {
    int value74r3 = 0;
    switch (argument0->field32) {
        case 1: {
            value74r3 = __ct__11CStaticMeshFP13CMeshResource(static_cast<Argument0_fn_801FA7B8*>(operator new(360)), argument0);
            break;
        }
        case 2: {
            value74r3 = __ct__12CDynamicMeshFP13CMeshResource(operator new(1008), argument0);
            break;
        }
        case 3: {
            value74r3 = __ct__10CWaterMeshFv(operator new(360));
            break;
        }
    }
    return value74r3;
}

// Name INFERRED (not recovered): describes what the code does.
void LoadViewMatrix__FRC7matrix4i(const WorldMatrix& world, int) {
    WorldMatrix viewMatrix, m;
    float out[12];
    GetW2VMatrix__4viewFR7matrix4(ENG_GetActiveView__Fv(), viewMatrix);
    m = MulAffine(viewMatrix, world);
    MakeViewRotation(out, m);
    GXLoadPosMtxImm(out, 18);
}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_80288724[] = "Blocking on an async load for CRC=%x.\n";
}
