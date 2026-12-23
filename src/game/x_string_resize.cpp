#include "x_std_string.hpp"

extern "C" void* x_memset__FPvii(void* destination, int value, int count);

// Cuts the text to `count` characters, or fills it up to `count` with `value`.
void x_std::string::resize(uint count, char value)
{
    uint length = Head().length;
    if (length < count) {
        uint extra = count - length;
        reserve(count);
        x_memset__FPvii(data + length, value, extra);
        data[count] = 0;
        Head().length = count;
    } else if (length > count) {
        data[count] = 0;
        Head().length = count;
    }
}
