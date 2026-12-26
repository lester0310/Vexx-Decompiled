// Vexx (GJXP51) - x_std: the functions that the game's own C++ library uses for memory
// Owns .rodata 0x80258D64-0x80258D98 and .data 0x8029CB58-0x8029CB60. A file of its own without code: retail has a second copy of the
// strings of x_debug.hpp in front of those of x_std_string.cpp, one for each source file. INFERRED: the file name.
#include "game/x_vector.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80258D64[] = "../x_files/x_debug.hpp";
extern const char lbl_80258D7C[] = "OS HALTED in DebugHalt()\n";

// InstallVexxAllocators sets both. While they are 0, the containers use new and delete.
void* (*x_std::x_std_allocator_function)(unsigned int) = 0;
void (*x_std::x_std_deallocator_function)(void*) = 0;
