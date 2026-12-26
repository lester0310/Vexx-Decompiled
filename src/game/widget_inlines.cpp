// Vexx (GJXP51) - separate copies of inline functions that were first used by the widgets (widget.cpp)
// Range: 0x80245328 - 0x802455A8 (7 functions)

#include "game/shared_inlines.hpp"

extern "C" {
// 0x80245328 (156 bytes)
void __dt__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__Fv(PointerVector* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x802453C4 (292 bytes)
void reserve__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__FUi(PointerVector* self, unsigned int count) { self->reserveItems(count); }
}

extern "C" {
// 0x802454E8 (12 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int DefaultFont__6CFontsCFv(const Vector8* self) {
    return self->first->b;
}
}

extern "C" {
// 0x802454F4 (12 bytes)
struct FloatPair { float a; float b; };
// Name INFERRED (not recovered): describes what the code does.
void Set__7vector2Fff(FloatPair* self, float a, float b) {
    self->a = a;
    self->b = b;
}
}

extern "C" {
// 0x80245500 (40 bytes)
PointerVector* __ct__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__FRCQ25x_std31allocator_P17CTextSubstitution_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x80245528 (112 bytes)
void push_back__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__FRCP17CTextSubstitution(PointerVector* self, void* const& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__FUi(self, self->size() + 1);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) Pointer(value);
    ++self->last;
}
}

extern "C" {
// 0x80245598 (16 bytes)
void pop_back__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__Fv(PointerVector* self) { self->popItem(); }
}
