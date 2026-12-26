// Vexx (GJXP51) - CWaterMeshBaseResource and CWaterMeshBase: the surface of water, one grid of waves for all meshes that share it
// Range: 0x8020D48C - 0x8020EA20 (5524 bytes). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x8028A090-0x8028A578 and the two method tables 0x802D2D90-0x802D2FD0, which the compiler makes.
#include "game/paired_matrix.hpp"
#include "game/actor.hpp"
#include "game/water_mesh.hpp"

struct CGame {
    char unknown0[184];
    unsigned int renderFlags;               // 184
};
struct DeferredRender {
    int unknown0;
    int flags;                              // 4
    int unknown8;
    int unknown12;
    int unknown16;
    short unknown20;
    int unknown24;
    float alpha;                            // 28
    void* timer;                            // 32
    int unknown36[4];
    void* mesh;                             // 52
    int unknown56[4];
    short matrix;                           // 72
    signed char matrixCount;                // 74
};
struct CMaterialManager {
    char unknown0[12524];
    matrix4* matrices;                      // 12524
    char unknown12528[32];
    DeferredRender* deferred;               // 12560
};
extern "C" {
extern CGame* _g_Game;
extern CMaterialManager* _g_pMaterialManager;
int DeferredAllocMatrices__16CMaterialManagerFi(CMaterialManager*, int count);
void DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(CMaterialManager*, const void* renderer, int material);
void DeferredEnd__16CMaterialManagerFv(CMaterialManager*);
int FindCollisionFromRay__C16CCollisionOctreeR10CCollisionRC7vector3T2(const CCollisionOctree*, CCollision&, const vector3&, const vector3&);
const int& max_i___5x_stdFRCiRCi(const int&, const int&);  // the larger one
int SMEM_StackPushMarker__Fv();
void* SMEM_StackAlloc__Fi(int);
void SMEM_StackPopToMarker__Fv();
int x_rand__Fv();
}

