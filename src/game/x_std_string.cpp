// Vexx (GJXP51) - x_std::string, the text class of the game's own C++ library
// Range: 0x80014AC8 - 0x80016A84 (8124 bytes). The original file is called x_string.cpp; that name is used here by the C text functions (0x801398F0).
#include "game/x_std_string.hpp"
#include "game/platform_game_varargs.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build. The first two come from another source file, which has no code
extern const char lbl_80258D64[] = "../x_files/x_debug.hpp";
extern const char lbl_80258D7C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80258D98[] = "../x_files/x_debug.hpp";
extern const char lbl_80258DB0[] = "OS HALTED in DebugHalt()\n";

extern "C" {
const int& maximum_int__FRCiRCi(const int& a, const int& b);      // x_std::max<int>
const uint& minimum_unsigned__FRCUiRCUi(const uint& a, const uint& b);   // x_std::min<unsigned>
const uint& maximum_unsigned__FRCUiRCUi(const uint& a, const uint& b);
int vsprintf(char* buffer, const char* format, PlatformVaList arguments);
}

struct x_std_PlacementNewDummy {};

void* operator new(uint size, x_std_PlacementNewDummy* p) { return p; }

namespace x_std_private {
typedef void (*PrintFunction)(const char*);
PrintFunction the_print_function;

void set_print_function(PrintFunction function) { the_print_function = function; }
PrintFunction print_function() { return the_print_function; }
}

extern "C" {
static int s_emptyText __asm__("lbl_8029CB68") = 0;  // the text of every string without characters
}
char* x_std::string::m_EmptyData = reinterpret_cast<char*>(&s_emptyText);
extern "C" {
void* (*lbl_8029CB70)(uint) = 0;
void (*_deallocator_function)(void*) = 0;
}

// The compiler writes inline functions behind the others, in the order of the source. These four stand here, because functions below expand them.
#pragma implementation
#pragma interface
inline void set_string_allocator(void* (*allocate)(uint), void (*release)(void*)) {
    lbl_8029CB70 = allocate;
    _deallocator_function = release;
}

