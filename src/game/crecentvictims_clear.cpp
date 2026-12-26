extern "C" {
void clear__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__Fv(void*);
}

class CRecentVictims {
public:
    char unknown0[0x10];
    char m_vector[1];

    void Clear();
};

void CRecentVictims::Clear() {
    clear__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__Fv(this);
    clear__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__Fv(m_vector);
}
