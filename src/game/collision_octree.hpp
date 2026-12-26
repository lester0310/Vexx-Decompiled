#ifndef GAME_COLLISION_OCTREE_HPP
#define GAME_COLLISION_OCTREE_HPP
#pragma interface

// CCollisionOctree: the fixed geometry of a level or an object, as a tree of cubes with lists of faces.
// Class and function names are from the PS2 build. Member names are descriptive.
#include "game/collision_octree_parts.hpp"

class Iff;
struct color {
    u8 r, g, b, a;
};

class CCollisionOctree {
public:
    typedef CCollisionOctreeMemoryUsage CMemoryUsage;
    enum { FACES_PER_BLOCK = 5357 };        // 28 bytes each: just under 150,000 bytes

    CCollisionOctree();
    virtual ~CCollisionOctree();
    void LoadFaces(Iff* iff);
    void LoadFaceLists(Iff* iff);
    void LoadOctreeNodes(Iff* iff);
    void Load(Iff* iff);
    void SetBounds(COctree* node, const CollisionOctree::CBounds& bounds);
    void unload();
    void Initialize();
    void Render(color tint) const;
    void SetMaterial(CCollision& collision) const;
    float Radius() const;

    bool FindCollisionFromRay(CCollision& collision, const vector3& start, const vector3& movement) const;
    bool FindCollisionFromSphere(CCollision& collision, const CSphereCast& cast) const;
    float SignedDistanceToBoundary(const vector3& point) const;
    void UseCachedNodes(int use) const;

    static float SignedDistanceToBoundary(const COctree* node, const vector3& point, float maxDistance);
    static bool FindCollisionWithRay(CCollision& collision, COctree* node, const vector3& start, const vector3& movement);
    static bool FindCollisionFromSphere(CCollision& collision, const COctree* node, const CSphereCast& cast, const Intersection::CBox& box);
    static bool FindCachedCollisionFromSphere(CCollision& collision, const CSphereCast& cast, const CCollisionOctreeCachedInfo& cached);
    static void ListNodesTouchingBox(CCollisionOctreeCachedInfo& cached, const COctree* node);

    int m_vertexCount;                          // 0
    int m_faceCount;                            // 4
    int m_nodeCount;                            // 8
    int m_faceListCount;                        // 12
    vector3* m_vertices;                        // 16
    CollisionOctree::CFace** m_faceBlocks;      // 20
    int m_faceBlockCount;                       // 24
    COctree* m_nodes;                           // 28
    const CollisionOctree::CFace** m_faceLists; // 32
    CMaterials* m_materials;                    // 36
    CollisionOctree::CBounds m_bounds;          // 40
    CollisionOctree::CBounds m_cube;            // 64: of the root
    COctree* m_root;                            // 88
    CMemoryUsage m_memoryUsage;                 // 92
    mutable CCollisionOctreeCachedInfo* m_cachedInfo;  // 124, 0 when not in use

    static float m_DebugMaxRenderingDistance;
    static CMemoryUsage m_MemoryUsedByAll;
    static vector3 m_DebugMaxRenderingPoint;
};

#endif
