#include "x_string_lifecycle.hpp"

// 0x80015FB4: x_std::string::x_resize(unsigned int)
extern "C" void x_resize__Q25x_std6stringFUi(void* object, unsigned int capacity)
{
    reserve__Q25x_std6stringFUi(object, capacity);
    char* data = *static_cast<char**>(object);
    data[capacity] = 0;
    *reinterpret_cast<unsigned int*>(data - 8) = capacity;
}
