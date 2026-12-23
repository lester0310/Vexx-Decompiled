#include "x_std_string.hpp"

// Makes room for `count` characters. With 0, frees the buffer of an empty string.
void x_std::string::reserve(uint count)
{
    if (!count) {
        if (!Head().length && data != m_EmptyData) {
            Free(data);
            data = m_EmptyData;
        }
        return;
    }
    char* text = data;
    if (!text) {
        // The original reads the header of a null string here.
        if (!Head().capacity || Head().capacity < count) {
            Delete();
            data = New(count);
        }
        Head().length = 0;
        return;
    }
    if (Head().capacity >= count)
        return;
    uint length = Head().length;
    char* grown = New(count);
    x_memcpy_pointer(grown, text, length + 1);
    char* previous = text;
    char* empty = m_EmptyData;
    text = grown;
    data = text;
    Head().length = length;
    if (previous != empty)
        Free(previous);
}
