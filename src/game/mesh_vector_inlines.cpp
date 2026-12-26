// Vexx (GJXP51) - separate copies of inline functions that were first used by the skeletal meshes (mesh.cpp), first part
// Range: 0x80245A34 - 0x80245BF4 (2 functions)

#include "game/shared_inlines.hpp"

extern "C" {
// 0x80245A34 (292 bytes)
void reserve__Q25x_std32vector_s_Q25x_std12allocator_s__FUi(ShortVector* self, unsigned int count) { self->reserveItems(count); }
}

extern "C" {
// 0x80245B58 (156 bytes)
void __dt__Q25x_std32vector_s_Q25x_std12allocator_s__Fv(Vector2* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}
