// Vexx (GJXP51): dynamic meshes, whose vertices follow the bones of a skeleton
// INFERRED: the file name, from the class.
// Range: 0x802020CC - 0x80204170. Owns .rodata 0x80288FF0-0x802891E0, so the constants must stay literals.
// A source file of its own in the original: its constants begin with the strings of the shared headers.
#include "game/enemies_world_combat_tail_types.hpp"

// Hardware write-gather pipe at 0xCC008000 (provided by ldscript.ld).
union PPCWGPipe {
    unsigned short u16;
    short s16;
    float f32;
    unsigned char u8;
};
extern volatile PPCWGPipe GXWGFifo;

static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}
static inline void GXTexCoord2f32(float u, float v) {
    GXWGFifo.f32 = u;
    GXWGFifo.f32 = v;
}

static inline void GXPosition3f32(float x, float y, float z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

// Strings of the inline functions in the shared headers. The code that used them is gone, but retail keeps one copy for each source file.
extern "C" {
extern const char lbl_80288FF0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028901C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80289038[] = "Filename not saved in release builds.";
}

inline CMorphTargets::CMorphTargets() : points(0), setCount(0), sets(0), targets(0) {}

// 0x802020CC (380 bytes)
CDynamicMeshResource::~CDynamicMeshResource() {
    delete[] texturePoints;
    texturePoints = 0;
    delete[] skin1;
    skin1 = 0;
    delete[] skin2;
    skin2 = 0;
    delete[] skin3;
    skin3 = 0;
    delete[] vertices1;
    vertices1 = 0;
    delete[] vertices2;
    vertices2 = 0;
    delete[] vertices3;
    vertices3 = 0;
    delete[] lists;
    lists = 0;
    delete[] chunks;
    chunks = 0;
    ReleaseMaterials();
}

// 0x80202224 (1700 bytes)
void CDynamicMeshResource::Load(Iff& iff) {
    float version;
    int target;
    uint pointCount;
    uint listSize;
    u16 count;
    u16 i;
    iff.seekChunk("VERS", 0);
    iff.read(&version, 1);
    if (version != 1.3f) {
        ReportSeriousError__5CGameFPCce(_g_Game,
                                        "CDynamicMeshResource::Load - unsupported version (supports %.1f, attempting %.1f)", 1.3f,
                                        version);
        return;
    }
    iff.seekChunk("DATE", 0);
    iff.exitChunk();
    iff.seekChunk("TGET", 0);
    iff.read(&target, 1);
    iff.exitChunk();
    skeleton.Load(iff);
    if (iff.seekForm("MTRL", 0)) {
        _g_pMaterialManager->Load(iff, &materials, 0, (CMeshResource*)this, (mesh_type)2, &timers);
        iff.exitForm();
    }
    iff.seekChunk("VRTS", 0);
    readU32(iff, &pointCount, 1);
    texturePoints = new TexturePoint[pointCount];
    readS32(iff, texturePoints, pointCount * sizeof(TexturePoint));
    iff.exitChunk();
    DCFlushRange(texturePoints, pointCount * sizeof(TexturePoint));
    iff.seekChunk("OPS", 0);
    readU16(iff, &vertexShift, 1);
    readU16(iff, &vertexCount, 1);
    readU16(iff, &count1, 1);
    if (count1) {
        skin1 = new SkinIndex[count1];
        readS32(iff, skin1, count1 * sizeof(SkinIndex));
        readU16(iff, &count, 1);
        vertices1 = new SkinVertex[count];
        readS32(iff, vertices1, count * sizeof(SkinVertex));
        for (i = 0; i < count1; ++i)
            skin1[i].vertices = (int)&vertices1[skin1[i].vertices];
    }
    readU16(iff, &count2, 1);
    if (count2) {
        skin2 = new SkinIndex2[count2];
        readS32(iff, skin2, count2 * sizeof(SkinIndex2));
        readU16(iff, &count, 1);
        vertices2 = new SkinVertex2[count];
        readS32(iff, vertices2, count * sizeof(SkinVertex2));
        for (i = 0; i < count2; ++i)
            skin2[i].vertices = (int)&vertices2[skin2[i].vertices];
    }
    readU16(iff, &count3, 1);
    if (count3) {
        skin3 = new SkinIndex3[count3];
        readS32(iff, skin3, count3 * sizeof(SkinIndex3));
        readU16(iff, &count, 1);
        vertices3 = new SkinVertex2[count];
        readS32(iff, vertices3, count * sizeof(SkinVertex2));
        for (i = 0; i < count3; ++i)
            skin3[i].vertices = (int)&vertices3[skin3[i].vertices];
    }
    iff.exitChunk();
    iff.seekChunk("DLST", 0);
    readU32(iff, &listSize, 1);
    lists = new char[listSize];
    readS32(iff, lists, listSize);
    DCFlushRange(lists, listSize);
    iff.exitChunk();
    iff.seekChunk("CNKS", 0);
    readU16(iff, &chunkCount, 1);
    chunks = new MeshChunk[chunkCount];
    readS32(iff, chunks, chunkCount * sizeof(MeshChunk));
    for (i = 0; i < chunkCount; ++i)
    {
        MeshChunk& chunk = chunks[i];
        chunk.list = (int)&lists[chunk.list];
    }
    iff.exitChunk();
    if (iff.seekForm("MORP", 0)) {
        morphTargets = new CMorphTargets;
        morphTargets->Load(iff);
        iff.exitForm();
    }
}

extern "C" {
// 0x802028C4 (532 bytes): CDynamicMesh::CDynamicMesh
CDynamicMesh* __ct__12CDynamicMeshFP13CMeshResource(CDynamicMesh* self) {
    __ct__16CDynamicMeshBaseFP13CMeshResource(self);
    self->methods = __vt__12CDynamicMesh;
    InitBlendStream__16CDynamicMeshBaseFv(self);
    int count = self->resource->skeleton.count;
    self->matrices = new Matrix[count];
    for (int i = 0; i < count; ++i)
        self->matrices[i].Identity();
    self->offset.Zero();
    CDynamicMeshResource* resource = self->resource;
    self->clients = (DynamicMeshClient*)new char[resource->chunkCount * sizeof(DynamicMeshClient)];
    if (self->resource->morphTargets) {
        self->morphWeights = new MorphWeightList(resource->count1 + resource->count2 + resource->count3);
        self->morphChannels = new MorphChannel[2];
    }
    lbl_802A7F94 = -1;
    lbl_802A7F98 = 0;
    return self;
}

// 0x80202AD8 (420 bytes): moves the bones. The offset keeps the vertices of a mesh that is far from its origin exact.
void Update__12CDynamicMeshFfPfPf(CDynamicMesh* self) {
    Update__16CDynamicMeshBaseFf(self);
    Matrix identity;
    identity.Identity();
    EvaluateSkeleton__16CDynamicMeshBaseFP7matrix4RC7matrix4(self, self->matrices, &identity);
    self->flags &= ~4;
    vector3 position(self->matrices[0].m[3][0], self->matrices[0].m[3][1], self->matrices[0].m[3][2]);
    if (position.IsLonger(3.0f)) {
        self->offset = vector3(self->matrices[0].m[3][0], self->matrices[0].m[3][1], self->matrices[0].m[3][2]);
        vector3 move = -self->offset;
        Matrix* bone = self->matrices;
        int count = self->resource->skeleton.count;
        while (count--) {
            bone->Move(move);
            ++bone;
        }
        self->flags |= 4;
    }
}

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

// 0x80202C7C (1420 bytes): Render: hands each chunk to the sorted render pass
void Render__12CDynamicMeshFPC7matrix4f(CDynamicMesh* self, const Matrix* world, float time) {
    if (!lbl_8030AA38.unknown24)
        return;
    CDynamicMeshResource* resource = self->resource;
    Matrix m = *world * self->matrices[0];
    if (self->flags & 4) {
        vector3 move = Rotate(*world, self->offset);
        m.Move(move);
    }
    if (!GetFrustumClipTest__16CDynamicMeshBaseFRC7matrix4P4view(self, &m, 0))
        return;
    if (self->morphWeights)
        EvaluateMorphs__16CDynamicMeshBaseFi(self, 0);
    int size = (resource->vertexCount * 12 + 62) & ~31;
    u8* vertices = (u8*)(((int)SMEM_StackAlloc(size) + 31) & ~31);
    if (!vertices)
        return;
    DCInvalidateRange(vertices, size);
    fn_80204090(self, vertices);
    int index = g_Materials->DeferredAllocMatrices(1);
    Matrix* toView = (Matrix*)&g_Materials->matrices[index];
    if (!(self->flags & 4)) {
        fn_801FF7B8(g_Materials, world, toView);
        fn_801FEF00(g_Materials, &self->lights, world, 2);
    } else {
        Matrix moved = *world;
        moved.Translate(self->offset);
        fn_801FF7B8(g_Materials, &moved, toView);
        fn_801FEF00(g_Materials, &self->lights, &moved, 2);
    }
    for (int i = 0; i < resource->chunkCount; ++i) {
        const MeshChunk& chunk = resource->chunks[i];
        int flags = 0;
        if ((g_Game->renderFlags & 0x50000) != 0x50000)
            flags = 4;
        int material = GetListedMaterial(resource->materials, chunk.material);
        const CAnimTimer* timer = self->timers.Get(chunk.material);
        self->clients[i].type = 2;
        self->clients[i].resource = resource;
        self->clients[i].vertices = vertices;
        if (self->unknown84 >= 0)
            DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(g_Materials, &self->clients[i], self->unknown84);
        else
            DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(g_Materials, &self->clients[i], material);
        g_Materials->SetClientLights(0, &self->lights, 0, 0);
        g_Materials->client->unknown28 = time;
        g_Materials->client->unknown32 = (int)timer;
        g_Materials->client->flags = flags;
        g_Materials->client->unknown8 = i;
        g_Materials->client->unknown12 = 1;
        g_Materials->client->unknown16 = 0;
        g_Materials->client->alpha = g_Game->alpha;
        g_Materials->client->unknown72 = index;
        g_Materials->client->unknown74 = 1;
        DeferredEnd__16CMaterialManagerFv(g_Materials);
    }
}

// A graphics quantization register: the number formats of the paired-single loads and stores
struct QuantFormat {
    uint unused0 : 2;
    uint loadScale : 6;
    uint unused8 : 5;
    uint loadType : 3;
    uint unused16 : 2;
    uint storeScale : 6;
    uint unused24 : 5;
    uint storeType : 3;
};

// 0x80203208 (60 bytes): sets the number formats of the skinned vertices. Loads are plain floats, stores are s16 (type 7) with
// `vertexShift` bits of fraction for positions (GQR6) and 14 for normals (GQR7).
// ASM EXCEPTION (docs/asm-exceptions.md): writes of special registers (918 = GQR6, 919 = GQR7) have no C++ form
void fn_80203208(CDynamicMesh* self) {
    uint shift = self->resource->vertexShift;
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
// The asm blocks do not tell the compiler that they change memory. Retail shows this: it loads `morphs->sets` once, before the inner loop.

// Copies the morph targets of one group of vertices and their weights. Returns how many there are.
static inline int GetMorphTargets(const MorphWeights& morph, int* target, float* weight) {
    for (int i = 0; i < morph.count; ++i) {
        target[i] = morph.target[i];
        weight[i] = morph.weight[i];
    }
    return morph.count;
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
void fn_80203244(CDynamicMesh* self, int out) {
    CDynamicMeshResource* resource = self->resource;
    CMorphTargets* morphs = (CMorphTargets*)resource->morphTargets;
    SkinIndex* skin = resource->skin1;
    SkinIndex* work = (SkinIndex*)s_pSkinFifo__12CDynamicMesh;
    work->vertices = (int)(work + 1);
    SkinIndex* to = work;
    for (int i = 0; i < resource->count1; ++skin, ++i) {
        int target[4];
        float weight[4];
        int count = 0;
        if (self->morphWeights) {
            const MorphWeights& morph = self->morphWeights->weights[i];
            count = GetMorphTargets(morph, target, weight);
        }
        const SkinIndex* source;
        if (count == 0) {
            source = skin;
        } else {
            work->bone = skin->bone;
            work->count = skin->count;
            const MorphPoints* points = &morphs->sets[target[0]];
            StartMorph1(points, weight[0], skin, to);
            for (int j = 1; j < count; ++j) {
                points = &morphs->sets[target[j]];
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
            : "b"(source), "b"(self->matrices), "b"(out)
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
void fn_802034D8(CDynamicMesh* self, int out) {
    CDynamicMeshResource* resource = self->resource;
    CMorphTargets* morphs = (CMorphTargets*)resource->morphTargets;
    int first = resource->count1;
    SkinIndex2* skin = resource->skin2;
    SkinIndex2* work = (SkinIndex2*)s_pSkinFifo__12CDynamicMesh;
    work->vertices = (int)(work + 1);
    SkinIndex2* to = work;
    for (int i = 0; i < resource->count2; ++skin, ++i) {
        int target[4];
        float weight[4];
        int count = 0;
        if (self->morphWeights) {
            const MorphWeights& morph = self->morphWeights->weights[first + i];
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
            const MorphPoints* points = &morphs->sets[target[0]];
            StartMorph2(points, weight[0], skin, to);
            for (int j = 1; j < count; ++j) {
                points = &morphs->sets[target[j]];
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
            : "b"(source), "b"(self->matrices), "b"(out)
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
void fn_802038C4(CDynamicMesh* self, int out) {
    CDynamicMeshResource* resource = self->resource;
    CMorphTargets* morphs = (CMorphTargets*)resource->morphTargets;
    int first = resource->count1 + resource->count2;
    SkinIndex3* skin = resource->skin3;
    SkinIndex3* work = (SkinIndex3*)s_pSkinFifo__12CDynamicMesh;
    work->vertices = (int)(work + 1);
    SkinIndex3* to = work;
    for (int i = 0; i < resource->count3; ++skin, ++i) {
        int target[4];
        float weight[4];
        int count = 0;
        if (self->morphWeights) {
            const MorphWeights& morph = self->morphWeights->weights[first + i];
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
            const MorphPoints* points = &morphs->sets[target[0]];
            StartMorph3(points, weight[0], skin, to);
            for (int j = 1; j < count; ++j) {
                points = &morphs->sets[target[j]];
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
            : "b"(source), "b"(self->matrices), "b"(out)
            : "r14", "r15", "r16", "r17", "r18", "r20", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15", "fr16", "fr17", "fr18", "fr19", "fr20", "fr21", "fr22", "fr23", "fr24", "fr25", "fr26", "fr27", "fr28", "fr29", "fr30", "fr31", "ctr", "cr0");
    }
}
}

// 0x80203DF0 (176 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
CDynamicMeshResource::CDynamicMeshResource()
    : vertexShift(1), vertexCount(0), count1(0), count2(0), count3(0), chunkCount(0), texturePoints(0), skin1(0), skin2(0),
      skin3(0), vertices1(0), vertices2(0), vertices3(0), lists(0), chunks(0) {}

extern "C" {
// 0x80203EA0 (92 bytes): CDynamicMesh::~CDynamicMesh
// Name INFERRED (not recovered): describes what the code does.
void __dt__12CDynamicMeshFv(CDynamicMesh* self, int flags) {
    self->methods = __vt__12CDynamicMesh;
    delete[] (char*)self->clients;
    self->clients = 0;
    __dt__16CDynamicMeshBaseFv(self, flags);
}

// 0x80203EFC (76 bytes)
void InstallSkinFifo(uint a, uint b) {
    ignore_arena_count__FRCUi(a);
    ignore_arena_count__FRCUi(b);
    s_pSkinFifo__12CDynamicMesh = new char[8192];
}

// 0x80203F48 (64 bytes)
void KillSkinFifo() {
    delete[] s_pSkinFifo__12CDynamicMesh;
    s_pSkinFifo__12CDynamicMesh = 0;
}
}

// 0x80203F88 (264 bytes)
void DynamicMeshClient::Render(int chunk) const {
    CDynamicMeshResource* mesh = resource;
    if (g_Materials->vertexFormat != 2) {
        g_Materials->vertexFormat = 2;
        GXClearVtxDesc();
        GXSetVtxDesc(9, 3);
        GXSetVtxDesc(10, 3);
        GXSetVtxDesc(13, 3);
        GXSetVtxAttrFmt(0, 10, 0, 3, 14);
        GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    }
    GXSetVtxAttrFmt(0, 9, 1, 3, mesh->vertexShift);
    MeshChunk* c = &mesh->chunks[chunk];
    const u8* v = vertices;
    GXSetArray(10, v, 12);
    GXSetArray(9, v + 6, 12);
    GXSetArray(13, mesh->texturePoints, 8);
    GXCallDisplayList((void*)c->list, c->size);
}

extern "C" {
// 0x80204090 (140 bytes)
void fn_80204090(CDynamicMesh* self, void* vertices) {
    int fifo = GXRedirectWriteGatherPipe(vertices);
    CDynamicMeshResource* resource = self->resource;
    fn_80203208(self);
    if (resource->count1)
        fn_80203244(self, fifo);
    if (resource->count2)
        fn_802034D8(self, fifo);
    if (resource->count3)
        fn_802038C4(self, fifo);
    GXRestoreWriteGatherPipe();
}

// 0x8020411C (12 bytes)
// Name INFERRED (not recovered): describes what the code does.
int GetMaterialCount__12CDynamicMeshCFv(CDynamicMesh* self) { return self->resource->chunkCount; }

// 0x80204128 (20 bytes)
// Name INFERRED (not recovered): describes what the code does.
int GetMaterial__12CDynamicMeshCFi(CDynamicMesh* self, int chunk) { return self->resource->chunks[chunk].material; }

// 0x8020413C (52 bytes)
int fn_8020413C(CDynamicMesh* self, int chunk) {
    CDynamicMeshResource* resource = self->resource;
    return resource->materials.GetMaterial(resource->chunks[chunk].material);
}
}
