#include "x_string_lifecycle.hpp"

extern "C" {
    void clear__Q25x_std6stringFv(void*);
    void fn_802214BC(void*);
    void fn_802214D4(void*);
}

// 0x80014AE8: string append/format helper
void fn_80014AE8(void* object, const char* str, unsigned int len)
{
    reserve__Q25x_std6stringFUi(object, len);
    char* data = *static_cast<char**>(object);
    x_memcpy_pointer(data, str, len);
}

// 0x80014CB0: x_std::string::operator=(const x_std::string&)
void* __as__Q25x_std6stringFRCQ25x_std6string(void* object, const void* source)
{
    if (object != source) {
        const char* src_data = *static_cast<char* const*>(source);
        unsigned int len = *reinterpret_cast<const unsigned int*>(src_data - 8);
        if (len) {
            reserve__Q25x_std6stringFUi(object, len);
            char* dst_data = *static_cast<char**>(object);
            x_memcpy_pointer(dst_data, src_data, len + 1);
            *reinterpret_cast<unsigned int*>(dst_data - 8) = len;
        } else {
            clear__Q25x_std6stringFv(object);
        }
    }
    return object;
}

// 0x80014D84: x_std::string::operator=(const char*)
void* __as__Q25x_std6stringFPCc(void* object, const char* s)
{
    if (!s) {
        Delete__Q25x_std6stringFv(object);
    } else {
        unsigned int len = (unsigned int)x_strlen(s);
        if (len) {
            reserve__Q25x_std6stringFUi(object, len);
            char* dst_data = *static_cast<char**>(object);
            x_memcpy_pointer(dst_data, s, len + 1);
            *reinterpret_cast<unsigned int*>(dst_data - 8) = len;
        } else {
            clear__Q25x_std6stringFv(object);
        }
    }
    return object;
}
