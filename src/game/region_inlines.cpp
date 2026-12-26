// Vexx (GJXP51) - separate copies of inline functions that were first used by the regions (region.cpp)
// Range: 0x80244840 - 0x80244CB4 (9 functions)

#include "game/shared_inlines.hpp"

extern "C" {
// 0x80244840 (156 bytes)
void __dt__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__Fv(void* vector, int flags) {
    PointerVector* self = static_cast<PointerVector*>(vector);
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x802448DC (292 bytes)
void reserve__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__FUi(PointerVector* self, unsigned int count) { self->reserveItems(count); }
}

extern "C" {
// 0x80244A00 (108 bytes)
// Name INFERRED (not recovered): describes what the code does.
void __dt__13CSphereRegionFv(OwnerActor* self, int flags) {
    self->vptr = __vt__7CRegion;
    --m_TotalCount__7CRegion.value;
    __dt__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__Fv(&self->second, 2);
    __dt__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__Fv(&self->first, 2);
    __dt__6CActorFv(self, flags);
}
}

extern "C" {
// 0x80244A6C (108 bytes)
void __dt__10CBoxRegionFv(OwnerActor* self, int flags) {
    self->vptr = __vt__7CRegion;
    --m_TotalCount__7CRegion.value;
    __dt__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__Fv(&self->second, 2);
    __dt__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__Fv(&self->first, 2);
    __dt__6CActorFv(self, flags);
}
}

extern "C" {
// 0x80244AD8 (108 bytes)
// Name INFERRED (not recovered): describes what the code does.
void __dt__15CCylinderRegionFv(OwnerActor* self, int flags) {
    self->vptr = __vt__7CRegion;
    --m_TotalCount__7CRegion.value;
    __dt__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__Fv(&self->second, 2);
    __dt__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__Fv(&self->first, 2);
    __dt__6CActorFv(self, flags);
}
}

extern "C" {
// 0x80244B44 (108 bytes)
void __dt__14CComplexRegionFv(OwnerActor* self, int flags) {
    self->vptr = __vt__7CRegion;
    --m_TotalCount__7CRegion.value;
    __dt__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__Fv(&self->second, 2);
    __dt__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__Fv(&self->first, 2);
    __dt__6CActorFv(self, flags);
}
}

extern "C" {
// 0x80244BB0 (108 bytes)
void __dt__12CSplitRegionFv(OwnerActor* self, int flags) {
    self->vptr = __vt__7CRegion;
    --m_TotalCount__7CRegion.value;
    __dt__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__Fv(&self->second, 2);
    __dt__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__Fv(&self->first, 2);
    __dt__6CActorFv(self, flags);
}
}

extern "C" {
// 0x80244C1C (40 bytes)
PointerVector* __ct__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__FRCQ25x_std20allocator_P7CRegion_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x80244C44 (112 bytes)
void push_back__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__FRCP7CRegion(PointerVector* self, void* const& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__FUi(self, self->size() + 1);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) Pointer(value);
    ++self->last;
}
}
