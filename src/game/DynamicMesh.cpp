// Vexx (GJXP51): dynamic meshes, whose vertices follow the bones of a skeleton
// INFERRED: the file name, from the class.
// Range: 0x802020CC - 0x80204170. Owns .rodata 0x80288FF0-0x802891E0, so the constants must stay literals, and the three method tables
// 0x802D2178-0x802D2340, which the compiler makes.
// A source file of its own in the original: its constants begin with the strings of the shared headers.
#pragma implementation "dynamic_mesh_resource_base_class"
#include "game/paired_matrix.hpp"
#include "game/dynamic_mesh.hpp"

// INFERRED: nothing reads it. Retail has it here, perhaps of a source file that is otherwise gone.
static int lbl_802A7F88[2] __attribute__((aligned(8))) = {0, 0};

struct CGame {
    char unknown0[184];
    unsigned int renderFlags;  // 184
    float alpha;               // 188
};
// One mesh that waits for the sorted pass
struct DeferredRender {
    int unknown0;
    int m_flags;                 // 4
    int m_chunk;                 // 8
    int unknown12;
    int unknown16;
    short unknown20;
    int unknown24;
    float m_time;                // 28
    const CAnimTimer* m_timer;   // 32
    float m_alpha;               // 36
    int unknown40[8];
    short m_matrix;              // 72
    signed char m_matrixCount;   // 74
    signed char m_lightCount;    // 75
    int unknown76[3];
};
// The part of the material manager that this file uses. INFERRED: the names of the fields
class CMaterialManager {
public:
    void SetClientLights(int count, LightSet* lights, int unknown80, int unknown84) {
        m_client->m_lightCount = count;
        m_client->unknown76[0] = (int)lights;
        m_client->unknown76[1] = unknown80;
        m_client->unknown76[2] = unknown84;
    }

    char unknown0[12524];
    matrix4* m_matrices;         // 12524
    char unknown12528[32];
    DeferredRender* m_client;    // 12560
    char unknown12564[56];
    // 12620: the virtual functions
    virtual ~CMaterialManager();
    virtual void Load(Iff* iff, int** materials, int* count, const void* names, CMeshResource* resource, int meshType);
    virtual void Load(Iff* iff, CMaterialList* list, const void* names, CMeshResource* resource, int meshType, CMesh::CTimers* timers);
};
class CPS2MaterialManager : public CMaterialManager {
public:
    char unknown12624[24];
    int m_vertexFormat;          // 12648: the kind of mesh that the vertex format is for
};
extern "C" {
extern CGame* _g_Game;
extern CPS2MaterialManager* _g_pMaterialManager;
extern int lbl_8030AA38[];
extern int lbl_802A7F94, lbl_802A7F98;
}
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
char* CDynamicMesh::s_pSkinFifo __attribute__((aligned(8))) = 0;
int lbl_802A7F94 = -1;
int lbl_802A7F98 = 0;
extern "C" {
int DeferredAllocMatrices__16CMaterialManagerFi(CMaterialManager*, int count);
void DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(CMaterialManager*, const void* renderer, int material);
void DeferredEnd__16CMaterialManagerFv(CMaterialManager*);
void BuildLights__19CPS2MaterialManagerFPvPC7matrix4i(CMaterialManager*, LightSet* lights, const matrix4* world, int type);
void GetLightViewMatrix__19CPS2MaterialManagerFPC7matrix4P7matrix4(CMaterialManager*, const matrix4* world, matrix4* result);
void ReportSeriousError__5CGameFPCce(void*, const char*, ...);
void ignore_arena_count__FRCUi(const unsigned int&);
void* SMEM_StackAlloc__Fi(int);
void DCInvalidateRange(void*, unsigned int);
void DCFlushRange(void*, unsigned int);
void GXClearVtxDesc();
void GXSetVtxDesc(int, int);
void GXSetVtxAttrFmt(int, int, int, int, unsigned char);
void GXSetArray(int, const void*, unsigned char);
void GXCallDisplayList(const void*, unsigned int);  // GXCallDisplayList
int GXRedirectWriteGatherPipe(void*);
void GXRestoreWriteGatherPipe();
void SetSkinningFormats__12CDynamicMeshFv(CDynamicMesh*);
void SkinOneBone__12CDynamicMeshFi(CDynamicMesh*, int out);
void SkinTwoBones__12CDynamicMeshFi(CDynamicMesh*, int out);
void SkinThreeBones__12CDynamicMeshFi(CDynamicMesh*, int out);
void SkinVertices__12CDynamicMeshFPv(CDynamicMesh*, void* vertices);
}

inline void Zero(vector3& v) { v.x = v.y = v.z = 0.0f; }
inline bool IsLonger(const vector3& v, float limit) { return v.x * v.x + v.y * v.y + v.z * v.z > limit * limit; }
// Moves a matrix along its own axes
inline void Translate(matrix4& m, const vector3& v) {
    m.M[3][0] += m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z;
    m.M[3][1] += m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z;
    m.M[3][2] += m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z;
    m.M[3][3] += m.M[0][3] * v.x + m.M[1][3] * v.y + m.M[2][3] * v.z;
}
inline const CAnimTimer* TimerAt(const CMesh::CTimers& timers, int i) {
    const CAnimTimer* timer = 0;
    if (i < timers.Size() && i >= 0)
        timer = timers.At(i);
    return timer;
}
inline int GetListedMaterial(const CDynamicMeshResource& resource, int i) {
    if (i < 0)
        return -1;
    return EntryAt(resource.Entries(), i).m_material;
}

// Strings of the inline functions in the shared headers. The code that used them is gone, but retail keeps one copy for each source file.
extern "C" {
extern const char lbl_80288FF0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028901C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80289038[] = "Filename not saved in release builds.";
}

inline CMorphTargets::CMorphTargets() : m_points(0), m_setCount(0), m_sets(0), m_targets(0) {}

// 0x802020CC (380 bytes)
CDynamicMeshResource::~CDynamicMeshResource() {
    delete[] m_texturePoints;
    m_texturePoints = 0;
    delete[] m_skin1;
    m_skin1 = 0;
    delete[] m_skin2;
    m_skin2 = 0;
    delete[] m_skin3;
    m_skin3 = 0;
    delete[] m_vertices1;
    m_vertices1 = 0;
    delete[] m_vertices2;
    m_vertices2 = 0;
    delete[] m_vertices3;
    m_vertices3 = 0;
    delete[] m_lists;
    m_lists = 0;
    delete[] m_chunks;
    m_chunks = 0;
    m_materials.DeleteAllMaterials();
}

