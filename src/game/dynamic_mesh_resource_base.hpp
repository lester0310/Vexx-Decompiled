#ifndef GAME_DYNAMIC_MESH_RESOURCE_BASE_HPP
#define GAME_DYNAMIC_MESH_RESOURCE_BASE_HPP
// CDynamicMeshResourceBase: the file data of a mesh with a skeleton. Included by dynamic_mesh_base.hpp, which has the types of its members.
// In a header of its own with #pragma interface: so no file writes out its inline functions or its method table a second time.
#pragma interface

// The vector of the expressions. The functions are the copies that retail has for this type.
struct MorphHandles : public x_std::vector<MorphHandle> {
    MorphHandles(const x_std::allocator& a = x_std::allocator()) __asm__("__ct__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRCQ25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream__");
    ~MorphHandles();
};

// DynamicMesh.cpp writes the method table (0x802D2320). The second line keeps it from writing copies of the small functions too.
#pragma interface "dynamic_mesh_resource_base_class"
class CDynamicMeshResourceBase : public CMeshResource {
#pragma interface
public:
    CDynamicMeshResourceBase() : m_morphTargets(0) {}
    // Name INFERRED (not recovered): describes what the code does.
    virtual ~CDynamicMeshResourceBase() {
        delete m_morphTargets;
        m_morphTargets = 0;
    }
    x_std::vector<MaterialEntry>& Entries() { return reinterpret_cast<x_std::vector<MaterialEntry>&>(m_materials.m_entries); }
    const x_std::vector<MaterialEntry>& Entries() const { return reinterpret_cast<const x_std::vector<MaterialEntry>&>(m_materials.m_entries); }
    int MaterialOf(int part) const { return part >= 0 ? EntryAt(Entries(), part).m_material : -1; }
    int NextOf(int part) const { return EntryAt(Entries(), part).m_next; }
    const Morph::CMorphStream* MorphStream(int morph) const {
        void* stream = 0;
        if (morph >= 0 && morph < static_cast<int>(m_morphs.size()))
            stream = DataOf(HandleAt(m_morphs, morph));
        return static_cast<Morph::CMorphStream*>(stream);
    }

    Anim::CSkeleton m_skeleton;                // 80
    Morph::CMorphTargetsBase* m_morphTargets;  // 96
    MorphHandles m_morphs;                    // 100: the expressions
};

#endif
