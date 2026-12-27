// Vexx (GJXP51) - CollisionOctree: the fixed collision geometry, its file, and the tests of rays and moving spheres against it
// Range: 0x8011D718 - 0x8012223C (19236 bytes). The file name is from the PS2 release.
// Built with -mps-float. Owns .rodata 0x8026DEC8-0x8026E140, so the strings and constants must stay literals.
#pragma implementation "collision_octree.hpp"
#include "game/collision_octree.hpp"
#include "game/game_allocator.hpp"
#include "game/iff.hpp"
#include "game/text_file_parser.hpp"

// INFERRED: nothing reads it. Retail has it here, perhaps of a source file that is otherwise gone.
static int lbl_802A6470[2] __attribute__((aligned(8))) = {0, 0};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026DEC8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026DEF4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026DF10[] = "Filename not saved in release builds.";
extern const float lbl_8026DF38 = 0.0f;
}

class CGame {
public:
    void LogWarning(const char* format, ...);
};
extern "C" CGame* _g_Game;
extern "C" void x_DumpHeapInfo2();
extern "C" float Distance__10CCollisionCFv(const CCollision* collision);  // the separate copy of CCollision::Fraction
CMaterial* CreateMaterialByParsing(CTextFileParser& parser) __asm__("CreateByParsing__9CMaterialFR15CTextFileParser");

namespace x_std {
template <class T> const T& max(const T& a, const T& b);
template <class T> const T& min(const T& a, const T& b);
template <class T> void fill(T* first, T* last, const T& value);
}

namespace Rendering {
class CBufferedLineSegmentVertexes {
public:
    CBufferedLineSegmentVertexes();
    ~CBufferedLineSegmentVertexes();
private:
    int m_count;
    char unknown4[804];
};
}

namespace CollisionOctree {
u8 m_NonCollidingFaceFlags = 0;
}
float CCollisionOctree::m_DebugMaxRenderingDistance = 0.0f;  // nothing reads it
namespace CollisionOctree {
int m_DebugCountForRayOctreeCast = 0;
int m_DebugCountForSphereOctreeCast = 0;
int m_DebugCountForRayFaceCast = 0;
int m_DebugCountForEarlyOutRayCast = 0;
int m_DebugCountForSphereFaceCast = 0;
int m_DebugCountForEarlyOutSphereCast = 0;
int m_DebugCountForSphereEdgeCheck = 0;
int m_DebugCountForSphereVertexCheck = 0;
int m_DebugCountForSphereLeafCheck = 0;
int m_DebugCountForEarlyOutSphereLeafCheck = 0;
int m_DebugCountForRayLeafCheck = 0;
int m_DebugCountForEarlyOutRayLeafCheck = 0;
int m_DebugCountForRayCastInLeaf = 0;
int m_DebugCountForSphereCastInLeaf = 0;
}
int FacesWithoutNormal = 0;

CCollisionOctree::CMemoryUsage CCollisionOctree::m_MemoryUsedByAll;
vector3 CCollisionOctree::m_DebugMaxRenderingPoint;  // nothing reads it
static Rendering::CBufferedLineSegmentVertexes DebugLines;

static inline float Absolute(float value) {
    float result = value;
    if (result < 0.0f)
        result = -result;
    return result;
}

static inline bool Normalize(vector3& v) {
    float lengthSquared = v.SquaredLength();
    bool valid = lengthSquared >= 1e-25f;
    if (valid)
        v *= x_1oversqrt(lengthSquared);
    return valid;
}

namespace CollisionOctree {
// 0x8011D718: the bounds of one of the eight parts of a cube
void CBounds::Build(const CBounds& parent, COctant octant) {
    float half = (parent.m_max.X - parent.m_min.X) * 0.5f;
    m_min = parent.m_min;
    switch (octant) {
    case 0:
        break;
    case 1:
        m_min.X += half;
        break;
    case 2:
        m_min.Y += half;
        break;
    case 3:
        m_min.X += half;
        m_min.Y += half;
        break;
    case 4:
        m_min.Z += half;
        break;
    case 5:
        m_min.X += half;
        m_min.Z += half;
        break;
    case 6:
        m_min.Y += half;
        m_min.Z += half;
        break;
    case 7:
        m_min.X += half;
        m_min.Y += half;
        m_min.Z += half;
        break;
    }
    m_max.X = m_min.X + half;
    m_max.Y = m_min.Y + half;
    m_max.Z = m_min.Z + half;
}

// 0x8011D854
void CFace::Load(const CCollisionFileFormat::CFaceFormat& format, const vector3* vertices) {
    for (int i = 0; i < 3; ++i)
        m_vertices[i] = &vertices[format.VertexIndex(i)];
    vector3 a = *m_vertices[1] - *m_vertices[0];
    vector3 b = *m_vertices[2] - *m_vertices[0];
    m_normal = a.Cross(b);
    if (!Normalize(m_normal))
        ++FacesWithoutNormal;
    m_flags = format.Flags();
}
}

// 0x8011DA38: only leaves have faces
void CCollisionOctreeNode::Load(const CCollisionFileFormat::COctreeNodeFormat& format, const CollisionOctree::CFace** faceLists) {
    if (format.IsLeaf()) {
        m_faces = faceLists + format.FaceListIndex();
        m_faceCount = format.NFaces();
    } else {
        m_faces = 0;
        m_faceCount = 0;
    }
}

