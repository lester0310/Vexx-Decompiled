extern "C" {
void Set__Q210CGeneralAi7CTargetFRC7vector3(void*, void*);
}

namespace Bosses {
class CSumo {
public:
    char pad[0x53c];
    char m_part1[0x558 - 0x53c];
    char m_part2[0x5d8 - 0x558];
    char m_target[1];

    void AdvanceAttackMode();
};

void CSumo::AdvanceAttackMode() {
    Set__Q210CGeneralAi7CTargetFRC7vector3(m_part1, m_target);
    Set__Q210CGeneralAi7CTargetFRC7vector3(m_part2, m_target);
}
}
