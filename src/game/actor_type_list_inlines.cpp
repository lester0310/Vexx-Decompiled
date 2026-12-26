// Vexx (GJXP51) - separate copies of inline functions that were first used by the list of actor types (actor_type_list.cpp)
// Range: 0x80241EE4 - 0x8024227C (7 functions)

#include "game/shared_inlines.hpp"

extern "C" {
// 0x80241EE4 (156 bytes)
void __dt__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__Fv(PointerVector* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80241F80 (292 bytes)
void reserve__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__FUi(PointerVector* self, unsigned int count) { self->reserveItems(count); }
}

extern "C" {
// 0x802420A4 (112 bytes)
void push_back__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__FRCP14CActorTypeInfo(PointerVector* self, void* const& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__FUi(self, self->size() + 1);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) Pointer(value);
    ++self->last;
}
}

extern "C" {
// 0x80242114 (40 bytes)
PointerVector* __ct__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__FRCQ25x_std28allocator_P14CActorTypeInfo_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x8024213C (16 bytes)
void pop_back__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__Fv(PointerVector* self) { self->popItem(); }
}

extern "C" {
// 0x8024214C (148 bytes)
Item4* erase__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__FPP14CActorTypeInfo(Vector4* self, Item4* position) {
    self->eraseItems(static_cast<unsigned int>(position - self->first), 1);
    return position;
}
}

extern "C" {
// 0x802421E0 (156 bytes)
extern const char __vt__6CDeity[];
void __dt__4CFogFv(void* self, int flags);
// An actor type with three texts and a list at its end. INFERRED
struct TextActor {
    char base[608];
    const char* table;  // 608
    char unknown612[32];
    String text644;
    String text648;
    char unknown652[8];
    String text660;
    char list664[4];
};
// Name INFERRED (not recovered): describes what the code does.
void __dt__6CDeityFv(TextActor* self, int flags) {
    self->table = __vt__6CDeity;
    __dt__4CFogFv(self->list664, 2);
    self->text660.~String();
    self->text648.~String();
    self->text644.~String();
    __dt__6CActorFv(self, flags);
}
}
