// Vexx (GJXP51) - CStaticMeshResource: loading and drawing
// Range: 0x801F856C - 0x801FA9A0 (9268 bytes, 31 functions). Owns .rodata 0x80288870-0x80288A18.
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

int lbl_8031ED6C;  // the value that field196 got last

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80288800[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028882C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80288848[] = "Filename not saved in release builds.";
}

extern "C" {
inline void LoadSubset(Iff* iff, MeshSubset* subset) {
    if (seekChunk__3IffFPCci(iff, "SIZE", 1)) readS32_pointer(iff, &subset->numTriangles, 1);
    subset->triangles = new SubsetTriangle[subset->numTriangles];
    if (seekChunk__3IffFPCci(iff, "MTRL", 1)) readS32_pointer(iff, &subset->materialIndex, 1);
    if (seekChunk__3IffFPCci(iff, "SUBS", 0)) {
        readS32_pointer(iff, &subset->material, 1);
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "TRIS", 1)) {
        for (int i = 0; i < subset->numTriangles; i++) {
            readF32_pointer(iff, subset->triangles[i].values, 39);
        }
    }
    subset->hidden = 0;
}

void fn_801F856C(MeshNode* self, int flags) {
    for (int i = 0; i < 8; i++) {
        if (self->children[i]) fn_801F856C(self->children[i], 3);
    }
    if (self->buckets) delete[] self->buckets;
    if (self->subsets) delete[] self->subsets;
    self->buckets = 0;
    self->subsets = 0;
    fn_801FA53C(self);
    if (flags & 1) __builtin_delete(self);
}

void fn_801F86B4(Argument0_fn_801FA5E8* argument0) {
    StaticMeshResource* self = reinterpret_cast<StaticMeshResource*>(argument0);
    fn_801FA71C(self, self->root);
    if (self->lods) delete[] self->lods;
    fn_801F8798(self, self->root);
    self->matrix = -1;
    self->numDetails = 0;
    self->field188 = 0;
    self->root = 0;
    self->lods = 0;
}

void fn_801F8798(StaticMeshResource* self, MeshNode* node) {
    if (node) {
        if (node->buckets) delete[] node->buckets;
        if (node->subsets) delete[] node->subsets;
        node->buckets = 0;
        node->subsets = 0;
        for (unsigned int i = 0; i < 8; i++) {
            if (node->children[i]) fn_801F8798(self, node->children[i]);
            node->children[i] = 0;
        }
        if (node) fn_801F856C(node, 3);
    }
}

void fn_801F88FC(StaticMeshResource* self, Iff* iff, MeshLod* lod) {
    int isShared = 0;
    if (seekChunk__3IffFPCci(iff, "ID", 1)) {
        readU32__3IffFPUii(iff, &lod->id, 1);
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "MTID", 1)) {
        readS32_pointer(iff, &lod->field4, 1);
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "ALEN", 0)) {
        int length;
        readS32_pointer(iff, &length, 1);
        lod->field12 = length;
        lod->field24 = length;
        lod->field36 = length;
        lod->numNormals = length;
        lod->numColors = length;
        isShared = 1;
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "POS", 1)) {
        readS32_pointer(iff, &lod->isShortPosition, 1);
        if (!isShared) readS32_pointer(iff, &lod->field12, 1);
        if (lod->isShortPosition) {
            lod->positions = new short[lod->field12 * 3];
            readS16__3IffFPsi(iff, static_cast<short*>(lod->positions), lod->field12 * 3);
            DCFlushRange(lod->positions, lod->field12 * 6);
        } else {
            lod->positions = new float[lod->field12 * 3];
            readF32_pointer(iff, static_cast<float*>(lod->positions), lod->field12 * 3);
            DCFlushRange(lod->positions, lod->field12 * 12);
        }
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "UV0", 1)) {
        readS32_pointer(iff, &lod->isShortTexture, 1);
        if (!isShared) readS32_pointer(iff, &lod->field24, 1);
        if (lod->isShortTexture) {
            lod->textures = new short[lod->field24 * 2];
            readS16__3IffFPsi(iff, static_cast<short*>(lod->textures), lod->field24 * 2);
            DCFlushRange(lod->textures, lod->field24 * 4);
        } else {
            lod->textures = new float[lod->field24 * 2];
            readF32_pointer(iff, static_cast<float*>(lod->textures), lod->field24 * 2);
            DCFlushRange(lod->textures, lod->field24 * 8);
        }
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "UV1", 0)) {
        readS32_pointer(iff, &lod->isShortTexture2, 1);
        if (!isShared) readS32_pointer(iff, &lod->field36, 1);
        if (lod->isShortTexture2) {
            lod->textures2 = new short[lod->field36 * 2];
            readS16__3IffFPsi(iff, static_cast<short*>(lod->textures2), lod->field36 * 2);
            exitChunk__3IffFv(iff);
            DCFlushRange(lod->textures2, lod->field36 * 4);
        } else {
            lod->textures2 = new float[lod->field36 * 2];
            readF32_pointer(iff, static_cast<float*>(lod->textures2), lod->field36 * 2);
            exitChunk__3IffFv(iff);
            DCFlushRange(lod->textures2, lod->field36 * 8);
        }
    }
    if (seekChunk__3IffFPCci(iff, "RGBA", 1)) {
        if (!isShared) readS32_pointer(iff, &lod->numColors, 1);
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
        if (!isShared) readS32_pointer(iff, &lod->numNormals, 1);
        lod->normals = new char[lod->numNormals * 3];
        sceSifLoadStartModule(iff, static_cast<char*>(lod->normals), lod->numNormals * 3);
        exitChunk__3IffFv(iff);
        DCFlushRange(lod->normals, lod->numNormals * 3);
    }
}

