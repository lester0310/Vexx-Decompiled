#ifndef GAME_Q_COLLISIONOCTREE_HPP
#define GAME_Q_COLLISIONOCTREE_HPP

#pragma interface

/**
 * @file Q_CollisionOctree.hpp
 * @brief Hierarchical spatial partitioning collision octree, nodes, and MTF file format.
 *
 * Reconstructed and verified for Vexx (GameCube PAL GJXP51).
 *
 * PROVENANCE & GROUND TRUTH EVIDENCE:
 *  - Verified Target DOL Disassembly (build/GJXP51/asm/auto_01_800FE04C_text.s):
 *      0x8011D718 (CollisionOctree::CBounds::Build)
 *      0x8011D854 (CollisionOctree::CFace::Load - packed 13-byte record -> 28-byte CFace)
 *      0x8011DA38 (CCollisionOctreeNode::Load)
 *      0x8011DAD4 (CCollisionOctreeNode::MightTouchMovingSphere)
 *      0x8011E05C (CCollisionOctreeNode::TouchesRay)
 *      0x8011E4E4 (CCollisionOctree::LoadFaces)
 *      0x8011E6D8 (CCollisionOctree::LoadFaceLists)
 *      0x8011E8DC (CCollisionOctree::LoadOctreeNodes - 68-byte / 0x44 node records)
 *      0x8011ECA0 (CCollisionOctree::Load)
 *      0x8011F1C8 (CCollisionOctree::unload / destruction cleanup)
 *      0x8012001C (CCollisionOctree::Radius - dynamic corner computation, no member var)
 *      0x80121E18 (CollisionOctree::SetNonCollidingFaceFlags)
 *      0x80121E24 (CollisionOctree::NonCollidingFaceFlags)
 *      0x80122DA0 (COctreeCollisionPart - reads m_Bounds at +0x28 and +0x34)
 *  - Vexx PS2 ELF .symtab (analysis-notes/runs/root-data/vexx_ps2_funcs.tsv: 0x00266ee0 - 0x0026c4d0)
 *  - Quagmire / RedStar default.map (GameEngine:CollisionOctree.obj)
 *  - MTF Final Documentation v3 (AI-RE/MTF_FINAL_DOCUMENTATION_v3.md: Vect, Boun, SBou, Face, OcNo, FaLi)
 *  - Turok 4 debug binary assert strings (Shared/World/Collision/CollisionOctree.cpp)
 */

#include "game/Q_Collision.hpp"

// Forward declarations
class Iff;
class CMaterial
{
public:
    char pad[8];
    u32  m_MaterialTypes; // 0x08
};

struct color
{
    u8 R, G, B, A;
};

/**
 * @brief 3D Spatial octant indexing for octree division.
 */
enum COctant
{
    OCTANT_MIN_X_MIN_Y_MIN_Z = 0, // 000: -X, -Y, -Z
    OCTANT_MAX_X_MIN_Y_MIN_Z = 1, // 001: +X, -Y, -Z
    OCTANT_MIN_X_MAX_Y_MIN_Z = 2, // 010: -X, +Y, -Z
    OCTANT_MAX_X_MAX_Y_MIN_Z = 3, // 011: +X, +Y, -Z
    OCTANT_MIN_X_MIN_Y_MAX_Z = 4, // 100: -X, -Y, +Z
    OCTANT_MAX_X_MIN_Y_MAX_Z = 5, // 101: +X, -Y, +Z
    OCTANT_MIN_X_MAX_Y_MAX_Z = 6, // 110: -X, +Y, +Z
    OCTANT_MAX_X_MAX_Y_MAX_Z = 7, // 111: +X, +Y, +Z
    OCTANTS_TOTAL            = 8
};

/**
 * @brief Binary serialization format helpers for collision chunks (Vect, Face, OcNo, FaLi).
 */
struct CCollisionFileFormat
{
    static u16 Read16(const void* pData);
    static u32 Read24(const void* pData);
    static u32 Read32(const void* pData);
    static s32 GetSmallIndex(const void* pData);
    static s32 GetLargeIndex(const void* pData);

    struct CValue16Format
    {
        u16 Value() const;
        static s32 PackedSize();
    };

    struct CValue24Format
    {
        u32 Value() const;
        static s32 PackedSize();
    };

    /**
     * @brief Packed 13-byte collision face record (MTF Face chunk).
     * Evidence: 0x8011E620 (mulli r5, r30, 0xd).
     */
    struct CFaceFormat
    {
        CFaceFormat();
        u32 Data() const;
        s32 VertexIndex(s32 n) const;
        static s32 PackedSize();
    };

