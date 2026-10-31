#include "x_string_lifecycle.hpp"

extern "C" void resize__Q25x_std6stringFUic(void *object,
    unsigned int new_length, char value)
{
    register unsigned int old_length __asm__("r30") =
        *reinterpret_cast<unsigned int *>(*static_cast<char **>(object) - 8);
    if (old_length < new_length) {
        reserve__Q25x_std6stringFUi(object, new_length);
        unsigned int count = new_length - old_length;
        __asm__ ("" : "+r"(count));
        x_memset(*static_cast<char **>(object) + old_length, value, count);
        (*static_cast<char **>(object))[new_length] = 0;
        *reinterpret_cast<unsigned int *>(*static_cast<char **>(object) - 8) = new_length;
    } else if (old_length > new_length) {
        (*static_cast<char **>(object))[new_length] = 0;
        *reinterpret_cast<unsigned int *>(*static_cast<char **>(object) - 8) = new_length;
    }
}
