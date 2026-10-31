#include "game_allocator.hpp"

// Original fallback consumes the size in r3; other argument registers are not
// initialized by these wrappers. Keep this observed call boundary explicit.
extern void *game_allocate_bytes(game_size_t size) __asm__("__nwa__FUiPCci");

void *CGameClassAllocator::operator new(game_size_t size) VEXX_ALLOC_NOEXCEPT
{
    if (!_g_GameAllocator) return game_allocate_bytes(size);
    return _g_GameAllocator->allocate(size);
}

void *CGameClassAllocator::operator new[](game_size_t size) VEXX_ALLOC_NOEXCEPT
{
    if (!_g_GameAllocator) return game_allocate_bytes(size);
    return _g_GameAllocator->allocate(size);
}

void CGameClassAllocator::operator delete(void *pointer)
{
    if (!_g_GameAllocator) {
        if (pointer) delete[] static_cast<char *>(pointer);
    } else {
        _g_GameAllocator->release(pointer);
    }
}
