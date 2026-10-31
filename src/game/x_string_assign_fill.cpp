#include "x_string_lifecycle.hpp"

extern "C" void *assign__Q25x_std6stringFUic(void *object,
                                                unsigned int count,
                                                char value)
{
    if (!count) {
        resize__Q25x_std6stringFUic(object, 0, 0);
    } else {
        char *data = *static_cast<char **>(object);
        unsigned int capacity = *reinterpret_cast<unsigned int *>(data - 4);
        if (!capacity || capacity < count) {
            unsigned int new_capacity = count + 10;
            Delete__Q25x_std6stringFv(object);
            register StringBufferHeader *base __asm__("r3");
            unsigned int request = count + 19;
            if (!lbl_8029CB70)
                base = static_cast<StringBufferHeader *>(__nwa__FUiPCci(request));
            else
                base = static_cast<StringBufferHeader *>(lbl_8029CB70(request));
            base->capacity = new_capacity;
            base->characters[0] = (base->length = 0);
            *static_cast<char **>(object) = base->characters;
        }
        data = *static_cast<char **>(object);
        *reinterpret_cast<unsigned int *>(data - 8) = 0;
        x_memset(*static_cast<char **>(object), value, static_cast<int>(count));
        data = *static_cast<char **>(object);
        data[count] = 0;
        register char *length_data __asm__("r11") =
            *static_cast<char **>(object);
        *reinterpret_cast<unsigned int *>(length_data - 8) = count;
    }
    return object;
}
