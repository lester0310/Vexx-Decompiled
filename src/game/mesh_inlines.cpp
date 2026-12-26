// Vexx (GJXP51) - separate copies of inline functions that were first used by the skeletal meshes (mesh.cpp, anim_geometry.cpp), second part
// Range: 0x80245CBC - 0x80246270 (12 functions)

#include "game/shared_inlines.hpp"

extern "C" {
// 0x80245CBC (112 bytes)
void reserve__Q25x_std32vector_s_Q25x_std12allocator_s__FUi(ShortVector* self, unsigned int count);
void push_back__Q25x_std32vector_s_Q25x_std12allocator_s__FRCs(ShortVector* self, const unsigned short& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std32vector_s_Q25x_std12allocator_s__FUi(self, self->size() + 1);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) unsigned short(value);
    ++self->last;
}
}

extern "C" {
// 0x80245D2C (40 bytes)
PointerVector* __ct__Q25x_std32vector_s_Q25x_std12allocator_s__FRCQ25x_std12allocator_s_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x80245D54 (260 bytes)
void DelReference__38TResourceManager_18CGeometryResources_FUi(void* data, unsigned int index);
void SetResourceCallback__38TResourceManager_18CGeometryResources_F37TResourceHandle_18CGeometryResources_PFPv_vPv(ModeTable* self, const ModeHandle* handle, void (*function)(void*), void* argument) {
    const ModeTable::Entry& entry = self->at(handle->index);
    if (entry.isNone() && !entry.isEmpty()) {
        ModeTable::Waiting call;
        call.index = handle->index;
        call.function = function;
        call.argument = argument;
        reinterpret_cast<x_std::inline_list<ModeTable::Waiting>*>(&self->waiting)->push_back(call);
    } else
        function(argument);
    DelReference__38TResourceManager_18CGeometryResources_FUi(handle->data, handle->index);
}
}

extern "C" {
// 0x80245E58 (100 bytes)
int IsLoaded__38TResourceManager_18CGeometryResources_CFUi(const ModeTable* self, unsigned int index) {
    unsigned int unused = index;
    ignore_arena_count__FRCUi(unused);
    UNREF__FRCUi(self);
    return !self->at(index).isNone();
}
}

extern "C" {
// 0x80245EBC (260 bytes)
void DelReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(void* data, unsigned int index);
void SetResourceCallback__42TResourceManager_Q24Anim15CSkeletonStream_F41TResourceHandle_Q24Anim15CSkeletonStream_PFPv_vPv(ModeTable* self, const ModeHandle* handle, void (*function)(void*), void* argument) {
    const ModeTable::Entry& entry = self->at(handle->index);
    if (entry.isNone() && !entry.isEmpty()) {
        ModeTable::Waiting call;
        call.index = handle->index;
        call.function = function;
        call.argument = argument;
        reinterpret_cast<x_std::inline_list<ModeTable::Waiting>*>(&self->waiting)->push_back(call);
    } else
        function(argument);
    DelReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(handle->data, handle->index);
}
}

extern "C" {
// 0x80245FC0 (260 bytes)
void DelReference__40TResourceManager_Q25Morph12CMorphStream_FUi(void* data, unsigned int index);
void SetResourceCallback__40TResourceManager_Q25Morph12CMorphStream_F39TResourceHandle_Q25Morph12CMorphStream_PFPv_vPv(ModeTable* self, const ModeHandle* handle, void (*function)(void*), void* argument) {
    const ModeTable::Entry& entry = self->at(handle->index);
    if (entry.isNone() && !entry.isEmpty()) {
        ModeTable::Waiting call;
        call.index = handle->index;
        call.function = function;
        call.argument = argument;
        reinterpret_cast<x_std::inline_list<ModeTable::Waiting>*>(&self->waiting)->push_back(call);
    } else
        function(argument);
    DelReference__40TResourceManager_Q25Morph12CMorphStream_FUi(handle->data, handle->index);
}
}

extern "C" {
// 0x802460C4 (156 bytes)
void __dt__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__Fv(PointerVector* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80246160 (100 bytes)
int IsLoaded__42TResourceManager_Q24Anim15CSkeletonStream_CFUi(const ModeTable* self, unsigned int index) {
    unsigned int unused = index;
    ignore_arena_count__FRCUi(unused);
    UNREF__FRCUi(self);
    return !self->at(index).isNone();
}
}

extern "C" {
// 0x802461C4 (60 bytes)
int ResourceSystem_FindFilename__FPCcRCQ25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__(const char*, const void*);
int FindResource__40TResourceManager_Q25Morph12CMorphStream_CFPCc(const void* self, const char* name) {
    if (ResourceSystem_FindFilename__FPCcRCQ25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__(name, self) != -1)
        return 1;
    return 0;
}
}

extern "C" {
// 0x80246200 (40 bytes)
PointerVector* __ct__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FRCQ25x_std24allocator_P10CAnimTimer_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x80246228 (56 bytes)
void erase__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUiUi(VecPtr*, unsigned int, unsigned int);
void clear__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___Fv(AllocatorVecPtr* self) {
    erase__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUiUi(reinterpret_cast<VecPtr*>(self), 0, static_cast<unsigned int>(((char*)self->last - (char*)self->first) >> 3));
}
}

extern "C" {
// 0x80246260 (16 bytes)
void pop_back__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__Fv(PointerVector* self) { self->popItem(); }
}
