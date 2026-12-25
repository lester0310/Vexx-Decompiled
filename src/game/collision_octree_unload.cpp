// Vexx (GJXP51) - collision_octree_unload
// Address: 0x8011F1C8 - 0x8011F39C (size 0x1D4)
// Symbol: unload__16CCollisionOctree
//
// Frees everything a collision octree owns and takes its memory off the global total.
// The unit declares its own small view of the class, because Q_CollisionOctree.hpp types these
// members differently (it has the partition table as a face array).

struct COctreeNode {
    char m_data[68];

    void DeleteChildren() __asm__("fn_80247928");
    ~COctreeNode(); // __dt__37COneWayOctree_20CCollisionOctreeNode_Fv
};

struct CMaterialList {
    ~CMaterialList(); // __dt__10CMaterialsFv
};

struct CMemoryUsage {
    int m_bytes[8];

    CMemoryUsage& operator-=(const CMemoryUsage& other) {
        m_bytes[0] -= other.m_bytes[0];
        m_bytes[1] -= other.m_bytes[1];
        m_bytes[2] -= other.m_bytes[2];
        m_bytes[3] -= other.m_bytes[3];
        m_bytes[4] -= other.m_bytes[4];
        m_bytes[5] -= other.m_bytes[5];
        m_bytes[6] -= other.m_bytes[6];
        m_bytes[7] -= other.m_bytes[7];
        return *this;
    }
};

extern "C" CMemoryUsage lbl_8030A114; // used by all octrees

class CCollisionOctree {
public:
    void unload();

    int m_VertexCount;
    int m_FaceCount;
    int m_NodeCount;
    int m_FaceListTableCount;
    char* m_Vertices;
    char** m_FacePartitions; // 20
    int m_FacePartitionCount;
    COctreeNode* m_NodeTable; // 28
    char* m_FaceListTable;
    CMaterialList* m_Materials; // 36
    char m_Bounds[48];
    COctreeNode* m_RootNode;     // 88
    CMemoryUsage m_MemoryUsage;  // 92
};

void CCollisionOctree::unload() {
    for (int i = 0; i < m_FacePartitionCount; i++) {
        delete[] m_FacePartitions[i];
        m_FacePartitions[i] = 0;
    }
    m_FacePartitionCount = 0;
    delete[] m_Vertices;
    m_Vertices = 0;
    delete[] m_FacePartitions;
    m_FacePartitions = 0;
    delete[] m_FaceListTable;
    m_FaceListTable = 0;
    if (m_NodeTable != 0) {
        // The nodes live in one array, so unlink them before freeing it.
        m_RootNode->DeleteChildren();
        delete[] m_NodeTable;
    } else {
        delete m_RootNode;
    }
    m_RootNode = 0;
    delete m_Materials;
    lbl_8030A114 -= m_MemoryUsage;
}
