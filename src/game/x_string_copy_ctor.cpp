#include "x_string_lifecycle.hpp"

extern "C" void *__ct__Q25x_std6stringFRCQ25x_std6string(
    void *object, const void *source)
{
    const char *source_data = *static_cast<char *const *>(source);
    unsigned int length = *reinterpret_cast<const unsigned int *>(source_data - 8);
    if (length) {
        unsigned int capacity = length + 10;
        unsigned int request = capacity + 9;
        register StringBufferHeader *base __asm__("r3");
        if (!lbl_8029CB70)
            base = static_cast<StringBufferHeader *>(__nwa__FUiPCci(request));
        else
            base = static_cast<StringBufferHeader *>(lbl_8029CB70(request));
        base->capacity = capacity;
        register unsigned int zero __asm__("r9") = 0;
        base->length = zero;
        base->characters[0] = zero;
        *static_cast<char **>(object) = base->characters;
        // Reload the source field after allocation, as the original does.
        x_memcpy_pointer(base->characters, *static_cast<char *const *>(source), length + 1);
        *reinterpret_cast<unsigned int *>(*static_cast<char **>(object) - 8) = length;
    } else {
        *static_cast<char **>(object) = m_EmptyData__Q25x_std6string;
    }
    return object;
}
