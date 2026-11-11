extern "C" {
void fn_80250444(void*);
void fn_8022599C(void*);
}

class CRecentPlayerAttacks {
public:
    char pad[0x10];
    char m_vector[1];

    void Clear();
};

void CRecentPlayerAttacks::Clear() {
    fn_80250444(this);
    fn_8022599C(m_vector);
}
