class CActor;

extern "C" {
void* fn_80250748(void* first, void* last, const void* val);
}

struct VictimVector {
    void* unk0;
    CActor** first;
    CActor** last;
};

class CRecentPlayerAttacks {
public:
    char pad[0x10];
    VictimVector m_victims;

    bool HasRecentVictim(CActor* victim);
};

bool CRecentPlayerAttacks::HasRecentVictim(CActor* victim)
{
    const VictimVector* v = &m_victims;
    return fn_80250748(v->first, v->last, &victim) != v->last;
}
