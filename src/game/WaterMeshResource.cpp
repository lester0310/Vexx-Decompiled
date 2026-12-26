// Vexx (GJXP51) - Water surface: loading, tests and drawing
// INFERRED: the file name, from the class.
// Range: 0x801FB080 - 0x801FC040 (4032 bytes, 17 functions). Owns .rodata 0x80288B10-0x80288BA0.
#include "game/paired_matrix.hpp"
#include "game/water_mesh.hpp"
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80288AA0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80288ACC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80288AE8[] = "Filename not saved in release builds.";
}

class CWaterMesh;
class CWaterMeshResource : public CWaterMeshBaseResource {
public:
    CWaterMeshResource(Iff* iff, CWaterMesh* mesh, signed char deferred);
    CWaterMeshResource(CWaterMesh* mesh);
    virtual void Load(Iff* iff, signed char deferred);                                       // 1
    virtual void Render(const matrix4& world, float alpha, const CMesh::CTimers* timers);    // 5
    virtual ~CWaterMeshResource();                                                           // 6
    virtual void Destroy();                                                                  // 9
    virtual int CollideVertex(int& vertex, Intersection::CContact& contact, const vector3& from, const vector3& to, float radius) const;  // 10
    virtual int SnapPointToSurface(vector3& point) const;                                    // 11
    virtual void PerturbSurface(const vector3& point, float strength);                       // 12
    virtual const void* GetDeferredRender();                                                 // 13
    virtual void CreatePlatformWaterSurfaces(const short* grid);                             // 14
    virtual void UpdatePlatformWaterSurfaces(const CWaterPoint* points);                     // 15

    int unknown316;
    int m_meshType;              // 320: the start of what the deferred renderer reads
    WaterVertex* m_current;      // 324
    int unknown328;
    WaterVertex* m_gridVertices; // 332: 17 by 17
};
class CWaterMesh : public CWaterMeshBase {
public:
    CWaterMesh();
    virtual ~CWaterMesh();                                       // 1
    virtual void Render(const matrix4& matrix, float alpha);     // 3
    virtual void Load(Iff* iff, signed char deferred);           // 48

    char m_lights[264];          // 96
};

// 0x801FB080
void CWaterMeshResource::CreatePlatformWaterSurfaces(const short*) {
    float stepU = lbl_8028A100 / (m_width - 1);
    float stepV = lbl_8028A100 / (m_height - 1);
    x_printf__FPCce("watersize = %3.2f x %3.2f\n", stepU, stepV);
    m_current = m_gridVertices = new WaterVertex[289];
    int i = 0;
    const float step = 0.0625f;
    for (float v = 0.0f; v <= 1.0f; v += step) {
        for (float u = 0.0f; u <= 1.0f; u += step) {
            WaterVertex* vertex = &m_gridVertices[i++];
            vertex->left = u * stepU;
            vertex->u = u;
            vertex->height = 0.0f;
            vertex->top = v * stepV;
            vertex->x = 0.0f;
            vertex->y = 1.0f;
            vertex->z = 0.0f;
            vertex->r = 255;
            vertex->g = 128;
            vertex->b = 0;
            vertex->a = 200;
            vertex->v = v;
        }
    }
}

// 0x801FB1E8
int CWaterMeshResource::CollideVertex(int& index, Intersection::CContact& contact, const vector3& from, const vector3& to, float radius) const {
    const Vector3& start = reinterpret_cast<const Vector3&>(from);
    const Vector3& direction = reinterpret_cast<const Vector3&>(to);
    WaterHit* hit = reinterpret_cast<WaterHit*>(&contact);
    float stepX = lbl_8028A100 / (m_width - 1);
    float stepZ = lbl_8028A100 / (m_height - 1);
    float step = stepX <= stepZ ? stepX : stepZ;
    float reach = step * 0.707f;
    float square = radius * radius;
    int first, last;
    if (direction.z > 0.0f) {
        first = static_cast<int>((start.z + lbl_8028A104 - stepZ) * m_height);
        last = static_cast<int>((start.z + direction.z + lbl_8028A104 + stepZ) * m_height);
    } else {
        first = static_cast<int>((start.z + direction.z + lbl_8028A104 - stepZ) * m_height);
        last = static_cast<int>((start.z + lbl_8028A104 + stepZ) * m_height);
    }
    if (first < 0) first = 0;
    if (last > m_height - 1) last = m_height - 1;
    for (int row = first; row < last; row++) {
        for (unsigned int i = m_rows[row]; i < m_rows[row + 1]; i++) {
            Vector3 point(m_vertices[i].x, 0.0f, m_vertices[i].z);
            float time;
            if (LineDistance(point, start, direction, &time) <= square + reach) {
                hit->time = time;
                hit->SetPoint(start + direction * time);
                Vector3& normal = hit->normal;
                normal.x = 0.0f;
                normal.y = 1.0f;
                normal.z = 0.0f;
                index = i;
                return 1;
            }
        }
    }
    return 0;
}

// 0x801FB5A4
int CWaterMeshResource::SnapPointToSurface(vector3& point) const {
    float stepX = lbl_8028A100 / (m_width - 1);
    float stepZ = lbl_8028A100 / (m_height - 1);
    int row = static_cast<int>((point.z + lbl_8028A104 - stepZ) * m_height);
    for (unsigned int i = m_rows[row]; i < m_rows[row + 1]; i++) {
        float x = point.x - m_vertices[i].x;
        float z = point.z - m_vertices[i].z;
        if (x >= 0.0f && x < stepX && z >= 0.0f && z < stepZ) {
            int column = static_cast<int>(x / stepX * 17.0f) & 15;
            int line = static_cast<int>(z / stepZ * 17.0f) & 15;
            point.y = s_SineTable__22CWaterMeshBaseResource[m_phases[line * 16 + column]] * m_perturbation;
            return 1;
        }
    }
    return 0;
}

