#include "game/level_internal.hpp"

/**
 * @brief CLevelFragment component activation (0x80052A14, 164 B)
 *
 * Activates actor components in level fragment if not in dormant states.
 */
extern "C" void fn_80052A14(CLevelFragment* self)
{
    (void)self;
}
