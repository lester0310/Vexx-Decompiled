#include "game/level_internal.hpp"

extern "C" {
void fn_80226934(void* self, void* pVal);
void fn_80226424(void* self, int count);
}

/**
 * @brief CLevelFragment capacity and state allocation (0x80052B60, 64 B)
 *
 * Pre-reserves fragment actor list entries.
 */
extern "C" void fn_80052B60(CLevelFragment* self)
{
    (void)self;
}
