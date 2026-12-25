// Vexx (GJXP51) - separate copies of inline functions that were first used by the widgets (widget.cpp)
// Range: 0x80245328 - 0x802455A8 (7 functions)

#include "game/shared_inlines.hpp"

extern "C" {
// 0x80245328 (156 bytes)
void fn_80245328(PointerVector* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x802453C4 (292 bytes)
void fn_802453C4(PointerVector* self, unsigned int count) { self->reserveItems(count); }
}

extern "C" {
// 0x802454E8 (12 bytes)
int fn_802454E8(const Vector8* self) {
    return self->first->b;
}
}

extern "C" {
// 0x802454F4 (12 bytes)
struct FloatPair { float a; float b; };
void fn_802454F4(FloatPair* self, float a, float b) {
    self->a = a;
    self->b = b;
}
}

extern "C" {
// 0x80245500 (40 bytes)
PointerVector* fn_80245500(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x80245528 (112 bytes)
void fn_80245528(PointerVector* self, void* const& value) {
    if (self->capacity <= self->last)
        fn_802453C4(self, self->size() + 1);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) Pointer(value);
    ++self->last;
}
}

extern "C" {
// 0x80245598 (16 bytes)
void fn_80245598(PointerVector* self) { self->popItem(); }
}