// 0x801FB750
// Name INFERRED (not recovered): describes what the code does.
extern "C" void RenderWaterSurface__FPv(WaterRenderer* self) {
    if (reinterpret_cast<RenderFlags*>(&lbl_8030AA38)->isWaterEnabled) {
        int format = 4;
        WaterVertex* vertices = self->vertices;
        if (format != MATERIALS->vertexFormat) {
            MATERIALS->vertexFormat = format;
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(10, 1);
            GXSetVtxDesc(13, 3);
            GXSetVtxAttrFmt(5, 9, 1, 4, 0);
            GXSetVtxAttrFmt(5, 10, 0, 1, 6);
            GXSetVtxAttrFmt(5, 13, 1, 4, 0);
        }
        GXSetArray(13, &vertices->u, 36);
        GXBegin(128, 5, 1024);
        for (unsigned int y = 0; y < 16; y++) {
            unsigned int index = y * 17;
            for (unsigned int x = 0; x < 16; x++) {
                WriteWaterVertex(vertices, index);
                WriteWaterVertex(vertices, index + 17);
                WriteWaterVertex(vertices, index + 18);
                WriteWaterVertex(vertices, index + 1);
                index++;
            }
        }
    }
}

// 0x801FB8B4
void CWaterMeshResource::Render(const matrix4& matrix_, float alpha, const CMesh::CTimers* timers) {
    const WorldMatrix& world = reinterpret_cast<const WorldMatrix&>(matrix_);
    void* timer = 0;
    if (timers && timers->m_last > timers->m_first) timer = timers->m_first[0];
    const void* renderer = GetDeferredRender();
    for (unsigned int i = 0; i < m_renderCount; i++) {
        int index = DeferredAllocMatrices__16CMaterialManagerFi(MATERIALS, 1);
        WorldMatrix& matrix = MATERIALS->matrices[index];
        matrix = world;
        matrix.Translate(reinterpret_cast<const Vector3&>(m_vertices[i]));
        DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(MATERIALS, renderer, m_material);
        MATERIALS->SetDeferredLight(&static_cast<CWaterMesh*>(m_mesh)->m_lights, 0, 0, 0);
        MATERIALS->client->alpha = alpha;
        MATERIALS->client->timer = timer;
        MATERIALS->SetDeferredState(4, 0, 1, 0);
        MATERIALS->client->matrix = index;
        MATERIALS->client->matrixCount = 1;
        MATERIALS->client->unknown20 = 0;
        void* mesh = m_mesh;
        MATERIALS->client->mesh = mesh;
        DeferredEnd__16CMaterialManagerFv(MATERIALS);
    }
}

// 0x801FBCEC
CWaterMesh::CWaterMesh() {
    m_resource = new CWaterMeshResource(this);
    m_resource->m_references++;
}

// 0x801FBD5C
CWaterMesh::~CWaterMesh() {}

// 0x801FBD8C
void CWaterMesh::Load(Iff* iff, signed char deferred) {
    m_resource = new CWaterMeshResource(iff, this, deferred);
    m_resource->m_references++;
}

// The constructors of the resource
CWaterMeshResource::CWaterMeshResource(Iff* iff, CWaterMesh* mesh, signed char deferred) : CWaterMeshBaseResource(iff, mesh) {
    m_meshType = 0x100001;
    m_current = m_gridVertices;
    CWaterMeshResource::Load(iff, deferred);
}
CWaterMeshResource::CWaterMeshResource(CWaterMesh* mesh) : CWaterMeshBaseResource(mesh) {
    m_meshType = 0x100001;
    m_current = m_gridVertices;
}

CWaterMeshResource::~CWaterMeshResource() {
    delete[] m_gridVertices;
    m_gridVertices = 0;
}

void CWaterMeshResource::Destroy() { CWaterMeshBaseResource::Destroy(); }
void CWaterMeshResource::Load(Iff*, signed char) {}

// 0x801FBF4C
void CWaterMeshResource::UpdatePlatformWaterSurfaces(const CWaterPoint* points) {
    for (int i = 0; i < 289; i++) {
        m_gridVertices[i].height = points->m_height * m_perturbation;
        m_gridVertices[i].x = points->m_normal.x;
        m_gridVertices[i].y = points->m_normal.y;
        m_gridVertices[i].z = points->m_normal.z;
        points++;
    }
}

void CWaterMeshResource::PerturbSurface(const vector3&, float) {}
const void* CWaterMeshResource::GetDeferredRender() { return &m_meshType; }

// 0x801FBFBC
// Name INFERRED (not recovered): describes what the code does.
void CWaterMesh::Render(const matrix4& matrix, float alpha) {
    BuildLights__19CPS2MaterialManagerFPvPC7matrix4i(reinterpret_cast<Enemy*>(_g_pMaterialManager), reinterpret_cast<Local8_fn_80200B18*>(m_lights), reinterpret_cast<int>(&matrix), 0x100001);
    m_resource->m_mesh = this;
    m_resource->Render(matrix, alpha, &m_timers);
}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_80288B74[] = "Blocking on an async load for CRC=%x.\n";