// 0x8011DAD4
bool CCollisionOctreeNode::MightTouchMovingSphere(const CSphereCast& cast) const
{
    float radius = cast.m_Radius;
    const vector3& movement = cast.m_Movement;

    float minX = m_bounds.m_min.X - radius;
    float maxX = m_bounds.m_max.X + radius;
    float minY = m_bounds.m_min.Y - radius;
    float maxY = m_bounds.m_max.Y + radius;
    float minZ = m_bounds.m_min.Z - radius;
    float maxZ = m_bounds.m_max.Z + radius;

    float endY = cast.m_Start.Y + movement.Y;
    float endX = cast.m_Start.X + movement.X;
    float endZ = cast.m_Start.Z + movement.Z;
    vector3 end;
    end.X = endX;
    end.Y = endY;
    end.Z = endZ;

    CollisionOctree::m_DebugCountForSphereLeafCheck++;

    if ((cast.m_Start.X >= minX && cast.m_Start.X <= maxX &&
         cast.m_Start.Y >= minY && cast.m_Start.Y <= maxY &&
         cast.m_Start.Z >= minZ && cast.m_Start.Z <= maxZ) ||
        (end.X >= minX && end.X <= maxX &&
         end.Y >= minY && end.Y <= maxY &&
         end.Z >= minZ && end.Z <= maxZ))
    {
        CollisionOctree::m_DebugCountForEarlyOutSphereLeafCheck++;
        return true;
    }

    // Plane 1: X = minX
    float dStartXMin = cast.m_Start.X - minX;
    float dEndXMin = end.X - minX;
    if (dStartXMin * dEndXMin < 0.0f)
    {
        float t = dStartXMin / (dStartXMin - dEndXMin);
        float y = cast.m_Start.Y + t * (end.Y - cast.m_Start.Y);
        if (y >= minY && y <= maxY)
        {
            float z = cast.m_Start.Z + t * (end.Z - cast.m_Start.Z);
            if (z >= minZ && z <= maxZ)
                return true;
        }
    }
    else if (dStartXMin < 0.0f)
    {
        return false;
    }

    // Plane 2: X = maxX
    float dStartXMax = cast.m_Start.X - maxX;
    float dEndXMax = end.X - maxX;
    if (dStartXMax * dEndXMax < 0.0f)
    {
        float t = dStartXMax / (dStartXMax - dEndXMax);
        float y = cast.m_Start.Y + t * (end.Y - cast.m_Start.Y);
        if (y >= minY && y <= maxY)
        {
            float z = cast.m_Start.Z + t * (end.Z - cast.m_Start.Z);
            if (z >= minZ && z <= maxZ)
                return true;
        }
    }
    else if (dStartXMax > 0.0f)
    {
        return false;
    }

    // Plane 3: Z = minZ
    float dStartZMin = cast.m_Start.Z - minZ;
    float dEndZMin = end.Z - minZ;
    if (dStartZMin * dEndZMin < 0.0f)
    {
        float t = dStartZMin / (dStartZMin - dEndZMin);
        float y = cast.m_Start.Y + t * (end.Y - cast.m_Start.Y);
        if (y >= minY && y <= maxY)
        {
            float x = cast.m_Start.X + t * (end.X - cast.m_Start.X);
            if (x >= minX && x <= maxX)
                return true;
        }
    }
    else if (dStartZMin < 0.0f)
    {
        return false;
    }

    // Plane 4: Z = maxZ
    float dStartZMax = cast.m_Start.Z - maxZ;
    float dEndZMax = end.Z - maxZ;
    if (dStartZMax * dEndZMax < 0.0f)
    {
        float t = dStartZMax / (dStartZMax - dEndZMax);
        float y = cast.m_Start.Y + t * (end.Y - cast.m_Start.Y);
        if (y >= minY && y <= maxY)
        {
            float x = cast.m_Start.X + t * (end.X - cast.m_Start.X);
            if (x >= minX && x <= maxX)
                return true;
        }
    }
    else if (dStartZMax > 0.0f)
    {
        return false;
    }

    // Plane 5: Y = minY
    float dStartYMin = cast.m_Start.Y - minY;
    float dEndYMin = end.Y - minY;
    if (dStartYMin * dEndYMin < 0.0f)
    {
        float t = dStartYMin / (dStartYMin - dEndYMin);
        float x = cast.m_Start.X + t * (end.X - cast.m_Start.X);
        if (x >= minX && x <= maxX)
        {
            float z = cast.m_Start.Z + t * (end.Z - cast.m_Start.Z);
            if (z >= minZ && z <= maxZ)
                return true;
        }
    }
    else if (dStartYMin < 0.0f)
    {
        return false;
    }

    // Plane 6: Y = maxY
    float dStartYMax = cast.m_Start.Y - maxY;
    float dEndYMax = end.Y - maxY;
    if (dStartYMax * dEndYMax < 0.0f)
    {
        float t = dStartYMax / (dStartYMax - dEndYMax);
        float x = cast.m_Start.X + t * (end.X - cast.m_Start.X);
        if (x >= minX && x <= maxX)
        {
            float z = cast.m_Start.Z + t * (end.Z - cast.m_Start.Z);
            if (z >= minZ && z <= maxZ)
                return true;
        }
    }
    else if (dStartYMax > 0.0f)
    {
        return false;
    }

    return false;
}

// 0x8011DF38
bool CCollisionOctreeNode::FindCollisionFromSphere(CCollision& collision, const CSphereCast& cast) const
{
    CCollision localCol;
    int faceCount = m_faceCount;
    const CollisionOctree::CFace* const* faceList = m_faces;
    const CollisionOctree::CFace* const* faceEnd = faceList + faceCount;
    const CollisionOctree::CFace* const* facePtr = faceList;
    CollisionOctree::m_DebugCountForSphereCastInLeaf++;
    bool bHit = false;
    float bestFraction = 100000.0f;

    while (facePtr < faceEnd)
    {
        const CollisionOctree::CFace* face = *facePtr;
        if (face->FindCollisionFromSphere(localCol, cast))
        {
            float fraction = localCol.m_contact.m_fraction;
            bHit = true;
            const CCollision* pBest = &localCol;
            if (fraction < bestFraction)
            {
                bestFraction = fraction;
                collision = *pBest;
                if (fraction <= 0.0f)
                    break;
            }
        }
        facePtr++;
    }

    return bHit;
}

