#ifndef GAME_DYNAMIC_MESH_RESOURCE_HPP
#define GAME_DYNAMIC_MESH_RESOURCE_HPP
// CDynamicMeshResource: the file data of a mesh with a skeleton
// In a header of its own, without #pragma interface: so the compiler makes the method table in the file of the class.
// Included by enemies_world_combat_tail_types.hpp, which has the base classes.

class CDynamicMeshResource : public CSkinnedMeshResource {
public:
    u16 vertexShift;                        // 116
    u16 vertexCount;                        // 118
    u16 count1;                             // 120
    u16 count2;                             // 122
    u16 count3;                             // 124
    u16 chunkCount;                         // 126
    TexturePoint* texturePoints;            // 128
    SkinIndex* skin1;                       // 132
    SkinIndex2* skin2;                      // 136
    SkinIndex3* skin3;                      // 140
    SkinVertex* vertices1;                  // 144
    SkinVertex2* vertices2;                 // 148
    SkinVertex2* vertices3;                 // 152
    char* lists;                            // 156
    MeshChunk* chunks;                      // 160

    CDynamicMeshResource();
    virtual ~CDynamicMeshResource();
    virtual void Load(Iff& iff);
};

#endif