    /**
     * @brief Packed octree node record (MTF OcNo chunk).
     */
    struct COctreeNodeFormat
    {
        COctreeNodeFormat();
        u32 Header() const;
        u32 FaceListData() const;
        bool UseLargeIndexes() const;
        s32 NChildren() const;
        bool HasChild(COctant octant) const;
        const void* ChildOctreeIndexes() const;
        s32 NFaces() const;
        s32 FaceListIndex() const;
        static s32 MinPackedSize();
        s32 PackedSize() const;
    };
};

/**
 * @brief Generic one-way hierarchical octree node template.
 *
 * Total size for T=CCollisionOctreeNode: 68 bytes (0x44).
 * Evidence: 0x8011EA58 (mulli r9, r26, 0x44 in LoadOctreeNodes).
 *  - 32 bytes (0x20): 8 child pointers (m_Children)
 *  - 36 bytes (0x24): Node payload (m_Value)
 */
namespace CollisionOctree {
    struct CBounds;
}

namespace CollisionOctree
{
    /**
     * @brief Hierarchical bounding box for octree subdivision.
     * Evidence: Build__Q215CollisionOctree7CBounds (0x8011D718, 316 B).
     * Size: 24 bytes (0x18).
     */
    struct CBounds
    {
        CBounds()
        {
            m_Min.Zero();
            m_Max.Zero();
        }

        vector3 m_Min; // 0x00 - 0x0C (12 bytes)
        vector3 m_Max; // 0x0C - 0x18 (12 bytes)

        void Build(const CBounds& parent, COctant octant);
    };

} // namespace CollisionOctree

template <class T>
class COneWayOctree
{
public:
    COneWayOctree();
    ~COneWayOctree();

    bool HasChild() const;
    COneWayOctree<T>* Child(COctant octant) const;
    COneWayOctree<T>* const* Children() const;
    const T& Value() const;
    T& Value();

    void ChangeChild(COctant octant, COneWayOctree<T>* pChild);
    void DetachChildren();
    COneWayOctree<T>* DetachChild(COctant octant);
    bool DeleteChild(COctant octant);
    void DeleteChildren();

    COneWayOctree<T>& operator=(const COneWayOctree<T>& other);

public:
    CollisionOctree::CBounds m_Bounds;                   // 0x00 - 0x18 (24 bytes)
    T                        m_Value;                    // 0x18 - 0x24 (12 bytes)
    COneWayOctree<T>*        m_Children[OCTANTS_TOTAL];  // 0x24 - 0x44 (32 bytes)
};

class CCollisionOctreeNode;

namespace CollisionOctree
{
    // Global flags & configuration (0x80121E18, 0x80121E24; data lbl_802A6478)
    extern u8 m_NonCollidingFaceFlags;
    void SetNonCollidingFaceFlags(u8 flags);
    u8 NonCollidingFaceFlags();

    /**
     * @brief Node identification and spatial clamp utility.
     */
    class CNodeID
    {
    public:
        struct COtNodeID
        {
            COtNodeID();
            u32 m_Depth;
            u32 m_Path;
        };

        static void ClampBoxToWorld(Intersection::CBox& box, const COtNodeID& nodeID);
    };

    /**
     * @brief Collision polygon face loaded from MTF Face chunk.
     * Evidence: 0x8011E618 (mulli r0, r30, 0x1c -> sizeof(CFace) == 28 bytes).
     */
    class CFace
    {
    public:
        CFace();
        void Load(const CCollisionFileFormat::CFaceFormat& format, const vector3* pVertices);

        bool FindCollisionWithRay(CCollision& collision, const vector3& start, const vector3& end) const;
        bool FindBetterCollisionWithRay(CCollision& collision, const vector3& start, const vector3& end) const;
        bool FindCollisionFromSphere(CCollision& collision, const CSphereCast& sphereCast) const;
        bool FindBetterCollisionFromSphere(CCollision& collision, const CSphereCast& sphereCast) const;

    public:
        // Layout: 28 bytes (0x1C)
        vector3              m_Normal;           // 0x00 - 0x0C (12 bytes)
        const vector3*       m_Vertices[3];      // 0x0C - 0x18 (12 bytes)
        // One 32-bit number from the file. The order of its halves in memory depends on the byte order of the processor.
#ifdef TARGET_GC
        u16                  m_Flags;            // 0x18 - 0x1A (2 bytes)
        u16                  m_MaterialIndex;    // 0x1A - 0x1C (2 bytes)
#else
        u16                  m_MaterialIndex;
        u16                  m_Flags;
#endif
    };

