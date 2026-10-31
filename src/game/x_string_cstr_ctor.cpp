#include "x_string_lifecycle.hpp"

extern "C" void *__ct__Q25x_std6stringFPCc(void *object, const char *source)
{
    unsigned int length;
    if (source)
        length = static_cast<unsigned int>(x_strlen(source));
    else
        length = 0;
    *static_cast<char **>(object) = m_EmptyData__Q25x_std6string;
    if (length) {
    unsigned int capacity = length + 10;
    unsigned int request = capacity + 9;
        register StringBufferHeader *base __asm__("r3");
        if (!lbl_8029CB70)
            base = static_cast<StringBufferHeader *>(__nwa__FUiPCci(request));
        else
            base = static_cast<StringBufferHeader *>(lbl_8029CB70(request));
    base->capacity = capacity;
    unsigned int zero = 0;
        base->length = zero;
        base->characters[0] = zero;
    *static_cast<char **>(object) = base->characters;
    x_memcpy_pointer(base->characters, source, length + 1);
    *reinterpret_cast<unsigned int *>(*static_cast<char **>(object) - 8) = length;
    }
    return object;
}
