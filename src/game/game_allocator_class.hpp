#ifndef GAME_GAME_ALLOCATOR_CLASS_HPP
#define GAME_GAME_ALLOCATOR_CLASS_HPP
// CGameAllocator: what a game must have behind _g_GameAllocator. CVexxGameAllocator (vexx_allocator.hpp) is the one of Vexx, with the same slots.
// Class and method names are from the PS2 build. game_allocator.hpp has a shorter form of it, GameAllocatorBackend.

#pragma interface  // game_controllers_front.cpp writes the method table (0x802A8340)

class CGameAllocator {
public:
    virtual void* New(unsigned int size) = 0;                               // 1
    virtual void* New(unsigned int size, const char* tag, int detail) = 0;  // 2
    virtual void Delete(void* pointer) = 0;                                 // 3
    virtual void ShowStatistics();                                          // 4
    virtual void Flush() = 0;                                               // 5
};

#endif