    // Debug instrumentation counters (0x802A6480..0x802A64B4)
    extern s32 m_DebugCountForRayOctreeCast;
    extern s32 m_DebugCountForSphereOctreeCast;
    extern s32 m_DebugCountForRayFaceCast;
    extern s32 m_DebugCountForEarlyOutRayCast;
    extern s32 m_DebugCountForSphereFaceCast;
    extern s32 m_DebugCountForEarlyOutSphereCast;
    extern s32 m_DebugCountForSphereEdgeCheck;
    extern s32 m_DebugCountForSphereVertexCheck;
    extern s32 m_DebugCountForSphereLeafCheck;
    extern s32 m_DebugCountForEarlyOutSphereLeafCheck;
    extern s32 m_DebugCountForRayLeafCheck;
    extern s32 m_DebugCountForEarlyOutRayLeafCheck;
    extern s32 m_DebugCountForRayCastInLeaf;
    extern s32 m_DebugCountForSphereCastInLeaf;
    extern s32 m_DebugCountForFindCollisionFromSphereHitCount;
} // namespace CollisionOctree

/**
 * @brief Leaf or interior octree node payload containing colliding face references.
 * Evidence:
 *  - Total payload size: 36 bytes (0x24) to complete COneWayOctree 68-byte node record.
 *  - 0x8011DA38 (CCollisionOctreeNode::Load).
 */
class CCollisionOctreeNode
{
public:
    CCollisionOctreeNode();
    CCollisionOctreeNode& operator=(const CCollisionOctreeNode& other);

    void Load(const CCollisionFileFormat::COctreeNodeFormat& format,
              const CollisionOctree::CFace* pFaces,
              CollisionOctree::CFace** ppFaceLists);

    bool MightTouchMovingSphere(const CSphereCast& sphereCast) const;
    bool TouchesRay(const vector3& start, const vector3& dir) const;
    bool TouchesBox(const Intersection::CBox& box,
                    const CollisionOctree::CNodeID::COtNodeID& nodeID) const;

    bool FindCollisionWithRay(CCollision& collision, const vector3& start, const vector3& end) const;
    bool FindCollisionFromSphere(CCollision& collision, const CSphereCast& sphereCast) const;
    bool FindBetterCollisionFromSphere(CCollision& collision, const CSphereCast& sphereCast) const;

public:
    s32                                  m_FaceCount;       // 0x00 - 0x04 (4 bytes)
    const CollisionOctree::CFace* const* m_FaceList;        // 0x04 - 0x08 (4 bytes)
    u32                                  m_Flags;           // 0x08 - 0x0C (4 bytes)
};

/**
 * @brief Vexx-specific query caching accelerator for repeated sphere tests.
 */
class CCollisionOctreeCachedInfo
{
public:
    CCollisionOctreeCachedInfo()
    {
        m_End = m_Nodes + 100;
        m_Unk1B1 = 0x1E;
        m_Unk1B0 = 0;
        m_Cur = m_Nodes;
    }

public:
    const COneWayOctree<CCollisionOctreeNode>* m_Nodes[100]; // 0x000 - 0x190
    const COneWayOctree<CCollisionOctreeNode>** m_Cur;       // 0x190 - 0x194
    const COneWayOctree<CCollisionOctreeNode>** m_End;       // 0x194 - 0x198
    Intersection::CBox                         m_Box;       // 0x198 - 0x1B0
    u8                                         m_Unk1B0;    // 0x1B0
    u8                                         m_Unk1B1;    // 0x1B1
    u8                                         m_Pad[2];    // 0x1B2 - 0x1B4
};

