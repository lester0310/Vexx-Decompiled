class CPlayerObject {
public:
    char pad[0xd80];
    int m_firstPersonOff;

    void FirstPersonOff();
};

void CPlayerObject::FirstPersonOff() {
    m_firstPersonOff = 1;
}
