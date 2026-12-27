// Vexx (GJXP51) - CStaticMeshResource: loading and drawing
// Range: 0x801F856C - 0x801FA9A0 (9268 bytes, 31 functions). Owns .rodata 0x80288870-0x80288A18.
#include "game/paired_matrix.hpp"
#include "game/static_mesh.hpp"
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

int lbl_8031ED6C;  // the value that field196 got last

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80288800[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028882C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80288848[] = "Filename not saved in release builds.";
}

// The materials of the parts, an x_std::vector in the first bytes of CMaterialList
inline MeshMaterials& MaterialsOf(CStaticMeshResource* resource) { return reinterpret_cast<MeshMaterials&>(resource->m_materials.m_entries); }
inline int MaterialAt(CStaticMeshResource* resource, int index) {
    int material;
    if (index < 0)
        material = -1;
    else
        material = MaterialsOf(resource).At(index).id;
    return material;
}
inline void RenderSubset(CStaticMeshResource* self, MeshSubset* subset) {
    MeshMaterials& materials = MaterialsOf(self);
    if (subset && subset->hidden >= 0) {
        int material = materials.GetMaterial(subset->materialIndex);
        AddAlphaTris__13CAlphaManagerFP8AlphaTriiiif(g_pAlphaManager, subset->triangles, self->shadow, subset->numTriangles, material, _g_Game->time);
    }
}


extern "C" {
void LoadVertexGroup__19CStaticMeshResourceFP3IffPv(CStaticMeshResource*, struct Iff*, MeshLod*);
void LoadBucket__19CStaticMeshResourceFP3IffPv(CStaticMeshResource*, struct Iff*, MeshBucket*);
void LoadNode__19CStaticMeshResourceFP3IffPQ219CStaticMeshResource11OctTreeNode(CStaticMeshResource*, struct Iff*, MeshNode*);
void RenderBucket__19CStaticMeshResourceFPvRC7matrix4fPCvi(CStaticMeshResource*, MeshBucket*, const WorldMatrix&, float, const AnimTimers*, int);
void RenderNode__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNodePC7matrix4fPCQ25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__(CStaticMeshResource*, MeshNode*, const WorldMatrix&, float, const AnimTimers*);
void DeleteNode__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNode(CStaticMeshResource*, MeshNode*);
void AccumulateRenderForSubspaceIDs__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNodeiiPCi(void*, MeshNode*, int, int, const int*);
void SetOctTreeDeferred__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNodeSc(CStaticMeshResource*, MeshNode*, int);
void DestroyNode__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNode(CStaticMeshResource*, MeshNode*);
}

inline void LoadSubset(Iff* iff, MeshSubset* subset) {
    if (seekChunk__3IffFPCci(iff, "SIZE", 1)) readS32__3IffFPii(iff, &subset->numTriangles, 1);
    subset->triangles = new SubsetTriangle[subset->numTriangles];
    if (seekChunk__3IffFPCci(iff, "MTRL", 1)) readS32__3IffFPii(iff, &subset->materialIndex, 1);
    if (seekChunk__3IffFPCci(iff, "SUBS", 0)) {
        readS32__3IffFPii(iff, &subset->material, 1);
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "TRIS", 1)) {
        for (int i = 0; i < subset->numTriangles; i++) {
            readF32__3IffFPfi(iff, subset->triangles[i].values, 39);
        }
    }
    subset->hidden = 0;
}

void __dt__Q219CStaticMeshResource11OctTreeNodeFv(MeshNode* self, int flags) {
    for (int i = 0; i < 8; i++) {
        if (self->children[i]) __dt__Q219CStaticMeshResource11OctTreeNodeFv(self->children[i], 3);
    }
    if (self->buckets) delete[] self->buckets;
    if (self->subsets) delete[] self->subsets;
    self->buckets = 0;
    self->subsets = 0;
    Initialize__Q219CStaticMeshResource11OctTreeNodeFv(self);
    if (flags & 1) __builtin_delete(self);
}

