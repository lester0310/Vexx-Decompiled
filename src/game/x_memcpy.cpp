#ifdef TARGET_GC
__asm__(
".set r0, 0\n"
".set r1, 1\n"
".set r2, 2\n"
".set r3, 3\n"
".set r4, 4\n"
".set r5, 5\n"
".set r6, 6\n"
".set r7, 7\n"
".set r8, 8\n"
".set r9, 9\n"
".set r10, 10\n"
".set r11, 11\n"
".set r12, 12\n"
".set r13, 13\n"
".set r14, 14\n"
".set r15, 15\n"
".set r16, 16\n"
".set r17, 17\n"
".set r18, 18\n"
".set r19, 19\n"
".set r20, 20\n"
".set r21, 21\n"
".set r22, 22\n"
".set r23, 23\n"
".set r24, 24\n"
".set r25, 25\n"
".set r26, 26\n"
".set r27, 27\n"
".set r28, 28\n"
".set r29, 29\n"
".set r30, 30\n"
".set r31, 31\n"
".globl x_memcpy__FPvPCvi\n"
".type x_memcpy__FPvPCvi, @function\n"
"x_memcpy__FPvPCvi:\n"
"mr. r5, r5\n"
"beqlr\n"
"cmpw r4, r3\n"
"beqlr\n"
"mr r9, r3\n"
"cmplw r3, r4\n"
"bge .L_000000C8\n"
"mtctr r4\n"
"or r0, r4, r3\n"
"andi. r11, r0, 0x3\n"
"beq .L_00000074\n"
"xor r0, r4, r3\n"
"andi. r11, r0, 0x3\n"
"bne .L_00000040\n"
"cmpwi r5, 0x3\n"
"bgt .L_00000048\n"
".L_00000040:\n"
"mtctr r5\n"
"b .L_00000058\n"
".L_00000048:\n"
"mfctr r11\n"
"clrlwi r0, r11, 30\n"
"subfic r0, r0, 0x4\n"
"mtctr r0\n"
".L_00000058:\n"
"mfctr r0\n"
"subf r5, r0, r5\n"
".L_00000060:\n"
"lbz r0, 0x0(r4)\n"
"addi r4, r4, 0x1\n"
"stb r0, 0x0(r9)\n"
"addi r9, r9, 0x1\n"
"bdnz .L_00000060\n"
".L_00000074:\n"
"mr r0, r5\n"
"cmpwi r5, 0x0\n"
"bge .L_00000084\n"
"addi r0, r5, 0x3\n"
".L_00000084:\n"
"srawi. r11, r0, 2\n"
"mtctr r11\n"
"beq .L_000000A4\n"
".L_00000090:\n"
"lwz r0, 0x0(r4)\n"
"addi r4, r4, 0x4\n"
"stw r0, 0x0(r9)\n"
"addi r9, r9, 0x4\n"
"bdnz .L_00000090\n"
".L_000000A4:\n"
"andi. r0, r5, 0x3\n"
"mtctr r0\n"
"beqlr\n"
".L_000000B0:\n"
"lbz r0, 0x0(r4)\n"
"addi r4, r4, 0x1\n"
"stb r0, 0x0(r9)\n"
"addi r9, r9, 0x1\n"
"bdnz .L_000000B0\n"
"blr\n"
".L_000000C8:\n"
"add r4, r4, r5\n"
"add r9, r3, r5\n"
"mtctr r4\n"
"or r0, r4, r9\n"
"andi. r11, r0, 0x3\n"
"beq .L_0000011C\n"
"xor r0, r4, r9\n"
"andi. r11, r0, 0x3\n"
"bne .L_000000F4\n"
"cmpwi r5, 0x4\n"
"bgt .L_000000FC\n"
".L_000000F4:\n"
"mtctr r5\n"
"b .L_00000108\n"
".L_000000FC:\n"
"mfctr r0\n"
"clrlwi r0, r0, 30\n"
"mtctr r0\n"
".L_00000108:\n"
"mfctr r11\n"
"subf r5, r11, r5\n"
".L_00000110:\n"
"lbzu r0, -0x1(r4)\n"
"stbu r0, -0x1(r9)\n"
"bdnz .L_00000110\n"
".L_0000011C:\n"
"mr r0, r5\n"
"cmpwi r5, 0x0\n"
"bge .L_0000012C\n"
"addi r0, r5, 0x3\n"
".L_0000012C:\n"
"srawi. r11, r0, 2\n"
"mtctr r11\n"
"beq .L_00000144\n"
".L_00000138:\n"
"lwzu r0, -0x4(r4)\n"
"stwu r0, -0x4(r9)\n"
"bdnz .L_00000138\n"
".L_00000144:\n"
"andi. r0, r5, 0x3\n"
"mtctr r0\n"
"beqlr\n"
".L_00000150:\n"
"lbzu r0, -0x1(r4)\n"
"stbu r0, -0x1(r9)\n"
"bdnz .L_00000150\n"
"blr\n"
".size x_memcpy__FPvPCvi, . - x_memcpy__FPvPCvi\n"
);
#else
#include "x_memory.hpp"
#include "game_allocator.hpp"
#include <cstring>
#include <stdexcept>

static inline void copy_word(unsigned char *destination, const unsigned char *source)
{
    std::memcpy(destination, source, 4);
}
void *x_memcpy(void *destination, const void *source, int count)
{
    if (count < 0) throw std::invalid_argument("negative memory copy size");
    if (!count || destination == source) return destination;
    unsigned char *d = static_cast<unsigned char *>(destination);
    const unsigned char *s = static_cast<const unsigned char *>(source);
    if (reinterpret_cast<game_size_t>(d) < reinterpret_cast<game_size_t>(s)) {
        if ((reinterpret_cast<game_size_t>(s) | reinterpret_cast<game_size_t>(d)) & 3) {
            int prefix;
            if (((reinterpret_cast<game_size_t>(s) ^ reinterpret_cast<game_size_t>(d)) & 3) || count <= 3) prefix = count;
            else prefix = 4 - (reinterpret_cast<game_size_t>(s) & 3);
            count -= prefix;
            while (prefix--) *d++ = *s++;
        }
        int words = count / 4;
        while (words--) { copy_word(d, s); s += 4; d += 4; }
        int tail = count & 3;
        while (tail--) *d++ = *s++;
    } else {
        s += count;
        d += count;
        if ((reinterpret_cast<game_size_t>(s) | reinterpret_cast<game_size_t>(d)) & 3) {
            int tail;
            if (((reinterpret_cast<game_size_t>(s) ^ reinterpret_cast<game_size_t>(d)) & 3) || count <= 4) tail = count;
            else tail = reinterpret_cast<game_size_t>(s) & 3;
            count -= tail;
            while (tail--) *--d = *--s;
        }
        int words = count / 4;
        while (words--) { s -= 4; d -= 4; copy_word(d, s); }
        int tail = count & 3;
        while (tail--) *--d = *--s;
    }
    return destination;
}

#endif
