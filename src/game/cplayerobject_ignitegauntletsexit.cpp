extern "C" {
void fn_80167468(void*, int);
}

class CPlayerObject {
public:
    char pad[0xda0];
    char m_gauntlets[1];

    void IgniteGauntletsExit();
};

void CPlayerObject::IgniteGauntletsExit() {
    fn_80167468(m_gauntlets, 1);
}
