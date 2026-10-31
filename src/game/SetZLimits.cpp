#include "raw_fields.hpp"
#ifndef TARGET_GC
#include <cstring>
#endif
extern "C" void *fn_800ABACC(void *object, unsigned int value)
{
#ifdef TARGET_GC
    static_cast<unsigned int *>(object)[6] = value;
#else
    std::memcpy(static_cast<char *>(object) + 0x18, &value, sizeof(value));
#endif
    return object;
}