void CStaticMeshResource::Destroy() {
    CStaticMeshResource* self = this;
    DestroyNode__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNode(self, self->root);
    if (self->lods) delete[] self->lods;
    DeleteNode__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNode(self, self->root);
    self->matrix = -1;
    self->numDetails = 0;
    self->field188 = 0;
    self->root = 0;
    self->lods = 0;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void DeleteNode__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNode(CStaticMeshResource* self, MeshNode* node) {
    if (node) {
        if (node->buckets) delete[] node->buckets;
        if (node->subsets) delete[] node->subsets;
        node->buckets = 0;
        node->subsets = 0;
        for (unsigned int i = 0; i < 8; i++) {
            if (node->children[i]) DeleteNode__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNode(self, node->children[i]);
            node->children[i] = 0;
        }
        if (node) __dt__Q219CStaticMeshResource11OctTreeNodeFv(node, 3);
    }
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void LoadVertexGroup__19CStaticMeshResourceFP3IffPv(CStaticMeshResource* self, Iff* iff, MeshLod* lod) {
    int isShared = 0;
    if (seekChunk__3IffFPCci(iff, "ID", 1)) {
        readU32__3IffFPUii(iff, &lod->id, 1);
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "MTID", 1)) {
        readS32__3IffFPii(iff, &lod->field4, 1);
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "ALEN", 0)) {
        int length;
        readS32__3IffFPii(iff, &length, 1);
        lod->field12 = length;
        lod->field24 = length;
        lod->field36 = length;
        lod->numNormals = length;
        lod->numColors = length;
        isShared = 1;
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "POS", 1)) {
        readS32__3IffFPii(iff, &lod->isShortPosition, 1);
        if (!isShared) readS32__3IffFPii(iff, &lod->field12, 1);
        if (lod->isShortPosition) {
            lod->positions = new short[lod->field12 * 3];
            readS16__3IffFPsi(iff, static_cast<short*>(lod->positions), lod->field12 * 3);
            DCFlushRange(lod->positions, lod->field12 * 6);
        } else {
            lod->positions = new float[lod->field12 * 3];
            readF32__3IffFPfi(iff, static_cast<float*>(lod->positions), lod->field12 * 3);
            DCFlushRange(lod->positions, lod->field12 * 12);
        }
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "UV0", 1)) {
        readS32__3IffFPii(iff, &lod->isShortTexture, 1);
        if (!isShared) readS32__3IffFPii(iff, &lod->field24, 1);
        if (lod->isShortTexture) {
            lod->textures = new short[lod->field24 * 2];
            readS16__3IffFPsi(iff, static_cast<short*>(lod->textures), lod->field24 * 2);
            DCFlushRange(lod->textures, lod->field24 * 4);
        } else {
            lod->textures = new float[lod->field24 * 2];
            readF32__3IffFPfi(iff, static_cast<float*>(lod->textures), lod->field24 * 2);
            DCFlushRange(lod->textures, lod->field24 * 8);
        }
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "UV1", 0)) {
        readS32__3IffFPii(iff, &lod->isShortTexture2, 1);
        if (!isShared) readS32__3IffFPii(iff, &lod->field36, 1);
        if (lod->isShortTexture2) {
            lod->textures2 = new short[lod->field36 * 2];
            readS16__3IffFPsi(iff, static_cast<short*>(lod->textures2), lod->field36 * 2);
            exitChunk__3IffFv(iff);
            DCFlushRange(lod->textures2, lod->field36 * 4);
        } else {
            lod->textures2 = new float[lod->field36 * 2];
            readF32__3IffFPfi(iff, static_cast<float*>(lod->textures2), lod->field36 * 2);
            exitChunk__3IffFv(iff);
            DCFlushRange(lod->textures2, lod->field36 * 8);
        }
    }
    if (seekChunk__3IffFPCci(iff, "RGBA", 1)) {
        if (!isShared) readS32__3IffFPii(iff, &lod->numColors, 1);
        lod->colors = new int[lod->numColors];
        readU32__3IffFPUii(iff, static_cast<int*>(lod->colors), lod->numColors);
        exitChunk__3IffFv(iff);
        DCFlushRange(lod->colors, lod->numColors * 4);
    }
    for (int i = 0; i < lod->numColors; i++) {
        unsigned int color = static_cast<unsigned int*>(lod->colors)[i];
        unsigned int r = color >> 24;
        unsigned int g = (color >> 16) & 255;
        unsigned int b = (color >> 8) & 255;
        unsigned int a = color & 255;
        r = static_cast<unsigned int>(x_pow__Fff(r, 1.2f));
        g = static_cast<unsigned int>(x_pow__Fff(g, 1.2f));
        b = static_cast<unsigned int>(x_pow__Fff(b, 1.2f));
        r += static_cast<unsigned int>((255 - r) * 0.3f);
        g += static_cast<unsigned int>((255 - g) * 0.3f);
        b += static_cast<unsigned int>((255 - b) * 0.3f);
        if (r > 255) r = 255;
        if (g > 255) g = 255;
        if (b > 255) b = 255;
        if (a > 255) a = 255;
        color = (r << 24) | (g << 16) | (b << 8) | a;
        static_cast<unsigned int*>(lod->colors)[i] = color;
    }
    DCFlushRange(lod->colors, lod->numColors * 4);
    if (seekChunk__3IffFPCci(iff, "NORM", 1)) {
        if (!isShared) readS32__3IffFPii(iff, &lod->numNormals, 1);
        lod->normals = new char[lod->numNormals * 3];
        readS8__3IffFPSci(iff, static_cast<char*>(lod->normals), lod->numNormals * 3);
        exitChunk__3IffFv(iff);
        DCFlushRange(lod->normals, lod->numNormals * 3);
    }
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void LoadBucket__19CStaticMeshResourceFP3IffPv(CStaticMeshResource* self, Iff* iff, MeshBucket* bucket) {
    int id = 0;
    if (seekChunk__3IffFPCci(iff, "MTRL", 1)) {
        readU32__3IffFPUii(iff, &bucket->materialIndex, 1);
        readU32__3IffFPUii(iff, &id, 1);
        exitChunk__3IffFv(iff);
    }
    bucket->lod = 0;
    for (int i = 0; i < self->numLods; i++) {
        if (id == self->lods[i].id) bucket->lod = &self->lods[i];
    }
    if (seekChunk__3IffFPCci(iff, "SUBS", 0)) {
        readS32__3IffFPii(iff, &bucket->material, 1);
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "STRP", 0)) {
        bucket->stripLength = chunkLength__3IffFv(iff);
        bucket->strips = new short[bucket->stripLength / 2];
        readU16__3IffFPUsi(iff, bucket->strips, bucket->stripLength / 2);
        exitChunk__3IffFv(iff);
        DCFlushRange(bucket->strips, bucket->stripLength / 2 * 2);
    }
    if (seekChunk__3IffFPCci(iff, "TRIS", 0)) {
        bucket->triangleLength = chunkLength__3IffFv(iff);
        bucket->triangles = new short[bucket->triangleLength / 2];
        readU16__3IffFPUsi(iff, bucket->triangles, bucket->triangleLength / 2);
        exitChunk__3IffFv(iff);
        DCFlushRange(bucket->triangles, bucket->triangleLength / 2 * 2);
    }
    if (seekChunk__3IffFPCci(iff, "CENT", 0)) {
        int length = chunkLength__3IffFv(iff);
        bucket->numCenters = length / 12;
        bucket->centers = new float[length / 4u];
    }
}

