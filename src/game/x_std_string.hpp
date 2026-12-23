#ifndef GAME_X_STD_STRING_HPP
#define GAME_X_STD_STRING_HPP
// x_std::string: a pointer to the characters, with the length and the capacity in the two words before them.
#include "x_string.hpp"

typedef unsigned int uint;

extern "C" {
extern void* (*lbl_8029CB70)(uint);                 // allocator callback, may be 0
extern void (*_deallocator_function)(void*);        // may be 0
void* x_memcpy_pointer(void* destination, const void* source, int count);
}
void* operator new[](uint size);
void operator delete[](void* memory);

namespace x_std {
class string {
public:
    string(const char* text);
    void reserve(uint count);
    void resize(uint count, char value);
private:
    struct Header {
        uint length;
        uint capacity;
    };
    char* data;
    static char* m_EmptyData;

    void Delete();
    Header& Head() const { return reinterpret_cast<Header*>(data)[-1]; }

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
};
}
#endif
