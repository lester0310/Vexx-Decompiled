#ifndef GAME_X_STD_STRING_HPP
#define GAME_X_STD_STRING_HPP
#pragma interface
// x_std::string: a pointer to the characters, with the length and the capacity in the two words before them.
#include "x_memory.hpp"
#include "x_string.hpp"

typedef unsigned int uint;

extern "C" {
extern void* (*lbl_8029CB70)(uint);                 // allocator callback, may be 0
extern void (*_deallocator_function)(void*);        // may be 0
void* x_memcpy_pointer(void* destination, const void* source, int count);
const int& minimum_int__FRCiRCi(const int& a, const int& b);  // x_std::min<int>
}
void* operator new[](uint size);
void operator delete[](void* memory);

namespace x_std {
class string {
public:
    static const uint npos = 0xFFFFFFFF;

private:
    // The compiler expands only inline functions that stand before their caller.
    struct Header {
        uint length;
        uint capacity;
    };
    char* data;
    static char* m_EmptyData;

    char* Replace(uint position, uint removed, const char* text, uint count);
    Header& Head() const { return reinterpret_cast<Header*>(data)[-1]; }
public:
    uint length() const { return Head().length; }
    bool empty() const { return length() == 0; }

private:
    void SetLength(uint count) { Head().length = count; }

    static void* Allocate(uint size) {
        if (!lbl_8029CB70)
            return new char[size];
        return lbl_8029CB70(size);
    }
    static void Free(char* text) {
        char* memory = text - sizeof(Header);
        if (!_deallocator_function)
            delete[] memory;
        else
            _deallocator_function(memory);
    }
    // Returns an empty text with some room to grow.
    static char* New(uint count) {
        count += 10;
        Header* header = static_cast<Header*>(Allocate(count + sizeof(Header) + 1));
        header->capacity = count;
        header->length = 0;
        char* text = reinterpret_cast<char*>(header + 1);
        text[0] = 0;
        return text;
    }

public:
    ~string() {
        if (data != m_EmptyData) Delete();
    }

private:
    // Makes room for a new text; the old one is lost.
    void Grow(uint count) {
        if (!Head().capacity || Head().capacity < count) {
            Delete();
            data = New(count);
        }
    }
    void Delete();
public:
    string(const string& other);
    string(const char* text);
    string() { data = m_EmptyData; }
    string(const string& other, uint position, uint count) {
        data = m_EmptyData;
        if (position + count >= other.length()) count = other.length() - position;
        if (count) {
            data = New(count);
            x_memcpy_pointer(data, other.data + position, count);
            data[count] = 0;
            SetLength(count);
        }
    }
    string& operator=(const string& other);
    string& operator=(const char* text);
    string& operator+=(const string& other);
    string& operator+=(const char* text);
    string& operator+=(char c);

    string& assign(const char* text, uint count);
    string& assign(uint count, char value);
    string& append(const string& other, uint position, uint count);
    string& append(const char* text, uint count);
    string& append(uint count, char value);
    string& insert(uint at, const string& other, uint position, uint count);
    string& insert(uint at, const char* text);
    string& insert(uint at, uint count, char value);
    string& erase(uint position, uint count);
    string& replace(uint position, uint removed, uint count, char value);
    void swap(string& other);
    void clear();
    void reserve(uint count);
    void resize(uint count, char value);

    string substr(uint position, uint count) const;
    int compare(uint position, uint count, const char* text) const;
    int compare(const string& other) const;
    int compare(const char* text) const;
    uint find(const char* text, uint position) const;
    uint rfind(char c, uint position) const;
    uint rfind(const char* text, uint position) const;
    uint find_last_of(const char* characters, uint position) const;

    // Not in the C++ library
    void x_remove_end(uint count);        // INFERRED: x_trim_right__Q25x_std6stringFUi
    string x_left(uint count) const;      // INFERRED: x_left__Q25x_std6stringCFUi
    string x_right(uint count) const;     // INFERRED: x_right__Q25x_std6stringCFUi
    string& x_format(const char* format, ...);
    char* x_data();
    void x_resize(uint count);
    void x_to_upper();
    void x_to_lower();

    const char* c_str() const { return data; }

private:
    void Append(const char* text, uint count) {
        if (count > 0) {
            uint oldLength = length();
            uint newLength = oldLength + count;
            reserve(newLength);
            x_memcpy_pointer(data + oldLength, text, count);
            data[newLength] = 0;
            SetLength(newLength);
        }
    }
    // With 0 as text, only makes the gap.
    void Insert(uint at, const char* text, uint count) {
        uint oldLength = length();
        int moved = static_cast<int>(oldLength) - static_cast<int>(at);
        if (moved < 0) return;
        if (count > 0) {
            uint newLength = oldLength + count;
            reserve(newLength);
            char* characters = data;
            x_memcpy(characters + (at + count), characters + at, moved);
            if (text != 0) x_memcpy_pointer(data + at, text, count);
            data[newLength] = 0;
            SetLength(newLength);
        }
    }
    void Erase(uint position, uint count) {
        int oldLength = length();
        const int most = oldLength - static_cast<int>(position);
        if (count > 0) {
            const int removed = minimum_int__FRCiRCi(most, static_cast<const int&>(count));
            if (removed > 0) {
                const int newLength = oldLength - removed;
                x_memcpy(data + position, data + (position + removed), most - removed);
                data[newLength] = 0;
                SetLength(newLength);
            }
        }
    }
    // The same, where npos stands for "up to the end".
    void EraseUpTo(uint position, uint count) {
        uint amount;
        if (count == npos) {
            amount = 1000000000;
        } else {
            amount = count;
        }
        Erase(position, amount);
    }
    void Truncate(uint count) {
        if (length() > count) {
            data[count] = 0;
            SetLength(count);
        }
    }

    friend string operator+(const string& left, const char* right);
    friend string operator+(const char* left, const string& right);
};
}
#endif