// 0x8011E05C
bool CCollisionOctreeNode::TouchesRay(const vector3& start, const vector3& movement) const
{
    const float eps = 0.01f;

    float minX = m_bounds.m_min.X - eps;
    float maxX = m_bounds.m_max.X + eps;
    float minY = m_bounds.m_min.Y - eps;
    float maxY = m_bounds.m_max.Y + eps;
    float minZ = m_bounds.m_min.Z - eps;
    float maxZ = m_bounds.m_max.Z + eps;

    float endX = start.X + movement.X;
    float endY = start.Y + movement.Y;
    float endZ = start.Z + movement.Z;
    vector3 end;
    end.X = endX;
    end.Y = endY;
    end.Z = endZ;

    CollisionOctree::m_DebugCountForRayLeafCheck++;

    bool bHit = false;

    if ((start.X >= minX && start.X <= maxX &&
         start.Y >= minY && start.Y <= maxY &&
         start.Z >= minZ && start.Z <= maxZ) ||
        (end.X >= minX && end.X <= maxX &&
         end.Y >= minY && end.Y <= maxY &&
         end.Z >= minZ && end.Z <= maxZ))
    {
        CollisionOctree::m_DebugCountForEarlyOutRayLeafCheck++;
        bHit = true;
    }
    else
    {
        // Planes 1 & 2: X
        if (movement.X != 0.0f)
        {
            // Plane 1: X = minX
            float dStartXMin = start.X - minX;
            float dEndXMin = end.X - minX;
            if (dStartXMin * dEndXMin < 0.0f)
            {
                float t = -dStartXMin / movement.X;
                float y = start.Y + t * movement.Y;
                if (y >= minY && y <= maxY)
                {
                    float z = start.Z + t * movement.Z;
                    if (z >= minZ && z <= maxZ)
                        return true;
                }
            }
            else if (dStartXMin < 0.0f)
            {
                return false;
            }

            // Plane 2: X = maxX
            float dStartXMax = start.X - maxX;
            float dEndXMax = end.X - maxX;
            if (dStartXMax * dEndXMax < 0.0f)
            {
                float t = -dStartXMax / movement.X;
                float y = start.Y + t * movement.Y;
                if (y >= minY && y <= maxY)
                {
                    float z = start.Z + t * movement.Z;
                    if (z >= minZ && z <= maxZ)
                        return true;
                }
            }
            else if (dStartXMax > 0.0f)
            {
                return false;
            }
        }

        // Planes 3 & 4: Z
        if (movement.Z != 0.0f)
        {
            // Plane 3: Z = minZ
            float dStartZMin = start.Z - minZ;
            float dEndZMin = end.Z - minZ;
            if (dStartZMin * dEndZMin < 0.0f)
            {
                float t = -dStartZMin / movement.Z;
                float y = start.Y + t * movement.Y;
                if (y >= minY && y <= maxY)
                {
                    float x = start.X + t * movement.X;
                    if (x >= minX && x <= maxX)
                        return true;
                }
            }
            else if (dStartZMin < 0.0f)
            {
                return false;
            }

            // Plane 4: Z = maxZ
            float dStartZMax = start.Z - maxZ;
            float dEndZMax = end.Z - maxZ;
            if (dStartZMax * dEndZMax < 0.0f)
            {
                float t = -dStartZMax / movement.Z;
                float y = start.Y + t * movement.Y;
                if (y >= minY && y <= maxY)
                {
                    float x = start.X + t * movement.X;
                    if (x >= minX && x <= maxX)
                        return true;
                }
            }
            else if (dStartZMax > 0.0f)
            {
                return false;
            }
        }

        // Planes 5 & 6: Y
        if (movement.Y != 0.0f)
        {
            // Plane 5: Y = minY
            float dStartYMin = start.Y - minY;
            float dEndYMin = end.Y - minY;
            if (dStartYMin * dEndYMin < 0.0f)
            {
                float t = -dStartYMin / movement.Y;
                float x = start.X + t * movement.X;
                if (x >= minX && x <= maxX)
                {
                    float z = start.Z + t * movement.Z;
                    if (z >= minZ && z <= maxZ)
                        return true;
                }
            }
            else if (dStartYMin < 0.0f)
            {
                return false;
            }

            // Plane 6: Y = maxY
            float dStartYMax = start.Y - maxY;
            float dEndYMax = end.Y - maxY;
            if (dStartYMax * dEndYMax < 0.0f)
            {
                float t = -dStartYMax / movement.Y;
                float x = start.X + t * movement.X;
                if (x >= minX && x <= maxX)
                {
                    float z = start.Z + t * movement.Z;
                    if (z >= minZ && z <= maxZ)
                        return true;
                }
            }
            else if (dStartYMax > 0.0f)
            {
                return false;
            }
        }
    }

    return bHit;
}

// 0x8011E4E4
void CCollisionOctree::LoadFaces(Iff* iff) {
    CLoadTimer timer("Load collision faces");
    iff->chunkLength();
    int count;
    iff->readS32(&count, 1);
    m_faceCount = count;
    m_faceBlockCount = (count + FACES_PER_BLOCK - 1) / FACES_PER_BLOCK;
    m_faceBlocks = new CollisionOctree::CFace*[m_faceBlockCount];
    x_std::fill(m_faceBlocks, m_faceBlocks + m_faceBlockCount, (CollisionOctree::CFace*)0);

    int left = m_faceCount;
    m_memoryUsage.m_faceBytes += left * sizeof(CollisionOctree::CFace);
    m_memoryUsage.m_faces += left;
    int block = 0;
    while (left > 0) {
        int n = x_std::min(left, (int)FACES_PER_BLOCK);
        CollisionOctree::CFace* faces = new CollisionOctree::CFace[n];
        m_faceBlocks[block] = faces;
        left -= n;
        if (!faces)
            x_DumpHeapInfo2();

        // Read the packed faces into the end of the block, then expand them from the start.
        CCollisionFileFormat::CFaceFormat packed;
        const u8* in = reinterpret_cast<u8*>(faces + n) - n * 13;
        iff->readMisc((void*)in, n * 13);
        for (int i = 0; i < n; ++i) {
            CCollisionFileFormat::CFaceFormat::PackedSize();
            packed.Set(in);
            faces[i].Load(packed, m_vertices);
            in += CCollisionFileFormat::CFaceFormat::PackedSize();
        }
        ++block;
    }

    if (FacesWithoutNormal > 0) {
        _g_Game->LogWarning("Could not find normals for %i faces (slivers?) in %s \n", FacesWithoutNormal, iff->fileName);
        FacesWithoutNormal = 0;
    }
}

