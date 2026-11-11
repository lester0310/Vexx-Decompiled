class CPlayerObject {
public:
    char pad[0xa6c];
    unsigned int m_flags_a6c;

    void NoHeightTuningOnJump();
};

void CPlayerObject::NoHeightTuningOnJump() {
    m_flags_a6c &= ~2;
}
