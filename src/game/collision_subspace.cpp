#include "game/Q_Collision.hpp"

class CLevel;
class CActor;

namespace Intersection {
    class CBox;
}

template <class T>
class CQuickVector;

extern "C" {
void ListCollidingActors__6CLevelCFR22CQuickVector<P6CActor>RCQ212Intersection4CBoxi(
    const CLevel* pLevel,
    void* pOutActors,
    const void* pBox,
    int mask
);
float x_sqrt__Ff(float);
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
    ListCollidingActors__6CLevelCFR22CQuickVector<P6CActor>RCQ212Intersection4CBoxi(
        &level,
        &m_Actors,
        this,
        mask
    );
}

extern "C" bool fn_80122884(void* self, const vector3* pt)
{
    (void)self;
    (void)pt;
    return true;
}