// 0x8011E6D8: the faces of all leaves, one list after the other
void CCollisionOctree::LoadFaceLists(Iff* iff) {
    int faceCount = m_faceCount;
    const bool smallIndexes = faceCount <= 65535;
    CLoadTimer timer("Load collision face lists");
    struct {
        CCollisionFileFormat::CValue16Format small;
        CCollisionFileFormat::CValue24Format large;
    } packed;  // INFERRED: the two are neighbours on the stack
    int bytes = iff->chunkLength();
    int count;
    iff->readS32(&count, 1);
    bytes -= 4;
    m_faceListCount = count;
    m_faceLists = new const CollisionOctree::CFace*[count];
    m_memoryUsage.m_faceListBytes += m_faceListCount * sizeof(m_faceLists[0]);

    // The indexes are read into the end of the array and replaced by addresses from its start.
    if (smallIndexes) {
        u8* in = reinterpret_cast<u8*>(m_faceLists + m_faceListCount) - bytes;
        iff->readMisc(in, bytes);
        for (int i = 0; i < m_faceListCount; ++i) {
            x_memcpy_pointer(&packed.small, in, 2);
            in += 2;
            int index = packed.small.Value();
            m_faceLists[i] = &m_faceBlocks[index / FACES_PER_BLOCK][index % FACES_PER_BLOCK];
        }
    } else {
        u8* in = reinterpret_cast<u8*>(m_faceLists + m_faceListCount) - bytes;
        iff->readMisc(in, bytes);
        for (int i = 0; i < m_faceListCount; ++i) {
            x_memcpy_pointer(&packed.large, in, 3);
            in += 3;
            int index = packed.large.Value();
            m_faceLists[i] = &m_faceBlocks[index / FACES_PER_BLOCK][index % FACES_PER_BLOCK];
        }
    }
}

// INFERRED: a copy that returns int, which gives the order of the arguments in the loader of the nodes
int CopyPacked(void* to, const void* from, unsigned int size) __asm__("x_memcpy_pointer");
static inline int SizeOfPackedNode(const u8* data) {
    CCollisionFileFormat::COctreeNodeFormat format;
    CopyPacked(&format, data, CCollisionFileFormat::COctreeNodeFormat::HeaderSize());
    return format.PackedSize();
}

// 0x8011E8DC: unpacks the nodes and links them to their children
void CCollisionOctree::LoadOctreeNodes(Iff* iff) {
    typedef CCollisionFileFormat::COctreeNodeFormat Format;
    CLoadTimer timer("Load collision octree nodes");
    int bytes = iff->chunkLength();
    int count;
    iff->readS32(&count, 1);
    bytes -= 4;
    m_nodeCount = count;
    m_nodes = new COctree[count];
    m_memoryUsage.m_nodeBytes += m_nodeCount * sizeof(COctree);

    // The packed nodes are read into the end of the array and unpacked from its start.
    u8* in = reinterpret_cast<u8*>(m_nodes + m_nodeCount) - bytes;
    iff->readMisc(in, bytes);
    for (int i = 0; i < m_nodeCount; i++) {
        Format format;
        int size = SizeOfPackedNode(in);
        CopyPacked(&format, in, size);
        COctree* node = &m_nodes[i];
        *node = COctree();
        node->Load(format, m_faceLists);
        if (format.NChildren() != 0) {
            const u8* child = format.ChildOctreeIndexes();
            bool large = format.UseLargeIndexes();
            for (int octant = 0; octant <= 7; octant++) {
                if (format.HasChild(octant)) {
                    int index;
                    if (large) {
                        index = CCollisionFileFormat::Read24(child);
                        child += 3;
                    } else {
                        index = CCollisionFileFormat::Read16(child);
                        child += 2;
                    }
                    node->ChangeChild((COctant)octant, &m_nodes[index]);
                }
            }
        }
        in += format.PackedSize();
    }
}

static inline void Add(CMaterials& materials, CMaterial* material) { materials.push_back(material); }

// 0x8011ECA0
void CCollisionOctree::Load(Iff* iff) {
    CLoadTimer timer("Load collision octree");
    if (iff->seekChunk("MTRL", 0)) {
        CLoadTimer materialTimer("Load collision materials");
        int length = iff->chunkLength();
        x_std::string text;
        text.Reserve(length);
        char* data = text.Data();
        iff->readString(data, length);
        data[length] = 0;

        CPlainTextFileParser parser(0);
        parser.Load(data, length);
        parser.GetNext();
        while (parser == "Material") {
            CMaterial* material = CreateMaterialByParsing(parser);
            if (material) {
                m_memoryUsage.m_materialBytes += 48;
                if (!m_materials)
                    m_materials = new CMaterials;
                Add(*m_materials, material);
            }
        }
    }

    iff->seekForm("STAT", 1);
    CLoadTimer vertexTimer("Load collision vertexes");
    while (iff->seekNextChunk("Vect", 0)) {
        unsigned int length = iff->chunkLength();
        m_vertexCount += length / 12;
        iff->exitChunk();
    }

    m_vertices = new vector3[m_vertexCount];
    m_memoryUsage.m_vertexBytes += m_vertexCount * 12;
    m_memoryUsage.m_vertexes += m_vertexCount;
    m_vertexCount = 0;

    if (iff->seekFirstChunk("Vect", 0)) {
        do {
            unsigned int count = (unsigned int)iff->chunkLength() / 12;
            iff->readMisc(&m_vertices[m_vertexCount], count * 12);
            m_vertexCount += count;
            iff->exitChunk();
        } while (iff->seekNextChunk("Vect", 0));
    }

    iff->seekChunk("Boun", 1);
    bool hasFaces = false;
    iff->readF32(&m_bounds.m_min.X, 1);
    iff->readF32(&m_bounds.m_max.X, 1);
    iff->readF32(&m_bounds.m_min.Y, 1);
    iff->readF32(&m_bounds.m_max.Y, 1);
    iff->readF32(&m_bounds.m_min.Z, 1);
    iff->readF32(&m_bounds.m_max.Z, 1);
    iff->exitChunk();

    iff->seekChunk("SBou", 1);
    iff->readF32(&m_cube.m_min.X, 1);
    iff->readF32(&m_cube.m_max.X, 1);
    iff->readF32(&m_cube.m_min.Y, 1);
    iff->readF32(&m_cube.m_max.Y, 1);
    iff->readF32(&m_cube.m_min.Z, 1);
    iff->readF32(&m_cube.m_max.Z, 1);
    iff->exitChunk();

    if (iff->seekNextChunk("Face", 0)) {
        LoadFaces(iff);
        hasFaces = true;
        iff->exitChunk();

        iff->seekChunk("FaLi", 1);
        LoadFaceLists(iff);
        iff->exitChunk();

        iff->seekChunk("OcNo", 1);
        LoadOctreeNodes(iff);
        iff->exitChunk();
    }

    if (hasFaces) {
        m_root = m_nodes;
        SetBounds(m_nodes, m_cube);
    }

    iff->exitForm();
    m_MemoryUsedByAll += m_memoryUsage;
}

