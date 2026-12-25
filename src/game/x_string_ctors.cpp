// Vexx (GJXP51) - x_std::string: substrings, comparison, formatting, operator+
// Range: 0x80015058 - 0x80015C1C (3012 bytes, 8 functions)
#include "game/x_string_lifecycle.hpp"
#include "game/platform_game_varargs.hpp"

extern "C" {
void* __as__Q25x_std6stringFRCQ25x_std6string(void* object, const void* other);
void* __as__Q25x_std6stringFPCc(void* object, const char* text);
const int& fn_802214BC(const int& a, const int& b);                     // std::min<int>
const unsigned int& fn_80221504(const unsigned int& a, const unsigned int& b);  // std::min<unsigned>
int fn_8003C0AC(char* buffer, const char* format, PlatformVaList arguments);   // vsprintf
}

const unsigned int npos = 0xFFFFFFFF;

struct String {
    char* data;

    StringBufferHeader* Header() const { return reinterpret_cast<StringBufferHeader*>(data - 8); }
    unsigned int Length() const {
        const StringBufferHeader* header = Header();
        return header->length;
    }
    void SetLength(unsigned int length) { Header()->length = length; }

    void Allocate(unsigned int length) {
        unsigned int capacity = length + 10;
        unsigned int request = capacity + 9;
        StringBufferHeader* base;
        if (!lbl_8029CB70)
            base = static_cast<StringBufferHeader*>(__nwa__FUiPCci(request));
        else
            base = static_cast<StringBufferHeader*>(lbl_8029CB70(request));
        base->capacity = capacity;
        char* characters = base->characters;
        base->length = 0;
        characters[0] = 0;
        data = characters;
    }

    String() { data = m_EmptyData__Q25x_std6string; }
    String(const char* text) {
        const unsigned int length = text ? x_strlen(text) : 0;
        data = m_EmptyData__Q25x_std6string;
        if (length) {
            Allocate(length);
            x_memcpy_pointer(data, text, length + 1);
            SetLength(length);
        }
    }
    String(const String& other) {
        const unsigned int length = other.Length();
        if (length) {
            Allocate(length);
            x_memcpy_pointer(data, other.data, length + 1);
            SetLength(length);
        } else {
            data = m_EmptyData__Q25x_std6string;
        }
    }
    String(const String& other, unsigned int position, unsigned int length) {
        data = m_EmptyData__Q25x_std6string;
        if (position + length >= other.Length())
            length = other.Length() - position;
        if (length) {
            Allocate(length);
            x_memcpy_pointer(data, other.data + position, length);
            data[length] = 0;
            SetLength(length);
        }
    }
    ~String() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete__Q25x_std6stringFv(this);
    }

    void Reserve(unsigned int length) { reserve__Q25x_std6stringFUi(this, length); }
    void Append(const char* text, unsigned int length) {
        if (length > 0) {
            unsigned int oldLength = Length();
            unsigned int newLength = oldLength + length;
            Reserve(newLength);
            x_memcpy_pointer(data + oldLength, text, length);
            data[newLength] = 0;
            SetLength(newLength);
        }
    }
    void Truncate(unsigned int newLength) {
        if (Length() > newLength) {
            data[newLength] = 0;
            SetLength(newLength);
        }
    }
    void Erase(unsigned int position, unsigned int length) {
        unsigned int count;
        if (length == npos)
            count = 1000000000;
        else
            count = length;
        int oldLength = Length();
        const int most = oldLength - static_cast<int>(position);
        if (count > 0) {
            const int removed = fn_802214BC(most, static_cast<const int&>(count));
            if (removed > 0) {
                const int newLength = oldLength - removed;
                x_memcpy(data + position, data + (position + removed), most - removed);
                data[newLength] = 0;
                SetLength(newLength);
            }
        }
    }
};

extern "C" {

// 0x80015058: substr
String substr__Q25x_std6stringCFUiUi(const String& self, unsigned int position, unsigned int length) {
    if (length == npos)
        length = 1000000000;
    else if (length && position + length >= self.Length())
        length = self.Length() - position;
    if (length == 0)
        return String("");
    if (length < 100) {
        char buffer[100];
        x_memcpy_pointer(buffer, self.data + position, length);
        buffer[length] = 0;
        return String(buffer);
    }
    return String(self, position, length);
}

// 0x80015294: compare part of the string with a C string
int compare__Q25x_std6stringCFUiUiPCc(const String& self, unsigned int position, unsigned int length, const char* text) {
    if (length && position + length >= self.Length())
        length = self.Length() - position;
    if (length == 0)
        return (text == 0 || text[0] == 0) ? 0 : -1;
    if (text == 0)
        return 1;
    const char* search = self.data + position;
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
void fn_80015358(String& self, unsigned int count) {
    if (count) {
        const unsigned int length = self.Length();
        if (count >= length)
            self.Truncate(0);
        else
            self.Erase(length - count, count);
    }
}

// 0x8001542C: the first characters
String fn_8001542C(const String& self, unsigned int length) {
    length = fn_80221504(length, self.Length());
    if (length == 0)
        return String("");
    if (length < 100) {
        char buffer[100];
        x_memcpy_pointer(buffer, self.data, length);
        buffer[length] = 0;
        return String(buffer);
    }
    return String(self, 0, length);
}

// 0x80015648: the last characters
String fn_80015648(const String& self, unsigned int length) {
    length = fn_80221504(length, self.Length());
    if (length == 0)
        return String("");
    if (length < 100) {
        char buffer[100];
        x_memcpy_pointer(buffer, self.data + (self.Length() - length), length);
        buffer[length] = 0;
        return String(buffer);
    }
    return String(self, self.Length() - length, length);
}

// 0x80015884: printf into the string
String& x_format__Q25x_std6stringFPCce(String& self, const char* format, ...) {
    char buffer[5001];
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    fn_8003C0AC(buffer, format, arguments);
    platform_va_end(arguments);
    __as__Q25x_std6stringFPCc(&self, buffer);
    return self;
}

// 0x80015938: operator+(const string&, const char*)
String __pl__5x_stdFRCQ25x_std6stringPCc(const String& left, const char* right) {
    const unsigned int length = x_strlen(right);
    String result;
    result.Reserve(left.Length() + length);
    __as__Q25x_std6stringFRCQ25x_std6string(&result, &left);
    result.Append(right, length);
    return result;
}

// 0x80015A88: operator+(const char*, const string&)
String __pl__5x_stdPCcRCQ25x_std6string(const char* left, const String& right) {
    const unsigned int length = x_strlen(left);
    String result;
    result.Reserve(length + right.Length());
    result.Append(left, length);
    result.Append(right.data, right.Length());
    return result;
}
}
