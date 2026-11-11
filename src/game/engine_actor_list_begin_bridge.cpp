class CFog {
public:
    char* m_ptr;

    void SetThickness(char* ptr);
};

void CFog::SetThickness(char* ptr) {
    m_ptr = ptr + 8;
}
