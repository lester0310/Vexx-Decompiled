class CPlayerObject {
public:
    char pad[0x890];
    int m_battleCam;

    void BattleCamOn();
};

void CPlayerObject::BattleCamOn() {
    m_battleCam = 1;
}
