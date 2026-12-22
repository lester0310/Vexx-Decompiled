#include "game/Q_Collision.hpp"

class CLevel;
class CActor;

extern "C" {
void fn_8004FE84(const void* level, void* actors, const void* box, int mask);
}

class CCollisionSubspace
{
public:
    void SetActors(const CLevel& level, int mask);

    char pad[0x18];
    void* m_pBegin; // 0x18
    void* m_pEnd;   // 0x1C
};

void CCollisionSubspace::SetActors(const CLevel& level, int mask)
{
    m_pEnd = m_pBegin;
    fn_8004FE84(&level, &m_pBegin, this, mask);
}

extern "C" bool fn_80122884(void* self, const vector3* pt)
{
    (void)self;
    (void)pt;
    return true;
}