// 0x80202220 (1700 bytes)
void CDynamicMeshResource::Load(Iff* iff, int, signed char) {
    float version;
    int target;
    unsigned int pointCount;
    unsigned int listSize;
    unsigned short count;
    unsigned short i;
    iff->seekChunk("VERS", 0);
    iff->readF32(&version, 1);
    if (version != 1.3f) {
        ReportSeriousError__5CGameFPCce(_g_Game,
                                        "CDynamicMeshResource::Load - unsupported version (supports %.1f, attempting %.1f)", 1.3f,
                                        version);
        return;
    }
    iff->seekChunk("DATE", 0);
    iff->exitChunk();
    iff->seekChunk("TGET", 0);
    iff->readS32(&target, 1);
    iff->exitChunk();
    m_skeleton.Load(*iff);
    if (iff->seekForm("MTRL", 0)) {
        _g_pMaterialManager->Load(iff, &m_materials, 0, this, 2, &m_timers);
        iff->exitForm();
    }
    iff->seekChunk("VRTS", 0);
    iff->readU32(&pointCount, 1);
    m_texturePoints = new TexturePoint[pointCount];
    iff->readMisc(m_texturePoints, pointCount * sizeof(TexturePoint));
    iff->exitChunk();
    DCFlushRange(m_texturePoints, pointCount * sizeof(TexturePoint));
    iff->seekChunk("OPS", 0);
    iff->readU16(&m_vertexShift, 1);
    iff->readU16(&m_vertexCount, 1);
    iff->readU16(&m_count1, 1);
    if (m_count1) {
        m_skin1 = new SkinIndex[m_count1];
        iff->readMisc(m_skin1, m_count1 * sizeof(SkinIndex));
        iff->readU16(&count, 1);
        m_vertices1 = new SkinVertex[count];
        iff->readMisc(m_vertices1, count * sizeof(SkinVertex));
        for (i = 0; i < m_count1; ++i)
            m_skin1[i].vertices = (int)&m_vertices1[m_skin1[i].vertices];
    }
    iff->readU16(&m_count2, 1);
    if (m_count2) {
        m_skin2 = new SkinIndex2[m_count2];
        iff->readMisc(m_skin2, m_count2 * sizeof(SkinIndex2));
        iff->readU16(&count, 1);
        m_vertices2 = new SkinVertex2[count];
        iff->readMisc(m_vertices2, count * sizeof(SkinVertex2));
        for (i = 0; i < m_count2; ++i)
            m_skin2[i].vertices = (int)&m_vertices2[m_skin2[i].vertices];
    }
    iff->readU16(&m_count3, 1);
    if (m_count3) {
        m_skin3 = new SkinIndex3[m_count3];
        iff->readMisc(m_skin3, m_count3 * sizeof(SkinIndex3));
        iff->readU16(&count, 1);
        m_vertices3 = new SkinVertex2[count];
        iff->readMisc(m_vertices3, count * sizeof(SkinVertex2));
        for (i = 0; i < m_count3; ++i)
            m_skin3[i].vertices = (int)&m_vertices3[m_skin3[i].vertices];
    }
    iff->exitChunk();
    iff->seekChunk("DLST", 0);
    iff->readU32(&listSize, 1);
    m_lists = new char[listSize];
    iff->readMisc(m_lists, listSize);
    DCFlushRange(m_lists, listSize);
    iff->exitChunk();
    iff->seekChunk("CNKS", 0);
    iff->readU16(&m_chunkCount, 1);
    m_chunks = new MeshChunk[m_chunkCount];
    iff->readMisc(m_chunks, m_chunkCount * sizeof(MeshChunk));
    for (i = 0; i < m_chunkCount; ++i)
    {
        MeshChunk& chunk = m_chunks[i];
        chunk.list = (int)&m_lists[chunk.list];
    }
    iff->exitChunk();
    if (iff->seekForm("MORP", 0)) {
        m_morphTargets = new CMorphTargets;
        m_morphTargets->Load(*iff);
        iff->exitForm();
    }
}

// 0x802028C4 (532 bytes)
CDynamicMesh::CDynamicMesh(CMeshResource* resource_) : CDynamicMeshBase(resource_) {
    InitBlendStream();
    int count = m_resource->m_skeleton.m_boneCount;
    m_matrices = new matrix4[count];
    for (int i = 0; i < count; ++i)
        m_matrices[i].Identity();
    Zero(m_vertexOffset);
    CDynamicMeshResource* resource = ResourceOf(this);
    m_clients = (DynamicMeshClient*)new char[resource->m_chunkCount * sizeof(DynamicMeshClient)];
    if (m_resource->m_morphTargets) {
        m_morphTable = new Morph::CMorphTable(resource->m_count1 + resource->m_count2 + resource->m_count3);
        m_morphData = new Anim::CStreamData[2];
    }
    lbl_802A7F94 = -1;
    lbl_802A7F98 = 0;
}

// 0x80202AD8 (420 bytes): moves the bones. The offset keeps the vertices of a mesh that is far from its origin exact.
void CDynamicMesh::Update(float time, float* from, float* to) {
    CDynamicMeshBase::Update(time, from, to);
    matrix4 identity;
    identity.Identity();
    EvaluateSkeleton(m_matrices, identity);
    m_options &= ~kMoved;
    vector3 position = m_matrices[0].GetTranslation();
    if (IsLonger(position, 3.0f)) {
        m_vertexOffset = m_matrices[0].GetTranslation();
        vector3 move = -m_vertexOffset;
        matrix4* bone = m_matrices;
        int count = m_resource->m_skeleton.m_boneCount;
        while (count--) {
            bone->AddTranslate(move);
            ++bone;
        }
        m_options |= kMoved;
    }
}