void LoadNode__19CStaticMeshResourceFP3IffPQ219CStaticMeshResource11OctTreeNode(CStaticMeshResource* self, Iff* iff, MeshNode* node) {
    if (iff) {
        seekChunk__3IffFPCci(iff, "BBOX", 1);
        readF32__3IffFPfi(iff, &node->low.x, 1);
        readF32__3IffFPfi(iff, &node->low.y, 1);
        readF32__3IffFPfi(iff, &node->low.z, 1);
        readF32__3IffFPfi(iff, &node->high.x, 1);
        readF32__3IffFPfi(iff, &node->high.y, 1);
        readF32__3IffFPfi(iff, &node->high.z, 1);
        exitChunk__3IffFv(iff);
        Vector3 center;
        center.x = (node->low.x + node->high.x) * 0.5f;
        center.y = (node->low.y + node->high.y) * 0.5f;
        center.z = (node->low.z + node->high.z) * 0.5f;
        float radius = x_sqrt__Ff((node->high.x - center.x) * (node->high.x - center.x) + (node->high.y - center.y) * (node->high.y - center.y)
            + (node->high.z - center.z) * (node->high.z - center.z));
        node->sphere.center = center;
        node->sphere.radius = radius;
        if (seekForm__3IffFPCci(iff, "NODE", 0)) {
            exitForm__3IffPointer(iff);
            node->buckets = 0;
            int i = 0;
            for (int isFound = seekFirstForm__3IffFPCci(iff, "NODE", 0); isFound; isFound = seekNextForm__3IffFPCci(iff, "NODE", 0)) {
                if (i <= 8) {
                    node->children[i] = new MeshNode;
                    LoadNode__19CStaticMeshResourceFP3IffPQ219CStaticMeshResource11OctTreeNode(self, iff, node->children[i]);
                }
                i++;
                exitForm__3IffPointer(iff);
            }
        } else {
            int isFound = seekFirstForm__3IffFPCci(iff, "GEOM", 0);
            int count = 0;
            while (isFound) {
                count++;
                exitForm__3IffPointer(iff);
                isFound = seekNextForm__3IffFPCci(iff, "GEOM", 0);
            }
            node->numBuckets = count;
            node->buckets = new MeshBucket[count];
            int i = 0;
            for (isFound = seekFirstForm__3IffFPCci(iff, "GEOM", 0); isFound; isFound = seekNextForm__3IffFPCci(iff, "GEOM", 0)) {
                LoadBucket__19CStaticMeshResourceFP3IffPv(self, iff, &node->buckets[i]);
                i++;
                exitForm__3IffPointer(iff);
            }
            isFound = seekFirstForm__3IffFPCci(iff, "AGEO", 0);
            count = 0;
            while (isFound) {
                count++;
                exitForm__3IffPointer(iff);
                isFound = seekNextForm__3IffFPCci(iff, "AGEO", 0);
            }
            node->numSubsets = count;
            if (count) {
                node->subsets = new MeshSubset[count];
                i = 0;
                for (isFound = seekFirstForm__3IffFPCci(iff, "AGEO", 0); isFound; isFound = seekNextForm__3IffFPCci(iff, "AGEO", 0)) {
                    LoadSubset(iff, &node->subsets[i]);
                    i++;
                    exitForm__3IffPointer(iff);
                }
            }
        }
    }
}