// Constants of a function that the original linker removed. Nothing reads them.
extern "C" {
extern const float lbl_8026E078[] = {100000.0f, 0.0f};
}

// 0x8011F1C8: frees everything and takes the memory off the total
void CCollisionOctree::unload() {
    for (int i = 0; i < m_faceBlockCount; i++) {
        delete[] m_faceBlocks[i];
        m_faceBlocks[i] = 0;
    }
    m_faceBlockCount = 0;
    delete[] m_vertices;
    m_vertices = 0;
    delete[] m_faceBlocks;
    m_faceBlocks = 0;
    delete[] m_faceLists;
    m_faceLists = 0;
    if (m_nodes != 0) {
        // The nodes live in one array, so unlink them before freeing it.
        m_root->DeleteChildren();
        delete[] m_nodes;
    } else {
        delete m_root;
    }
    m_root = 0;
    delete m_materials;
    m_MemoryUsedByAll -= m_memoryUsage;
}

static inline bool IsInUse(const CCollisionOctreeCachedInfo* cached) { return cached != 0; }
struct CCastBox : Intersection::CBox {
    CCastBox(const CSphereCast& cast) { Enclose(cast); }
};
static inline bool Contains(const Intersection::CBox& outer, const Intersection::CBox& box) {
    return outer.m_Min.X <= box.m_Min.X && outer.m_Max.X >= box.m_Max.X && outer.m_Min.Z <= box.m_Min.Z && outer.m_Max.Z >= box.m_Max.Z &&
           outer.m_Min.Y <= box.m_Min.Y && outer.m_Max.Y >= box.m_Max.Y;
}
static inline void SetMaterialOf(CCollision& collision, CMaterial* material) {
    collision.m_material = material;
    collision.m_materialTypes = material->m_types;
}

// Finds a better collision for a moving sphere. While the node cache is on, only the nodes near the
// last cast are tested. A cache that overflows is skipped for 100 casts, then switched off for good
// once its retries run out.
// 0x8011F39C
bool CCollisionOctree::FindCollisionFromSphere(CCollision& collision, const CSphereCast& cast) const {
    CollisionOctree::m_DebugCountForSphereOctreeCast++;
    CCastBox box(cast);
    bool found = false;
    bool usedCache = false;
    if (IsInUse(m_cachedInfo)) {
        if (m_cachedInfo->m_skip > 0) {
            m_cachedInfo->m_skip--;
        } else {
            if (m_cachedInfo->IsEmpty() || !Contains(m_cachedInfo->m_box, box)) {
                m_cachedInfo->Clear();
                m_cachedInfo->m_box = box;
                m_cachedInfo->m_box.m_Min.X -= 1.0f;
                m_cachedInfo->m_box.m_Min.Y -= 1.0f;
                m_cachedInfo->m_box.m_Min.Z -= 1.0f;
                m_cachedInfo->m_box.m_Max.X += 1.0f;
                m_cachedInfo->m_box.m_Max.Y += 1.0f;
                m_cachedInfo->m_box.m_Max.Z += 1.0f;
                ListNodesTouchingBox(*m_cachedInfo, m_root);
            }
            if (!m_cachedInfo->IsFull()) {
                usedCache = true;
                found = FindCachedCollisionFromSphere(collision, cast, *m_cachedInfo);
            } else {
                m_cachedInfo->Clear();
                usedCache = false;
                if (m_cachedInfo->m_retries > 0) {
                    m_cachedInfo->m_retries--;
                    m_cachedInfo->m_skip = 100;
                } else {
                    _g_Game->LogWarning("More than %i nodes needed to cache collision - no longer caching.", 100);
                    UseCachedNodes(0);
                }
            }
        }
    }
    if (!usedCache) {
        found = FindCollisionFromSphere(collision, m_root, cast, box);
    }
    if (found && collision.m_face) {
        int index = CollisionOctree::CFace::Of(collision)->MaterialIndex();
        if (index > 0 && m_materials && index <= m_materials->size()) {
            SetMaterialOf(collision, (*m_materials)[index - 1]);
        }
    }
    return found;
}

float CCollisionOctree::SignedDistanceToBoundary(const COctree* node,
                                                const vector3& point,
                                                float maxDist)
{
    float absMaxDist = Absolute(maxDist);

    if (node->m_bounds.m_min.X - point.X >= absMaxDist ||
        point.X - node->m_bounds.m_max.X >= absMaxDist ||
        node->m_bounds.m_min.Z - point.Z >= absMaxDist ||
        point.Z - node->m_bounds.m_max.Z >= absMaxDist ||
        node->m_bounds.m_min.Y - point.Y >= absMaxDist ||
        point.Y - node->m_bounds.m_max.Y >= absMaxDist)
    {
        return maxDist;
    }

    bool bHasChildren = node->m_childCount > 0;
    if (bHasChildren)
    {
        const COctree* const* childPtr = node->m_children;
        const COctree* const* endChild = childPtr + 7;
        do
        {
            const COctree* child = *childPtr++;
            if (child != 0)
            {
                maxDist = SignedDistanceToBoundary(child, point, maxDist);
            }
        } while ((game_ptrdiff_t)childPtr <= (game_ptrdiff_t)endChild);
        return maxDist;
    }

    const CollisionOctree::CFace* const* faceList = node->m_faces;
    for (int i = 0; i < (int)node->m_faceCount; i++)
    {
        const CollisionOctree::CFace* face = faceList[i];
        float dist;
        {
            vector3 diff = point - *face->m_vertices[0];
            dist = diff.Dot(face->m_normal);
        }

        float absDist = dist;
        if (dist < 0.0f)
            absDist = -dist;

        if (absDist < absMaxDist)
        {
            vector3 projPoint = point - face->m_normal * dist;

            int outsideEdge = -1;
            int j = 0;
            while (j < 3)
            {
                const vector3* edgeV0 = face->m_vertices[j];
                const vector3* edgeV1 = face->m_vertices[(j + 1) % 3];
                vector3 toPt = projPoint - *edgeV0;
                vector3 edge = *edgeV1 - *edgeV0;

                vector3 cross = face->m_normal.Cross(edge);
                float side = toPt.Dot(cross);
                if (side > 0.0f)
                {
                    outsideEdge = j;
                    float edgeDot = toPt.Dot(edge);
                    float edgeLenSq = edge.SquaredLength();

                    if (edgeDot <= 0.0f)
                    {
                        vector3 vDiff = point - *edgeV0;
                        float distSq = vDiff.SquaredLength();
                        if (distSq < maxDist * maxDist)
                        {
                            maxDist = x_sqrt(distSq);
                            if (dist < 0.0f)
                                maxDist = -maxDist;
                            absMaxDist = Absolute(maxDist);
                        }
                    }
                    else if (edgeDot >= edgeLenSq)
                    {
                        vector3 vDiff = point - *edgeV1;
                        float distSq = vDiff.SquaredLength();
                        if (distSq < maxDist * maxDist)
                        {
                            maxDist = x_sqrt(distSq);
                            if (dist < 0.0f)
                                maxDist = -maxDist;
                            absMaxDist = Absolute(maxDist);
                        }
                    }
                    else
                    {
                        float dSq = maxDist * maxDist - dist * dist;
                        float sideSq = side * side;
                        if (sideSq <= edgeLenSq * dSq)
                        {
                            maxDist = x_sqrt(dist * dist + sideSq / edgeLenSq);
                            if (dist < 0.0f)
                                maxDist = -maxDist;
                            absMaxDist = Absolute(maxDist);
                        }
                    }
                }

                j++;
                if (outsideEdge >= 0)
                    break;
            }

            if (outsideEdge < 0)
            {
                maxDist = dist;
                absMaxDist = Absolute(maxDist);
            }

        }
    }

    return maxDist;
}