extern "C" {
// Constants that no function here reads: they belong to functions that the original linker removed, such as one that printed matrices.
extern const float lbl_8028911C[] = {0.0f, 1.0f};
extern const char lbl_80289124[] = "\n\n\n----------\n";
extern const char lbl_80289134[] = "mC\n";
extern const char lbl_80289138[] = "%.3f %.3f %.3f %.3f\n";
extern const char lbl_80289150[] = "mD\n";
extern const char lbl_80289154[] = "\n----------\n\n";
extern const char lbl_80289164[] = "%f\n";
extern const char lbl_80289168[] = "\n\nA :%f\nB :%f\n";
extern const float lbl_80289178[] = {0.0f, 1.0f, -3.1415927f, 3.1415927f, -100.0f, 100.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f};
extern const char lbl_802891B4[] = "Blocking on an async load for CRC=%x.\n";

}

// 0x80202C7C (1420 bytes): Render: hands each chunk to the sorted render pass
void CDynamicMesh::Render(const matrix4& world, float time) {
    if (!lbl_8030AA38[6])
        return;
    CDynamicMeshResource* resource = ResourceOf(this);
    matrix4 m = MultiplyAffine(world, m_matrices[0]);
    if (m_options & kMoved) {
        vector3 move = world.TransformNoTranslate(m_vertexOffset);
        m.AddTranslate(move);
    }
    if (!GetFrustumClipTest(m, 0))
        return;
    if (m_morphTable)
        EvaluateMorphs(0);
    int size = (resource->m_vertexCount * 12 + 62) & ~31;
    unsigned char* vertices = (unsigned char*)(((int)SMEM_StackAlloc__Fi(size) + 31) & ~31);
    if (!vertices)
        return;
    DCInvalidateRange(vertices, size);
    SkinVertices__12CDynamicMeshFPv(this, vertices);
    int index = DeferredAllocMatrices__16CMaterialManagerFi(_g_pMaterialManager, 1);
    matrix4* toView = &_g_pMaterialManager->m_matrices[index];
    if (!(m_options & kMoved)) {
        GetLightViewMatrix__19CPS2MaterialManagerFPC7matrix4P7matrix4(_g_pMaterialManager, &world, toView);
        BuildLights__19CPS2MaterialManagerFPvPC7matrix4i(_g_pMaterialManager, &m_lights, &world, 2);
    } else {
        matrix4 moved = world;
        Translate(moved, m_vertexOffset);
        GetLightViewMatrix__19CPS2MaterialManagerFPC7matrix4P7matrix4(_g_pMaterialManager, &moved, toView);
        BuildLights__19CPS2MaterialManagerFPvPC7matrix4i(_g_pMaterialManager, &m_lights, &moved, 2);
    }
    for (int i = 0; i < resource->m_chunkCount; ++i) {
        const MeshChunk& chunk = resource->m_chunks[i];
        int flags = 0;
        if ((_g_Game->renderFlags & 0x50000) != 0x50000)
            flags = 4;
        int material = GetListedMaterial(*resource, chunk.material);
        const CAnimTimer* timer = TimerAt(m_timers, chunk.material);
        m_clients[i].type = 2;
        m_clients[i].resource = resource;
        m_clients[i].vertices = vertices;
        if (m_forcedMaterial >= 0)
            DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(_g_pMaterialManager, &m_clients[i], m_forcedMaterial);
        else
            DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(_g_pMaterialManager, &m_clients[i], material);
        _g_pMaterialManager->SetClientLights(0, &m_lights, 0, 0);
        _g_pMaterialManager->m_client->m_time = time;
        _g_pMaterialManager->m_client->m_timer = timer;
        _g_pMaterialManager->m_client->m_flags = flags;
        _g_pMaterialManager->m_client->m_chunk = i;
        _g_pMaterialManager->m_client->unknown12 = 1;
        _g_pMaterialManager->m_client->unknown16 = 0;
        _g_pMaterialManager->m_client->m_alpha = _g_Game->alpha;
        _g_pMaterialManager->m_client->m_matrix = index;
        _g_pMaterialManager->m_client->m_matrixCount = 1;
        DeferredEnd__16CMaterialManagerFv(_g_pMaterialManager);
    }
}