void CStaticMeshResource::Load(Iff* iff, int isSkybox, signed char argument3) {
    CStaticMeshResource* self = this;
    x_printf__FPCce("Attempting CStaticMeshResource::load\n");
    if (iff) {
        char message[1024];
        char date[1024];
        float version;
        seekChunk__3IffFPCci(iff, "VERS", 1);
        readF32__3IffFPfi(iff, &version, 1);
        exitChunk__3IffFv(iff);
        if (version != 1.6f) {
            seekChunk__3IffFPCci(iff, "DATE", 1);
            readString__3IffFPci(iff, date, chunkLength__3IffFv(iff));
            exitChunk__3IffFv(iff);
            x_sprintf__FPcPCce(message, "This static mesh is out of date: %s (version: %5.2f != %5.2f)", iff->name, version, 1.6f);
        }
        if (isSkybox)
            self->m_meshType = lbl_8031ED6C = 4;
        else
            self->m_meshType = lbl_8031ED6C = 1;
        if (seekForm__3IffFPCci(iff, "MTRL", 0)) {
            MATERIALS->LoadMaterials(iff, self, 0, self, self->m_meshType, reinterpret_cast<char*>(self) + 56);
            exitForm__3IffPointer(iff);
        }
        int count = 0;
        for (int isFound = seekFirstForm__3IffFPCci(iff, "VARY", 0); isFound; isFound = seekNextForm__3IffFPCci(iff, "VARY", 0)) {
            count++;
            exitForm__3IffPointer(iff);
        }
        self->numLods = count;
        self->lods = new MeshLod[count];
        if (seekFirstForm__3IffFPCci(iff, "VARY", 0)) {
            int i = 0;
            do {
                LoadVertexGroup__19CStaticMeshResourceFP3IffPv(self, iff, &self->lods[i]);
                i++;
                exitForm__3IffPointer(iff);
            } while (seekNextForm__3IffFPCci(iff, "VARY", 0));
        }
        if (seekForm__3IffFPCci(iff, "NODE", 0)) {
            MeshNode* node = new MeshNode;
            self->root = node;
            LoadNode__19CStaticMeshResourceFP3IffPQ219CStaticMeshResource11OctTreeNode(self, iff, node);
            exitForm__3IffPointer(iff);
        }
        if (seekForm__3IffFPCci(iff, "LOD", 0)) {
            self->numDetails = 0;
            float last = 0.0f;
            int limit = 10;
            while (seekNextChunk__3IffFPCci(iff, "HDR", 0) && self->numDetails < 10 && self->numDetails < limit) {
                x_printf__FPCce("*********************\nLOADING LOD %i\n********************* \n", self->numDetails);
                readF32__3IffFPfi(iff, &self->details[self->numDetails].size, 1);
                readU32__3IffFPUii(iff, &limit, 1);
                if (self->details[self->numDetails].size < last) break;
                last = self->details[self->numDetails].size;
                exitChunk__3IffFv(iff);
                if (seekNextForm__3IffFPCci(iff, "NODE", 0)) {
                    self->details[self->numDetails].node = new MeshNode;
                    LoadNode__19CStaticMeshResourceFP3IffPQ219CStaticMeshResource11OctTreeNode(self, iff, self->details[self->numDetails].node);
                    exitForm__3IffPointer(iff);
                }
                self->numDetails++;
            }
            exitForm__3IffPointer(iff);
        } else {
            self->numDetails = 0;
        }
    }
    SetOctTreeDeferred__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNodeSc(self, self->root, argument3);
}

