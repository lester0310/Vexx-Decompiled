#ifndef GAME_COLLISION_OCTREE_PARTS_HPP
#define GAME_COLLISION_OCTREE_PARTS_HPP
#pragma interface

// Small classes of the collision octree: the packed records of its file, and helpers with inline functions only.
// They have their own header, so that CollisionOctree.cpp does not write separate copies of the inline functions.
// Class and function names are from the PS2 build. Member names are descriptive.
#include "game/Q_Collision.hpp"
#include "game/x_memory.hpp"

enum COctant { OCTANTS_TOTAL = 8 };  // bit 0: upper x, bit 1: upper y, bit 2: upper z

// The numbers in the file are little-endian and not aligned.
struct CCollisionFileFormat {
    static int Read16(const u8* p) { return p[0] | (p[1] << 8); }
    static int Read24(const u8* p) { return (p[2] << 16) | (p[1] << 8) | p[0]; }
    static u32 Read32(const u8* p) { return (p[3] << 24) | (p[2] << 16) | (p[1] << 8) | p[0]; }

    struct CValue16Format {
        u8 m_data[8];       // 2 are used
        int Value() const { return m_data[0] | (m_data[1] << 8); }
    };
    struct CValue24Format {
        u8 m_data[8];       // 3 are used
        int Value() const { return (m_data[2] << 16) | (m_data[1] << 8) | m_data[0]; }
    };

    // A face: 13 bytes
    struct CFaceFormat {
        u8 m_flags[4];      // 0
        u8 m_low[3][2];     // 4: the lower 16 bits of the vertex indexes
        u8 m_high[3];       // 10

        void Clear() __asm__("__ct__Q220CCollisionFileFormat11CFaceFormatFv");   // the constructor, which is empty
        CFaceFormat() { Clear(); }
        static int PackedSize() {
            CFaceFormat format;
            return 13;
        }
        void Set(const void* data) { x_memcpy_pointer(this, data, sizeof(CFaceFormat)); }
        u32 Flags() const { return Read32(m_flags); }
        u32 VertexIndex(int i) const { return (m_high[i] << 16) | Read16(m_low[i]); }
    };

    struct CHeader {
        u8 m_data[32];

        CHeader() __asm__("__ct__Q220CCollisionFileFormat17COctreeNodeFormatFv");      // an empty function
    };
    // A node: 32 bits of header, then the indexes of its children, or its faces when it has no children
    struct COctreeNodeFormat {
        u8 m_header[4];     // 0
        u8 m_faceList[28];  // 4

        static int HeaderSize() {
            CHeader header;
            return 4;
        }
        static int ChildrenOffset() __asm__("HeaderSize__Q220CCollisionFileFormat17COctreeNodeFormatFv");  // the separate copy of HeaderSize

        u32 Header() const { return Read32(m_header); }
        int NChildren() const { return Header() >> 28; }
        bool IsLeaf() const { return (Header() >> 28) == 0; }
        bool UseLargeIndexes() const { return (Header() & 0x0F000000) != 0; }
        bool HasChild(int octant) const { return (Header() & (0x10000 << octant)) != 0; }
        u32 FaceListData() const { return Read32(m_faceList); }
        u32 FaceListIndex() const { return FaceListData() & 0xFFFFFF; }
        int NFaces() const { return (Header() & 0xFFFF) | ((FaceListData() >> 24) << 16); }
        const u8* ChildOctreeIndexes() const { return m_header + ChildrenOffset(); }
        int PackedSize() const {
            int children = NChildren();
            bool large = UseLargeIndexes();
            int size = HeaderSize();
            if (children != 0) {
                if (large)
                    return size + children * 3;
                return size + children * 2;
            }
            return size + 4;
        }
    };
};

namespace CollisionOctree {
struct CBounds {
    vector3 m_min;  // 0
    vector3 m_max;  // 12

    CBounds() {
        m_min.Zero();
        m_max.Zero();
    }
    void Build(const CBounds& parent, COctant octant);
};
}

class CMaterial {
public:
    char unknown0[8];
    int m_types;    // 8
};

