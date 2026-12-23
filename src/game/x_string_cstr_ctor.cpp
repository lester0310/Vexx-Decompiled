#include "x_std_string.hpp"

x_std::string::string(const char* text)
{
    uint length = text ? x_strlen(text) : 0;
    data = m_EmptyData;
    if (length) {
        data = New(length);
        x_memcpy_pointer(data, text, length + 1);
        Head().length = length;
    }
}