// Name INFERRED (not recovered): describes what the code does.
void RenderDeferredBucket__FPv(BucketRenderer* self) {
    MeshBucket* bucket = self->bucket;
    if (bucket->hidden >= 0) {
        int isShortPosition = bucket->lod->isShortPosition;
        int isShortTexture = bucket->lod->isShortTexture;
        int isShortTexture2 = bucket->lod->isShortTexture2;
        int format = 1;
        if (isShortPosition) format |= 8;
        if (isShortTexture) format |= 16;
        if (isShortTexture2) format |= 32;
        if (format != MATERIALS->vertexFormat) {
            MATERIALS->vertexFormat = format;
            GXClearVtxDesc();
            GXSetVtxDesc(9, 3);
            GXSetVtxDesc(10, 3);
            GXSetVtxDesc(11, 3);
            GXSetVtxDesc(13, 3);
            GXSetVtxDesc(14, 3);
            if (isShortPosition) GXSetVtxAttrFmt(6, 9, 1, 3, 9);
            else GXSetVtxAttrFmt(6, 9, 1, 4, 0);
            GXSetVtxAttrFmt(6, 10, 0, 1, 0);
            GXSetVtxAttrFmt(6, 11, 1, 5, 0);
            if (isShortTexture) GXSetVtxAttrFmt(6, 13, 1, 3, 9);
            else GXSetVtxAttrFmt(6, 13, 1, 4, 0);
            if (isShortTexture2) GXSetVtxAttrFmt(6, 14, 1, 3, 9);
            else GXSetVtxAttrFmt(6, 14, 1, 4, 0);
        }
        if (isShortPosition) GXSetArray(9, bucket->lod->positions, 6);
        else GXSetArray(9, bucket->lod->positions, 12);
        GXSetArray(10, bucket->lod->normals, 3);
        GXSetArray(11, bucket->lod->colors, 4);
        if (isShortTexture) GXSetArray(13, bucket->lod->textures, 4);
        else GXSetArray(13, bucket->lod->textures, 8);
        if (isShortTexture2) GXSetArray(14, bucket->lod->textures2, 4);
        else GXSetArray(14, bucket->lod->textures2, 8);
        if (bucket->strips) GXCallDisplayList(bucket->strips, bucket->stripLength);
        if (bucket->triangles) GXCallDisplayList(bucket->triangles, bucket->triangleLength);
    }
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void RenderBucket__19CStaticMeshResourceFPvRC7matrix4fPCvi(CStaticMeshResource* self, MeshBucket* bucket, const WorldMatrix&, float alpha, const AnimTimers* timers, int isShadowed) {
    if (bucket && bucket->hidden >= 0) {
        int material = MaterialAt(self, bucket->materialIndex);
        int index = bucket->materialIndex;
        void* timer = 0;
        if (index < timers->Count() && index >= 0) timer = timers->At(index);
        int flags = GetFadeFlags();
        if ((_g_Game->renderFlags & 0x50000) == 0x50000) {
            if ((_g_Game->renderFlags & 0x50000000) == 0x50000000) flags |= 32;
        }
        if (self->mesh->GetShadowType() && isShadowed) flags |= 8;
        if (self->mesh->m_forcedMaterial >= 0)
            DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(MATERIALS, &bucket->field36, self->mesh->m_forcedMaterial);
        else
            DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(MATERIALS, &bucket->field36, material);
        MATERIALS->SetDeferredLight(&self->mesh->m_lights, 0, 0, 0);
        MATERIALS->client->alpha = alpha;
        MATERIALS->SetDeferredState(flags, 0, FOG->isActive != 0, MATERIALS->unknown12568);
        MATERIALS->client->timer = timer;
        MATERIALS->client->time = _g_Game->time;
        void* mesh = self->mesh;
        MATERIALS->client->mesh = mesh;
        MATERIALS->SetDeferredMatrix(self->matrix, 2);
        DeferredEnd__16CMaterialManagerFv(MATERIALS);
    }
}

void RenderNode__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNodePC7matrix4fPCQ25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__(CStaticMeshResource* self, MeshNode* node, const WorldMatrix& world, float alpha, const AnimTimers* timers) {
    view* active = ENG_GetActiveView__Fv();
    Vector3 low(node->low.x, node->low.y, node->low.z);
    Vector3 high(node->high.x, node->high.y, node->high.z);
    TransformBox__FRC7matrix4R7vector3R7vector3(world, low, high);
    if (IsBoxVisible(active, low, high)) {
        int isShadowed = BBoxInView__4viewFRC7vector3RC7vector3(MATERIALS->shadowView + 16, low, high);
        for (unsigned int i = 0; i < node->numBuckets; i++) {
            RenderBucket__19CStaticMeshResourceFPvRC7matrix4fPCvi(self, &node->buckets[i], world, alpha, timers, isShadowed);
        }
        for (unsigned int i = 0; i < node->numSubsets; i++) {
            RenderSubset(self, &node->subsets[i]);
        }
        for (unsigned int i = 0; i < 8; i++) {
            if (node->children[i]) RenderNode__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNodePC7matrix4fPCQ25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__(self, node->children[i], world, alpha, timers);
        }
    }
}

void CStaticMeshResource::Render(const matrix4& matrix_, float alpha, const CMesh::CTimers* timers_) {
    CStaticMeshResource* self = this;
    const WorldMatrix& world = reinterpret_cast<const WorldMatrix&>(matrix_);
    const AnimTimers* timers = reinterpret_cast<const AnimTimers*>(timers_);
    self->matrix = DeferredAllocMatrices__16CMaterialManagerFi(MATERIALS, 2);
    WorldMatrix* matrices = &MATERIALS->matrices[self->matrix];
    matrices[0] = world;
    GetLightViewMatrix__19CPS2MaterialManagerFPC7matrix4P7matrix4(MATERIALS, world, matrices[1]);
    self->shadow = RegisterMatrixForUse__13CAlphaManagerFPC7matrix4(g_pAlphaManager, world);
    float angle;
    GetXFOV__C4viewRf(ENG_GetActiveView__Fv(), angle);
    float size = self->sizeScale * x_tan__Ff(angle * 0.5f);
    if (self->numDetails && self->details[0].size < size) {
        int i = 0;
        while (i + 2 <= self->numDetails && self->details[i + 1].size < size) i++;
        RenderNode__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNodePC7matrix4fPCQ25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__(self, self->details[i].node, world, alpha, timers);
    } else {
        RenderNode__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNodePC7matrix4fPCQ25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__(self, self->root, world, alpha, timers);
    }
}

void AccumulateRenderForSubspaceIDs__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNodeiiPCi(void* self, MeshNode* node, int isHidden, int count, const int* materials) {
    int hasChildren = 0;
    for (int i = 0; i < 8; i++) {
        if (node->children[i]) {
            AccumulateRenderForSubspaceIDs__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNodeiiPCi(self, node->children[i], isHidden, count, materials);
            hasChildren = 1;
        }
    }
    if (!hasChildren) {
        MeshBucket* buckets = node->buckets;
        for (int i = 0; i < node->numBuckets; i++) {
            for (int j = 0; j < count; j++) {
                if (buckets[i].material == materials[j]) {
                    buckets[i].hidden += isHidden ? 1 : -1;
                    break;
                }
            }
        }
        MeshSubset* subsets = node->subsets;
        for (int i = 0; i < node->numSubsets; i++) {
            for (int j = 0; j < count; j++) {
                if (subsets[i].material == materials[j]) {
                    subsets[i].hidden += isHidden ? 1 : -1;
                    break;
                }
            }
        }
    }
}

// Name INFERRED (not recovered): describes what the code does.
void InitializeBucket__FPv(MeshBucket* self) {
    self->materialIndex = -1;
    self->stripLength = -1;
    self->triangleLength = -1;
    self->strips = 0;
    self->triangles = 0;
    self->field32 = 0;
    self->centers = 0;
    self->field24 = 0;
    self->numCenters = 0;
    self->material = -1;
    self->hidden = 0;
}

// Name INFERRED (not recovered): describes what the code does.
void InitializeSubset__FPv(MeshSubset* self) {
    self->numTriangles = 0;
    self->triangles = 0;
    self->materialIndex = -1;
    self->material = -1;
    self->hidden = 0;
}

void Initialize__Q219CStaticMeshResource11OctTreeNodeFv(MeshNode* self) {
    x_memset__FPvii(self->children, 0, sizeof(self->children));
    x_memset__FPvii(&self->low, 0, sizeof(self->low) + sizeof(self->high));
    x_memset__FPvii(&self->sphere, 0, sizeof(self->sphere));
    self->numBuckets = 0;
    self->buckets = 0;
    self->subsets = 0;
    self->numSubsets = 0;
}

// 0x801FA5A4
CStaticMeshResource::CStaticMeshResource() { Initialize(); }

// 0x801FA5E8
CStaticMeshResource::~CStaticMeshResource() {
    Destroy();
    Initialize();
}

// 0x801FA638
void CStaticMeshResource::Initialize() {
    numDetails = 0;
    field188 = 0;
    root = 0;
    lods = 0;
    matrix = -1;
}

void SetOctTreeDeferred__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNodeSc(CStaticMeshResource* self, MeshNode* node, int value) {
    if (node) {
        int hasChildren = 0;
        for (int i = 0; i < 8; i++) {
            if (node->children[i]) {
                SetOctTreeDeferred__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNodeSc(self, node->children[i], value);
                hasChildren = 1;
            }
        }
        if (!hasChildren) {
            for (int i = 0; i < node->numBuckets; i++) {
                node->buckets[i].field36 = self->m_meshType;
                node->buckets[i].field40 = &node->buckets[i];
                node->buckets[i].field44 = 0;
            }
        }
    }
}

// Name INFERRED (not recovered): describes what the code does.
void DestroyNode__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNode(CStaticMeshResource* self, MeshNode* node) {
    if (node) {
        for (int i = 0; i < 8; i++) {
            if (node->children[i]) DestroyNode__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNode(self, node->children[i]);
        }
    }
}

// 0x801FA774
int CStaticMesh::GetMaterial(int part) const {
    CStaticMeshResource* resource = m_resource;
    return part < 0 ? -1 : MaterialsOf(resource).At(part).id;
}

// 0x801FA79C
int CStaticMesh::GetMaterialCount() const { return MaterialsOf(m_resource).last - MaterialsOf(m_resource).first; }

// 0x801FA7B8
CStaticMesh::CStaticMesh(CMeshResource* resource) : CStaticMeshBase(resource) { Initialize(); }

// 0x801FA7FC
CStaticMesh::~CStaticMesh() {
    Destroy();
    Initialize();
}

// 0x801FA84C, 0x801FA850
void CStaticMesh::Initialize() {}
// Name INFERRED (not recovered): describes what the code does.
void CStaticMesh::Destroy() {}

// 0x801FA854
void CStaticMesh::Render(const matrix4& matrix, float alpha) {
    if (m_resource && reinterpret_cast<RenderFlags*>(&lbl_8030AA38)->isMeshEnabled) {
        BuildLights__19CPS2MaterialManagerFPvPC7matrix4i(reinterpret_cast<Enemy*>(_g_pMaterialManager), reinterpret_cast<Local8_fn_80200B18*>(m_lights), reinterpret_cast<int>(&matrix), m_resource->m_meshType);
        if (m_resource) {
            m_resource->mesh = this;
            m_resource->Render(matrix, alpha, &m_timers);
        }
    }
}

// 0x801FA8F8
void CStaticMesh::ShowSubspaces(int count, const int* subspaces) { m_resource->ShowSubspaces(count, subspaces); }

// 0x801FA91C
void CStaticMesh::HideSubspaces(int count, const int* subspaces) { m_resource->HideSubspaces(count, subspaces); }

// 0x801FA940
void CStaticMeshResource::ShowSubspaces(int count, const int* subspaces) { AccumulateRenderForSubspaceIDs__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNodeiiPCi(this, root, 1, count, subspaces); }

// 0x801FA970
void CStaticMeshResource::HideSubspaces(int count, const int* subspaces) { AccumulateRenderForSubspaceIDs__19CStaticMeshResourceFPQ219CStaticMeshResource11OctTreeNodeiiPCi(this, root, 0, count, subspaces); }

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_802889F0[] = "Blocking on an async load for CRC=%x.\n";
