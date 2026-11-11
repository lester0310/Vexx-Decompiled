#include "x_string_lifecycle.hpp"

extern "C" {
const unsigned int& maximum_unsigned__FRCUiRCUi(const unsigned int& a, const unsigned int& b);
void reserve__Q25x_std6stringFUi(void* object, unsigned int capacity);

void x_resize__Q25x_std6stringFUi(void* object, unsigned int capacity)
{
    const unsigned int zero = 0;
    capacity = maximum_unsigned__FRCUiRCUi(capacity, zero);
    reserve__Q25x_std6stringFUi(object, capacity);
    (*static_cast<char**>(object))[capacity] = 0;
    *reinterpret_cast<unsigned int*>(*static_cast<char**>(object) - 8) = capacity;
}
}
