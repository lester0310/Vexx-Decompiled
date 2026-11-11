extern "C" {
void fn_801D3550(void*, void*);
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
    fn_801D3550(m_part1, m_target);
    fn_801D3550(m_part2, m_target);
}
}