void fn_801F9028(StaticMeshResource* self, Iff* iff, MeshBucket* bucket) {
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
        readS32_pointer(iff, &bucket->material, 1);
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

void LoadNode__19CStaticMeshResourceFP3IffPQ219CStaticMeshResource11OctTreeNode(StaticMeshResource* self, Iff* iff, MeshNode* node) {
    if (iff) {
        seekChunk__3IffFPCci(iff, "BBOX", 1);
        readF32_pointer(iff, &node->low.x, 1);
        readF32_pointer(iff, &node->low.y, 1);
        readF32_pointer(iff, &node->low.z, 1);
        readF32_pointer(iff, &node->high.x, 1);
        readF32_pointer(iff, &node->high.y, 1);
        readF32_pointer(iff, &node->high.z, 1);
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
                fn_801F9028(self, iff, &node->buckets[i]);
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

void Load__19CStaticMeshResourceFP3IffiSc(StaticMeshResource* self, Iff* iff, int isSkybox, int argument3) {
    x_printf__FPCce("Attempting CStaticMeshResource::load\n");
    if (iff) {
        char message[1024];
        char date[1024];
        float version;
        seekChunk__3IffFPCci(iff, "VERS", 1);
        readF32_pointer(iff, &version, 1);
        exitChunk__3IffFv(iff);
        if (version != 1.6f) {
            seekChunk__3IffFPCci(iff, "DATE", 1);
            readString__3IffFPci(iff, date, chunkLength__3IffFv(iff));
            exitChunk__3IffFv(iff);
            x_sprintf__FPcPCce(message, "This static mesh is out of date: %s (version: %5.2f != %5.2f)", iff->name, version, 1.6f);
        }
        if (isSkybox)
            self->field196 = lbl_8031ED6C = 4;
        else
            self->field196 = lbl_8031ED6C = 1;
        if (seekForm__3IffFPCci(iff, "MTRL", 0)) {
            MATERIALS->LoadMaterials(iff, self, 0, self, self->field196, reinterpret_cast<char*>(self) + 56);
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
                fn_801F88FC(self, iff, &self->lods[i]);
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
                readF32_pointer(iff, &self->details[self->numDetails].size, 1);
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
    fn_801FA658(self, self->root, argument3);
}

void fn_801F9B74(BucketRenderer* self) {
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
        if (bucket->strips) fn_8021922C(bucket->strips, bucket->stripLength);
        if (bucket->triangles) fn_8021922C(bucket->triangles, bucket->triangleLength);
    }
}

void fn_801F9E04(StaticMeshResource* self, MeshBucket* bucket, const WorldMatrix&, float alpha, const AnimTimers* timers, int isShadowed) {
    if (bucket && bucket->hidden >= 0) {
        int material = self->MaterialAt(bucket->materialIndex);
        int index = bucket->materialIndex;
        void* timer = 0;
        if (index < timers->Count() && index >= 0) timer = timers->At(index);
        int flags = GetFadeFlags();
        if ((_g_Game->renderFlags & 0x50000) == 0x50000) {
            if ((_g_Game->renderFlags & 0x50000000) == 0x50000000) flags |= 32;
        }
        if (sym_CMesh_GetShadowType(self->mesh) && isShadowed) flags |= 8;
        if (self->mesh->material >= 0)
            DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(MATERIALS, &bucket->field36, self->mesh->material);
        else
            DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(MATERIALS, &bucket->field36, material);
        MATERIALS->SetDeferredLight(&self->mesh->field96, 0, 0, 0);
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

void fn_801F9FFC(StaticMeshResource* self, MeshNode* node, const WorldMatrix& world, float alpha, const AnimTimers* timers) {
    view* active = ENG_GetActiveView__Fv();
    Vector3 low(node->low.x, node->low.y, node->low.z);
    Vector3 high(node->high.x, node->high.y, node->high.z);
    fn_802088D4(world, low, high);
    if (IsBoxVisible(active, low, high)) {
        int isShadowed = BBoxInView__4viewFRC7vector3RC7vector3(MATERIALS->shadowView + 16, low, high);
        for (unsigned int i = 0; i < node->numBuckets; i++) {
            fn_801F9E04(self, &node->buckets[i], world, alpha, timers, isShadowed);
        }
        for (unsigned int i = 0; i < node->numSubsets; i++) {
            RenderSubset(self, &node->subsets[i]);
        }
        for (unsigned int i = 0; i < 8; i++) {
            if (node->children[i]) fn_801F9FFC(self, node->children[i], world, alpha, timers);
        }
    }
}

void Render__19CStaticMeshResourceFPC7matrix4fPCQ25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__(StaticMeshResource* self, const WorldMatrix& world, const AnimTimers* timers, float alpha) {
    self->matrix = DeferredAllocMatrices__16CMaterialManagerFi(MATERIALS, 2);
    WorldMatrix* matrices = &MATERIALS->matrices[self->matrix];
    matrices[0] = world;
    fn_801FF7B8(MATERIALS, world, matrices[1]);
    self->shadow = fn_800F3FD4(g_pAlphaManager, world);
    float angle;
    GetXFOV__C4viewRf(ENG_GetActiveView__Fv(), angle);
    float size = self->sizeScale * x_tan__Ff(angle * 0.5f);
    if (self->numDetails && self->details[0].size < size) {
        int i = 0;
        while (i + 2 <= self->numDetails && self->details[i + 1].size < size) i++;
        fn_801F9FFC(self, self->details[i].node, world, alpha, timers);
    } else {
        fn_801F9FFC(self, self->root, world, alpha, timers);
    }
}

void fn_801FA388(void* self, MeshNode* node, int isHidden, int count, const int* materials) {
    int hasChildren = 0;
    for (int i = 0; i < 8; i++) {
        if (node->children[i]) {
            fn_801FA388(self, node->children[i], isHidden, count, materials);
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

void fn_801FA4E4(MeshBucket* self) {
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

void fn_801FA51C(MeshSubset* self) {
    self->numTriangles = 0;
    self->triangles = 0;
    self->materialIndex = -1;
    self->material = -1;
    self->hidden = 0;
}

void fn_801FA53C(MeshNode* self) {
    x_memset__FPvii(self->children, 0, sizeof(self->children));
    x_memset__FPvii(&self->low, 0, sizeof(self->low) + sizeof(self->high));
    x_memset__FPvii(&self->sphere, 0, sizeof(self->sphere));
    self->numBuckets = 0;
    self->buckets = 0;
    self->subsets = 0;
    self->numSubsets = 0;
}

int __ct__19CStaticMeshResourceFv(Argument0_fn_801FA5A4* argument0) {
    sym_CMeshResource___ct(argument0);
    argument0->field76 = reinterpret_cast<int>(&__vt__19CStaticMeshResource);
    Initialize__19CStaticMeshResourceFv(reinterpret_cast<Argument0_fn_801FA638*>(argument0));
    return reinterpret_cast<int>(argument0);
}

void __dt__19CStaticMeshResourceFv(Argument0_fn_801FA5E8* argument0, int argument1) {
    argument0->field76 = reinterpret_cast<int>(&__vt__19CStaticMeshResource);
    fn_801F86B4(argument0);
    Initialize__19CStaticMeshResourceFv(reinterpret_cast<Argument0_fn_801FA638*>(argument0));
    __dt__13CMeshResourceFv(argument0, argument1);
}

void Initialize__19CStaticMeshResourceFv(Argument0_fn_801FA638* argument0) {
    argument0->field104 = 0;
    argument0->field188 = 0;
    argument0->field100 = 0;
    argument0->field84 = 0;
    argument0->field88 = -1;
}

void fn_801FA658(StaticMeshResource* self, MeshNode* node, int value) {
    if (node) {
        int hasChildren = 0;
        for (int i = 0; i < 8; i++) {
            if (node->children[i]) {
                fn_801FA658(self, node->children[i], value);
                hasChildren = 1;
            }
        }
        if (!hasChildren) {
            for (int i = 0; i < node->numBuckets; i++) {
                node->buckets[i].field36 = self->field196;
                node->buckets[i].field40 = &node->buckets[i];
                node->buckets[i].field44 = 0;
            }
        }
    }
}

void fn_801FA71C(StaticMeshResource* self, MeshNode* node) {
    if (node) {
        for (int i = 0; i < 8; i++) {
            if (node->children[i]) fn_801FA71C(self, node->children[i]);
        }
    }
}

int GetMaterial__11CStaticMeshCFi(StaticMesh* self, int index) {
    StaticMeshResource* resource = self->resource;
    return index < 0 ? -1 : resource->materials.At(index).id;
}

int GetMaterialCount__11CStaticMeshCFv(Argument0_fn_801FA79C* argument0) {
    return reinterpret_cast<Argument0_fn_801FA79C_92*>(argument0->field92)->field16.DoArgument0_fn_801FA79C_92In160();
}

int fn_801FA7B8(Argument0_fn_801FA7B8* argument0, Argument0_fn_801F7B18* argument1) {
    __ct__15CStaticMeshBaseFP13CMeshResource(argument0, argument1);
    argument0->field88 = reinterpret_cast<int>(&__vt__11CStaticMesh);
    fn_801FA84C(argument0);
    return reinterpret_cast<int>(argument0);
}

void __dt__11CStaticMeshFv(Argument0_fn_801FA7FC* argument0, int argument1) {
    argument0->field88 = reinterpret_cast<int>(&__vt__11CStaticMesh);
    fn_801FA850();
    fn_801FA84C(argument0);
    __dt__5CMeshFv(argument0, argument1);
}

void fn_801FA84C(void* argument0) {
}

void fn_801FA850() {
}

void Render__11CStaticMeshFPC7matrix4f(StaticMesh* self, int argument1, float argument2) {
    if (self->resource && reinterpret_cast<RenderFlags*>(&lbl_8030AA38)->isMeshEnabled) {
        fn_801FEF00(reinterpret_cast<Enemy*>(_g_pMaterialManager), reinterpret_cast<Local8_fn_80200B18*>(self->field96), argument1, self->resource->field196);
        if (self->resource) {
            self->resource->mesh = self;
            self->resource->Slot3(argument1, argument2, self->field68);
        }
    }
}

void ShowSubspaces__11CStaticMeshFiPCi(Argument0_fn_801FA8F8* argument0, int argument1, int argument2) {
    fn_801FA940(reinterpret_cast<Argument0_fn_801FA940*>(argument0->field92), argument1, argument2);
}

void HideSubspaces__11CStaticMeshFiPCi(Argument0_fn_801FA91C* argument0, int argument1, int argument2) {
    fn_801FA970(reinterpret_cast<Argument0_fn_801FA970*>(argument0->field92), argument1, argument2);
}

void fn_801FA940(Argument0_fn_801FA940* argument0, int argument1, int argument2) {
    fn_801FA388(argument0, reinterpret_cast<MeshNode*>(argument0->field100), 1, argument1, reinterpret_cast<const int*>(argument2));
}

void fn_801FA970(Argument0_fn_801FA970* argument0, int argument1, int argument2) {
    fn_801FA388(argument0, reinterpret_cast<MeshNode*>(argument0->field100), 0, argument1, reinterpret_cast<const int*>(argument2));
}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_802889F0[] = "Blocking on an async load for CRC=%x.\n";
}