extern "C" {
// A graphics quantization register: the number formats of the paired-single loads and stores
struct QuantFormat {
    unsigned int unused0 : 2;
    unsigned int loadScale : 6;
    unsigned int unused8 : 5;
    unsigned int loadType : 3;
    unsigned int unused16 : 2;
    unsigned int storeScale : 6;
    unsigned int unused24 : 5;
    unsigned int storeType : 3;
};

// 0x80203208 (60 bytes): sets the number formats of the skinned vertices. Loads are plain floats, stores are s16 (type 7) with
// `vertexShift` bits of fraction for positions (GQR6) and 14 for normals (GQR7).
// ASM EXCEPTION (docs/asm-exceptions.md): writes of special registers (918 = GQR6, 919 = GQR7) have no C++ form
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void SetSkinningFormats__12CDynamicMeshFv(CDynamicMesh* self) {
    unsigned int shift = ResourceOf(self)->m_vertexShift;
    QuantFormat position;
    position.loadType = 0;
    position.loadScale = 0;
    position.storeType = 7;
    position.storeScale = shift;
    asm volatile("mtspr 918,%0" : : "r"(position));
    QuantFormat normal;
    normal.loadType = 0;
    normal.loadScale = 0;
    normal.storeType = 7;
    normal.storeScale = 14;
    asm volatile("mtspr 919,%0" : : "r"(normal));
}

// The skinning of the next three functions. Each group of vertices has its own bones. If the group has morph targets, a changed copy of its
// vertices is made in the work memory first. Then the vertices are transformed and written to `out`, the redirected write-gather pipe.
// `bc 17,0` is `bdnz` with the prediction bit that retail has.
// The asm blocks do not tell the compiler that they change memory. Retail shows this: it loads `morphs->m_sets` once, before the inner loop.

// Copies the morph targets of one group of vertices and their weights. Returns how many there are.
static inline int GetMorphTargets(const Morph::CMorphTable::CEntry& morph, int* target, float* weight) {
    for (int i = 0; i < morph.m_count; ++i) {
        target[i] = morph.m_ids[i];
        weight[i] = morph.m_weights[i];
    }
    return morph.m_count;
}

// ASM EXCEPTION (docs/asm-exceptions.md): paired singles. For each point of the target:
//     to.position = from.position + target.offset * weight; the normal is copied.
static inline void StartMorph1(const MorphPoints* target, float weight, const SkinIndex* from, SkinIndex* to) {
    asm volatile(
        "lhz 14,0(%0)\n"
        "lwz 15,4(%0)\n"
        "lwz 16,4(%1)\n"
        "lwz 17,4(%2)\n"
        "addi 16,16,-8\n"
        "addi 17,17,-8\n"
        "addi 15,15,-8\n"
        "mtctr 14\n"
        "1: psq_l 24,8(16),0,0\n"
        "lfs 28,16(16)\n"
        "lfs 29,20(16)\n"
        "psq_lu 26,24(16),0,0\n"
        "psq_l 30,8(15),0,0\n"
        "lfsu 31,16(15)\n"
        "ps_madds0 24,30,%3,24\n"
        "fmadds 28,31,%3,28\n"
        "psq_st 24,8(17),0,0\n"
        "stfs 28,16(17)\n"
        "stfs 29,20(17)\n"
        "psq_stu 26,24(17),0,0\n"
        "bc 17,0,1b"
        :
        : "b"(target), "b"(from), "b"(to), "f"(weight)
        : "r14", "r15", "r16", "r17", "fr24", "fr26", "fr28", "fr29", "fr30", "fr31", "ctr", "cr0");
}

// ASM EXCEPTION (docs/asm-exceptions.md): paired singles. For each point of the target:
//     to.position += target.offset * weight
static inline void AddMorph1(const MorphPoints* target, float weight, SkinIndex* to) {
    asm volatile(
        "lhz 14,0(%0)\n"
        "lwz 15,4(%0)\n"
        "lwz 17,4(%1)\n"
        "addi 17,17,-16\n"
        "addi 15,15,-8\n"
        "mtctr 14\n"
        "1: psq_l 24,16(17),0,0\n"
        "lfs 28,24(17)\n"
        "psq_l 30,8(15),0,0\n"
        "lfsu 31,16(15)\n"
        "ps_madds0 24,30,%2,24\n"
        "fmadds 28,31,%2,28\n"
        "psq_st 24,16(17),0,0\n"
        "stfsu 28,24(17)\n"
        "bc 17,0,1b"
        :
        : "b"(target), "b"(to), "f"(weight)
        : "r14", "r15", "r17", "fr24", "fr28", "fr30", "fr31", "ctr", "cr0");
}

// 0x80203244 (660 bytes): skins the vertices that have one bone
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void SkinOneBone__12CDynamicMeshFi(CDynamicMesh* self, int out) {
    CDynamicMeshResource* resource = ResourceOf(self);
    CMorphTargets* morphs = (CMorphTargets*)resource->m_morphTargets;
    SkinIndex* skin = resource->m_skin1;
    SkinIndex* work = (SkinIndex*)CDynamicMesh::s_pSkinFifo;
    work->vertices = (int)(work + 1);
    SkinIndex* to = work;
    for (int i = 0; i < resource->m_count1; ++skin, ++i) {
        int target[4];
        float weight[4];
        int count = 0;
        if (self->m_morphTable) {
            const Morph::CMorphTable::CEntry& morph = self->m_morphTable->m_entries[i];
            count = GetMorphTargets(morph, target, weight);
        }
        const SkinIndex* source;
        if (count == 0) {
            source = skin;
        } else {
            work->bone = skin->bone;
            work->count = skin->count;
            const MorphPoints* points = &morphs->m_sets[target[0]];
            StartMorph1(points, weight[0], skin, to);
            for (int j = 1; j < count; ++j) {
                points = &morphs->m_sets[target[j]];
                AddMorph1(points, weight[j], to);
            }
            source = work;
        }
        // ASM EXCEPTION (docs/asm-exceptions.md): paired singles. For each vertex, with m = matrices[bone] (`bone` is an offset in bytes):
        //     write m.rotation * normal as s16 with GQR7, then m * position as s16 with GQR6. All writes go to the same address.
        // Steps:
        //   - f0-f7: the bone matrix, one row of three floats in two registers
        //   - f24-f26: position x y, position z and normal x, normal y z
        //   - f30, f31: the rotated normal
        //   - f30, f31: the rotated and moved position
        asm volatile(
            "lhz 14,0(%0)\n"
            "lhz 17,2(%0)\n"
            "lwz 20,4(%0)\n"
            "add 14,14,%1\n"
            "mtctr 17\n"
            "addi 20,20,-8\n"
            "psq_l 0,0(14),0,0\n"
            "psq_l 1,8(14),1,0\n"
            "psq_l 2,16(14),0,0\n"
            "psq_l 3,24(14),1,0\n"
            "psq_l 4,32(14),0,0\n"
            "psq_l 5,40(14),1,0\n"
            "psq_l 6,48(14),0,0\n"
            "psq_l 7,56(14),1,0\n"
            "1: psq_lu 24,8(20),0,6\n"
            "psq_lu 25,8(20),0,6\n"
            "psq_lu 26,8(20),0,6\n"
            "ps_muls1 30,0,25\n"
            "ps_muls1 31,1,25\n"
            "ps_madds0 30,2,26,30\n"
            "ps_madds0 31,3,26,31\n"
            "ps_madds1 30,4,26,30\n"
            "ps_madds1 31,5,26,31\n"
            "psq_st 30,0(%2),0,7\n"
            "psq_st 31,0(%2),1,7\n"
            "ps_madds0 30,0,24,6\n"
            "ps_madds0 31,1,24,7\n"
            "ps_madds1 30,2,24,30\n"
            "ps_madds1 31,3,24,31\n"
            "ps_madds0 30,4,25,30\n"
            "ps_madds0 31,5,25,31\n"
            "psq_st 30,0(%2),0,6\n"
            "psq_st 31,0(%2),1,6\n"
            "bc 17,0,1b"
            :
            : "b"(source), "b"(self->m_matrices), "b"(out)
            : "r14", "r17", "r20", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr24", "fr25", "fr26", "fr30", "fr31", "ctr", "cr0");
    }
}

// ASM EXCEPTION (docs/asm-exceptions.md): paired singles. For each point of the target:
//     to.position = from.position + target.offset * weight; the normal and the bone weights are copied.
static inline void StartMorph2(const MorphPoints* target, float weight, const SkinIndex2* from, SkinIndex2* to) {
    asm volatile(
        "lhz 14,0(%0)\n"
        "lwz 15,4(%0)\n"
        "lwz 16,8(%1)\n"
        "lwz 17,8(%2)\n"
        "addi 16,16,-8\n"
        "addi 17,17,-8\n"
        "addi 15,15,-8\n"
        "mtctr 14\n"
        "1: psq_l 24,8(16),0,0\n"
        "lfs 28,16(16)\n"
        "lfs 29,20(16)\n"
        "psq_l 26,24(16),0,0\n"
        "psq_lu 27,32(16),0,0\n"
        "psq_l 30,8(15),0,0\n"
        "lfsu 31,16(15)\n"
        "ps_madds0 24,30,%3,24\n"
        "fmadds 28,31,%3,28\n"
        "psq_st 24,8(17),0,0\n"
        "stfs 28,16(17)\n"
        "stfs 29,20(17)\n"
        "psq_st 26,24(17),0,0\n"
        "psq_stu 27,32(17),0,0\n"
        "bc 17,0,1b"
        :
        : "b"(target), "b"(from), "b"(to), "f"(weight)
        : "r14", "r15", "r16", "r17", "fr24", "fr26", "fr27", "fr28", "fr29", "fr30", "fr31", "ctr", "cr0");
}

// ASM EXCEPTION (docs/asm-exceptions.md): paired singles. For each point of the target:
//     to.position += target.offset * weight
static inline void AddMorph2(const MorphPoints* target, float weight, SkinIndex2* to) {
    asm volatile(
        "lhz 14,0(%0)\n"
        "lwz 15,4(%0)\n"
        "lwz 17,8(%1)\n"
        "addi 17,17,-24\n"
        "addi 15,15,-8\n"
        "mtctr 14\n"
        "1: psq_l 24,24(17),0,0\n"
        "lfs 28,32(17)\n"
        "psq_l 30,8(15),0,0\n"
        "lfsu 31,16(15)\n"
        "ps_madds0 24,30,%2,24\n"
        "fmadds 28,31,%2,28\n"
        "psq_st 24,24(17),0,0\n"
        "stfsu 28,32(17)\n"
        "bc 17,0,1b"
        :
        : "b"(target), "b"(to), "f"(weight)
        : "r14", "r15", "r17", "fr24", "fr28", "fr30", "fr31", "ctr", "cr0");
}

// 0x802034D8 (1004 bytes): skins the vertices that have two bones
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void SkinTwoBones__12CDynamicMeshFi(CDynamicMesh* self, int out) {
    CDynamicMeshResource* resource = ResourceOf(self);
    CMorphTargets* morphs = (CMorphTargets*)resource->m_morphTargets;
    int first = resource->m_count1;
    SkinIndex2* skin = resource->m_skin2;
    SkinIndex2* work = (SkinIndex2*)CDynamicMesh::s_pSkinFifo;
    work->vertices = (int)(work + 1);
    SkinIndex2* to = work;
    for (int i = 0; i < resource->m_count2; ++skin, ++i) {
        int target[4];
        float weight[4];
        int count = 0;
        if (self->m_morphTable) {
            const Morph::CMorphTable::CEntry& morph = self->m_morphTable->m_entries[first + i];
            count = GetMorphTargets(morph, target, weight);
        }
        const SkinIndex2* source;
        if (count == 0) {
            source = skin;
        } else {
            work->bones[0] = skin->bones[0];
            work->bones[1] = skin->bones[1];
            work->count[0] = skin->count[0];
            work->count[1] = skin->count[1];
            const MorphPoints* points = &morphs->m_sets[target[0]];
            StartMorph2(points, weight[0], skin, to);
            for (int j = 1; j < count; ++j) {
                points = &morphs->m_sets[target[j]];
                AddMorph2(points, weight[j], to);
            }
            source = work;
        }
        // ASM EXCEPTION (docs/asm-exceptions.md): paired singles. The first count[0] vertices take the normal from bone 0, the other
        // count[1] from bone 1. For each vertex, with m0, m1 = the matrices of the bones (offsets in bytes):
        //     write m.rotation * normal as s16 with GQR7, then (m0 * position) * weight0 + (m1 * position) * weight1 as s16 with GQR6.
        // Steps:
        //   - f0-f7: matrix of bone 0; f8-f15: matrix of bone 1
        //   - the vertices whose normal follows bone 0
        //   - f30, f31: the rotated normal
        //   - f28, f29: the position with bone 0, then with bone 1; f30, f31: the weighted sum
        //   - the vertices whose normal follows bone 1
        //   - f30, f31: the rotated normal
        //   - the position as above
        asm volatile(
            "lhz 14,0(%0)\n"
            "lhz 15,2(%0)\n"
            "lhz 17,4(%0)\n"
            "lhz 18,6(%0)\n"
            "lwz 20,8(%0)\n"
            "add 14,14,%1\n"
            "add 15,15,%1\n"
            "addi 20,20,-8\n"
            "psq_l 0,0(14),0,0\n"
            "psq_l 1,8(14),1,0\n"
            "psq_l 2,16(14),0,0\n"
            "psq_l 3,24(14),1,0\n"
            "psq_l 4,32(14),0,0\n"
            "psq_l 5,40(14),1,0\n"
            "psq_l 6,48(14),0,0\n"
            "psq_l 7,56(14),1,0\n"
            "psq_l 8,0(15),0,0\n"
            "psq_l 9,8(15),1,0\n"
            "psq_l 10,16(15),0,0\n"
            "psq_l 11,24(15),1,0\n"
            "psq_l 12,32(15),0,0\n"
            "psq_l 13,40(15),1,0\n"
            "psq_l 14,48(15),0,0\n"
            "psq_l 15,56(15),1,0\n"
            "cmpwi 17,0\n"
            "beq 2f\n"
            "mtctr 17\n"
            "1: psq_lu 24,8(20),0,6\n"
            "psq_lu 25,8(20),0,6\n"
            "psq_lu 26,8(20),0,6\n"
            "psq_lu 27,8(20),0,7\n"
            "ps_muls1 30,0,25\n"
            "ps_muls1 31,1,25\n"
            "ps_madds0 30,2,26,30\n"
            "ps_madds0 31,3,26,31\n"
            "ps_madds1 30,4,26,30\n"
            "ps_madds1 31,5,26,31\n"
            "psq_st 30,0(%2),0,7\n"
            "psq_st 31,0(%2),1,7\n"
            "ps_madds0 28,0,24,6\n"
            "ps_madds0 29,1,24,7\n"
            "ps_madds1 28,2,24,28\n"
            "ps_madds1 29,3,24,29\n"
            "ps_madds0 28,4,25,28\n"
            "ps_madds0 29,5,25,29\n"
            "ps_muls0 30,28,27\n"
            "ps_muls0 31,29,27\n"
            "ps_madds0 28,8,24,14\n"
            "ps_madds0 29,9,24,15\n"
            "ps_madds1 28,10,24,28\n"
            "ps_madds1 29,11,24,29\n"
            "ps_madds0 28,12,25,28\n"
            "ps_madds0 29,13,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "psq_st 30,0(%2),0,6\n"
            "psq_st 31,0(%2),1,6\n"
            "bc 17,0,1b\n"
            "2: cmpwi 18,0\n"
            "beq 4f\n"
            "mtctr 18\n"
            "3: psq_lu 24,8(20),0,6\n"
            "psq_lu 25,8(20),0,6\n"
            "psq_lu 26,8(20),0,6\n"
            "psq_lu 27,8(20),0,7\n"
            "ps_muls1 30,8,25\n"
            "ps_muls1 31,9,25\n"
            "ps_madds0 30,10,26,30\n"
            "ps_madds0 31,11,26,31\n"
            "ps_madds1 30,12,26,30\n"
            "ps_madds1 31,13,26,31\n"
            "psq_st 30,0(%2),0,7\n"
            "psq_st 31,0(%2),1,7\n"
            "ps_madds0 28,0,24,6\n"
            "ps_madds0 29,1,24,7\n"
            "ps_madds1 28,2,24,28\n"
            "ps_madds1 29,3,24,29\n"
            "ps_madds0 28,4,25,28\n"
            "ps_madds0 29,5,25,29\n"
            "ps_muls0 30,28,27\n"
            "ps_muls0 31,29,27\n"
            "ps_madds0 28,8,24,14\n"
            "ps_madds0 29,9,24,15\n"
            "ps_madds1 28,10,24,28\n"
            "ps_madds1 29,11,24,29\n"
            "ps_madds0 28,12,25,28\n"
            "ps_madds0 29,13,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "psq_st 30,0(%2),0,6\n"
            "psq_st 31,0(%2),1,6\n"
            "bc 17,0,3b\n"
            "4:"
            :
            : "b"(source), "b"(self->m_matrices), "b"(out)
            : "r14", "r15", "r17", "r18", "r20", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15", "fr16", "fr17", "fr18", "fr19", "fr20", "fr21", "fr22", "fr23", "fr24", "fr25", "fr26", "fr27", "fr28", "fr29", "fr30", "fr31", "ctr", "cr0");
    }
}

// ASM EXCEPTION (docs/asm-exceptions.md): paired singles. For each point of the target:
//     to.position = from.position + target.offset * weight; the normal and the bone weights are copied.
static inline void StartMorph3(const MorphPoints* target, float weight, const SkinIndex3* from, SkinIndex3* to) {
    asm volatile(
        "lhz 14,0(%0)\n"
        "lwz 15,4(%0)\n"
        "lwz 16,8(%1)\n"
        "lwz 17,8(%2)\n"
        "addi 16,16,-8\n"
        "addi 17,17,-8\n"
        "addi 15,15,-8\n"
        "mtctr 14\n"
        "1: psq_l 24,8(16),0,0\n"
        "lfs 28,16(16)\n"
        "lfs 29,20(16)\n"
        "psq_l 26,24(16),0,0\n"
        "psq_lu 27,32(16),0,0\n"
        "psq_l 30,8(15),0,0\n"
        "lfsu 31,16(15)\n"
        "ps_madds0 24,30,%3,24\n"
        "fmadds 28,31,%3,28\n"
        "psq_st 24,8(17),0,0\n"
        "stfs 28,16(17)\n"
        "stfs 29,20(17)\n"
        "psq_st 26,24(17),0,0\n"
        "psq_stu 27,32(17),0,0\n"
        "bc 17,0,1b"
        :
        : "b"(target), "b"(from), "b"(to), "f"(weight)
        : "r14", "r15", "r16", "r17", "fr24", "fr26", "fr27", "fr28", "fr29", "fr30", "fr31", "ctr", "cr0");
}

// ASM EXCEPTION (docs/asm-exceptions.md): paired singles. For each point of the target:
//     to.position += target.offset * weight
static inline void AddMorph3(const MorphPoints* target, float weight, SkinIndex3* to) {
    asm volatile(
        "lhz 14,0(%0)\n"
        "lwz 15,4(%0)\n"
        "lwz 17,8(%1)\n"
        "addi 17,17,-24\n"
        "addi 15,15,-8\n"
        "mtctr 14\n"
        "1: psq_l 24,24(17),0,0\n"
        "lfs 28,32(17)\n"
        "psq_l 30,8(15),0,0\n"
        "lfsu 31,16(15)\n"
        "ps_madds0 24,30,%2,24\n"
        "fmadds 28,31,%2,28\n"
        "psq_st 24,24(17),0,0\n"
        "stfsu 28,32(17)\n"
        "bc 17,0,1b"
        :
        : "b"(target), "b"(to), "f"(weight)
        : "r14", "r15", "r17", "fr24", "fr28", "fr30", "fr31", "ctr", "cr0");
}

// 0x802038C4 (1324 bytes): skins the vertices that have three bones
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void SkinThreeBones__12CDynamicMeshFi(CDynamicMesh* self, int out) {
    CDynamicMeshResource* resource = ResourceOf(self);
    CMorphTargets* morphs = (CMorphTargets*)resource->m_morphTargets;
    int first = resource->m_count1 + resource->m_count2;
    SkinIndex3* skin = resource->m_skin3;
    SkinIndex3* work = (SkinIndex3*)CDynamicMesh::s_pSkinFifo;
    work->vertices = (int)(work + 1);
    SkinIndex3* to = work;
    for (int i = 0; i < resource->m_count3; ++skin, ++i) {
        int target[4];
        float weight[4];
        int count = 0;
        if (self->m_morphTable) {
            const Morph::CMorphTable::CEntry& morph = self->m_morphTable->m_entries[first + i];
            count = GetMorphTargets(morph, target, weight);
        }
        const SkinIndex3* source;
        if (count == 0) {
            source = skin;
        } else {
            work->bones[0] = skin->bones[0];
            work->bones[1] = skin->bones[1];
            work->bones[2] = skin->bones[2];
            work->count[0] = skin->count[0];
            work->count[1] = skin->count[1];
            work->count[2] = skin->count[2];
            const MorphPoints* points = &morphs->m_sets[target[0]];
            StartMorph3(points, weight[0], skin, to);
            for (int j = 1; j < count; ++j) {
                points = &morphs->m_sets[target[j]];
                AddMorph3(points, weight[j], to);
            }
            source = work;
        }
        // ASM EXCEPTION (docs/asm-exceptions.md): paired singles. Three groups of vertices take the normal from bone 0, 1 and 2.
        // For each vertex, with m0, m1, m2 = the matrices of the bones (offsets in bytes):
        //     write m.rotation * normal as s16 with GQR7, then the weighted sum of m0, m1 and m2 * position as s16 with GQR6.
        //     The third weight is 1 - weight0 - weight1.
        // The block uses r19 without naming it as changed. Retail shows this: the compiler took r18, not r19, for `count`. It is harmless,
        // because the function saves r14-r31.
        // Steps:
        //   - f0-f7: matrix of bone 0; f8-f15: matrix of bone 1; f16-f23: matrix of bone 2
        //   - the vertices whose normal follows bone 0
        //   - f30, f31: the rotated normal
        //   - f28, f29: the position with one bone; f30, f31: the weighted sum of bones 0 and 1
        //   - f27: the weight of bone 2 = 1 - the sum of the two weights (f23 is 1 in its second half)
        //   - the vertices whose normal follows bone 1
        //   - f30, f31: the rotated normal
        //   - the position as above
        //   - the vertices whose normal follows bone 2
        //   - f30, f31: the rotated normal
        //   - the position as above
        asm volatile(
            "lhz 14,0(%0)\n"
            "lhz 15,2(%0)\n"
            "lhz 16,4(%0)\n"
            "lhz 17,6(%0)\n"
            "lhz 18,8(%0)\n"
            "lhz 19,10(%0)\n"
            "lwz 20,12(%0)\n"
            "add 14,14,%1\n"
            "add 15,15,%1\n"
            "add 16,16,%1\n"
            "addi 20,20,-8\n"
            "psq_l 0,0(14),0,0\n"
            "psq_l 1,8(14),1,0\n"
            "psq_l 2,16(14),0,0\n"
            "psq_l 3,24(14),1,0\n"
            "psq_l 4,32(14),0,0\n"
            "psq_l 5,40(14),1,0\n"
            "psq_l 6,48(14),0,0\n"
            "psq_l 7,56(14),1,0\n"
            "psq_l 8,0(15),0,0\n"
            "psq_l 9,8(15),1,0\n"
            "psq_l 10,16(15),0,0\n"
            "psq_l 11,24(15),1,0\n"
            "psq_l 12,32(15),0,0\n"
            "psq_l 13,40(15),1,0\n"
            "psq_l 14,48(15),0,0\n"
            "psq_l 15,56(15),1,0\n"
            "psq_l 16,0(16),0,0\n"
            "psq_l 17,8(16),1,0\n"
            "psq_l 18,16(16),0,0\n"
            "psq_l 19,24(16),1,0\n"
            "psq_l 20,32(16),0,0\n"
            "psq_l 21,40(16),1,0\n"
            "psq_l 22,48(16),0,0\n"
            "psq_l 23,56(16),1,0\n"
            "cmpwi 17,0\n"
            "beq 2f\n"
            "mtctr 17\n"
            "1: psq_lu 24,8(20),0,6\n"
            "psq_lu 25,8(20),0,6\n"
            "psq_lu 26,8(20),0,6\n"
            "psq_lu 27,8(20),0,7\n"
            "ps_muls1 30,0,25\n"
            "ps_muls1 31,1,25\n"
            "ps_madds0 30,2,26,30\n"
            "ps_madds0 31,3,26,31\n"
            "ps_madds1 30,4,26,30\n"
            "ps_madds1 31,5,26,31\n"
            "psq_st 30,0(%2),0,7\n"
            "psq_st 31,0(%2),1,7\n"
            "ps_madds0 28,0,24,6\n"
            "ps_madds0 29,1,24,7\n"
            "ps_madds1 28,2,24,28\n"
            "ps_madds1 29,3,24,29\n"
            "ps_madds0 28,4,25,28\n"
            "ps_madds0 29,5,25,29\n"
            "ps_muls0 30,28,27\n"
            "ps_muls0 31,29,27\n"
            "ps_madds0 28,8,24,14\n"
            "ps_madds0 29,9,24,15\n"
            "ps_madds1 28,10,24,28\n"
            "ps_madds1 29,11,24,29\n"
            "ps_madds0 28,12,25,28\n"
            "ps_madds0 29,13,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "ps_sum1 27,27,27,27\n"
            "ps_sub 27,23,27\n"
            "ps_madds0 28,16,24,22\n"
            "ps_madds0 29,17,24,23\n"
            "ps_madds1 28,18,24,28\n"
            "ps_madds1 29,19,24,29\n"
            "ps_madds0 28,20,25,28\n"
            "ps_madds0 29,21,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "psq_st 30,0(%2),0,6\n"
            "psq_st 31,0(%2),1,6\n"
            "bc 17,0,1b\n"
            "2: cmpwi 18,0\n"
            "beq 4f\n"
            "mtctr 18\n"
            "3: psq_lu 24,8(20),0,6\n"
            "psq_lu 25,8(20),0,6\n"
            "psq_lu 26,8(20),0,6\n"
            "psq_lu 27,8(20),0,7\n"
            "ps_muls1 30,8,25\n"
            "ps_muls1 31,9,25\n"
            "ps_madds0 30,10,26,30\n"
            "ps_madds0 31,11,26,31\n"
            "ps_madds1 30,12,26,30\n"
            "ps_madds1 31,13,26,31\n"
            "psq_st 30,0(%2),0,7\n"
            "psq_st 31,0(%2),1,7\n"
            "ps_madds0 28,0,24,6\n"
            "ps_madds0 29,1,24,7\n"
            "ps_madds1 28,2,24,28\n"
            "ps_madds1 29,3,24,29\n"
            "ps_madds0 28,4,25,28\n"
            "ps_madds0 29,5,25,29\n"
            "ps_muls0 30,28,27\n"
            "ps_muls0 31,29,27\n"
            "ps_madds0 28,8,24,14\n"
            "ps_madds0 29,9,24,15\n"
            "ps_madds1 28,10,24,28\n"
            "ps_madds1 29,11,24,29\n"
            "ps_madds0 28,12,25,28\n"
            "ps_madds0 29,13,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "ps_sum1 27,27,27,27\n"
            "ps_sub 27,23,27\n"
            "ps_madds0 28,16,24,22\n"
            "ps_madds0 29,17,24,23\n"
            "ps_madds1 28,18,24,28\n"
            "ps_madds1 29,19,24,29\n"
            "ps_madds0 28,20,25,28\n"
            "ps_madds0 29,21,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "psq_st 30,0(%2),0,6\n"
            "psq_st 31,0(%2),1,6\n"
            "bc 17,0,3b\n"
            "4: cmpwi 19,0\n"
            "beq 6f\n"
            "mtctr 19\n"
            "5: psq_lu 24,8(20),0,6\n"
            "psq_lu 25,8(20),0,6\n"
            "psq_lu 26,8(20),0,6\n"
            "psq_lu 27,8(20),0,7\n"
            "ps_muls1 30,16,25\n"
            "ps_muls1 31,17,25\n"
            "ps_madds0 30,18,26,30\n"
            "ps_madds0 31,19,26,31\n"
            "ps_madds1 30,20,26,30\n"
            "ps_madds1 31,21,26,31\n"
            "psq_st 30,0(%2),0,7\n"
            "psq_st 31,0(%2),1,7\n"
            "ps_madds0 28,0,24,6\n"
            "ps_madds0 29,1,24,7\n"
            "ps_madds1 28,2,24,28\n"
            "ps_madds1 29,3,24,29\n"
            "ps_madds0 28,4,25,28\n"
            "ps_madds0 29,5,25,29\n"
            "ps_muls0 30,28,27\n"
            "ps_muls0 31,29,27\n"
            "ps_madds0 28,8,24,14\n"
            "ps_madds0 29,9,24,15\n"
            "ps_madds1 28,10,24,28\n"
            "ps_madds1 29,11,24,29\n"
            "ps_madds0 28,12,25,28\n"
            "ps_madds0 29,13,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "ps_sum1 27,27,27,27\n"
            "ps_sub 27,23,27\n"
            "ps_madds0 28,16,24,22\n"
            "ps_madds0 29,17,24,23\n"
            "ps_madds1 28,18,24,28\n"
            "ps_madds1 29,19,24,29\n"
            "ps_madds0 28,20,25,28\n"
            "ps_madds0 29,21,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "psq_st 30,0(%2),0,6\n"
            "psq_st 31,0(%2),1,6\n"
            "bc 17,0,5b\n"
            "6:"
            :
            : "b"(source), "b"(self->m_matrices), "b"(out)
            : "r14", "r15", "r16", "r17", "r18", "r20", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15", "fr16", "fr17", "fr18", "fr19", "fr20", "fr21", "fr22", "fr23", "fr24", "fr25", "fr26", "fr27", "fr28", "fr29", "fr30", "fr31", "ctr", "cr0");
    }
}
}

// 0x80203DF0 (176 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
CDynamicMeshResource::CDynamicMeshResource()
    : m_vertexShift(1), m_vertexCount(0), m_count1(0), m_count2(0), m_count3(0), m_chunkCount(0), m_texturePoints(0), m_skin1(0), m_skin2(0),
      m_skin3(0), m_vertices1(0), m_vertices2(0), m_vertices3(0), m_lists(0), m_chunks(0) {}

// 0x80203EA0 (92 bytes)
// Name INFERRED (not recovered): describes what the code does.
CDynamicMesh::~CDynamicMesh() {
    delete[] (char*)m_clients;
    m_clients = 0;
}

// 0x80203EFC (76 bytes)
void CDynamicMesh::InstallSkinFifo(unsigned int a, unsigned int b) {
    ignore_arena_count__FRCUi(a);
    ignore_arena_count__FRCUi(b);
    s_pSkinFifo = new char[8192];
}

// 0x80203F48 (64 bytes)
void CDynamicMesh::RemoveSkinFifo() {
    delete[] s_pSkinFifo;
    s_pSkinFifo = 0;
}

// 0x80203F88 (264 bytes)
// Name INFERRED (not recovered): describes what the code does.
void DynamicMeshClient::Render(int chunk) const {
    CDynamicMeshResource* mesh = resource;
    if (_g_pMaterialManager->m_vertexFormat != 2) {
        _g_pMaterialManager->m_vertexFormat = 2;
        GXClearVtxDesc();
        GXSetVtxDesc(9, 3);
        GXSetVtxDesc(10, 3);
        GXSetVtxDesc(13, 3);
        GXSetVtxAttrFmt(0, 10, 0, 3, 14);
        GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    }
    GXSetVtxAttrFmt(0, 9, 1, 3, mesh->m_vertexShift);
    MeshChunk* c = &mesh->m_chunks[chunk];
    const unsigned char* v = vertices;
    GXSetArray(10, v, 12);
    GXSetArray(9, v + 6, 12);
    GXSetArray(13, mesh->m_texturePoints, 8);
    GXCallDisplayList((void*)c->list, c->size);
}

extern "C" {
// 0x80204090 (140 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void SkinVertices__12CDynamicMeshFPv(CDynamicMesh* self, void* vertices) {
    int fifo = GXRedirectWriteGatherPipe(vertices);
    CDynamicMeshResource* resource = ResourceOf(self);
    SetSkinningFormats__12CDynamicMeshFv(self);
    if (resource->m_count1)
        SkinOneBone__12CDynamicMeshFi(self, fifo);
    if (resource->m_count2)
        SkinTwoBones__12CDynamicMeshFi(self, fifo);
    if (resource->m_count3)
        SkinThreeBones__12CDynamicMeshFi(self, fifo);
    GXRestoreWriteGatherPipe();
}

}

// 0x8020411C (12 bytes)
// Name INFERRED (not recovered): describes what the code does.
int CDynamicMesh::GetMaterialCount() const { return ResourceOf(this)->m_chunkCount; }

// 0x80204128 (20 bytes)
// Name INFERRED (not recovered): describes what the code does.
int CDynamicMesh::GetMaterial(int part) const { return ResourceOf(this)->m_chunks[part].material; }

// 0x8020413C (52 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CDynamicMesh::GetPartMaterial(int part) {
    CDynamicMeshResource* resource = ResourceOf(this);
    return resource->MaterialOf(resource->m_chunks[part].material);
}
