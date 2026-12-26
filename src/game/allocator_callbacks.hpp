#ifndef GAME_ALLOCATOR_CALLBACKS_HPP
#define GAME_ALLOCATOR_CALLBACKS_HPP
#include "game_allocator.hpp"
#ifdef TARGET_GC
enum { allocator_header_size = 4 };
#else
#include <cstddef>
enum { allocator_header_size = alignof(std::max_align_t) };
#endif

typedef void *(*GameAllocationCallback)(unsigned int);
typedef void (*GameReleaseCallback)(void *);
extern GameAllocationCallback lbl_8029CB70;
extern GameReleaseCallback _deallocator_function;
void set_string_allocator(GameAllocationCallback, GameReleaseCallback);

// Pools are opaque at this callback boundary; their layouts are in bucket_pool.hpp.
extern void *(*lbl_802A6668)(unsigned int, const char *, int);
extern void *lbl_802A79D8;
extern void *lbl_802A79DC;
extern "C" {
void *fn_801597B0(unsigned int size);
void fn_80159810(void *pointer);
void *fn_80159860(unsigned int size);
void fn_801598C0(void *pointer);
void *New__18CVexxGameAllocatorFUi(void *context, unsigned int size);
void *New__18CVexxGameAllocatorFUiPCci(void *context, unsigned int size, const char *tag, int detail);
void Delete__18CVexxGameAllocatorFPv(void *context, void *pointer);
void *__nwa__FUiPCci(unsigned int size, const char *tag, int detail);
void *New__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FUi(void *pool, unsigned int total_size);
void Delete__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FPv(void *pool, void *allocation);
}
#endif
