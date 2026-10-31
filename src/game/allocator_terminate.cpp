#include "allocator_lifecycle.hpp"
extern "C" void TerminateGameAllocator()
{
    if (_g_GameAllocator) EndGameAllocators();
}
