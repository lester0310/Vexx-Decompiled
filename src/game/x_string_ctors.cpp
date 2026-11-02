#include "x_string_lifecycle.hpp"

extern "C" {
    void clear__Q25x_std6stringFv(void*);
}

// 0x80015058: string(const string&, size_type pos, size_type n)
void* fn_80015058(void* object, const void* source, unsigned int pos, unsigned int n)
{
    const char* src_data = *static_cast<char* const*>(source);
    unsigned int src_len = *reinterpret_cast<const unsigned int*>(src_data - 8);

    if (pos >= src_len) {
        *static_cast<char**>(object) = m_EmptyData__Q25x_std6string;
        return object;
    }

    if (pos + n > src_len) {
        n = src_len - pos;
    }

    reserve__Q25x_std6stringFUi(object, n);
    char* dst_data = *static_cast<char**>(object);
    x_memcpy_pointer(dst_data, src_data + pos, n);
    dst_data[n] = 0;
    *reinterpret_cast<unsigned int*>(dst_data - 8) = n;
    return object;
}

// 0x80015294: string(const char* s, size_type n)
void* fn_80015294(void* object, const char* s, unsigned int n)
{
    if (!s || n == 0) {
        *static_cast<char**>(object) = m_EmptyData__Q25x_std6string;
    } else {
        reserve__Q25x_std6stringFUi(object, n);
        char* dst_data = *static_cast<char**>(object);
        x_memcpy_pointer(dst_data, s, n);
        dst_data[n] = 0;
        *reinterpret_cast<unsigned int*>(dst_data - 8) = n;
    }
    return object;
}

// 0x80015358: string(size_type n, char c)
void* fn_80015358(void* object, unsigned int n, char c)
{
    if (n == 0) {
        *static_cast<char**>(object) = m_EmptyData__Q25x_std6string;
    } else {
        reserve__Q25x_std6stringFUi(object, n);
        char* dst_data = *static_cast<char**>(object);
        for (unsigned int i = 0; i < n; i++) dst_data[i] = c;
        dst_data[n] = 0;
        *reinterpret_cast<unsigned int*>(dst_data - 8) = n;
    }
    return object;
}

// 0x8001542C: assign substring
void* fn_8001542C(void* object, const void* source, unsigned int pos, unsigned int n)
{
    return fn_80015058(object, source, pos, n);
}

// 0x80015648: assign buffer
void* fn_80015648(void* object, const char* s, unsigned int n)
{
    return fn_80015294(object, s, n);
}

// 0x80015884: assign char fill
void* fn_80015884(void* object, unsigned int n, char c)
{
    return fn_80015358(object, n, c);
}

// 0x80015938: operator+(const string&, const char*)
void* fn_80015938(void* result, const void* lhs, const char* rhs)
{
    __ct__Q25x_std6stringFRCQ25x_std6string(result, lhs);
    if (rhs) {
        unsigned int rlen = (unsigned int)x_strlen(rhs);
        const char* ldata = *(char* const*)result;
        unsigned int llen = *reinterpret_cast<const unsigned int*>(ldata - 8);
        reserve__Q25x_std6stringFUi(result, llen + rlen);
        char* dst = *static_cast<char**>(result);
        x_memcpy_pointer(dst + llen, rhs, rlen + 1);
        *reinterpret_cast<unsigned int*>(dst - 8) = llen + rlen;
    }
    return result;
}

// 0x80015A88: operator+(const char*, const string&)
void* __pl__5x_stdPCcRCQ25x_std6string(void* result, const char* lhs, const void* rhs)
{
    unsigned int llen = lhs ? (unsigned int)x_strlen(lhs) : 0;
    const char* rdata = *static_cast<char* const*>(rhs);
    unsigned int rlen = *reinterpret_cast<const unsigned int*>(rdata - 8);

    reserve__Q25x_std6stringFUi(result, llen + rlen);
    char* dst = *static_cast<char**>(result);
    if (llen) x_memcpy_pointer(dst, lhs, llen);
    if (rlen) x_memcpy_pointer(dst + llen, rdata, rlen);
    dst[llen + rlen] = 0;
    *reinterpret_cast<unsigned int*>(dst - 8) = llen + rlen;
    return result;
}
