#ifndef GAME_VEXX_ALLOCATOR_HPP
#define GAME_VEXX_ALLOCATOR_HPP
// CVexxGameAllocator: the allocator behind _g_GameAllocator. Class and method names are from the PS2 build. It has no members:
// the two pools are separate variables.

#pragma interface  // VexxAllocator.cpp writes the method table

class CVexxGameAllocator {
public:
    virtual void *New(unsigned int size);                               // 1
    virtual void *New(unsigned int size, const char *tag, int detail);  // 2
    virtual void Delete(void *pointer);                                 // 3
    virtual void ShowStatistics();                                      // 4
    virtual void Flush();                                               // 5
};

#endif
