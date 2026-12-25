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
extern char lbl_802AF5B8[];
extern void* _g_pMaterialManager;
void fn_80246200(MeshObjectList*, const x_std::allocator*);
void fn_801277A4(void*);
void fn_80246260(MeshObjectList*);
void fn_802460C4(MeshObjectList*, int);
void fn_80127714(void*, int);
void __builtin_delete(void*);
int AllTexturesLoaded__16CMaterialManagerFP13CMaterialList(void*, CMeshResource*);

}

CMeshResource* CMeshResource::__ct() {
    CMeshResource* self = this;
    self->table = lbl_802AF5B8;
    safe_material_list_ctor(&self->materials);
    self->ready = 0;
    self->callback = 0;
    x_std::allocator allocator;
    fn_80246200(&self->objects, &allocator);
    return self;
}

extern "C" {
void fn_800FBBE4(CMeshResource* self, int flags) {
    self->table = lbl_802AF5B8;
    fn_801277A4(self);
    while (self->objects.end() > self->objects.begin()) {
        delete self->objects.back();
        fn_80246260(&self->objects);
    }
    fn_802460C4(&self->objects, 2);
    fn_80127714(self, 2);
    if (flags & 1) __builtin_delete(self);
}

void fn_800FBCA4(CMeshResource* self) {
    if (AllTexturesLoaded__16CMaterialManagerFP13CMaterialList(_g_pMaterialManager, self)) {
        self->ready = 1;
        if (self->callback) {
            self->callback(self->arg1, self->arg2, self->arg3);
            self->callback = 0;
        }
    }
}

void fn_800FBD14(CMeshResource* self, ReadyCallback callback, unsigned a, unsigned b, unsigned c) {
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
