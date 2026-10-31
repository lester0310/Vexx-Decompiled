#include "allocator_lifecycle.hpp"
extern "C" void *MakeGameAllocator() { return _vexx_allocator; }
extern "C" void TestGameAllocator() {}
