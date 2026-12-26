// Vexx (GJXP51) - CWaterMeshBaseResource and CWaterMeshBase: the surface of water, one grid of waves for all meshes that share it
// Range: 0x8020D48C - 0x8020EA20 (5524 bytes). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x8028A090-0x8028A578.
#include "game/water_mesh_follow_types.hpp"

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

struct CAnimTimer;
typedef x_std::vector<CAnimTimer*> TimerList;
struct Contact;

struct WaterVertex {
    vector3 normal;
    float height;                   // 12
    WaterVertex() {}
};

// Water surface that several meshes can share.
class CWaterMeshBaseResource {
public:
    int material;
    int references;                         // 4
    void* mesh;                             // 8
    short* rows;                            // 12: first vertex of each row
    unsigned int renderCount;               // 16
    int count;                              // 20
    vector3* vertices;                      // 24
    unsigned char phases[256];              // 28
    float unknown284;
    float speed;                            // 288
    float unknown292;
    float unknown296;
    int width;                              // 300
    int height;                             // 304
    int unknown308;

    CWaterMeshBaseResource(void* mesh_);
    CWaterMeshBaseResource(int, void* mesh_);
    // 312: table of virtual functions
    virtual void Initialize();              // 1
    virtual void Update();                  // 2
    virtual void CreateWaterSurfaces(const CLevel& level, const matrix4& world, int detail, float scale);   // 3
    SLOT(4)
    virtual void Render(const matrix4& world, const TimerList& timers, float alpha);    // 5
    virtual ~CWaterMeshBaseResource();      // 6
    virtual void SetProperties(float, float, float, int, int);  // 7
    SLOT(8) SLOT(9)
    virtual int CollideVertex(int& vertex, Contact&, const vector3&, const vector3&, float);  // 10
    virtual int SnapPointToSurface(vector3&);       // 11
    virtual void PerturbSurface(const vector3&);    // 12
    virtual const void* Renderer();         // 13
    virtual void FinishSurfaces(const short* grid); // 14
    virtual void SetVertices(const WaterVertex* vertices);  // 15
    bool IsRealVertex(const short* grid, int x, int z) const;
};

class CWaterMeshBase {
public:
    int unknown0[17];
    TimerList timers;                       // 68
    int unknown84;
    const char* functions;                  // 88
    CWaterMeshBaseResource* resource;       // 92
};

