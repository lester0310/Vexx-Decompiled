extern "C" {
void fn_80252178(void*);
}

class CRecentVictims {
public:
    char unknown0[0x10];
    char m_vector[1];

    void Clear();
};

void CRecentVictims::Clear() {
    fn_80252178(this);
    fn_80252178(m_vector);
}
