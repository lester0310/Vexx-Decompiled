extern "C" {
void Activate__17CVexxFireBallModeFi(void*, int);
}

class CPlayerObject {
public:
    char pad[0xda0];
    char m_gauntlets[1];

    void IgniteGauntletsExit();
};

void CPlayerObject::IgniteGauntletsExit() {
    Activate__17CVexxFireBallModeFi(m_gauntlets, 1);
}
