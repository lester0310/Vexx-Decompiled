// CStaticMeshBase: the part of a mesh without a skeleton that is the same on all consoles
// Range: 0x8020D2E4 - 0x8020D48C.
#pragma implementation "static_mesh_base.hpp"
#define STATIC_MESH_BASE_SOURCE
#include "game/static_mesh_base.hpp"

extern "C" {
extern const char lbl_80289FF4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028A020[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028A03C[40] = "Filename not saved in release builds.";
int find__Q25x_std7stringsCFPCci(const void* names, const char* name, int start);
}

struct Material {
    char unknown0[20];
    unsigned int m_flags;           // 20
};
class CMaterialManager {
public:
    void AddFlags(int number, unsigned int flags) {
        if (number >= 0) {
            Material* material = m_materials[number];
            if (material) material->m_flags |= flags;
        }
    }
    void RemoveFlags(int number, unsigned int flags) {
        if (number >= 0) {
            Material* material = m_materials[number];
            if (material) material->m_flags &= ~flags;
        }
    }

    char unknown0[5136];
    Material* m_materials[1];       // 5136
};
extern CMaterialManager* _g_pMaterialManager;

// An entry of CMaterialList
struct MeshMaterial {
    int unknown0;
    int m_number;                   // 4: in the material manager
    int unknown8;
    int m_next;                     // 12: -1 for the last one of a chain
};
// x_std::vector<MeshMaterial>
struct MeshMaterials {
    const MeshMaterial& operator[](unsigned int index) const { return m_first[index]; }

    int m_allocator;
    MeshMaterial* m_first;
    MeshMaterial* m_last;
    MeshMaterial* m_end;
};
static inline const MeshMaterials& MaterialsOf(const CMeshResource* resource) {
    return reinterpret_cast<const MeshMaterials&>(resource->m_materials.m_entries);
}
static inline int NumberOf(const CMeshResource* resource, int index) { return index >= 0 ? MaterialsOf(resource)[index].m_number : -1; }
static inline int NextOf(const CMeshResource* resource, int index) { return MaterialsOf(resource)[index].m_next; }

// 0x8020D2E4: turns a chain of materials on or off. INFERRED: 0x800 is the flag of a visible material.
void CStaticMeshBase::SetMaterialVisibility(int material, float visibility) {
    if (material < 0) return;
    const CMeshResource* resource = reinterpret_cast<const CMeshResource*>(m_resource);
    if (!resource) return;
    if (visibility > 0.0f) {
        for (; material != -1; material = NextOf(resource, material)) _g_pMaterialManager->AddFlags(NumberOf(resource, material), 0x800);
    } else {
        for (; material != -1; material = NextOf(resource, material)) _g_pMaterialManager->RemoveFlags(NumberOf(resource, material), 0x800);
    }
}

// 0x8020D410
CStaticMeshBase::CStaticMeshBase(CMeshResource* resource) : CMesh(resource) { m_resource = reinterpret_cast<CStaticMeshResource*>(resource); }

// 0x8020D454
int CStaticMeshBase::GetLocalMaterialIndexByName(const char* name) const { return m_resource ? find__Q25x_std7stringsCFPCci(m_resource, name, 0) : -1; }

extern "C" {
extern const char lbl_8028A068[] = "Blocking on an async load for CRC=%x.\n";
}