namespace x_std {
template <class T> class allocator;
template <class T, class A> class vector {
public:
    int size() const { return m_finish - m_start; }
    T& operator[](int i) { return m_start[i]; }
    void push_back(const T& value);

private:
    int unknown0;
    T* m_start;     // 4
    T* m_finish;    // 8
    T* m_limit;
};
}
class CMaterials : public x_std::vector<CMaterial*, x_std::allocator<CMaterial*> > {
public:
    CMaterials();
    ~CMaterials();
};

namespace CollisionOctree {
class CFace {
public:
    vector3 m_normal;               // 0
    const vector3* m_vertices[3];   // 12
    // One 32-bit number from the file: the kinds of the face are bits 16 to 23, its material bits 0 to 15.
    union {
        u32 m_flags;                // 24
        u8 m_flagBytes[4];
        u16 m_flagHalves[2];
    };
    // Which part of the number that is depends on the byte order of the processor.
#ifdef TARGET_GC
    enum { KINDS_BYTE = 1, MATERIAL_HALF = 1 };
#else
    enum { KINDS_BYTE = 2, MATERIAL_HALF = 0 };
#endif

    CFace() {}
    void Load(const CCollisionFileFormat::CFaceFormat& format, const vector3* vertices);
    bool FindCollisionWithRay(CCollision& collision, const vector3& start, const vector3& movement) const;
    bool FindCollisionFromSphere(CCollision& collision, const CSphereCast& cast) const;

    u8 Kinds() const { return m_flagBytes[KINDS_BYTE]; }
    int MaterialIndex() const { return m_flagHalves[MATERIAL_HALF]; }  // counted from 1
    // The result of a test keeps the same record under the name CCollision::CFace.
    const CCollision::CFace* Record() const { return reinterpret_cast<const CCollision::CFace*>(this); }
    static const CFace* Of(const CCollision& collision) { return reinterpret_cast<const CFace*>(collision.m_face); }

    // Is the point inside the edge from a to b, or at most `radius` away from it?
    bool IsInsideEdge(const vector3& point, const vector3& a, const vector3& b, float radius) const {
        bool inside = false;
        vector3 edge = b - a;
        vector3 outward = edge.Cross(m_normal);
        float lengthSquared = edge.SquaredLength();
        vector3 fromA = point - a;
        float side = fromA.Dot(outward);
        if (side <= 0.0f) {
            inside = true;
        } else if (side * side <= lengthSquared * radius * radius) {
            if (fromA.Dot(edge) >= 0.0f) {
                vector3 fromB = point - b;
                if (fromB.Dot(edge) <= 0.0f)
                    inside = true;
                else
                    inside = fromB.SquaredLength() <= radius * radius;
            }
        }
        return inside;
    }
    bool IsInside(const vector3& point, const vector3& a, const vector3& b, const vector3& c, float radius) const {
        bool inside = false;
        if (IsInsideEdge(point, a, b, radius) && IsInsideEdge(point, b, c, radius) && IsInsideEdge(point, c, a, radius))
            inside = true;
        return inside;
    }
};

void SetNonCollidingFaceFlags(u8 flags);
u8 NonCollidingFaceFlags();

extern u8 m_NonCollidingFaceFlags;  // kinds of faces that do not collide
// Counters for debugging. The game never shows them.
extern int m_DebugCountForRayOctreeCast;
extern int m_DebugCountForSphereOctreeCast;
extern int m_DebugCountForRayFaceCast;
extern int m_DebugCountForEarlyOutRayCast;
extern int m_DebugCountForSphereFaceCast;
extern int m_DebugCountForEarlyOutSphereCast;
extern int m_DebugCountForSphereEdgeCheck;
extern int m_DebugCountForSphereVertexCheck;
extern int m_DebugCountForSphereLeafCheck;
extern int m_DebugCountForEarlyOutSphereLeafCheck;
extern int m_DebugCountForRayLeafCheck;
extern int m_DebugCountForEarlyOutRayLeafCheck;
extern int m_DebugCountForRayCastInLeaf;
extern int m_DebugCountForSphereCastInLeaf;
}

