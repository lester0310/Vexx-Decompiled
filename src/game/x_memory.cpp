#include "x_memory.hpp"
#include "game_allocator.hpp"
#ifndef TARGET_GC
#include <cstring>
#include <stdexcept>
#endif

static inline unsigned int read_word(const void *pointer)
{
#ifdef TARGET_GC
    return *static_cast<const unsigned int *>(pointer);
#else
    unsigned int value;
    std::memcpy(&value, pointer, sizeof(value));
    return value;
#endif
}
static inline void write_word(void *pointer, unsigned int value)
{
#ifdef TARGET_GC
    *static_cast<unsigned int *>(pointer) = value;
#else
    std::memcpy(pointer, &value, sizeof(value));
#endif
}
void *x_memset(void *destination, int value, int count)
{
#ifndef TARGET_GC
    if (count < 0) throw std::invalid_argument("negative memory fill size");
    if (!count) return destination;
#endif
    unsigned int byte = static_cast<unsigned char>(value);
    unsigned char *end = static_cast<unsigned char *>(destination) + count;
    unsigned int packed = byte << 24 | byte << 16 | byte << 8 | byte;
    unsigned char *cursor = static_cast<unsigned char *>(destination);
    while (cursor < end && (reinterpret_cast<game_size_t>(cursor) & 3)) *cursor++ = byte;
#ifdef TARGET_GC
    unsigned int *words = reinterpret_cast<unsigned int *>(cursor);
    while (reinterpret_cast<unsigned char *>(words + 1) < end) {
        write_word(words, packed);
        ++words;
    }
    cursor = reinterpret_cast<unsigned char *>(words);
#else
    while (end - cursor > 4) {
        write_word(cursor, packed);
        cursor += 4;
    }
#endif
    while (cursor < end) *cursor++ = byte;
    return destination;
}
int x_memcmp(const void *left, const void *right, int count)
{
#ifndef TARGET_GC
    if (count < 0) throw std::invalid_argument("negative memory comparison size");
    if (!count) return 0;
#endif
    const unsigned char *a = static_cast<const unsigned char *>(left);
    const unsigned char *b = static_cast<const unsigned char *>(right);
    const unsigned char *end = a + count;
    if (count > 3 && !(reinterpret_cast<game_size_t>(a) & 3) && !(reinterpret_cast<game_size_t>(b) & 3)) {
        const unsigned char *last_word = end - 4;
        while (a <= last_word) {
            if (read_word(a) != read_word(b)) break;
            a += 4;
            b += 4;
        }
    }
    while (a < end) {
        unsigned int av = *a, bv = *b;
        if (av != bv) {
            if (av < bv) return -1;
            return 1;
        }
        ++a;
        ++b;
    }
    return 0;
}
