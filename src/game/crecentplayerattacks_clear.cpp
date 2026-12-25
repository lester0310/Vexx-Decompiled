extern "C" {
void clear__Q25x_std80vector_23CPlayerAttackDamageInfo_Q25x_std36allocator_23CPlayerAttackDamageInfo__Fv(void*);
void clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(void*);
}

class CRecentPlayerAttacks {
public:
    char pad[0x10];
    char m_vector[1];

    void Clear();
};

void CRecentPlayerAttacks::Clear() {
    clear__Q25x_std80vector_23CPlayerAttackDamageInfo_Q25x_std36allocator_23CPlayerAttackDamageInfo__Fv(this);
    clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(m_vector);
}
