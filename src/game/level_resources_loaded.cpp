#include "game/level_internal.hpp"

extern "C" {
extern void* _g_Game;
}

/**
 * @brief CLevel::ResourcesHaveBeenLoaded (0x80052574, 52 B)
 *
 * Verifies that all level resources have completed loading.
 */
extern "C" int fn_80052574(const CLevel* self)
{
    void* game = _g_Game;
    if (game != 0)
    {
        void* pSub = *(void**)((char*)game + 0x9C);
        if (pSub != 0)
        {
            int check = *(int*)((char*)pSub + 0x1C);
            if (check != 0)
            {
                int state = *(int*)((const char*)self + 0x310);
                return (state == 0xB) ? 0 : 1;
            }
        }
    }
    return 1;
}
