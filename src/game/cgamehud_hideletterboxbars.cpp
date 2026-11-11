extern "C" void fn_8015D5C4(void*);

class CGameHUD {
public:
    char pad[0x280];
    void* m_letterbox;

    void HideLetterBoxBars();
};

void CGameHUD::HideLetterBoxBars() {
    if (m_letterbox != 0) {
        fn_8015D5C4(m_letterbox);
    }
}