bool CCollisionOctree::FindCollisionWithRay(CCollision& collision,
                                           COctree* node,
                                           const vector3& start,
                                           const vector3& end)
{
    CCollision localCol;
    const vector3& r_start = start;
    const vector3& r_end = end;
    CCollision* r_collision = &collision;
    bool bHit = false;

    if (node->TouchesRay(r_start, r_end))
    {
        bool bHasChildren = node->m_childCount > 0;
        if (bHasChildren)
        {
            COctree* const* childBase;
            {
                childBase = node->m_children;
            }
            for (int i = 0; i < 8; i++)
            {
                COctree* child = childBase[i];
                if (child != 0)
                {
                    if (FindCollisionWithRay(localCol, child, r_start, r_end))
                    {
                        if (bHit)
                        {
                            const CCollision* pLocal = &localCol;
                            float localDist = Distance__10CCollisionCFv(pLocal);
                            bool bCloser = localDist < Distance__10CCollisionCFv(r_collision);
                            if (!bCloser)
                                goto skip_interior;
                        }
                        *r_collision = localCol;
                    skip_interior:
                        bHit = true;
                    }
                }
            }
        }
        else
        {
            const CollisionOctree::CFace* const* faceList = node->m_faces;
            CollisionOctree::m_DebugCountForRayCastInLeaf++;
            bool leafHit = false;
            for (int i = 0; i < (int)node->m_faceCount; i++)
            {
                if (faceList[i]->FindCollisionWithRay(localCol, r_start, r_end))
                {
                    if (leafHit)
                    {
                        float localDist = Distance__10CCollisionCFv(&localCol);
                        bool bCloser = localDist < Distance__10CCollisionCFv(r_collision);
                        if (!bCloser)
                            goto skip_leaf;
                    }
                    *r_collision = localCol;
                skip_leaf:
                    leafHit = true;
                }
            }

            bHit = leafHit;
        }
    }

    return bHit;
}


// 0x8011FD0C
bool CCollisionOctree::FindCollisionFromSphere(CCollision& collision,
                            const COctree* node,
                            const CSphereCast& cast,
                            const Intersection::CBox& box)
{
    CCollision localCol;
    bool bHit = false;

    bool bTouch = false;
    if (box.m_Min.X < node->m_bounds.m_max.X &&
        box.m_Max.X > node->m_bounds.m_min.X &&
        box.m_Min.Z < node->m_bounds.m_max.Z &&
        box.m_Max.Z > node->m_bounds.m_min.Z &&
        box.m_Min.Y < node->m_bounds.m_max.Y &&
        box.m_Max.Y > node->m_bounds.m_min.Y)
    {
        bTouch = true;
    }

    if (bTouch)
    {
        if (node->MightTouchMovingSphere(cast))
        {
            bool bHasChildren = node->m_childCount > 0;
            if (bHasChildren)
            {
                float bestDist = 100000.0f;
                const COctree* const* childPtr = node->m_children;
                const COctree* const* endChild = childPtr + 7;
                do
                {
                    const COctree* child = *childPtr++;
                    if (child != 0)
                    {
                        if (FindCollisionFromSphere(localCol, child, cast, box))
                        {
                            bHit = true;
                            const CCollision* pBest = &localCol;
                            float dist = localCol.m_contact.m_fraction;
                            if (dist < bestDist)
                            {
                                bestDist = dist;
                                collision = *pBest;
                                if (dist <= 0.0f)
                                    return true;
                            }
                        }
                    }
                } while ((game_ptrdiff_t)childPtr <= (game_ptrdiff_t)endChild);
            }
            else
            {
                bHit = node->FindCollisionFromSphere(collision, cast);
            }
        }
    }

    return bHit;
}

bool CCollisionOctree::FindCachedCollisionFromSphere(CCollision& collision,
                            const CSphereCast& cast,
                            const CCollisionOctreeCachedInfo& cachedInfo)
{
    CCollision localCol;
    float bestDist = 100000.0f;
    bool bHit = false;
    const COctree* const* pCur = cachedInfo.m_nodes;
    if (pCur != cachedInfo.m_finish)
    {
        do
        {
            const COctree* node = *pCur;
            if (node->MightTouchMovingSphere(cast))
            {
                if (node->FindCollisionFromSphere(localCol, cast))
                {
                    bHit = true;
                    const CCollision* pBest = &localCol;
                    float dist = localCol.m_contact.m_fraction;
                    if (dist < bestDist)
                    {
                        bestDist = dist;
                        collision = *pBest;
                        if (dist <= 0.0f)
                            return true;
                    }
                }
            }
            pCur++;
        } while (pCur != cachedInfo.m_finish);
    }
    return bHit;
}

