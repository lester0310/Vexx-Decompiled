#ifndef GAME_LEVEL_FRONT_TYPES_HPP
#define GAME_LEVEL_FRONT_TYPES_HPP

// The x_std string types that the original files at 0x80044A4C - 0x80046F80 share. Only history.cpp is written so far.
// Members that are declared only are out of line (tools/sym_fixups.json has their addresses).
#include "game/x_vector.hpp"

extern char* m_EmptyData__Q25x_std6string;
extern const unsigned int npos__Q25x_std6string;
extern "C" void Delete__Q25x_std6stringFv(void*);

namespace x_std {
struct string {
    char* data;
    string() : data(m_EmptyData__Q25x_std6string) {}
    string(const char* text);
    string(const string& other);
    string(const string& other, unsigned int position, unsigned int count);
    ~string() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete__Q25x_std6stringFv(this);
    }
    string& operator=(const char* text);
    string& operator=(const string& other);
    void reserve(unsigned int count);
    void x_to_lower();
    unsigned int find(const char* text, unsigned int position) const;
    unsigned int rfind(const char* text, unsigned int position) const;
    string substr(unsigned int position, unsigned int count) const { return string(*this, position, count); }
    const char* c_str() const { return data; }
    bool empty() const { return *data == 0; }
};

struct string_vector {
    allocator alloc;
    string** first;
    string** last;
    string** capacity;
    string_vector(const allocator& source = allocator()) __asm__("__ct__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FRCQ25x_std27allocator_PQ25x_std6string_");
};
// A vector that owns its strings.
struct strings : string_vector {
    strings() {}
    ~strings();
    strings& operator=(const strings& other);
    void clear();
    int size() const { return last - first; }
    string*& operator[](int index) const { return first[index]; }
};
}

#endif
