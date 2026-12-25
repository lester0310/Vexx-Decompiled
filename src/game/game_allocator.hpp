#ifndef GAME_GAME_ALLOCATOR_HPP
#define GAME_GAME_ALLOCATOR_HPP
typedef __SIZE_TYPE__ game_size_t;
typedef __PTRDIFF_TYPE__ game_ptrdiff_t; // a signed number that can hold a pointer
#ifdef TARGET_GC
#define VEXX_ALLOC_NOEXCEPT
#else
// The observed dispatch returns the backend result unchanged, including null.
#if __cplusplus >= 201103L
#define VEXX_ALLOC_NOEXCEPT noexcept
#else
#define VEXX_ALLOC_NOEXCEPT throw()
#endif
#endif

// Three virtual slots observed at vtable offsets 8, 16, and 24 on ProDG.
// The middle slot forwards a size and two diagnostic arguments.
class GameAllocatorBackend {
public:
    virtual void *allocate(game_size_t size) = 0;
    virtual void *allocate_debug(game_size_t size, const char *tag, int detail) = 0;
    virtual void release(void *pointer) = 0;
};
extern GameAllocatorBackend *_g_GameAllocator;

class CGameClassAllocator {
public:
    static void *operator new(game_size_t size) VEXX_ALLOC_NOEXCEPT;
    static void *operator new[](game_size_t size) VEXX_ALLOC_NOEXCEPT;
    static void operator delete(void *pointer);
};
#endif
