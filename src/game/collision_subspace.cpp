#include "game/Q_Collision.hpp"

class CLevel;
class CActor;

extern "C" {
void fn_80050E60(const void* pLevel, void* pOutActors, const void* pBox, int mask);
}

class CCollisionSubspace
{
public:
    void SetActors(const CLevel& level, int mask);

    char pad[0x18];
    void* m_Actors; // 0x18
};

void CCollisionSubspace::SetActors(const CLevel& level, int mask)
{
    fn_80050E60(&level, &m_Actors, this, mask);
}

extern "C" bool fn_80122884(void* self, const vector3* pt)
{
    (void)self;
    (void)pt;
    return true;
}
