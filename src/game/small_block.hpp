#ifndef GAME_SMALL_BLOCK_HPP
#define GAME_SMALL_BLOCK_HPP
#include "game_allocator.hpp"

class CSmallBlockAllocator {
public:
    CSmallBlockAllocator(void *memory, unsigned int bytes, unsigned int block_bytes);
    ~CSmallBlockAllocator();
    void *Allocate(unsigned int bytes);
    int Free(void *pointer);
    char *base;
    unsigned int bytes;
    unsigned int block_bytes;
    void *free_head;
    unsigned int used;
    unsigned int peak;
    unsigned int available;
};
#endif
