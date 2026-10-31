#ifndef GAME_X_STRING_LIFECYCLE_HPP
#define GAME_X_STRING_LIFECYCLE_HPP
#include "allocator_callbacks.hpp"
#include "x_memory.hpp"
#include "x_string.hpp"

struct StringBufferHeader {
    unsigned int length;
    unsigned int capacity;
    char characters[1];
};

// Exact legacy ABI names. Object word +0 holds the character pointer;
// its allocation has uint32 length/capacity words at data-8 and data-4.
extern "C" {
extern char *m_EmptyData__Q25x_std6string;
void *__nwa__FUiPCci(unsigned int size);
void __builtin_vec_delete(void *base);
void Delete__Q25x_std6stringFv(void *object);
void *__ct__Q25x_std6stringFRCQ25x_std6string(void *object, const void *source);
void *__ct__Q25x_std6stringFPCc(void *object, const char *source);
void reserve__Q25x_std6stringFUi(void *object, unsigned int capacity);
void resize__Q25x_std6stringFUic(void *object, unsigned int length, char value);
}
#endif
