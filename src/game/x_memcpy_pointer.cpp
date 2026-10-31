#include "x_memory.hpp"
extern "C" void *x_memcpy_pointer(void *destination, const void *source, int count)
{
    return x_memcpy(destination, source, count);
}
