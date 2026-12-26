#ifndef GAME_DYNAMIC_MESH_HPP
#define GAME_DYNAMIC_MESH_HPP
// CDynamicMesh and CDynamicMeshResource: a mesh whose vertices follow the bones of a skeleton, and its file data. Class and function names are from
// the PS2 build, but the data is that of the GameCube. INFERRED: the names of the fields and of the small structures.
// Without #pragma interface: so the compiler makes the method tables in DynamicMesh.cpp.
#include "game/dynamic_mesh_base.hpp"
#include "game/morph_targets.hpp"

struct SkinIndex {                          // vertices that one bone moves
    unsigned short bone;
    unsigned short count;                              // 2
    int vertices;                           // 4: an index in the file, then a pointer
    SkinIndex() : bone(0), count(0), vertices(0) {}
};
struct SkinIndex2 {                         // vertices that two bones move
    unsigned short bones[2];
    unsigned short count[2];                           // 4
    int vertices;                           // 8
    SkinIndex2() {
        bones[0] = 0;
        bones[1] = 0;
        count[0] = 0;
        count[1] = 0;
        vertices = 0;
    }
};
struct SkinIndex3 {                         // vertices that three bones move
    unsigned short bones[3];
    unsigned short count[3];                           // 6
    int vertices;                           // 12
    SkinIndex3() {
        bones[0] = 0;
        bones[1] = 0;
        bones[2] = 0;
        count[0] = 0;
        count[1] = 0;
        count[2] = 0;
        vertices = 0;
    }
};
// Position and normal
struct SkinVertex {
    int words[6];
    SkinVertex() {}
};
// The same with weights
struct SkinVertex2 {
    int words[8];
    SkinVertex2() {}
};
struct TexturePoint {
    float u, v;
    TexturePoint() {}
};
struct MeshChunk {
    int material;
    int size;                               // 4
    int list;                               // 8: an offset in the file, then a pointer
    MeshChunk() : material(-1), size(0), list(0) {}
};

class CDynamicMeshResource : public CDynamicMeshResourceBase {
public:
    CDynamicMeshResource();
    virtual ~CDynamicMeshResource();
    virtual void Load(Iff* iff, int unknown, signed char deferred);

    unsigned short m_vertexShift;                      // 116
    unsigned short m_vertexCount;                      // 118
    unsigned short m_count1;                           // 120
    unsigned short m_count2;                           // 122
    unsigned short m_count3;                           // 124
    unsigned short m_chunkCount;                       // 126
    TexturePoint* m_texturePoints;          // 128
    SkinIndex* m_skin1;                     // 132
    SkinIndex2* m_skin2;                    // 136
    SkinIndex3* m_skin3;                    // 140
    SkinVertex* m_vertices1;                // 144
    SkinVertex2* m_vertices2;               // 148
    SkinVertex2* m_vertices3;               // 152
    char* m_lists;                          // 156
    MeshChunk* m_chunks;                    // 160
};

// The lights of a mesh
struct LightSet {
    int count;
    int lights[4][16];  // 4: GXLightObj
    int mask;           // 260
};

// What the deferred renderer draws: one chunk of a mesh
struct DynamicMeshClient {
    void Render(int chunk) const;

    int type;
    CDynamicMeshResource* resource;  // 4
    unsigned char* vertices;         // 8
};

// The method table goes on after the one of CDynamicMeshBase, with the same slots.
class CDynamicMesh : public CDynamicMeshBase {
public:
    enum { kMoved = 4 };  // INFERRED: the bones and the vertices are moved by m_vertexOffset

    CDynamicMesh(CMeshResource* resource);
    static void InstallSkinFifo(unsigned int, unsigned int);
    static void RemoveSkinFifo();

    virtual ~CDynamicMesh();                                  // 1
    virtual void Update(float time, float* from, float* to);  // 2
    virtual void Render(const matrix4& matrix, float alpha);  // 3
    virtual int GetMaterialCount() const;                     // 6: of the chunks
    virtual int GetMaterial(int part) const;                  // 7: of a chunk, its place in the list of the mesh
    virtual int GetPartMaterial(int part);                        // 8: the same, its number in the material manager

    static char* s_pSkinFifo;  // work memory of the skinning code

    int unknown712[2];
    LightSet m_lights;             // 720
    DynamicMeshClient* m_clients;  // 984: one for each chunk
    vector3 m_vertexOffset;        // 988: of a mesh that is far from its origin
    int unknown1000[2];
};

// Not a member: the compiler would write it out in the file of the class.
inline CDynamicMeshResource* ResourceOf(const CDynamicMesh* mesh) { return static_cast<CDynamicMeshResource*>(mesh->m_resource); }

#ifdef TARGET_GC
typedef char CDynamicMeshResource_has_164_bytes[sizeof(CDynamicMeshResource) == 164 ? 1 : -1];
typedef char CDynamicMesh_has_1008_bytes[sizeof(CDynamicMesh) == 1008 ? 1 : -1];
#endif

#endif
