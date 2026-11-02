#include "game/level_internal.hpp"

class CGame
{
public:
    static void StartThreadedLevelLoad();
};

void CGame::StartThreadedLevelLoad()
{
}

void CLevel::RemoveFromRenderList(CActor& actor)
{
    unsigned short* pSlot = (unsigned short*)((char*)&actor + 0x2C);
    unsigned int slot = *pSlot;
    if (slot != 0)
    {
        *pSlot = 0;
        void** renderList = *(void***)((char*)this + 0x14C);
        if (renderList != 0)
        {
            renderList[slot] = 0;
        }
    }
}
