// Vexx (GJXP51) - CCompiledTextPart: one entry of a compiled text file
// INFERRED: the file name, from the class.
// Range: 0x8012D9A4 - 0x8012E68C (3304 bytes, 18 functions). Owns .rodata 0x80270028-0x80270084.
#include "game/x_std_string.hpp"
#include "game/compiled_text_part.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026FFE0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027000C[] = "OS HALTED in DebugHalt()\n";
}

// The values stand at any address, so each is read byte by byte. The files have the byte order of the GameCube.
static inline void Read(signed char& value, const unsigned char* from) { reinterpret_cast<unsigned char*>(&value)[0] = from[0]; }
static inline void Read(unsigned char& value, const unsigned char* from) { value = from[0]; }
template <class T>
static inline void ReadTwo(T& value, const unsigned char* from) {
    reinterpret_cast<unsigned char*>(&value)[0] = from[0];
    reinterpret_cast<unsigned char*>(&value)[1] = from[1];
}
static inline void Read(short& value, const unsigned char* from) { ReadTwo(value, from); }
static inline void Read(unsigned short& value, const unsigned char* from) { ReadTwo(value, from); }
template <class T>
static inline void ReadFour(T& value, const unsigned char* from) {
    reinterpret_cast<unsigned char*>(&value)[0] = from[0];
    reinterpret_cast<unsigned char*>(&value)[1] = from[1];
    reinterpret_cast<unsigned char*>(&value)[2] = from[2];
    reinterpret_cast<unsigned char*>(&value)[3] = from[3];
}
static inline void Read(int& value, const unsigned char* from) { ReadFour(value, from); }

// The inline functions of the class stand at the end of the file in retail.
#pragma implementation
#pragma interface

// 0x8012E274 (52 bytes)
inline CCompiledTextPart::CCompiledTextPart()
    : m_start(0), m_type(0), m_size(0), m_name(0), m_text(0), m_values(0), m_length(0), m_indentation(0), m_count(0), unknown36(0) {}

// 0x8012D9A4 (632 bytes)
void CCompiledTextPart::Open(const void* start) {
    enum { kTypeMask = 0x1F, kHasCount = 0x20 };
    *this = CCompiledTextPart();
    if (start == 0) return;
    m_start = start;
    const unsigned char* at = static_cast<const unsigned char*>(start);
    unsigned char first = *at;
    int header = (signed char)first;
    int sizeKind = (header >> 6) & 3;
    m_type = header & kTypeMask;
    at++;
    m_indentation = *at;
    at++;
    switch (sizeKind) {
    case 0:
        m_size = 0;
        break;
    case 1:
        m_size = *at++;
        break;
    case 2: {
        unsigned short size;
        Read(size, at);
        at += 2;
        m_size = size;
        break;
    }
    case 3:
        Read(m_size, at);
        at += 4;
        break;
    }
    m_count = 0;
    if ((first & kHasCount) != 0) {
        unsigned short count;
        Read(count, at);
        at += 2;
        m_count = count;
    }
    unsigned int nameLength = *at++;
    m_name = reinterpret_cast<const char*>(at);
    at += nameLength;
    at++;
    m_values = at;
    m_length = (unsigned int)(at - static_cast<const unsigned char*>(start)) + m_size;
    if (m_type == kNamedGroup) {
        unsigned int length = *at++;
        m_text = reinterpret_cast<const char*>(at);
        at += length;
        at++;
        m_values = at;
    } else if (m_type == kText) {
        m_text = reinterpret_cast<const char*>(at);
    }
    switch (m_type) {
    case kNothing:
    case kGroup:
    case kNamedGroup:
    case kEmpty:
        break;
    case kBoolean:
        m_count = m_size;
        break;
    case kInt8:
        m_count = m_size;
        break;
    case kInt16:
        m_count = (unsigned int)m_size >> 1;
        break;
    case kInt32:
        m_count = (unsigned int)m_size >> 2;
        break;
    case kUInt8:
        m_count = m_size;
        break;
    case kUInt16:
        m_count = (unsigned int)m_size >> 1;
        break;
    case kFloat:
        m_count = (unsigned int)m_size >> 2;
        break;
    case kText:
    case kTexts:
        break;
    }
}

template <class Stored>
static inline const unsigned char* PlaceOf(const unsigned char* values, int index) {
    return reinterpret_cast<const unsigned char*>(index * sizeof(Stored) + reinterpret_cast<int>(values));
}

#define GET_NUMBER(T)                                           \
    int isFound = 1;                                            \
    switch (m_type) {                                           \
    case kInt8: {                                               \
        signed char stored;                                     \
        Read(stored, m_values + index);                         \
        value = static_cast<T>(stored);                         \
        break;                                                  \
    }                                                           \
    case kInt16: {                                              \
        short stored;                                           \
        Read(stored, PlaceOf<short>(m_values, index));          \
        value = static_cast<T>(stored);                         \
        break;                                                  \
    }                                                           \
    case kInt32: {                                              \
        int stored;                                             \
        Read(stored, PlaceOf<int>(m_values, index));            \
        value = static_cast<T>(stored);                         \
        break;                                                  \
    }                                                           \
    case kUInt8: {                                              \
        unsigned char stored;                                   \
        Read(stored, m_values + index);                         \
        value = static_cast<T>(stored);                         \
        break;                                                  \
    }                                                           \
    case kUInt16: {                                             \
        unsigned short stored;                                  \
        Read(stored, PlaceOf<unsigned short>(m_values, index)); \
        value = static_cast<T>(stored);                         \
        break;                                                  \
    }                                                           \
    default:                                                    \
        isFound = 0;                                            \
        break;                                                  \
    }                                                           \
    return isFound;

