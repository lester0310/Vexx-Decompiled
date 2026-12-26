// Vexx (GJXP51) - StaticMeshBase
// Range: 0x8020D2E4 - 0x8020D48C.
#include "game/mesh_base_types.hpp"

extern const char lbl_80289FF4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028A020[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028A03C[40] = "Filename not saved in release builds.";

struct MeshMaterial {
    int unknown0[5];
    unsigned int flags;             // 20
};
struct MaterialManager {
    char unknown0[5136];
    MeshMaterial* materials[1];     // 5136
    void SetFlags(int index, unsigned int flags) {
        if (index >= 0) {
            MeshMaterial* material = materials[index];
            if (material)
                material->flags |= flags;
        }
    }
    void ClearFlags(int index, unsigned int flags) {
        if (index >= 0) {
            MeshMaterial* material = materials[index];
            if (material)
                material->flags &= ~flags;
        }
    }
};

struct StaticMeshResource {
    int unknown0[4];
    x_std::vector<SubMesh> parts;   // 16
    int MaterialOf(int index) const { return index >= 0 ? Part(parts, index).material : -1; }
    int NextOf(int index) const { return Part(parts, index).next; }
};
class CStaticMeshBase : public CMesh {
public:
    StaticMeshResource* resource;   // 92
};

extern "C" {
extern MaterialManager* _g_pMaterialManager;
extern void* __vt__15CStaticMeshBase[];
void __ct__5CMeshFP13CMeshResource(CStaticMeshBase*, StaticMeshResource*);

// 0x8020D2E4: turns the glow of a chain of parts on or off
void SetMaterialVisibility__15CStaticMeshBaseFif(CStaticMeshBase* self, int part, float amount) {
    if (part < 0)
        return;
    StaticMeshResource* resource = self->resource;
    if (!resource)
        return;
    if (amount > 0.0f) {
        for (; part != -1; part = resource->NextOf(part))
            _g_pMaterialManager->SetFlags(resource->MaterialOf(part), 0x800);
    } else {
        for (; part != -1; part = resource->NextOf(part))
            _g_pMaterialManager->ClearFlags(resource->MaterialOf(part), 0x800);
    }
}

// 0x8020D410: constructor
CStaticMeshBase* __ct__15CStaticMeshBaseFP13CMeshResource(CStaticMeshBase* self, StaticMeshResource* resource) {
    __ct__5CMeshFP13CMeshResource(self, resource);
    self->resource = resource;
    *reinterpret_cast<void***>(&self->unknown8[80]) = __vt__15CStaticMeshBase;
    return self;
}

// 0x8020D454
int GetLocalMaterialIndexByName__15CStaticMeshBaseCFPCc(CStaticMeshBase* self, const char* name) {
    return self->resource ? find__Q25x_std7stringsCFPCci(self->resource, name, 0) : -1;
}
}

extern const char lbl_8028A068[] = "Blocking on an async load for CRC=%x.\n";