extern const char lbl_8028A090[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028A0BC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028A0D8[40] = "Filename not saved in release builds.";

// These three are also read by the water mesh resource at 0x801FB0C8.
extern const float lbl_8028A100 = 1.0f;
extern const float lbl_8028A104 = 0.5f;
// Height of the water at each phase: a cosine.
extern const float s_SineTable__22CWaterMeshBaseResource[256] = {
    1.0f, 0.999699f, 0.998795f, 0.99729f, 0.995185f, 0.99248f, 0.989177f, 0.985278f,
    0.980785f, 0.975702f, 0.970031f, 0.963776f, 0.95694f, 0.949528f, 0.941544f, 0.932993f,
    0.92388f, 0.91421f, 0.903989f, 0.893224f, 0.881921f, 0.870087f, 0.857729f, 0.844854f,
    0.83147f, 0.817585f, 0.803207f, 0.788346f, 0.77301f, 0.757209f, 0.740951f, 0.724247f,
    0.707107f, 0.68954f, 0.671559f, 0.653173f, 0.634393f, 0.615231f, 0.595699f, 0.575808f,
    0.55557f, 0.534997f, 0.514103f, 0.492898f, 0.471397f, 0.449611f, 0.427555f, 0.405241f,
    0.382684f, 0.359895f, 0.33689f, 0.313682f, 0.290285f, 0.266713f, 0.242981f, 0.219102f,
    0.195091f, 0.170962f, 0.146731f, 0.122411f, 0.0980178f, 0.0735653f, 0.0490685f, 0.0245421f,
    0.0f, -0.0245403f, -0.0490667f, -0.0735635f, -0.098016f, -0.12241f, -0.146729f, -0.170961f,
    -0.195089f, -0.2191f, -0.242979f, -0.266711f, -0.290283f, -0.31368f, -0.336888f, -0.359894f,
    -0.382682f, -0.40524f, -0.427554f, -0.44961f, -0.471395f, -0.492897f, -0.514102f, -0.534997f,
    -0.555569f, -0.575807f, -0.595698f, -0.615231f, -0.634392f, -0.653172f, -0.671558f, -0.68954f,
    -0.707106f, -0.724247f, -0.740951f, -0.757209f, -0.77301f, -0.788346f, -0.803207f, -0.817585f,
    -0.83147f, -0.844854f, -0.857729f, -0.870087f, -0.881921f, -0.893224f, -0.903989f, -0.91421f,
    -0.92388f, -0.932993f, -0.941544f, -0.949528f, -0.956941f, -0.963776f, -0.970031f, -0.975702f,
    -0.980785f, -0.985278f, -0.989177f, -0.99248f, -0.995185f, -0.997291f, -0.998796f, -0.999699f,
    -1.0f, -0.999699f, -0.998795f, -0.99729f, -0.995185f, -0.992479f, -0.989176f, -0.985277f,
    -0.980785f, -0.975702f, -0.970031f, -0.963775f, -0.95694f, -0.949527f, -0.941543f, -0.932992f,
    -0.923879f, -0.914209f, -0.903988f, -0.893223f, -0.88192f, -0.870086f, -0.857727f, -0.844852f,
    -0.831468f, -0.817583f, -0.803206f, -0.788344f, -0.773008f, -0.757207f, -0.740949f, -0.724245f,
    -0.707104f, -0.689538f, -0.671556f, -0.65317f, -0.63439f, -0.615229f, -0.595696f, -0.575805f,
    -0.555567f, -0.534994f, -0.514099f, -0.492894f, -0.471393f, -0.449607f, -0.427551f, -0.405237f,
    -0.382679f, -0.359891f, -0.336885f, -0.313677f, -0.29028f, -0.266708f, -0.242975f, -0.219096f,
    -0.195085f, -0.170957f, -0.146725f, -0.122405f, -0.0980117f, -0.0735591f, -0.0490621f, -0.0245356f,
    0.0f, 0.024547f, 0.0490735f, 0.0735705f, 0.0980231f, 0.122417f, 0.146737f, 0.170968f,
    0.195096f, 0.219107f, 0.242986f, 0.266719f, 0.290291f, 0.313688f, 0.336896f, 0.359901f,
    0.38269f, 0.405248f, 0.427561f, 0.449618f, 0.471403f, 0.492904f, 0.514109f, 0.535004f,
    0.555576f, 0.575814f, 0.595705f, 0.615238f, 0.634399f, 0.653179f, 0.671565f, 0.689546f,
    0.707112f, 0.724253f, 0.740957f, 0.757214f, 0.773016f, 0.788352f, 0.803213f, 0.81759f,
    0.831474f, 0.844858f, 0.857733f, 0.870091f, 0.881925f, 0.893228f, 0.903993f, 0.914213f,
    0.923883f, 0.932996f, 0.941547f, 0.949531f, 0.956943f, 0.963779f, 0.970034f, 0.975704f,
    0.980787f, 0.985279f, 0.989178f, 0.992481f, 0.995186f, 0.997291f, 0.998796f, 0.999699f};

extern "C" {
const unsigned char& max_Uc___5x_stdFRCUcRCUc(const unsigned char&, const unsigned char&);
void* x_memcpy_pointer(void*, const void*, int);
float x_1oversqrt__Ff(float);
}

// The fields of the water actor that the mesh reads. WaterActor.cpp has the class.
class CWaterActor : public CActor {
public:
    int unknown616;
    float m_viscosity;     // 620
    float m_dampening;     // 624
    float m_perturbation;  // 628
    int m_initialRipple;   // 632
};
inline const matrix4& ObjectToWorld(const CActor& actor) {
    if (actor.m_oldParts) {
        actor.RecomputeMatrices(actor.m_parent ? actor.m_parent->Refresh() : 0);
        actor.m_oldParts = 0;
    }
    return actor.m_objectToWorld;
}
// Moves a matrix along its own axes
inline void Translate(matrix4& m, const vector3& v) {
    m.M[3][0] += m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z;
    m.M[3][1] += m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z;
    m.M[3][2] += m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z;
    m.M[3][3] += m.M[0][3] * v.x + m.M[1][3] * v.y + m.M[2][3] * v.z;
}
// The flags of a material of the drawing code (40)
inline bool HasFlag(const CMaterial* material, unsigned int flag) {
    bool set = true;
    if (!(reinterpret_cast<const unsigned int*>(material)[10] & flag))
        set = false;
    return set;
}

// 0x8020D48C: UpdateWaterPosition. The grid is 17 by 17; its last row and column repeat the first ones.
void CWaterMeshBaseResource::UpdateWaterPosition(float time) {
    unsigned char step = max_Uc___5x_stdFRCUcRCUc(1, static_cast<unsigned char>(time * m_viscosity * 256.0f));
    CWaterPoint grid[17 * 17];
    int row, column;
    unsigned char* phase = m_phases;
    for (int i = 0; i < 256; ++i)
        *phase++ += step;

    // Every second point has its own phase.
    CWaterPoint* vertex = grid;
    phase = m_phases;
    for (row = 0; row < 16; row += 2) {
        for (column = 0; column < 16; column += 2) {
            vertex[column].m_height = s_SineTable__22CWaterMeshBaseResource[*phase];
            phase += 2;
        }
        vertex[16].m_height = vertex[0].m_height;
        phase += 16;
        vertex += 34;
    }
    for (column = 0; column < 17; column += 2)
        vertex[column].m_height = grid[column].m_height;

    // The points between two of them on a row or a column.
    vertex = grid;
    for (row = 0; row < 16; ++row) {
        for (column = 1; column < 16; column += 2) {
            vertex[1].m_height = (vertex[0].m_height + vertex[2].m_height) * 0.5f;
            vertex += 2;
        }
        ++vertex;
        ++row;
        const CWaterPoint* first = vertex;
        for (column = 0; column < 16; column += 2) {
            vertex[0].m_height = (vertex[-17].m_height + vertex[17].m_height) * 0.5f;
            vertex += 2;
        }
        vertex->m_height = first->m_height;
        ++vertex;
    }
    for (column = 1; column < 17; column += 2)
        vertex[column].m_height = grid[column].m_height;

    // The points between four of them.
    vertex = grid + 17;
    for (row = 1; row < 16; row += 2) {
        for (column = 1; column < 16; column += 2)
            vertex[column].m_height = (vertex[column - 18].m_height + vertex[column - 16].m_height + vertex[column + 16].m_height + vertex[column + 18].m_height) * 0.25f;
        vertex += 34;
    }

    CWaterPoint* line = grid;
    int previousRow = 16 * 17;
    int nextRow;
    for (row = 0; row < 16 * 17; previousRow = row, row = nextRow) {
        nextRow = row + 17;
        int previousColumn = 16;
        int nextColumn;
        for (column = 0; column < 16; previousColumn = column, column = nextColumn) {
            nextColumn = column + 1;
            float x = grid[column + nextRow].m_height - grid[column + previousRow].m_height;
            float z = grid[nextColumn + row].m_height - grid[previousColumn + row].m_height;
            float scale = x_1oversqrt__Ff(x * x + z * z + 1.0f);
            line[column].m_normal.x = scale * x;
            line[column].m_normal.y = scale;
            line[column].m_normal.z = scale * z;
        }
        line[column] = line[0];
        line += 17;
    }
    x_memcpy_pointer(line, grid, 17 * sizeof(CWaterPoint));
    UpdatePlatformWaterSurfaces(grid);
}

// Tells which vertices around one vertex belong to the surface.
struct RealVertex {
    void MoveTo(const short& vertex_) { vertex = &vertex_; }
    const short* vertex;
    bool operator()(int offset) const {
        bool real = true;
        if (vertex[offset] == -1)
            real = false;
        return real;
    }
};

// 0x8020D7F0: a vertex is real when it or a neighbour is a vertex of the surface
int CWaterMeshBaseResource::IsRealVertex(const short* grid, int x, int z) const {
    int w = m_width;
    int h = m_height;
    RealVertex real;
    const short* center = &grid[x + z * w];
    bool left = x > 0;
    bool right = x < w - 1;
    real.MoveTo(*center);
    if (real(0) || (left && real(-1)) || (right && real(1)))
        return true;
    if (z > 0) {
        real.MoveTo(*(center - w));
        if (real(0) || (left && real(-1)) || (right && real(1)))
            return true;
    }
    if (z < h - 1) {
        real.MoveTo(*(center + w));
        if (real(0) || (left && real(-1)) || (right && real(1)))
            return true;
    }
    return false;
}

struct RenderedVertex {
    void MoveTo(const short& vertex_) { vertex = &vertex_; }
    const short* vertex;
    int limit;
    bool operator()(int offset) const { return vertex[offset] != -1 && vertex[offset] < limit; }
};

// 0x8020D980: the same for the vertices below a limit
int CWaterMeshBaseResource::IsRealVertex(const short* grid, int x, int z, int limit) const {
    int w = m_width;
    int h = m_height;
    RenderedVertex rendered;
    rendered.limit = limit;
    const short* center = &grid[x + z * w];
    bool left = x > 0;
    bool right = x < w - 1;
    rendered.MoveTo(*center);
    if (rendered(0) || (left && rendered(-1)) || (right && rendered(1)))
        return true;
    if (z > 0) {
        rendered.MoveTo(*(center - w));
        if (rendered(0) || (left && rendered(-1)) || (right && rendered(1)))
            return true;
    }
    if (z < h - 1) {
        rendered.MoveTo(*(center + w));
        if (rendered(0) || (left && rendered(-1)) || (right && rendered(1)))
            return true;
    }
    return false;
}

// 0x8020DB9C: CreateWaterSurfaces
void CWaterMeshBaseResource::CreateWaterSurfaces(const CLevel& level, const matrix4& world, int, float) {
    int index;
    short x, z;
    int width = m_width;
    const float extent = 1.0f;
    const float half = 0.5f;
    float cells = width - 1;
    float stepX = extent / cells;
    int height = m_height;
    cells = height - 1;
    float stepZ = extent / cells;
    const CCollisionOctree* octree = level.m_worldOctree;
    int size = width * height * sizeof(short);
    short* grid;
    bool onStack;
    if (SMEM_StackPushMarker__Fv() >= size) {
        grid = static_cast<short*>(SMEM_StackAlloc__Fi(size));
        onStack = true;
    } else {
        SMEM_StackPopToMarker__Fv();
        grid = static_cast<short*>(operator new[](size));
        onStack = false;
    }
    vector3 point(0.0f, 0.0f, 0.0f);
    index = 0;
    for (z = 0; z < height; ++z) {
        point.z = stepZ * (z + half) - half;
        for (x = 0; x < width; ++x) {
            point.x = stepX * (x + half) - half;
            bool shown = false;
            vector3 position = world * point;
            static const vector3 down(0.0f, -10000.0f, 0.0f);
            CCollision collision;
            int hit = FindCollisionFromRay__C16CCollisionOctreeR10CCollisionRC7vector3T2(octree, collision, position, down);
            bool clear = hit && !(collision.m_material && HasFlag(collision.m_material, 4));
            if (clear && z != height - 1)
                shown = true;
            if (shown)
                grid[index] = -2;
            else
                grid[index] = -1;
            ++index;
        }
    }
    index = 0;
    for (z = 0; z < height; ++z) {
        for (x = 0; x < width - 1; ++x) {
            if (grid[index] == -1 && grid[index + 1] != -1)
                grid[index] = -2;
            ++index;
        }
        ++index;
    }
    for (z = 0; z < height; ++z)
        for (x = 0; x < width; ++x)
            IsRealVertex(grid, x, z);

    m_rows = new unsigned short[height + 1];
    m_count = 0;
    for (z = 0; z < height - 1; ++z) {
        m_rows[z] = m_count;
        index = z * width;
        for (x = 0; x < width - 1; ++x) {
            if (grid[index] == -2) {
                grid[index] = m_count;
                ++m_count;
            }
            ++index;
        }
    }
    m_rows[z] = m_count;
    m_renderCount = m_count;
    index = 0;
    for (z = 0; z < height; ++z) {
        for (x = 0; x < width; ++x) {
            if ((grid[index] == -1 || grid[index] == -2) && IsRealVertex(grid, x, z, m_renderCount)) {
                grid[index] = m_count;
                ++m_count;
            }
            ++index;
        }
    }
    for (z = 0; z < 256; ++z)
        m_phases[z] = x_rand__Fv();
    m_vertices = new vector3[m_count];
    float localZ = 0.0f;
    index = 0;
    for (z = 0; z < height; ++z) {
        float localX = 0.0f;
        for (x = 0; x < width; ++x) {
            if (grid[index] != -1)
                m_vertices[grid[index]].Set(localX - half, 0.0f, localZ - half);
            localX += stepX;
            ++index;
        }
        localZ += stepZ;
    }
    CreatePlatformWaterSurfaces(grid);
    if (onStack)
        SMEM_StackPopToMarker__Fv();
    else
        delete[] grid;
}

extern const char lbl_8028A530[] = "Blocking on an async load for CRC=%x.\n";

// 0x8020E1F0: Render
void CWaterMeshBaseResource::Render(const matrix4& world, float alpha, const CMesh::CTimers* timers) {
    int flags = (_g_Game->renderFlags & 0x30000) == 0x30000 ? 4 : 0;
    CAnimTimer* timer = 0;
    if (timers && timers->m_last > timers->m_first)
        timer = timers->m_first[0];
    const void* renderer = GetDeferredRender();
    for (unsigned int i = 0; i < m_renderCount; ++i) {
        int index = DeferredAllocMatrices__16CMaterialManagerFi(_g_pMaterialManager, 1);
        matrix4& matrix = _g_pMaterialManager->matrices[index];
        matrix = world;
        Translate(matrix, m_vertices[i]);
        DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(_g_pMaterialManager, renderer, m_material);
        _g_pMaterialManager->deferred->alpha = alpha;
        _g_pMaterialManager->deferred->timer = timer;
        _g_pMaterialManager->deferred->flags = flags;
        _g_pMaterialManager->deferred->unknown8 = 0;
        _g_pMaterialManager->deferred->unknown12 = 1;
        _g_pMaterialManager->deferred->unknown16 = 0;
        _g_pMaterialManager->deferred->matrix = index;
        _g_pMaterialManager->deferred->matrixCount = 1;
        _g_pMaterialManager->deferred->unknown20 = 0;
        void* mesh = m_mesh;
        _g_pMaterialManager->deferred->mesh = mesh;
        DeferredEnd__16CMaterialManagerFv(_g_pMaterialManager);
    }
}

// 0x8020E47C
CWaterMeshBase::CWaterMeshBase() : m_resource(0) {}

// 0x8020E4C0
CWaterMeshBase::~CWaterMeshBase() {
    if (m_resource) {
        if (--m_resource->m_references == 0)
            delete m_resource;
        m_resource = 0;
    }
}

// 0x8020E554
void CWaterMeshBase::SetProperties(const CActor* actor, int width, int height) {
    const CWaterActor* water = static_cast<const CWaterActor*>(actor);
    m_resource->SetProperties(water->m_viscosity, water->m_dampening, water->m_perturbation, width, height);
    m_resource->CreateWaterSurfaces(*water->m_level, ObjectToWorld(*water), water->m_initialRipple, water->m_perturbation);
}

// 0x8020E638
void CWaterMeshBase::Render(const matrix4& matrix, float alpha) {
    m_resource->m_mesh = this;
    m_resource->Render(matrix, alpha, &m_timers);
}

// 0x8020E67C
void CWaterMeshBase::Update(float time, float*, float*) {
    if (m_resource)
        m_resource->Update(time);
}

// 0x8020E6BC
void CWaterMeshBase::SetMaterial(int material) {
    if (m_resource)
        m_resource->m_material = material;
}

// 0x8020E6D0
int CWaterMeshBase::GetMaterial(int) const {
    if (m_resource)
        return m_resource->m_material;
    return -1;
}

// 0x8020E6EC
int CWaterMeshBase::GetMaterialCount() const { return m_resource ? 1 : 0; }

// 0x8020E704
int CWaterMeshBase::CollideVertex(Intersection::CContact& contact, const vector3& from, const vector3& to, float radius) const {
    int vertex;
    return m_resource->CollideVertex(vertex, contact, from, to, radius);
}

// 0x8020E750
int CWaterMeshBase::SnapPointToSurface(vector3& point) const { return m_resource->SnapPointToSurface(point); }

// 0x8020E788
void CWaterMeshBase::PerturbSurface(const vector3& point, float strength) { m_resource->PerturbSurface(point, strength); }

// 0x8020E7C0
CWaterMeshBaseResource::CWaterMeshBaseResource(Iff*, CWaterMeshBase* mesh)
    : m_references(0), m_mesh(mesh), m_rows(0), m_renderCount(0), m_count(0), m_vertices(0), unknown284(0.75f), m_viscosity(1.0f), m_dampening(0.0f),
      m_perturbation(1.0f), m_width(0), m_height(0), unknown308(1) {
    m_material = -1;
}

// 0x8020E830
CWaterMeshBaseResource::CWaterMeshBaseResource(CWaterMeshBase* mesh)
    : m_references(0), m_mesh(mesh), m_rows(0), m_renderCount(0), m_count(0), m_vertices(0), unknown284(0.75f), m_viscosity(1.0f), m_dampening(0.0f),
      m_perturbation(1.0f), m_width(0), m_height(0), unknown308(1) {
    m_material = -1;
}

extern "C" {
extern const float lbl_8028A570[] = {0.0f, -10000.0f};
}

// 0x8020E8A0
CWaterMeshBaseResource::~CWaterMeshBaseResource() { CWaterMeshBaseResource::Destroy(); }

// 0x8020E8EC
void CWaterMeshBaseResource::SetProperties(float viscosity, float dampening, float perturbation, int width, int height) {
    m_viscosity = viscosity;
    m_dampening = dampening;
    m_perturbation = perturbation;
    m_width = max_i___5x_stdFRCiRCi(4, width / 16);
    m_height = max_i___5x_stdFRCiRCi(4, height / 16);
}

// 0x8020E984
void CWaterMeshBaseResource::Destroy() {
    delete[] m_rows;
    m_rows = 0;
    delete[] m_vertices;
    m_vertices = 0;
}

// 0x8020E9D8
void CWaterMeshBaseResource::Initialize() {
    m_references = 0;
    m_material = -1;
}

// 0x8020E9EC
void CWaterMeshBaseResource::Update(float time) { UpdateWaterPosition(time); }
