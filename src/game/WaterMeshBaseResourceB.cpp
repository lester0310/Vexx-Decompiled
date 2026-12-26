// Vexx (GJXP51) - WaterMeshBaseResourceB
// Range: 0x8020D7F0 - 0x8020EA20.
#include "game/water_mesh_follow_types.hpp"

struct CAnimTimer;
typedef x_std::vector<CAnimTimer*> TimerList;
struct Contact;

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
    float unknown288;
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
void fn_8020E638(CWaterMeshBase* self, const matrix4& world, float alpha) {
    self->resource->mesh = self;
    self->resource->Render(world, self->timers, alpha);
}

// 0x8020E67C: Update
void Update__14CWaterMeshBaseFfPfPf(CWaterMeshBase* self) {
    if (self->resource)
        self->resource->Update();
}

// 0x8020E6BC: SetMaterial
void fn_8020E6BC(CWaterMeshBase* self, int material) {
    if (self->resource)
        self->resource->material = material;
}

// 0x8020E6D0: GetMaterial
int fn_8020E6D0(const CWaterMeshBase* self) {
    if (self->resource)
        return self->resource->material;
    return -1;
}

// 0x8020E6EC: GetMaterialCount
int fn_8020E6EC(const CWaterMeshBase* self) { return self->resource ? 1 : 0; }

// 0x8020E704: CollideVertex
int fn_8020E704(CWaterMeshBase* self, Contact& contact, const vector3& from, const vector3& to, float radius) {
    int vertex;
    return self->resource->CollideVertex(vertex, contact, from, to, radius);
}

// 0x8020E750: SnapPointToSurface
int fn_8020E750(CWaterMeshBase* self, vector3& point) { return self->resource->SnapPointToSurface(point); }

// 0x8020E788: PerturbSurface
void fn_8020E788(CWaterMeshBase* self, const vector3& point) { self->resource->PerturbSurface(point); }
}

// 0x8020E7C0
CWaterMeshBaseResource::CWaterMeshBaseResource(int, void* mesh_)
    : references(0), mesh(mesh_), rows(0), renderCount(0), count(0), vertices(0), unknown284(0.75f), unknown288(1.0f), unknown292(0.0f),
      unknown296(1.0f), width(0), height(0), unknown308(1) {
    material = -1;
}

// 0x8020E830
CWaterMeshBaseResource::CWaterMeshBaseResource(void* mesh_)
    : references(0), mesh(mesh_), rows(0), renderCount(0), count(0), vertices(0), unknown284(0.75f), unknown288(1.0f), unknown292(0.0f),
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
    self->unknown288 = a;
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
