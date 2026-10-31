#include "x_string_lifecycle.hpp"

extern "C" void reserve__Q25x_std6stringFUi(void *object, unsigned int requested)
{
    if (!requested) {
        char *data = *static_cast<char **>(object);
        unsigned int length = *reinterpret_cast<unsigned int *>(data - 8);
        char *base = data - 8;
        if (!length && data != m_EmptyData__Q25x_std6string) {
            if (!_deallocator_function) {
                if (base) __builtin_vec_delete(base);
            } else {
                _deallocator_function(base);
            }
            *static_cast<char **>(object) = m_EmptyData__Q25x_std6string;
        }
        return;
    }

    char *data = *static_cast<char **>(object);
    if (!data) {
        StringBufferHeader *header = reinterpret_cast<StringBufferHeader *>(data - 8);
        unsigned int capacity = header->capacity;
        if (!capacity || capacity < requested) {
            unsigned int new_capacity = requested + 10;
            Delete__Q25x_std6stringFv(object);
            register StringBufferHeader *base __asm__("r3");
            unsigned int request = requested + 19;
            if (!lbl_8029CB70)
                base = static_cast<StringBufferHeader *>(__nwa__FUiPCci(request));
            else
                base = static_cast<StringBufferHeader *>(lbl_8029CB70(request));
            base->capacity = new_capacity;
            base->characters[0] = (base->length = 0);
            *static_cast<char **>(object) = base->characters;
        }
        *reinterpret_cast<unsigned int *>(*static_cast<char **>(object) - 8) = 0;
        return;
    }

    unsigned int capacity = *reinterpret_cast<unsigned int *>(data - 4);
    if (capacity >= requested) return;

    unsigned int new_capacity = requested + 10;
    __asm__ ("" : "+r"(new_capacity));
    unsigned int request = new_capacity + 9;
    unsigned int length = *reinterpret_cast<unsigned int *>(data - 8);
    StringBufferHeader *base;
    if (!lbl_8029CB70)
        base = static_cast<StringBufferHeader *>(__nwa__FUiPCci(request));
    else
        base = static_cast<StringBufferHeader *>(lbl_8029CB70(request));

    base->capacity = new_capacity;
    asm ("" : : "m"(base->capacity));
    register int zero __asm__("r0") = 0;
    char *new_data = base->characters;
    new_data[0] = zero;
    asm ("" : : "m"(new_data[0]));
    base->length = zero;
    asm ("");
    x_memcpy_pointer(new_data, data, static_cast<int>(length + 1));
    char *empty = m_EmptyData__Q25x_std6string;
    *static_cast<char **>(object) = new_data;
    base->length = length;
    register char *old_data __asm__("r4") = data;
    if (old_data != empty) {
        char *old_base = old_data - 8;
        if (!_deallocator_function) {
            if (old_base) __builtin_vec_delete(old_base);
        } else {
            _deallocator_function(old_base);
        }
    }
}
