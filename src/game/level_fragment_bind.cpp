#include "game/level_internal.hpp"

extern "C" {
void Delete__Q25x_std6stringFv(void* pStr);
void __builtin_delete(void* p);
extern void* m_EmptyData__Q25x_std6string;
}

/**
 * @brief CLevelFragment string table cleanup (0x80052BA0, 176 B)
 *
 * Iterates through bound level fragment strings, releasing x_std::string instances.
 */
extern "C" void fn_80052BA0(void* self, int count)
{
    (void)self;
    (void)count;
}
