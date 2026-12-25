// Vexx (GJXP51) - collision_octree_load_nodes
// Address: 0x8011E8DC - 0x8011ECA0 (size 0x3C4)
// Symbol: LoadOctreeNodes__16CCollisionOctreeFP3Iff
//
// CCollisionOctree::LoadOctreeNodes: unpacks the nodes of the octree and links them to their children.

class Iff;
struct CFace;
struct COctreeNode;
struct COctreeNodeFormat;

extern "C" {
int chunkLength__3IffFv(Iff*);
void readS32_pointer(Iff*, int*, int count);
void readS32__3IffFPii(Iff*, void*, int);
int x_memcpy_pointer(void*, const void*, unsigned int); // returning int gives the argument order
void Load__20CCollisionOctreeNodeFRCQ220CCollisionFileFormat17COctreeNodeFormatPCQ215CollisionOctree5CFacePPCQ215CollisionOctree5CFace(COctreeNode*, const COctreeNodeFormat&, CFace**); // loads the node's faces
int fn_8024772C();                                                 // packed size of the flags
void ChangeChild__37COneWayOctree_20CCollisionOctreeNode_F7COctantP37COneWayOctree_20CCollisionOctreeNode_(COctreeNode*, int octant, COctreeNode* child);    // changes a child
}

struct ZeroPair {
    int first, second;
};

// Same timer block as in the other octree loaders.
struct CLoadTimer {
    ZeroPair m_pair;
    char m_gap[8];
    int m_third;
    char m_tail[12];
};

static inline int Read16(const unsigned char* data) { return data[0] | (data[1] << 8); }
static inline int Read24(const unsigned char* data) { return (data[2] << 16) | (data[1] << 8) | data[0]; }
static inline unsigned int Read32(const unsigned char* data) {
    return (data[3] << 24) | (data[2] << 16) | (data[1] << 8) | data[0];
}

struct CPackedValue {
    char m_data[32];

    CPackedValue() __asm__("fn_80247754");
};

// A packed node: 32 bits of flags, then the indexes of its children.
struct COctreeNodeFormat {
    unsigned char m_data[32];

    static int FlagsSize() {
        CPackedValue value;
        return 4;
    }

    unsigned int Flags() const { return Read32(m_data); }
    int ChildCount() const { return Flags() >> 28; }
    bool UsesLargeIndexes() const { return (Flags() & 0x0F000000) != 0; }
    bool HasChild(int octant) const { return (Flags() & (0x10000 << octant)) != 0; }
    int PackedSize() const {
        int children = ChildCount();
        bool large = UsesLargeIndexes();
        int size = FlagsSize();
        if (children != 0) {
            if (large) {
                return size + children * 3;
            }
            return size + children * 2;
        }
        return size + 4;
    }
    static int PackedSize(const char* data) {
        COctreeNodeFormat format;
        x_memcpy_pointer(&format, data, FlagsSize());
        return format.PackedSize();
    }
};

struct COctreeNode {
    char m_data[68];

    COctreeNode() __asm__("fn_802477E8");
    ~COctreeNode(); // __dt__37COneWayOctree_20CCollisionOctreeNode_Fv
};

struct CCollisionOctree {
    int m_vertexCount;
    int m_faceCount;
    int m_nodeCount;        // 8
    char padC[28 - 12];
    COctreeNode* m_nodes;   // 28
    CFace** m_faceLists;    // 32
    char pad24[104 - 36];
    int m_nodeBytes;        // 104
};

extern "C" void LoadOctreeNodes__16CCollisionOctreeFP3Iff(CCollisionOctree* self, Iff* iff) {
    CLoadTimer timer;
    ZeroPair zero = { 0, 0 };
    timer.m_pair = zero;
    timer.m_third = 0;

    int bytes = chunkLength__3IffFv(iff);
    int count;
    readS32_pointer(iff, &count, 1);
    bytes -= 4;
    self->m_nodeCount = count;
    self->m_nodes = new COctreeNode[count];
    self->m_nodeBytes += self->m_nodeCount * 68;

    // The packed nodes are read into the end of the array and unpacked from its start.
    char* input = (char*)(self->m_nodes + self->m_nodeCount) - bytes;
    readS32__3IffFPii(iff, input, bytes);
    for (int i = 0; i < self->m_nodeCount; i++) {
        COctreeNodeFormat format;
        int size = COctreeNodeFormat::PackedSize(input);
        x_memcpy_pointer(&format, input, size);
        COctreeNode* node = &self->m_nodes[i];
        *node = COctreeNode();
        Load__20CCollisionOctreeNodeFRCQ220CCollisionFileFormat17COctreeNodeFormatPCQ215CollisionOctree5CFacePPCQ215CollisionOctree5CFace(node, format, self->m_faceLists);
        if (format.ChildCount() != 0) {
            const unsigned char* child = format.m_data + fn_8024772C();
            bool large = format.UsesLargeIndexes();
            for (int octant = 0; octant <= 7; octant++) {
                if (format.HasChild(octant)) {
                    int index;
                    if (large) {
                        index = Read24(child);
                        child += 3;
                    } else {
                        index = Read16(child);
                        child += 2;
                    }
                    ChangeChild__37COneWayOctree_20CCollisionOctreeNode_F7COctantP37COneWayOctree_20CCollisionOctreeNode_(node, octant, &self->m_nodes[index]);
                }
            }
        }
        input += format.PackedSize();
    }
}
