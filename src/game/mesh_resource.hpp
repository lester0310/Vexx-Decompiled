#ifndef GAME_MESH_RESOURCE_HPP
#define GAME_MESH_RESOURCE_HPP

// CMeshResource: the loaded data of a model, shared by all its meshes
#include "game/mesh.hpp"
class Iff;

// The materials of a mesh. Its names and entries are described in materials_textures_types.hpp.
class CMaterialList {
public:
    CMaterialList();
    ~CMaterialList();
    void DeleteAllMaterials();

    int m_names[4];
    int m_entries[4];
    int m_meshKind;              // 32
};

class CMeshResource {
public:
    typedef void (*ReadyCallback)(unsigned int, unsigned int, unsigned int);

    CMeshResource();
    void LoadedATexture();
    void SetReadyCallback(ReadyCallback callback, unsigned int first, unsigned int second, unsigned int third);

    CMaterialList m_materials;
    int m_isReady;               // 36: all textures are loaded
    ReadyCallback m_callback;    // 40: called once, when the last texture has arrived
    unsigned int m_arguments[3]; // 44
    CMesh::CTimers m_timers;     // 56
    int unknown72;

    // 76: the virtual functions, in the order of the method table (0x802AF5B8)
    virtual ~CMeshResource();
    virtual void Load(Iff* iff, int unknown, signed char deferred) = 0;
};

#endif
