// Vexx (GJXP51) - separate copies of inline functions that were first used by the text messages (text_message.cpp)
// Range: 0x802451C4 - 0x80245328 (3 functions)

#include "game/shared_inlines.hpp"

extern "C" {
// 0x802451C4 (156 bytes)
void __dt__Q25x_std48vector_P7CWidget_Q25x_std20allocator_P7CWidget__Fv(PointerVector* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80245260 (52 bytes)
// Name from the official library, identified by use; not in the PS2 symbols.
int* find_PP7CWidget_P7CWidget___5x_stdFPP7CWidgetPP7CWidgetRCP7CWidget(int* first, int* last, const int& value) {
    for (; first != last; ++first) {
        if (*first == value)
            break;
    }
    return first;
}
}

extern "C" {
// 0x80245294 (148 bytes)
Item4* erase__Q25x_std48vector_P7CWidget_Q25x_std20allocator_P7CWidget__FPP7CWidget(Vector4* self, Item4* position) {
    self->eraseItems(static_cast<unsigned int>(position - self->first), 1);
    return position;
}
}