extern "C" {
const unsigned char& fn_8025662C(const unsigned char&, const unsigned char&);
void* x_memcpy_pointer(void*, const void*, int);
float x_1oversqrt__Ff(float);

// 0x8020D48C: UpdateWaterPosition. The grid is 17 by 17; its last row and column repeat the first ones.
void UpdateWaterPosition__22CWaterMeshBaseResourceFf(CWaterMeshBaseResource* self, float time) {
    unsigned char step = fn_8025662C(1, static_cast<unsigned char>(time * self->speed * 256.0f));
    WaterVertex grid[17 * 17];
    int row, column;
    unsigned char* phase = self->phases;
    for (int i = 0; i < 256; ++i)
        *phase++ += step;

    // Every second point has its own phase.
    WaterVertex* vertex = grid;
    phase = self->phases;
    for (row = 0; row < 16; row += 2) {
        for (column = 0; column < 16; column += 2) {
            vertex[column].height = s_SineTable__22CWaterMeshBaseResource[*phase];
            phase += 2;
        }
        vertex[16].height = vertex[0].height;
        phase += 16;
        vertex += 34;
    }
    for (column = 0; column < 17; column += 2)
        vertex[column].height = grid[column].height;

    // The points between two of them on a row or a column.
    vertex = grid;
    for (row = 0; row < 16; ++row) {
        for (column = 1; column < 16; column += 2) {
            vertex[1].height = (vertex[0].height + vertex[2].height) * 0.5f;
            vertex += 2;
        }
        ++vertex;
        ++row;
        const WaterVertex* first = vertex;
        for (column = 0; column < 16; column += 2) {
            vertex[0].height = (vertex[-17].height + vertex[17].height) * 0.5f;
            vertex += 2;
        }
        vertex->height = first->height;
        ++vertex;
    }
    for (column = 1; column < 17; column += 2)
        vertex[column].height = grid[column].height;

    // The points between four of them.
    vertex = grid + 17;
    for (row = 1; row < 16; row += 2) {
        for (column = 1; column < 16; column += 2)
            vertex[column].height = (vertex[column - 18].height + vertex[column - 16].height + vertex[column + 16].height + vertex[column + 18].height) * 0.25f;
        vertex += 34;
    }

    WaterVertex* line = grid;
    int previousRow = 16 * 17;
    int nextRow;
    for (row = 0; row < 16 * 17; previousRow = row, row = nextRow) {
        nextRow = row + 17;
        int previousColumn = 16;
        int nextColumn;
        for (column = 0; column < 16; previousColumn = column, column = nextColumn) {
            nextColumn = column + 1;
            float x = grid[column + nextRow].height - grid[column + previousRow].height;
            float z = grid[nextColumn + row].height - grid[previousColumn + row].height;
            float scale = x_1oversqrt__Ff(x * x + z * z + 1.0f);
            line[column].normal.x = scale * x;
            line[column].normal.y = scale;
            line[column].normal.z = scale * z;
        }
        line[column] = line[0];
        line += 17;
    }
    x_memcpy_pointer(line, grid, 17 * sizeof(WaterVertex));
    self->SetVertices(grid);
}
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
bool CWaterMeshBaseResource::IsRealVertex(const short* grid, int x, int z) const {
    int w = width;
    int h = height;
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

extern "C" {
// 0x8020D980: the same for the vertices below a limit
bool IsRealVertex__22CWaterMeshBaseResourceCFPCsiii(const CWaterMeshBaseResource* self, const short* grid, int x, int z, int limit) {
    int w = self->width;
    int h = self->height;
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
void CreateWaterSurfaces__22CWaterMeshBaseResourceFRC6CLevelRC7matrix4if(CWaterMeshBaseResource* self, const CLevel& level, const matrix4& world, int, float) {
    int index;
    short x, z;
    int width = self->width;
    const float extent = 1.0f;
    const float half = 0.5f;
    float cells = width - 1;
    float stepX = extent / cells;
    int height = self->height;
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
            bool clear = hit && !(collision.m_material && collision.m_material->IsSet(4));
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
            self->IsRealVertex(grid, x, z);

    self->rows = new short[height + 1];
    self->count = 0;
    for (z = 0; z < height - 1; ++z) {
        self->rows[z] = self->count;
        index = z * width;
        for (x = 0; x < width - 1; ++x) {
            if (grid[index] == -2) {
                grid[index] = self->count;
                ++self->count;
            }
            ++index;
        }
    }
    self->rows[z] = self->count;
    self->renderCount = self->count;
    index = 0;
    for (z = 0; z < height; ++z) {
        for (x = 0; x < width; ++x) {
            if ((grid[index] == -1 || grid[index] == -2) && IsRealVertex__22CWaterMeshBaseResourceCFPCsiii(self, grid, x, z, self->renderCount)) {
                grid[index] = self->count;
                ++self->count;
            }
            ++index;
        }
    }
    for (z = 0; z < 256; ++z)
        self->phases[z] = x_rand__Fv();
    self->vertices = new vector3[self->count];
    float localZ = 0.0f;
    index = 0;
    for (z = 0; z < height; ++z) {
        float localX = 0.0f;
        for (x = 0; x < width; ++x) {
            if (grid[index] != -1)
                self->vertices[grid[index]].Set(localX - half, 0.0f, localZ - half);
            localX += stepX;
            ++index;
        }
        localZ += stepZ;
    }
    self->FinishSurfaces(grid);
    if (onStack)
        SMEM_StackPopToMarker__Fv();
    else
        delete[] grid;
}

extern const char lbl_8028A530[] = "Blocking on an async load for CRC=%x.\n";

// 0x8020E1F0: Render
void Render__22CWaterMeshBaseResourceFPC7matrix4fPCQ25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__(CWaterMeshBaseResource* self, const matrix4& world, const TimerList* timers, float alpha) {
    int flags = (_g_Game->renderFlags & 0x30000) == 0x30000 ? 4 : 0;
    CAnimTimer* timer = 0;
    if (timers && timers->last > timers->first)
        timer = timers->first[0];
    const void* renderer = self->Renderer();
    for (unsigned int i = 0; i < self->renderCount; ++i) {
        int index = DeferredAllocMatrices__16CMaterialManagerFi(_g_pMaterialManager, 1);
        matrix4& matrix = _g_pMaterialManager->matrices[index];
        matrix = world;
        matrix.Translate(self->vertices[i]);
        DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(_g_pMaterialManager, renderer, self->material);
        _g_pMaterialManager->deferred->alpha = alpha;
        _g_pMaterialManager->deferred->timer = timer;
        _g_pMaterialManager->deferred->flags = flags;
        _g_pMaterialManager->deferred->unknown8 = 0;
        _g_pMaterialManager->deferred->unknown12 = 1;
        _g_pMaterialManager->deferred->unknown16 = 0;
        _g_pMaterialManager->deferred->matrix = index;
        _g_pMaterialManager->deferred->matrixCount = 1;
        _g_pMaterialManager->deferred->unknown20 = 0;
        void* mesh = self->mesh;
        _g_pMaterialManager->deferred->mesh = mesh;
        DeferredEnd__16CMaterialManagerFv(_g_pMaterialManager);
    }
}

// 0x8020E47C: constructor of CWaterMeshBase
CWaterMeshBase* __ct__14CWaterMeshBaseFv(CWaterMeshBase* self) {
    __ct__5CMeshFv(self);
    self->functions = __vt__14CWaterMeshBase;
    self->resource = 0;
    return self;
}

// 0x8020E4C0: destructor of CWaterMeshBase
void __dt__14CWaterMeshBaseFv(CWaterMeshBase* self, int inCharge) {
    self->functions = __vt__14CWaterMeshBase;
    if (self->resource) {
        if (--self->resource->references == 0)
            delete self->resource;
        self->resource = 0;
    }
    __dt__5CMeshFv(self, inCharge);
}

// 0x8020E554: SetProperties
void SetProperties__14CWaterMeshBaseFPC6CActorii(CWaterMeshBase* self, CWaterActor* actor, int width, int height) {
    self->resource->SetProperties(actor->amplitude, actor->speed, actor->scale, width, height);
    self->resource->CreateWaterSurfaces(*actor->level, actor->World(), actor->detail, actor->scale);
}

// 0x8020E638: Render
void Render__14CWaterMeshBaseFPC7matrix4f(CWaterMeshBase* self, const matrix4& world, float alpha) {
    self->resource->mesh = self;
    self->resource->Render(world, self->timers, alpha);
}

// 0x8020E67C: Update
void Update__14CWaterMeshBaseFfPfPf(CWaterMeshBase* self) {
    if (self->resource)
        self->resource->Update();
}

// 0x8020E6BC: SetMaterial
void SetMaterial__14CWaterMeshBaseFi(CWaterMeshBase* self, int material) {
    if (self->resource)
        self->resource->material = material;
}

// 0x8020E6D0: GetMaterial
int GetMaterial__14CWaterMeshBaseCFi(const CWaterMeshBase* self) {
    if (self->resource)
        return self->resource->material;
    return -1;
}

// 0x8020E6EC: GetMaterialCount
int GetMaterialCount__14CWaterMeshBaseCFv(const CWaterMeshBase* self) { return self->resource ? 1 : 0; }

// 0x8020E704: CollideVertex
int CollideVertex__14CWaterMeshBaseCFRQ212Intersection8CContactRC7vector3RC7vector3f(CWaterMeshBase* self, Contact& contact, const vector3& from, const vector3& to, float radius) {
    int vertex;
    return self->resource->CollideVertex(vertex, contact, from, to, radius);
}

// 0x8020E750: SnapPointToSurface
int SnapPointToSurface__14CWaterMeshBaseCFR7vector3(CWaterMeshBase* self, vector3& point) { return self->resource->SnapPointToSurface(point); }

// 0x8020E788: PerturbSurface
void PerturbSurface__14CWaterMeshBaseFRC7vector3f(CWaterMeshBase* self, const vector3& point) { self->resource->PerturbSurface(point); }
}

// 0x8020E7C0
CWaterMeshBaseResource::CWaterMeshBaseResource(int, void* mesh_)
    : references(0), mesh(mesh_), rows(0), renderCount(0), count(0), vertices(0), unknown284(0.75f), speed(1.0f), unknown292(0.0f),
      unknown296(1.0f), width(0), height(0), unknown308(1) {
    material = -1;
}

// 0x8020E830
CWaterMeshBaseResource::CWaterMeshBaseResource(void* mesh_)
    : references(0), mesh(mesh_), rows(0), renderCount(0), count(0), vertices(0), unknown284(0.75f), speed(1.0f), unknown292(0.0f),
      unknown296(1.0f), width(0), height(0), unknown308(1) {
    material = -1;
}

extern "C" {
void Destroy__22CWaterMeshBaseResourceFv(CWaterMeshBaseResource*);

extern const float lbl_8028A570[] = {0.0f, -10000.0f};
}

// 0x8020E8A0
CWaterMeshBaseResource::~CWaterMeshBaseResource() { Destroy__22CWaterMeshBaseResourceFv(this); }

extern "C" {
// 0x8020E8EC: SetProperties
void SetProperties__22CWaterMeshBaseResourceFfffii(CWaterMeshBaseResource* self, float a, float b, float c, int width, int height) {
    self->speed = a;
    self->unknown292 = b;
    self->unknown296 = c;
    self->width = fn_80225DFC(4, width / 16);
    self->height = fn_80225DFC(4, height / 16);
}

// 0x8020E984: Destroy
void Destroy__22CWaterMeshBaseResourceFv(CWaterMeshBaseResource* self) {
    delete[] self->rows;
    self->rows = 0;
    delete[] self->vertices;
    self->vertices = 0;
}

// 0x8020E9D8: Initialize
void Initialize__22CWaterMeshBaseResourceFv(CWaterMeshBaseResource* self) {
    self->references = 0;
    self->material = -1;
}

// 0x8020E9EC: Update
void Update__22CWaterMeshBaseResourceFf(CWaterMeshBaseResource* self) { self->Slot4(); }
}