namespace x_std {
const uint string::npos;

inline void string::Delete() {
    if (data != m_EmptyData) {
        Free(data);
        data = m_EmptyData;
    }
}

inline string::string(const string& other) {
    uint count = other.length();
    if (count) {
        data = New(count);
        x_memcpy_pointer(data, other.data, count + 1);
        SetLength(count);
    } else {
        data = m_EmptyData;
    }
}

inline string::string(const char* text) {
    uint length = text ? x_strlen(text) : 0;
    data = m_EmptyData;
    if (length) {
        data = New(length);
        x_memcpy_pointer(data, text, length + 1);
        SetLength(length);
    }
}

// Removes `removed` characters and makes room for `count`. Copies `text` there, if there is one. Returns the place.
char* string::Replace(uint position, uint removed, const char* text, uint count) {
    int oldLength = length();
    int cut = maximum_int__FRCiRCi(0, minimum_int__FRCiRCi(static_cast<const int&>(removed), oldLength - static_cast<int>(position)));
    int difference = count - cut;
    int newLength = oldLength + difference;
    char* place = 0;
    if (difference > 0) {
        Insert(position, 0, difference);
        place = data + position;
        if (count && text) x_memcpy(place, text, count);
        data[newLength] = 0;
        SetLength(newLength);
    } else if (difference < 0) {
        Erase(position, -difference);
        place = data + position;
        if (count && text) x_memcpy(place, text, count);
    } else if (cut) {
        place = data + position;
        if (text) x_memcpy(place, text, cut);
    }
    return place;
}

string& string::operator=(const string& other) {
    if (this != &other) {
        uint count = other.length();
        if (!count) {
            clear();
        } else {
            Grow(count);
            SetLength(0);
            x_memcpy_pointer(data, other.data, count + 1);
            SetLength(count);
        }
    }
    return *this;
}

string& string::operator=(const char* text) {
    if (!text) {
        if (data != m_EmptyData) {
            Free(data);
            data = m_EmptyData;
        }
    } else {
        uint count = x_strlen(text);
        if (!count) {
            clear();
        } else {
            Grow(count);
            SetLength(0);
            x_memcpy_pointer(data, text, count + 1);
            SetLength(count);
        }
    }
    return *this;
}

// Makes room for `count` characters. With 0, frees the buffer of an empty string.
void string::reserve(uint count) {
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
        Grow(count);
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

// 0x80015058: substr
string string::substr(uint position, uint length) const {
    if (length == npos)
        length = 1000000000;
    else if (length && position + length >= this->length())
        length = this->length() - position;
    if (length == 0)
        return string("");
    if (length < 100) {
        char buffer[100];
        x_memcpy_pointer(buffer, data + position, length);
        buffer[length] = 0;
        return string(buffer);
    }
    return string(*this, position, length);
}

// 0x80015294: compare part of the string with a C string
int string::compare(uint position, uint length, const char* text) const {
    if (length && position + length >= this->length())
        length = this->length() - position;
    if (length == 0)
        return (text == 0 || text[0] == 0) ? 0 : -1;
    if (text == 0)
        return 1;
    const char* search = data + position;
    if (text[0] == 0)
        return 1;
    const char* const end = search + length;
    for (; search < end; search++, text++) {
        if (text[0] == 0)
            return 1;
        if (search[0] != text[0])
            return search[0] - text[0];
    }
    return text[0] == 0 ? 0 : -1;
}

// 0x80015358: remove characters from the end
void string::x_remove_end(uint count) {
    if (count) {
        const uint length = this->length();
        if (count >= length)
            Truncate(0);
        else
            EraseUpTo(length - count, count);
    }
}

// 0x8001542C: the first characters
// Name INFERRED (not recovered): describes what the code does.
string string::x_left(uint length) const {
    length = minimum_unsigned__FRCUiRCUi(length, this->length());
    if (length == 0)
        return string("");
    if (length < 100) {
        char buffer[100];
        x_memcpy_pointer(buffer, data, length);
        buffer[length] = 0;
        return string(buffer);
    }
    return string(*this, 0, length);
}

// 0x80015648: the last characters
// Name INFERRED (not recovered): describes what the code does.
string string::x_right(uint length) const {
    length = minimum_unsigned__FRCUiRCUi(length, this->length());
    if (length == 0)
        return string("");
    if (length < 100) {
        char buffer[100];
        x_memcpy_pointer(buffer, data + (this->length() - length), length);
        buffer[length] = 0;
        return string(buffer);
    }
    return string(*this, this->length() - length, length);
}

// 0x80015884: printf into the string
string& string::x_format(const char* format, ...) {
    char buffer[5001];
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    vsprintf(buffer, format, arguments);
    platform_va_end(arguments);
    *this = buffer;
    return *this;
}

// 0x80015938: operator+(const string&, const char*)
string operator+(const string& left, const char* right) {
    const uint length = x_strlen(right);
    string result;
    result.reserve(left.length() + length);
    result = left;
    result.Append(right, length);
    return result;
}

// 0x80015A88: operator+(const char*, const string&)
string operator+(const char* left, const string& right) {
    const uint length = x_strlen(left);
    string result;
    result.reserve(length + right.length());
    result.Append(left, length);
    result.Append(right.data, right.length());
    return result;
}

// The rest are inline functions. The compiler writes them behind the others.
inline string& string::assign(const char* text, uint count) {
    if (count) {
        Grow(count);
        SetLength(0);
        x_memcpy_pointer(data, text, count);
        data[count] = 0;
        SetLength(count);
    } else {
        resize(0, 0);
        return *this;
    }
    return *this;
}

inline string& string::assign(uint count, char value) {
    if (!count) {
        resize(0, 0);
    } else {
        Grow(count);
        SetLength(0);
        x_memset(data, value, count);
        data[count] = 0;
        SetLength(count);
    }
    return *this;
}

inline char* string::x_data() { return data; }

inline void string::x_resize(uint count) {
    const uint zero = 0;
    count = maximum_unsigned__FRCUiRCUi(count, zero);
    reserve(count);
    data[count] = 0;
    SetLength(count);
}

// Cuts the text to `count` characters, or fills it up to `count` with `value`.
inline void string::resize(uint count, char value) {
    uint length = Head().length;
    if (length < count) {
        uint extra = count - length;
        reserve(count);
        x_memset(data + length, value, extra);
        data[count] = 0;
        SetLength(count);
    } else if (length > count) {
        data[count] = 0;
        SetLength(count);
    }
}

inline void string::clear() {
    data[0] = 0;
    SetLength(0);
}

inline string& string::operator+=(const string& other) {
    Append(other.data, other.length());
    return *this;
}

inline string& string::operator+=(const char* text) {
    const int count = (text == 0) ? 0 : x_strlen(text);
    Append(text, count);
    return *this;
}

inline string& string::operator+=(char c) {
    Append(&c, 1);
    return *this;
}

inline string& string::append(const string& other, uint position, uint count) {
    if (count > 0) {
        if (position + count >= other.length()) count = other.length() - position;
        if (count > 0) Append(other.data + position, count);
    }
    return *this;
}

inline string& string::append(const char* text, uint count) {
    if (count > 0) Append(text, count);
    return *this;
}

inline string& string::append(uint count, char value) {
    if (count > 0) {
        uint oldLength = length();
        uint newLength = oldLength + count;
        reserve(newLength);
        x_memset(data + oldLength, value, count);
        data[newLength] = 0;
        SetLength(newLength);
    }
    return *this;
}

inline string& string::insert(uint at, const string& other, uint position, uint count) {
    if (count > 0) {
        if (position + count >= other.length()) count = other.length() - position;
        Insert(at, other.data + position, count);
    }
    return *this;
}

inline string& string::insert(uint at, const char* text) {
    uint count = x_strlen(text);
    Insert(at, text, count);
    return *this;
}

inline string& string::insert(uint at, uint count, char value) {
    if (count > 0) {
        Insert(at, 0, count);
        x_memset(data + at, value, count);
    }
    return *this;
}

inline string& string::erase(uint position, uint count) {
    EraseUpTo(position, count);
    return *this;
}

inline string& string::replace(uint position, uint removed, uint count, char value) {
    char* place = Replace(position, removed, 0, count);
    if (place != 0) x_memset(place, value, count);
    return *this;
}

inline void string::swap(string& other) {
    char* theirs = other.data;
    char* ours = data;
    data = theirs;
    other.data = ours;
}

// 0x800166D0
inline int string::compare(const string& other) const
{
    const char* lhs = data;
    const char* rhs = other.data;
    uint lhsLength = this->length();
    uint rhsLength = other.length();
    int compare;

    if (lhsLength == 0) {
        compare = (rhsLength == 0) ? 0 : -1;
    } else if (rhsLength == 0) {
        compare = 1;
    } else if (lhsLength > rhsLength) {
        compare = x_memcmp(lhs, rhs, rhsLength);
        if (compare == 0) {
            compare = 1;
        }
    } else if (rhsLength > lhsLength) {
        compare = x_memcmp(lhs, rhs, lhsLength);
        if (compare == 0) {
            compare = -1;
        }
    } else {
        compare = x_memcmp(lhs, rhs, lhsLength);
    }
    return compare;
}

// 0x80016764
inline int string::compare(const char* s) const
{
    int compare;

    if (this->length() == 0) {
        compare = (s == 0 || s[0] == 0) ? 0 : -1;
    } else if (s == 0) {
        compare = 1;
    } else {
        compare = x_strcmp(data, s);
    }
    return compare;
}

// 0x800167C4
inline uint string::find(const char* s, uint pos) const
{
    uint length = this->length();

    if (length != 0 && pos < length && s != 0 && s[0] != 0) {
        const char * const Find = s;
        const char * Search = &data[pos];
        const char * const SearchEnd = &data[length];
        for (; Search <= SearchEnd; Search++) {
            if (Search[0] == Find[0]) {
                const char * Check = Search;
                const char * Compare = Find;
                do {
                    Check++;
                    Compare++;
                    if (Compare[0] == 0) {
                        return Search - data;
                    }
                } while (Check[0] == Compare[0]);
            }
        }
    }
    return npos;
}

// 0x80016868
inline uint string::rfind(char c, uint pos) const
{
    uint length = this->length();

    if (length > 0) {
        if (pos == npos || pos >= length) {
            pos = length - 1;
        }

        const char * pD = &data[pos];
        const char * FirstD = data;
        while (pD >= FirstD) {
            if (pD[0] == c) {
                return pD - data;
            }
            pD--;
        }
    }
    return npos;
}

// 0x800168C8
inline uint string::rfind(const char* s, uint pos) const
{
    uint length = this->length();

    if (length > 0) {
        if (pos == npos || pos >= length) {
            pos = length - 1;
        }

        if (s != 0 && s[0] != 0) {
            const char * const Find = s;
            const char * const SearchEnd = &data[0];
            const char * Search = &data[pos];
            for (; Search >= SearchEnd; Search--) {
                if (Search[0] == Find[0]) {
                    const char * Check = Search;
                    const char * Compare = Find;
                    do {
                        Check++;
                        Compare++;
                        if (Compare[0] == 0) {
                            return Search - data;
                        }
                    } while (Check[0] == Compare[0]);
                }
            }
        }
    }
    return npos;
}

// 0x80016974
inline uint string::find_last_of(const char* s, uint pos) const
{
    uint length = this->length();

    if (length > 0) {
        if (pos == npos || pos >= length) {
            pos = length - 1;
        }

        if (s != 0 && s[0] != 0) {
            const char * const Find = s;
            const char * Search = &data[pos];
            const char * const SearchEnd = &data[0];
            for (; Search >= SearchEnd; Search--) {
                const char S = Search[0];
                const char * F;
                for (F = Find; F[0] != 0; F++) {
                    if (S == F[0]) {
                        return Search - data;
                    }
                }
            }
        }
    }
    return npos;
}

// 0x80016A0C
inline void string::x_to_upper() {
    if (!data) return;
    char *cursor = data;
    unsigned char character = static_cast<unsigned char>(*cursor);
    if (!character) return;
    do {
        if (character >= 'a' && character <= 'z')
            *cursor = static_cast<char>(character - 32);
        character = static_cast<unsigned char>(*++cursor);
    } while (character);
}
inline void string::x_to_lower() {
    if (!data) return;
    char *cursor = data;
    unsigned char character = static_cast<unsigned char>(*cursor);
    if (!character) return;
    do {
        if (character >= 'A' && character <= 'Z')
            *cursor = static_cast<char>(character + 32);
        character = static_cast<unsigned char>(*++cursor);
    } while (character);
}
}

// No code of the game reads these
extern "C" {
extern const char lbl_80258DD4[] = " \t\n\v\f\r";
extern const float lbl_80258DDC = 0.0f;
}