// 0x8012DC1C (268 bytes)
int CCompiledTextPart::Get(int& value, int index) const { GET_NUMBER(int) }

// 0x8012DD28 (268 bytes)
int CCompiledTextPart::Get(short& value, int index) const { GET_NUMBER(short) }

// 0x8012DE34 (248 bytes)
int CCompiledTextPart::Get(signed char& value, int index) const { GET_NUMBER(signed char) }

// 0x8012DF2C (268 bytes)
int CCompiledTextPart::Get(unsigned short& value, int index) const { GET_NUMBER(unsigned short) }

// 0x8012E038 (248 bytes)
int CCompiledTextPart::Get(unsigned char& value, int index) const { GET_NUMBER(unsigned char) }

// 0x8012E130 (324 bytes)
int CCompiledTextPart::Get(x_std::string& value) const {
    int isFound = 0;
    switch (m_type) {
    case kText:
        value = reinterpret_cast<const char*>(m_values);
        isFound = 1;
        break;
    case kInt8: {
        signed char stored;
        Read(stored, m_values);
        value.x_format("%i", stored);
        isFound = 1;
        break;
    }
    case kInt16: {
        short stored;
        Read(stored, m_values);
        value.x_format("%i", stored);
        isFound = 1;
        break;
    }
    case kInt32: {
        int stored;
        Read(stored, m_values);
        value.x_format("%i", stored);
        isFound = 1;
        break;
    }
    case kUInt8: {
        unsigned char stored;
        Read(stored, m_values);
        value.x_format("%i", stored);
        isFound = 1;
        break;
    }
    case kUInt16: {
        unsigned short stored;
        Read(stored, m_values);
        value.x_format("%i", stored);
        isFound = 1;
        break;
    }
    }
    return isFound;
}

// The functions from here to the end are inline functions of the class in retail.

// 0x8012E2A8 (32 bytes)
inline const void* CCompiledTextPart::Next() const { return m_start ? static_cast<const char*>(m_start) + m_length : 0; }

// 0x8012E2C8 (72 bytes)
// Writes only 4 of the 8 bytes of a double: on the PS2, the two types have the same size.
inline int CCompiledTextPart::Get(double& value, int index) const {
    int isFound = 0;
    if (m_type == kFloat) {
        ReadFour(value, reinterpret_cast<const unsigned char*>(index * 4 + reinterpret_cast<int>(m_values)));
        isFound = 1;
    }
    return isFound;
}

// 0x8012E310 (72 bytes)
inline int CCompiledTextPart::Get(float& value, int index) const {
    int isFound = 0;
    if (m_type == kFloat) {
        ReadFour(value, reinterpret_cast<const unsigned char*>(index * 4 + reinterpret_cast<int>(m_values)));
        isFound = 1;
    }
    return isFound;
}

// The entry must have exactly the size of one value.
#define GET_FLOATS(count)                                                                                            \
    int isFound = 0;                                                                                                 \
    if (m_type == kFloat && m_size == static_cast<int>((count) * sizeof(float))) {                                   \
        x_memcpy(&value, m_values + index * static_cast<int>((count) * sizeof(float)), (count) * sizeof(float));     \
        isFound = 1;                                                                                                 \
    }                                                                                                                \
    return isFound;

// 0x8012E358 (92 bytes)
inline int CCompiledTextPart::Get(vector2& value, int index) const { GET_FLOATS(2) }

// 0x8012E3B4 (92 bytes)
inline int CCompiledTextPart::Get(vector3& value, int index) const { GET_FLOATS(3) }

// 0x8012E410 (92 bytes)
inline int CCompiledTextPart::Get(vector4& value, int index) const { GET_FLOATS(4) }

// 0x8012E46C (92 bytes)
inline int CCompiledTextPart::Get(quaternion& value, int index) const { GET_FLOATS(4) }

// 0x8012E4C8 (140 bytes)
// Reads the text at `position` and moves the position behind it.
inline int CCompiledTextPart::GetNext(x_std::string& value, int& position) const {
    int isFound = 0;
    if (m_type == kTexts) {
        int at = position;
        if (at < m_size) {
            const unsigned char* from = m_values + at;
            unsigned short length;
            Read(length, from);
            value.assign(reinterpret_cast<const char*>(from + 2), length);
            position += length + 3;
            isFound = 1;
        }
    }
    return isFound;
}

// 0x8012E554 (236 bytes)
inline int CCompiledTextPart::GetBoolean(int& value) const {
    int isFound = 0;
    if (m_type == kBoolean) {
        value = (*m_values != 0) ? 1 : 0;
        isFound = 1;
    } else {
        int number;
        if (Get(number, 0) != 0) {
            value = (number != 0) ? 1 : 0;
            isFound = 1;
        } else if (m_type == kText) {
            if (m_text != 0) {
                if (x_stricmp(m_text, "true") == 0) {
                    isFound = 1;
                    value = 1;
                } else {
                    int order = x_stricmp(m_text, "false");
                    if (order == 0) {
                        isFound = 1;
                        value = order;
                    }
                }
            }
        }
    }
    return isFound;
}

// 0x8012E640 (76 bytes)
inline int CCompiledTextPart::GetInteger(int& value, int index) const {
    int isFound = 0;
    int number;
    if (Get(number, index) != 0) {
        isFound = 1;
        value = number;
    }
    return isFound;
}

// Strings of the inline functions in x_debug.hpp, emitted by this file
extern "C" {
extern const char lbl_8027003C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80270068[] = "OS HALTED in DebugHalt()\n";
}