// The contents of a node: 32 bytes. Only leaves have faces.
class CCollisionOctreeNode {
public:
    CollisionOctree::CBounds m_bounds;          // 0
    int m_faceCount;                            // 24
    const CollisionOctree::CFace** m_faces;     // 28

    void Load(const CCollisionFileFormat::COctreeNodeFormat& format, const CollisionOctree::CFace** faceLists);
    bool MightTouchMovingSphere(const CSphereCast& cast) const;
    bool FindCollisionFromSphere(CCollision& collision, const CSphereCast& cast) const;
    bool TouchesRay(const vector3& start, const vector3& movement) const;
};

template <class T> class COneWayOctree : public T {
public:
    int m_childCount;                               // 32
    COneWayOctree<T>* m_children[OCTANTS_TOTAL];    // 36

    COneWayOctree();
    ~COneWayOctree();
    void ChangeChild(COctant octant, COneWayOctree<T>* child);
    void DeleteChildren();
    bool HasChildren() const { return m_childCount > 0; }
};
typedef COneWayOctree<CCollisionOctreeNode> COctree;


// The nodes near the last sphere that was tested
class CCollisionOctreeCachedInfo {
public:
    const COctree* m_nodes[100];    // 0
    const COctree** m_finish;       // 400
    const COctree** m_limit;        // 404
    Intersection::CBox m_box;       // 408
    signed char m_skip;             // 432: number of tests that do not use the list
    signed char m_retries;          // 433

    CCollisionOctreeCachedInfo() {
        m_limit = m_nodes + 100;
        m_retries = 30;
        m_skip = 0;
        m_finish = m_nodes;
    }
    bool IsEmpty() const { return m_nodes == m_finish; }
    bool IsFull() const { return m_finish >= m_limit; }
    void Clear() { m_finish = m_nodes; }
};

// CCollisionOctree::CMemoryUsage. INFERRED: the names of the numbers.
struct CCollisionOctreeMemoryUsage {
    int m_faces;            // 0
    int m_faceBytes;        // 4
    int m_faceListBytes;    // 8
    int m_nodeBytes;        // 12
    int m_materialBytes;    // 16
    int m_vertexes;         // 20
    int m_vertexBytes;      // 24
    int m_unknown28;

    CCollisionOctreeMemoryUsage() {
        m_faces = 0;
        m_faceBytes = 0;
        m_faceListBytes = 0;
        m_nodeBytes = 0;
        m_materialBytes = 0;
        m_vertexes = 0;
        m_vertexBytes = 0;
        m_unknown28 = 0;
    }
    CCollisionOctreeMemoryUsage& operator+=(const CCollisionOctreeMemoryUsage& other) {
        m_faces += other.m_faces;
        m_faceBytes += other.m_faceBytes;
        m_faceListBytes += other.m_faceListBytes;
        m_nodeBytes += other.m_nodeBytes;
        m_materialBytes += other.m_materialBytes;
        m_vertexes += other.m_vertexes;
        m_vertexBytes += other.m_vertexBytes;
        m_unknown28 += other.m_unknown28;
        return *this;
    }
    CCollisionOctreeMemoryUsage& operator-=(const CCollisionOctreeMemoryUsage& other) {
        m_faces -= other.m_faces;
        m_faceBytes -= other.m_faceBytes;
        m_faceListBytes -= other.m_faceListBytes;
        m_nodeBytes -= other.m_nodeBytes;
        m_materialBytes -= other.m_materialBytes;
        m_vertexes -= other.m_vertexes;
        m_vertexBytes -= other.m_vertexBytes;
        m_unknown28 -= other.m_unknown28;
        return *this;
    }
};

// Measured how long a part of the loading takes. INFERRED: only the zeros and the names are left in the retail game.
class CLoadTimer {
public:
    CLoadTimer(const char* name) {
        m_total = 0;
        m_isRunning = 0;
    }

private:
    long long m_total;  // 0
    long long m_start;  // 8
    int m_isRunning;    // 16
    int m_samples;      // 20
    int m_unknown24[2];
};

#endif