/**
 * @brief Root collision octree managing static level geometry partitioning.
 *
 * NOTE: Non-polymorphic struct/class. NO vtable at 0x00 (destructor is non-virtual).
 *
 * LAYOUT VERIFICATION (Target: GC 32-bit PowerPC, big-endian):
 *  - 0x00: m_VertexCount (s32) [Load: 0x8011EE7C/0x8011EE94: lwz r11, 0x0(r31)]
 *  - 0x04: m_FaceCount (s32) [LoadFaceLists: 0x8011E6F0: lwz r8, 0x4(r31)]
 *  - 0x08: m_NodeCount (s32) [LoadOctreeNodes: 0x8011EC78: lwz r0, 0x8(r27)]
 *  - 0x0C: m_FaceListTableCount (s32) [LoadFaceLists: 0x8011E74C: stw r0, 0xc(r31)]
 *  - 0x10: m_Vertices (vector3*) [Load: 0x8011EEF4: stw r3, 0x10(r31), unload: 0x8011F224]
 *  - 0x14: m_Faces (CollisionOctree::CFace*) [LoadFaceLists: 0x8011E7D0, unload: 0x8011F23C]
 *  - 0x18: m_FacePartitionCount (s32) [unload: 0x8011F1E0: lwz r0, 0x18(r30)] (provisional name)
 *  - 0x1C: m_NodeTable (COneWayOctree<CCollisionOctreeNode>*) [LoadOctreeNodes: 0x8011EA5C, unload: 0x8011F280]
 *  - 0x20: m_FaceListTable (CollisionOctree::CFace**) [LoadFaceLists: 0x8011E768, unload: 0x8011F250]
 *  - 0x24: m_Materials (x_std::vector<CMaterial*>*) [Load: 0x8011EDA8: stw r3, 0x24(r31), unload: 0x8011F2E4]
 *  - 0x28 - 0x3F: m_Bounds (CollisionOctree::CBounds, 24 B) [Load: 0x8011EE38, Radius: 0x80120034, Part: 0x80122DC8]
 *  - 0x40 - 0x57: m_ScaledBounds (CollisionOctree::CBounds, 24 B) [Load: 0x8011EE50 from MTF SBou]
 *  - 0x58: m_RootNode (COneWayOctree<CCollisionOctreeNode>*) [unload: 0x8011F274, 0x8011F2EC: lwz r3, 0x58(r30)]
 *  - 0x5C - 0x7C: m_MemoryUsage (CMemoryUsage, 32 B = 8 x u32) [Load: 0x8011EE68, unload: 0x8011F304..0x8011F384]
 *  Total verified active layout span: 0x00 to 0x7C (124 bytes).
 *  NOTE: m_Radius is NOT a member; Radius() (0x8012001C) is computed on the fly from m_Bounds.
 */
class CCollisionOctree
{
public:
    /**
     * @brief Runtime memory tracking struct for octrees.
     * Evidence: unload (0x8011F300..0x8011F384) subtracts 8 words (32 bytes = 0x20) from lbl_8030A114.
     */
    struct CMemoryUsage
    {
        CMemoryUsage()
        {
            m_TotalBytes = 0;
            m_NodeBytes = 0;
            m_FaceBytes = 0;
            m_FaceListBytes = 0;
            m_VertexBytes = 0;
            m_UnkBytes5 = 0;
            m_UnkBytes6 = 0;
            m_UnkBytes7 = 0;
        }
        CMemoryUsage& operator+=(const CMemoryUsage& other);
        CMemoryUsage& operator-=(const CMemoryUsage& other);

        u32 m_TotalBytes;     // 0x00
        u32 m_NodeBytes;      // 0x04
        u32 m_FaceBytes;      // 0x08
        u32 m_FaceListBytes;  // 0x0C
        u32 m_VertexBytes;    // 0x10
        u32 m_UnkBytes5;      // 0x14 (provisional)
        u32 m_UnkBytes6;      // 0x18 (provisional)
        u32 m_UnkBytes7;      // 0x1C (provisional)
    };

public:
    CCollisionOctree();


    // Iff loading and initialization
    void Load(Iff* pIff);
    void LoadFaces(Iff* pIff);
    void LoadFaceLists(Iff* pIff);
    void LoadOctreeNodes(Iff* pIff);
    void SetBounds(COneWayOctree<CCollisionOctreeNode>* pNode,
                   const CollisionOctree::CBounds& bounds);
    void unload();
    void Initialize();

    // Rendering and debug display
    void Render(color col) const;
    static void RenderOctree(const COneWayOctree<CCollisionOctreeNode>* pNode,
                             color col,
                             const CollisionOctree::CNodeID::COtNodeID& nodeID);

    // Collision queries - Ray
    bool FindCollisionFromRay(CCollision& collision,
                              const vector3& start,
                              const vector3& end) const;
    bool FindBetterCollisionFromRay(CCollision& collision,
                                    const vector3& start,
                                    const vector3& end) const;
    static bool FindCollisionWithRay(CCollision& collision,
                                     COneWayOctree<CCollisionOctreeNode>* pNode,
                                     const vector3& start,
                                     const vector3& end);
    static bool FindCollisionWithRay(CCollision& collision,
                                     const COneWayOctree<CCollisionOctreeNode>* pNode,
                                     const vector3& start,
                                     const vector3& end,
                                     const CollisionOctree::CNodeID::COtNodeID& nodeID);
    static bool FindBetterCollisionWithRay(CCollision& collision,
                                           const COneWayOctree<CCollisionOctreeNode>* pNode,
                                           const vector3& start,
                                           const vector3& end,
                                           const CollisionOctree::CNodeID::COtNodeID& nodeID);

