#include "game/x_vector.hpp"
// CMeshResource lifetime and texture readiness callbacks
typedef void (*ReadyCallback)(unsigned, unsigned, unsigned);
struct MeshObject {
    int unknown;
    virtual ~MeshObject();
};
typedef x_std::vector<MeshObject*> MeshObjectList;
struct CMaterialList {
    char storage[36];
};
struct CMeshResource {
    CMaterialList materials;
    CMeshResource* __ct();
    int ready;
    ReadyCallback callback;
    unsigned arg1, arg2, arg3;
    MeshObjectList objects;
    int unknown;
    void* table;
};

extern "C" {
void safe_material_list_ctor(CMaterialList*);
extern char __vt__13CMeshResource[];
extern void* _g_pMaterialManager;
void __ct__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FRCQ25x_std24allocator_P10CAnimTimer_(MeshObjectList*, const x_std::allocator*);
void DeleteAllMaterials__13CMaterialListFv(void*);
void pop_back__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__Fv(MeshObjectList*);
void __dt__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__Fv(MeshObjectList*, int);
void __dt__13CMaterialListFv(void*, int);
void __builtin_delete(void*);
int AllTexturesLoaded__16CMaterialManagerFP13CMaterialList(void*, CMeshResource*);

}

CMeshResource* CMeshResource::__ct() {
    CMeshResource* self = this;
    self->table = __vt__13CMeshResource;
    safe_material_list_ctor(&self->materials);
    self->ready = 0;
    self->callback = 0;
    x_std::allocator allocator;
    __ct__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FRCQ25x_std24allocator_P10CAnimTimer_(&self->objects, &allocator);
    return self;
}

extern "C" {
void __dt__13CMeshResourceFv(CMeshResource* self, int flags) {
    self->table = __vt__13CMeshResource;
    DeleteAllMaterials__13CMaterialListFv(self);
    while (self->objects.end() > self->objects.begin()) {
        delete self->objects.back();
        pop_back__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__Fv(&self->objects);
    }
    __dt__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__Fv(&self->objects, 2);
    __dt__13CMaterialListFv(self, 2);
    if (flags & 1) __builtin_delete(self);
}

void LoadedATexture__13CMeshResourceFv(CMeshResource* self) {
    if (AllTexturesLoaded__16CMaterialManagerFP13CMaterialList(_g_pMaterialManager, self)) {
        self->ready = 1;
        if (self->callback) {
            self->callback(self->arg1, self->arg2, self->arg3);
            self->callback = 0;
        }
    }
}

void SetReadyCallback__13CMeshResourceFPFUiUiUi_vUiUiUi(CMeshResource* self, ReadyCallback callback, unsigned a, unsigned b, unsigned c) {
    if (AllTexturesLoaded__16CMaterialManagerFP13CMaterialList(_g_pMaterialManager, self)) self->ready = 1;
    if (self->ready != 1) {
        self->callback = callback;
        self->arg1 = a;
        self->arg2 = b;
        self->arg3 = c;
    } else {
        callback(a, b, c);
    }
}
}
