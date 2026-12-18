#include "x_memory.hpp"
#include "game_allocator.hpp"
#ifndef TARGET_GC
#include <stdexcept>
#endif

// One unsigned counter drives every copy loop. SN GCC only emits
// mtctr/bdnz for `do { } while (--n)` with an unsigned count, and keeping
// the source address in the same variable before the alignment test is what
// places it in CTR (retail `mtctr r4` ... `mfctr r11`).
void *x_memcpy(void *destination, const void *source, int count)
{
#ifndef TARGET_GC
    if (count < 0) throw std::invalid_argument("negative memory copy size");
#endif
    if (!count) return destination;
    if (source == destination) return destination;
    unsigned char *d = static_cast<unsigned char *>(destination);
    const unsigned char *s = static_cast<const unsigned char *>(source);
    unsigned int n;
    if ((game_size_t)d < (game_size_t)s) {
        n = (game_size_t)s;
        if (((game_size_t)s | (game_size_t)d) & 3) {
            if ((((game_size_t)s ^ (game_size_t)d) & 3) || count <= 3) n = count;
            else n = 4 - (n & 3);
            count -= n;
            do { *d++ = *s++; } while (--n);
        }
        n = count / 4;
        if (n) do { *(int *)d = *(const int *)s; s += 4; d += 4; } while (--n);
        n = count & 3;
        if (n) do { *d++ = *s++; } while (--n);
    } else {
        s += count;
        d += count;
        n = (game_size_t)s;
        if (((game_size_t)s | (game_size_t)d) & 3) {
            if ((((game_size_t)s ^ (game_size_t)d) & 3) || count <= 4) n = count;
            else n = n & 3;
            count -= n;
            do { *--d = *--s; } while (--n);
        }
        n = count / 4;
        if (n) do { s -= 4; d -= 4; *(int *)d = *(const int *)s; } while (--n);
        n = count & 3;
        if (n) do { *--d = *--s; } while (--n);
    }
    return destination;
}
