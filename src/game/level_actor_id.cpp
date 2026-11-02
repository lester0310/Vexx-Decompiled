#include "game/level_internal.hpp"

/**
 * @brief CLevel::LastActorId (0x800524D4, 28 B)
 *
 * Returns the index of the last actor in the level's actor vector.
 */
extern "C" int fn_800524D4(const CLevel* self)
{
    const int* vectorPtr = (const int*)((const char*)self + 0xC0);
    int begin = vectorPtr[1];
    int end = vectorPtr[2];
    return ((end - begin) >> 2) - 1;
}
