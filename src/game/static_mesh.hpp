#ifndef GAME_STATIC_MESH_HPP
#define GAME_STATIC_MESH_HPP
// CStaticMesh and CStaticMeshResource: a mesh without a skeleton, and its file data in a tree of boxes. Class and function names are from the
// PS2 build. INFERRED: the names of the fields. Without #pragma interface: so the compiler makes the method tables in static_mesh_resource.cpp.
#include "game/mesh_resource.hpp"

struct AnimTimers;
struct MeshBucket;
struct MeshLod;
struct MeshNode;
class CStaticMesh;

class CStaticMeshResource : public CMeshResource {
public:
    CStaticMeshResource();
    virtual ~CStaticMeshResource();                                                          // 1
    virtual void Load(Iff* iff, int isSkybox, signed char deferred);                          // 2
    virtual void Render(const matrix4& matrix, float alpha, const CMesh::CTimers* timers);   // 3
    void Destroy();
    void Initialize();
    void ShowSubspaces(int count, const int* subspaces);
    void HideSubspaces(int count, const int* subspaces);

    struct Detail {
        float size;
        MeshNode* node;
    };
    // The materials of the parts, an x_std::vector
    struct MeshMaterial {
        int words[4];
    };

    int numLods;          // 80
    MeshLod* lods;        // 84
    int matrix;           // 88
    int shadow;           // 92
    float sizeScale;      // 96
    MeshNode* root;       // 100
    int numDetails;       // 104
    Detail details[10];   // 108
    int field188;
    CStaticMesh* mesh;    // 192: that is drawn now
    int m_meshType;       // 196
};

class CStaticMeshBase : public CMesh {
public:
    CStaticMeshBase(CMeshResource* resource);
    virtual void SetMaterialVisibility(int material, float visibility);      // 11
    virtual int GetLocalMaterialIndexByName(const char* name) const;         // 12

    CStaticMeshResource* m_resource;  // 92
};
class CStaticMesh : public CStaticMeshBase {
public:
    CStaticMesh(CMeshResource* resource);
    virtual ~CStaticMesh();                                                  // 1
    virtual void Render(const matrix4& matrix, float alpha);                 // 3
    virtual int GetMaterialCount() const;                                    // 6
    virtual int GetMaterial(int part) const;                                 // 7
    virtual void ShowSubspaces(int count, const int* subspaces);             // 9
    virtual void HideSubspaces(int count, const int* subspaces);             // 10
    void Initialize();
    void fn_801FA850();  // empty

    char m_lights[4];                 // 96
};

#endif