float CCollisionOctree::Radius() const
{
    float d0, d1, maxDistSq, d2, d3, d4, d5, d6, d7;

    d0 = m_bounds.m_max.X * m_bounds.m_max.X + m_bounds.m_max.Y * m_bounds.m_max.Y + m_bounds.m_max.Z * m_bounds.m_max.Z;
    d1 = m_bounds.m_max.X * m_bounds.m_max.X + m_bounds.m_max.Y * m_bounds.m_max.Y + m_bounds.m_min.Z * m_bounds.m_min.Z;
    d2 = m_bounds.m_max.X * m_bounds.m_max.X + m_bounds.m_min.Y * m_bounds.m_min.Y + m_bounds.m_max.Z * m_bounds.m_max.Z;
    d3 = m_bounds.m_max.X * m_bounds.m_max.X + m_bounds.m_min.Y * m_bounds.m_min.Y + m_bounds.m_min.Z * m_bounds.m_min.Z;
    d4 = m_bounds.m_min.X * m_bounds.m_min.X + m_bounds.m_max.Y * m_bounds.m_max.Y + m_bounds.m_max.Z * m_bounds.m_max.Z;
    d5 = m_bounds.m_min.X * m_bounds.m_min.X + m_bounds.m_max.Y * m_bounds.m_max.Y + m_bounds.m_min.Z * m_bounds.m_min.Z;
    d6 = m_bounds.m_min.X * m_bounds.m_min.X + m_bounds.m_min.Y * m_bounds.m_min.Y + m_bounds.m_max.Z * m_bounds.m_max.Z;
    d7 = m_bounds.m_min.X * m_bounds.m_min.X + m_bounds.m_min.Y * m_bounds.m_min.Y + m_bounds.m_min.Z * m_bounds.m_min.Z;

    maxDistSq = x_std::max(d0, d1);
    maxDistSq = x_std::max(maxDistSq, d2);
    maxDistSq = x_std::max(maxDistSq, d3);
    maxDistSq = x_std::max(maxDistSq, d4);
    maxDistSq = x_std::max(maxDistSq, d5);
    maxDistSq = x_std::max(maxDistSq, d6);
    maxDistSq = x_std::max(maxDistSq, d7);

    return x_sqrt(maxDistSq);
}

void CCollisionOctree::ListNodesTouchingBox(CCollisionOctreeCachedInfo& cachedInfo,
                            const COctree* node)
{
    const Intersection::CBox& box = cachedInfo.m_box;
    bool bTouch = false;
    if (box.m_Min.X < node->m_bounds.m_max.X &&
        box.m_Max.X > node->m_bounds.m_min.X &&
        box.m_Min.Z < node->m_bounds.m_max.Z &&
        box.m_Max.Z > node->m_bounds.m_min.Z &&
        box.m_Min.Y < node->m_bounds.m_max.Y &&
        box.m_Max.Y > node->m_bounds.m_min.Y)
    {
        bTouch = true;
    }

    if (!bTouch)
        return;

    bool bHasChildren = node->m_childCount > 0;
    if (bHasChildren)
    {
        int i = 0;
        if (cachedInfo.m_finish >= cachedInfo.m_limit)
            return;

        const COctree* const* childPtr = node->m_children;
        for (; i < 8; )
        {
            const COctree* child = *childPtr++;
            if (child != 0)
            {
                ListNodesTouchingBox(cachedInfo, child);
            }
            if (++i, cachedInfo.m_finish >= cachedInfo.m_limit)
                return;
        }
    }
    else
    {
        if (cachedInfo.m_finish >= cachedInfo.m_limit)
            return;
        *cachedInfo.m_finish = node;
        cachedInfo.m_finish++;
    }
}

// Constants of a function that the original linker removed. Nothing reads them.
extern "C" {
extern const float lbl_8026E0DC[] = {100000.0f, 0.0f};
}

