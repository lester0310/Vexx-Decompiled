class CActor;

namespace x_std {
template <class T>
class allocator {};

template <class T, class Allocator = allocator<T> >
class vector {
public:
    void push_back(const T& val);
};
}

class CRecentPlayerAttacks {
public:
    char pad[0x10];
    x_std::vector<CActor*> m_victims;

    void AddRecentVictim(CActor* pVictim);
};

void CRecentPlayerAttacks::AddRecentVictim(CActor* pVictim) {
    m_victims.push_back(pVictim);
}