    // Collision queries - Sphere
    bool FindCollisionFromSphere(CCollision& collision,
                                 const CSphereCast& sphereCast) const;
    bool FindBetterCollisionFromSphere(CCollision& collision,
                                       const CSphereCast& sphereCast) const;
    static bool FindCollisionFromSphere(CCollision& collision,
                                        COneWayOctree<CCollisionOctreeNode>* pNode,
                                        const CSphereCast& sphereCast);
    static bool FindCollisionFromSphere(CCollision& collision,
                                        const COneWayOctree<CCollisionOctreeNode>* pNode,
                                        const CSphereCast& sphereCast,
                                        const Intersection::CBox& box,
                                        const CollisionOctree::CNodeID::COtNodeID& nodeID);
    static bool FindBetterCollisionFromSphere(CCollision& collision,
                                              const COneWayOctree<CCollisionOctreeNode>* pNode,
                                              const CollisionOctree::CNodeID::COtNodeID& nodeID,
                                              const CSphereCast& sphereCast,
                                              const Intersection::CBox& box);

    // Vexx-specific query acceleration
    bool FindCachedCollisionFromSphere(CCollision& collision,
                                       const CSphereCast& sphereCast,
                                       const CCollisionOctreeCachedInfo& cachedInfo);
    void ListNodesTouchingBox(CCollisionOctreeCachedInfo& cachedInfo,
                              const COneWayOctree<CCollisionOctreeNode>* pNode);
    void UseCachedNodes(int bUse);

    // Metrics & Material properties (Radius computes dynamically, not stored in member)
    float Radius() const;
    float SignedDistanceToBoundary(const vector3& point) const;
    static float SignedDistanceToBoundary(const COneWayOctree<CCollisionOctreeNode>* pNode,
                                          const vector3& point,
                                          float maxDist);
    static float SignedDistanceToBoundary(const COneWayOctree<CCollisionOctreeNode>* pNode,
                                          const vector3& point,
                                          float maxDist,
                                          const CollisionOctree::CNodeID::COtNodeID& nodeID);
    void SetMaterial(CCollision& collision) const;

public:
    // Static debug metrics
    static float        m_DebugMaxRenderingDistance;
    static CMemoryUsage m_MemoryUsedByAll;
    static vector3      m_DebugMaxRenderingPoint;

public:
    /*
     * Concrete Evidence-Backed Layout (DOL 0x8011E4E4 - 0x80120158):
     */
    s32                                  m_VertexCount;         // 0x00 [Load: 0x8011EE7C/0x8011EE94]
    s32                                  m_FaceCount;           // 0x04 [LoadFaceLists: 0x8011E6F0]
    s32                                  m_NodeCount;           // 0x08 [LoadOctreeNodes: 0x8011EC78]
    s32                                  m_FaceListTableCount;  // 0x0C [LoadFaceLists: 0x8011E74C]
    vector3*                             m_Vertices;            // 0x10 [Load: 0x8011EEF4, unload: 0x8011F224]
    CollisionOctree::CFace*              m_Faces;               // 0x14 [LoadFaceLists: 0x8011E7D0, unload: 0x8011F23C]
    s32                                  m_FacePartitionCount;  // 0x18 [unload: 0x8011F1E0] (provisional name)
    COneWayOctree<CCollisionOctreeNode>* m_NodeTable;           // 0x1C [LoadOctreeNodes: 0x8011EA5C, unload: 0x8011F280]
    CollisionOctree::CFace**             m_FaceListTable;       // 0x20 [LoadFaceLists: 0x8011E768, unload: 0x8011F250]
    void*                                m_Materials;           // 0x24 (x_std::vector<CMaterial*>*) [Load: 0x8011EDA8, unload: 0x8011F2E4]
    CollisionOctree::CBounds             m_Bounds;              // 0x28 - 0x40 [Load: 0x8011EE38, Radius: 0x80120034, Part: 0x80122DC8]
    CollisionOctree::CBounds             m_ScaledBounds;        // 0x40 - 0x58 [Load: 0x8011EE50 from MTF SBou]
    COneWayOctree<CCollisionOctreeNode>* m_RootNode;            // 0x58 [unload: 0x8011F274, 0x8011F2EC]
    CMemoryUsage                         m_MemoryUsage;         // 0x5C - 0x7C (32 B = 8 words) [unload: 0x8011F304..0x8011F384]
    CCollisionOctreeCachedInfo*          m_CachedInfo;          // 0x7C - 0x80

    virtual ~CCollisionOctree();
};

#endif // GAME_Q_COLLISIONOCTREE_HPP
