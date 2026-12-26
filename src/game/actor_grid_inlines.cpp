// Vexx (GJXP51) - separate copies of inline functions that were first used by the actor grids (actor_grid_setup.cpp)
// Range: 0x8023F57C - 0x8023F9D4 (12 functions)

#include "game/shared_inlines.hpp"

extern "C" {
// 0x8023F57C (156 bytes)
void __dt__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__Fv(PointerVector* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8023F618 (292 bytes)
void reserve__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__FUi(PointerVector* self, unsigned int count) { self->reserveItems(count); }
}

extern "C" {
// 0x8023F73C (16 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void* CellIndex__10CActorGridCFii(StrideIndex* self, char* base, int index) { return reinterpret_cast<void*>(index * self->stride + reinterpret_cast<unsigned int>(base)); }
}

extern "C" {
// 0x8023F74C (112 bytes)
void push_back__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__FRCP10CActorGrid(PointerVector* self, void* const& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__FUi(self, self->size() + 1);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) Pointer(value);
    ++self->last;
}
}

// 0x8023F7BC (92 bytes)
template <> void CSimpleInlineFrontList<CActor, CActorsInSameOctreeNodeLinks>::erase(CActor*& head, CActor* item) { eraseItem(head, item); }

// 0x8023F818 (68 bytes)
template <> void CSimpleInlineFrontList<CActor, CActorsInSameOctreeNodeLinks>::push_front(CActor*& head, CActor* item) { pushItem(head, item); }

// 0x8023F85C (92 bytes)
template <> void CSimpleInlineFrontList<CActor, CActorsInSameZoneLinks>::erase(CActor*& head, CActor* item) { eraseItem(head, item); }

// 0x8023F8B8 (68 bytes)
template <> void CSimpleInlineFrontList<CActor, CActorsInSameZoneLinks>::push_front(CActor*& head, CActor* item) { pushItem(head, item); }

// 0x8023F8FC (92 bytes)
template <> void CSimpleInlineFrontList<CActor, CActorsInSameRenderGridLinks>::erase(CActor*& head, CActor* item) { eraseItem(head, item); }

// 0x8023F958 (68 bytes)
template <> void CSimpleInlineFrontList<CActor, CActorsInSameRenderGridLinks>::push_front(CActor*& head, CActor* item) { pushItem(head, item); }

extern "C" {
// 0x8023F99C (40 bytes)
PointerVector* __ct__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__FRCQ25x_std24allocator_P10CActorGrid_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x8023F9C4 (16 bytes)
void pop_back__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__Fv(PointerVector* self) { self->popItem(); }
}
