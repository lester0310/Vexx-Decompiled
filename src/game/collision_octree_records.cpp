// Vexx (GJXP51) - octree bounds, and the faces and nodes as they are in the file
// Range: 0x8011D718 - 0x8011DAD4 (956 bytes, 3 functions). Owns .rodata 0x8026DF3C-0x8026DF44.
//
// Class and function names are from the PS2 build. Member names are descriptive.

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
float x_1oversqrt__Ff(float);
extern int lbl_802A64B8; // number of faces without a normal
}

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float LengthSquared() const { return x * x + y * y + z * z; }
    vector3 Cross(const vector3& v) const { return vector3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x); }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    bool Normalize() {
        float lengthSquared = LengthSquared();
        bool valid = lengthSquared >= 1e-25f;
        if (valid) {
            *this *= x_1oversqrt__Ff(lengthSquared);
        }
        return valid;
    }
};
inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }

// The file is little-endian and not aligned.
inline u32 Read16(const u8* p) { return p[0] | (p[1] << 8); }
inline u32 Read32(const u8* p) { return (p[3] << 24) | (p[2] << 16) | (p[1] << 8) | p[0]; }

struct PackedFace {
    u8 m_flags[4];     // 0
    u8 m_low[3][2];    // 4
    u8 m_high[3];      // 10

    u32 Flags() const { return Read32(m_flags); }
    u32 VertexIndex(int i) const { return (m_high[i] << 16) | Read16(m_low[i]); }
};

struct PackedNode {
    u8 m_header[4];    // 0
    u8 m_faceList[4];  // 4

    u32 Header() const { return Read32(m_header); }
    bool IsLeaf() const { return (Header() >> 28) == 0; }
    u32 FaceList() const { return Read32(m_faceList); }
    u32 FaceListIndex() const { return FaceList() & 0xFFFFFF; }
    int FaceCount() const { return (Header() & 0xFFFF) | ((FaceList() >> 24) << 16); }
};

struct Bounds {
    vector3 m_min; // 0
    vector3 m_max; // 12
};

struct Face {
    vector3 m_normal;             // 0
    const vector3* m_vertices[3]; // 12
    u32 m_flags;                  // 24
};

struct Node {
    Bounds m_bounds;          // 0
    int m_faceCount;          // 24
    const Face** m_faces;     // 28
};

extern "C" {
// 0x8011D718: the bounds of one of the eight parts of a cube
void Build__Q215CollisionOctree7CBoundsRCQ215CollisionOctree7CBounds7COctant(Bounds* self, const Bounds& parent, int octant) {
    float half = (parent.m_max.x - parent.m_min.x) * 0.5f;
    self->m_min = parent.m_min;
    switch (octant) {
    case 0:
        break;
    case 1:
        self->m_min.x += half;
        break;
    case 2:
        self->m_min.y += half;
        break;
    case 3:
        self->m_min.x += half;
        self->m_min.y += half;
        break;
    case 4:
        self->m_min.z += half;
        break;
    case 5:
        self->m_min.x += half;
        self->m_min.z += half;
        break;
    case 6:
        self->m_min.y += half;
        self->m_min.z += half;
        break;
    case 7:
        self->m_min.x += half;
        self->m_min.y += half;
        self->m_min.z += half;
        break;
    }
    self->m_max.x = self->m_min.x + half;
    self->m_max.y = self->m_min.y + half;
    self->m_max.z = self->m_min.z + half;
}

// 0x8011D854
void Load__Q215CollisionOctree5CFaceFRCQ220CCollisionFileFormat11CFaceFormatPC7vector3(Face* self, const PackedFace& packed, const vector3* vertices) {
    for (int i = 0; i < 3; ++i)
        self->m_vertices[i] = &vertices[packed.VertexIndex(i)];
    vector3 a = *self->m_vertices[1] - *self->m_vertices[0];
    vector3 b = *self->m_vertices[2] - *self->m_vertices[0];
    self->m_normal = a.Cross(b);
    if (!self->m_normal.Normalize())
        ++lbl_802A64B8;
    self->m_flags = packed.Flags();
}

// 0x8011DA38: only leaves have faces
void Load__20CCollisionOctreeNodeFRCQ220CCollisionFileFormat17COctreeNodeFormatPCQ215CollisionOctree5CFacePPCQ215CollisionOctree5CFace(Node* self, const PackedNode& packed, const Face** faceLists) {
    if (packed.IsLeaf()) {
        self->m_faces = faceLists + packed.FaceListIndex();
        self->m_faceCount = packed.FaceCount();
    } else {
        self->m_faces = 0;
        self->m_faceCount = 0;
    }
}
}
