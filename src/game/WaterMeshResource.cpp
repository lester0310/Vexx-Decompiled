// Vexx (GJXP51) - Water surface: loading, tests and drawing
// INFERRED: the file name, from the class.
// Range: 0x801FB080 - 0x801FC040 (4032 bytes, 17 functions). Owns .rodata 0x80288B10-0x80288BA0.
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80288AA0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80288ACC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80288AE8[] = "Filename not saved in release builds.";
}

extern "C" {
void CreatePlatformWaterSurfaces__18CWaterMeshResourceFPCs(WaterResource* self) {
    float stepU = lbl_8028A100 / (self->width - 1);
    float stepV = lbl_8028A100 / (self->height - 1);
    x_printf__FPCce("watersize = %3.2f x %3.2f\n", stepU, stepV);
    self->current = self->vertices = new WaterVertex[289];
    int i = 0;
    const float step = 0.0625f;
    for (float v = 0.0f; v <= 1.0f; v += step) {
        for (float u = 0.0f; u <= 1.0f; u += step) {
            WaterVertex* vertex = &self->vertices[i++];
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

int CollideVertex__18CWaterMeshResourceCFRiRQ212Intersection8CContactRC7vector3RC7vector3f(WaterResource* self, unsigned int* index, WaterHit* hit, const Vector3& start, const Vector3& direction, float radius) {
    float stepX = lbl_8028A100 / (self->width - 1);
    float stepZ = lbl_8028A100 / (self->height - 1);
    float step = stepX <= stepZ ? stepX : stepZ;
    float reach = step * 0.707f;
    float square = radius * radius;
    int first, last;
    if (direction.z > 0.0f) {
        first = static_cast<int>((start.z + lbl_8028A104 - stepZ) * self->height);
        last = static_cast<int>((start.z + direction.z + lbl_8028A104 + stepZ) * self->height);
    } else {
        first = static_cast<int>((start.z + direction.z + lbl_8028A104 - stepZ) * self->height);
        last = static_cast<int>((start.z + lbl_8028A104 + stepZ) * self->height);
    }
    if (first < 0) first = 0;
    if (last > self->height - 1) last = self->height - 1;
    for (int row = first; row < last; row++) {
        for (unsigned int i = self->rows[row]; i < self->rows[row + 1]; i++) {
            Vector3 point(self->cells[i].x, 0.0f, self->cells[i].z);
            float time;
            if (LineDistance(point, start, direction, &time) <= square + reach) {
                hit->time = time;
                hit->SetPoint(start + direction * time);
                Vector3& normal = hit->normal;
                normal.x = 0.0f;
                normal.y = 1.0f;
                normal.z = 0.0f;
                *index = i;
                return 1;
            }
        }
    }
    return 0;
}

int SnapPointToSurface__18CWaterMeshResourceCFR7vector3(WaterResource* self, Vector3* point) {
    float stepX = lbl_8028A100 / (self->width - 1);
    float stepZ = lbl_8028A100 / (self->height - 1);
    int row = static_cast<int>((point->z + lbl_8028A104 - stepZ) * self->height);
    for (unsigned int i = self->rows[row]; i < self->rows[row + 1]; i++) {
        float x = point->x - self->cells[i].x;
        float z = point->z - self->cells[i].z;
        if (x >= 0.0f && x < stepX && z >= 0.0f && z < stepZ) {
            int column = static_cast<int>(x / stepX * 17.0f) & 15;
            int line = static_cast<int>(z / stepZ * 17.0f) & 15;
            point->y = s_SineTable__22CWaterMeshBaseResource[self->phases[line * 16 + column]] * self->scale;
            return 1;
        }
    }
    return 0;
}

void fn_801FB750(WaterRenderer* self) {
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

void Render__18CWaterMeshResourceFPC7matrix4fPCQ25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__(WaterResource* self, const WorldMatrix& world, const AnimTimers* timers, float alpha) {
    void* timer = 0;
    if (timers && timers->last > timers->first) timer = timers->first[0];
    const void* renderer = self->Renderer();
    for (unsigned int i = 0; i < self->renderCount; i++) {
        int index = DeferredAllocMatrices__16CMaterialManagerFi(MATERIALS, 1);
        WorldMatrix& matrix = MATERIALS->matrices[index];
        matrix = world;
        matrix.Translate(self->cells[i]);
        DeferredBegin__16CMaterialManagerFPC19CDeferredRenderBasei(MATERIALS, renderer, self->material);
        MATERIALS->SetDeferredLight(&self->mesh->field96, 0, 0, 0);
        MATERIALS->client->alpha = alpha;
        MATERIALS->client->timer = timer;
        MATERIALS->SetDeferredState(4, 0, 1, 0);
        MATERIALS->client->matrix = index;
        MATERIALS->client->matrixCount = 1;
        MATERIALS->client->unknown20 = 0;
        void* mesh = self->mesh;
        MATERIALS->client->mesh = mesh;
        DeferredEnd__16CMaterialManagerFv(MATERIALS);
    }
}

int __ct__10CWaterMeshFv(void* memory) {
    WaterMesh* self = static_cast<WaterMesh*>(memory);
    __ct__14CWaterMeshBaseFv(self);
    self->table = &__vt__10CWaterMesh;
    self->resource = __ct__18CWaterMeshResourceFP10CWaterMesh(static_cast<WaterResource*>(operator new(336)), self);
    self->resource->references++;
    return reinterpret_cast<int>(self);
}

void __dt__10CWaterMeshFv(Argument0_fn_801FBD8C* argument0, int argument1) {
    argument0->field88 = reinterpret_cast<int>(&__vt__10CWaterMesh);
    __dt__14CWaterMeshBaseFv(argument0, argument1);
}

void Load__10CWaterMeshFP3IffSc(WaterMesh* self, int argument1, int argument2) {
    self->resource = __ct__18CWaterMeshResourceFP3IffP10CWaterMeshSc(static_cast<WaterResource*>(operator new(336)), argument1, self, argument2);
    self->resource->references++;
}

WaterResource* __ct__18CWaterMeshResourceFP3IffP10CWaterMeshSc(WaterResource* self, int argument1, void* mesh, int argument3) {
    __ct__22CWaterMeshBaseResourceFP3IffP14CWaterMeshBase(self, argument1, mesh, argument3);
    *reinterpret_cast<void**>(reinterpret_cast<char*>(self) + 312) = &__vt__18CWaterMeshResource;
    self->flags = 0x100001;
    self->current = self->vertices;
    Load__18CWaterMeshResourceFP3IffSc(self, argument1, argument3);
    return self;
}

WaterResource* __ct__18CWaterMeshResourceFP10CWaterMesh(WaterResource* self, void* mesh) {
    __ct__22CWaterMeshBaseResourceFP14CWaterMeshBase(self, mesh);
    *reinterpret_cast<void**>(reinterpret_cast<char*>(self) + 312) = &__vt__18CWaterMeshResource;
    self->flags = 0x100001;
    self->current = self->vertices;
    return self;
}

void __dt__18CWaterMeshResourceFv(WaterResource* self, int flags) {
    *reinterpret_cast<void**>(reinterpret_cast<char*>(self) + 312) = &__vt__18CWaterMeshResource;
    if (self->vertices) __builtin_vec_delete(self->vertices);
    self->vertices = 0;
    __dt__22CWaterMeshBaseResourceFv(self, flags);
}

void Destroy__18CWaterMeshResourceFv(int argument0) {
    Destroy__22CWaterMeshBaseResourceFv(argument0);
}

void Load__18CWaterMeshResourceFP3IffSc(WaterResource*, int, int) {
}

void UpdatePlatformWaterSurfaces__18CWaterMeshResourceFPC7vector4(WaterResource* self, const FloatVector* source) {
    for (int i = 0; i < 289; i++) {
        self->vertices[i].height = source->w * self->scale;
        self->vertices[i].x = source->x;
        self->vertices[i].y = source->y;
        self->vertices[i].z = source->z;
        source++;
    }
}

void PerturbSurface__18CWaterMeshResourceFRC7vector3f() {
}

int GetDeferredRender__18CWaterMeshResourceFv(int argument0) {
    return argument0 + 320;
}

// Name INFERRED (not recovered): describes what the code does.
void Render__10CWaterMeshFPC7matrix4f(WaterMesh* self, int argument1, float argument2) {
    fn_801FEF00(reinterpret_cast<Enemy*>(_g_pMaterialManager), reinterpret_cast<Local8_fn_80200B18*>(self->field96), argument1, 0x100001);
    self->resource->mesh = self;
    self->resource->Slot5(argument1, argument2, self->field68);
}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_80288B74[] = "Blocking on an async load for CRC=%x.\n";
}