namespace CollisionOctree {
// 0x80120284
bool CFace::FindCollisionWithRay(CCollision& collision, const vector3& start, const vector3& movement) const {
    vector3 projected;
    bool found = false;
    float fraction = 0.0f;
    ++m_DebugCountForRayFaceCast;
    vector3 vertex;
    vertex = *m_vertices[0];
    vector3 offset = start - vertex;
    float startDistance = offset.Dot(m_normal);
    float change = movement.Dot(m_normal);
    float endDistance = startDistance + change;
    if (endDistance >= 0.01f || change >= 0.0f) {
        ++m_DebugCountForEarlyOutRayCast;
        return false;
    }
    if (m_NonCollidingFaceFlags && (Kinds() & m_NonCollidingFaceFlags))
        return false;

    bool isAtPlane = false;
    bool reachesFront = false;
    bool reachesPlane = false;
    if (startDistance >= 0.01f) {
        reachesFront = true;
        reachesPlane = endDistance < 0.0f;
    } else if (startDistance >= 0.0f) {
        isAtPlane = true;
        reachesPlane = endDistance < 0.0f;
    } else if (startDistance >= -0.01f) {
        isAtPlane = true;
    } else {
        ++m_DebugCountForEarlyOutRayCast;
        return false;
    }

    const vector3& a = *m_vertices[0];
    const vector3& b = *m_vertices[1];
    const vector3& c = *m_vertices[2];
    vector3 point(0.0f, 0.0f, 0.0f);
    if (!found && isAtPlane) {
        point = start;
        projected = point - m_normal * point.Dot(m_normal);
        if (IsInside(projected, a, b, c, 0.01f)) {
            found = true;
            fraction = 0.0f;
        }
    }
    if (!found && reachesFront) {
        fraction = (0.01f - startDistance) / change;
        point = movement * fraction + start;
        projected = point - m_normal * point.Dot(m_normal);
        if (IsInside(projected, a, b, c, 0.01f))
            found = true;
    }
    if (!found && reachesPlane) {
        fraction = -startDistance / change;
        point = movement * fraction + start;
        projected = point;
        if (IsInside(projected, a, b, c, 0.01f))
            found = true;
    }
    if (found) {
        collision.Reset(0, Record());
        collision.m_contact.m_normal = m_normal;
        collision.m_contact.m_fraction = fraction;
        collision.m_contact.m_touchPoint = point;
    }
    return found;
}

// Constants of a function that the original linker removed. Nothing reads them.
extern "C" {
extern const float lbl_8026E0F0[] = {0.0f, 0.01f, 1.0f};
}

// 0x801213C0
bool CFace::FindCollisionFromSphere(CCollision& collision, const CSphereCast& cast) const {
    vector3 center;
    vector3 projected;
    float fraction = 0.0f;
    ++m_DebugCountForSphereFaceCast;
    vector3 offset = cast.m_Start - *m_vertices[0];
    float startDistance = offset.Dot(m_normal);
    float radius = cast.m_Radius;
    if (startDistance < 0.0f) {
        ++m_DebugCountForEarlyOutSphereCast;
        return false;
    }
    float change = cast.m_Movement.Dot(m_normal);
    if (change >= 0.0f || startDistance + change >= radius) {
        ++m_DebugCountForEarlyOutSphereCast;
        return false;
    }
    if (m_NonCollidingFaceFlags && (Kinds() & m_NonCollidingFaceFlags))
        return false;

    if (startDistance <= radius) {
        fraction = 0.0f;
        center = cast.m_Start;
        projected = cast.m_Start - m_normal * startDistance;
    } else {
        fraction = (radius - startDistance) / change;
        center = cast.m_Movement * fraction + cast.m_Start;
        projected = center - m_normal * radius;
    }

    bool testEdges = false;
    bool found = IsInside(projected, *m_vertices[0], *m_vertices[1], *m_vertices[2], 0.01f);
    if (found) {
        collision.Reset(0, Record());
        collision.m_contact.m_normal = m_normal;
        collision.m_contact.m_fraction = fraction;
        collision.m_contact.m_touchPoint = projected;
    } else {
        testEdges = true;
    }

    bool testVertices = false;
    int testVertex[3];
    if (testEdges) {
        Intersection::CSphereToSegmentContact contacts[3];
        int closest = -1;
        int count = 0;
        for (int i = 0; i < 3; ++i) {
            ++m_DebugCountForSphereEdgeCheck;
            testVertex[i] = 0;
            const int next = (i + 1) % 3;
            if (m_flags & (0x40000000 >> i)) {
                testVertices = true;
                testVertex[i] = 1;
                testVertex[next] = 1;
            } else if (Intersection::MovingSphereCollidesWithLine(contacts[i], cast.m_Start, cast.m_Movement, radius, *m_vertices[i], *m_vertices[next])) {
                ++count;
                if (contacts[i].m_position < 0.0f) {
                    if (contacts[i].m_mayTouchEnds) {
                        testVertices = true;
                        testVertex[i] = 1;
                    }
                } else if (contacts[i].m_position > 1.0f) {
                    if (contacts[i].m_mayTouchEnds) {
                        testVertices = true;
                        testVertex[next] = 1;
                    }
                } else if (closest < 0 || contacts[i].Fraction() < contacts[closest].Fraction()) {
                    closest = i;
                }
            }
        }
        if (count && closest >= 0) {
            testVertices = false;
            found = true;
            collision.Reset(&contacts[closest], Record());
            collision.m_targetEdge = closest;
        }
    }
    if (!found && testVertices) {
        ++m_DebugCountForSphereVertexCheck;
        Intersection::CContact contacts[3];
        int closest = -1;
        for (int i = 0; i < 3; ++i) {
            if (testVertex[i] && !(m_flags & (0x08000000 >> i))) {
                if (Intersection::MovingSphereCollidesWithPoint(contacts[i], cast.m_Start, cast.m_Movement, radius, *m_vertices[i])) {
                    if (closest < 0 || contacts[i].Fraction() < contacts[closest].Fraction())
                        closest = i;
                }
            }
        }
        if (closest >= 0) {
            found = true;
            collision.Reset(&contacts[closest], Record());
            collision.m_targetVertex = closest;
        }
    }
    return found;
}

}

extern "C" {
// A string of an inline function, not used in this build, and constants of functions that the original linker removed
extern const char lbl_8026E108[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_8026E130 = 0.025f;
}

// 0x80121D98 is the static initializer. The compiler writes the short inline functions after it.
#pragma implementation
#pragma interface
namespace CollisionOctree {
inline void SetNonCollidingFaceFlags(u8 flags) { m_NonCollidingFaceFlags = flags; }
inline u8 NonCollidingFaceFlags() { return m_NonCollidingFaceFlags; }
}

inline CCollisionOctree::CCollisionOctree() {
    m_cachedInfo = 0;
    Initialize();
}

inline CCollisionOctree::~CCollisionOctree() {
    unload();
    delete m_cachedInfo;
}

inline void CCollisionOctree::SetBounds(COctree* node, const CollisionOctree::CBounds& bounds) {
    if (node == 0)
        return;
    node->m_bounds = bounds;
    for (int i = 0; i < OCTANTS_TOTAL; ++i) {
        COctree* child = node->m_children[i];
        if (child != 0) {
            CollisionOctree::CBounds childBounds;
            childBounds.Build(bounds, (COctant)i);
            SetBounds(child, childBounds);
        }
    }
}

inline void CCollisionOctree::Initialize() {
    m_vertexCount = 0;
    m_faceCount = 0;
    m_nodeCount = 0;
    m_faceListCount = 0;
    m_vertices = 0;
    m_faceBlocks = 0;
    m_faceBlockCount = 0;
    m_nodes = 0;
    m_faceLists = 0;
    m_materials = 0;
    m_root = 0;
}

inline void CCollisionOctree::Render(color tint) const {}

inline void CCollisionOctree::SetMaterial(CCollision& collision) const {
    const CollisionOctree::CFace* face = CollisionOctree::CFace::Of(collision);
    if (face == 0)
        return;
    int index = face->MaterialIndex();
    if (index > 0 && m_materials && index <= m_materials->size())
        SetMaterialOf(collision, (*m_materials)[index - 1]);
}

inline bool CCollisionOctree::FindCollisionFromRay(CCollision& collision, const vector3& start, const vector3& movement) const {
    CollisionOctree::m_DebugCountForRayOctreeCast++;
    bool found = FindCollisionWithRay(collision, m_root, start, movement);
    if (found)
        SetMaterial(collision);
    return found;
}

inline void CCollisionOctree::UseCachedNodes(int use) const {
    if (use) {
        if (m_cachedInfo != 0)
            return;
        CCollisionOctreeCachedInfo* created = new CCollisionOctreeCachedInfo;
        delete m_cachedInfo;
        m_cachedInfo = created;
    } else {
        delete m_cachedInfo;
        m_cachedInfo = 0;
    }
}

inline float CCollisionOctree::SignedDistanceToBoundary(const vector3& point) const {
    return SignedDistanceToBoundary(m_root, point, 1e30f);
}
