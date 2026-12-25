extern "C" void Hide__14CLetterBoxBarsFv(void*);

class CGameHUD {
public:
    char pad[0x280];
    void* m_letterbox;

    void HideLetterBoxBars();
};

void CGameHUD::HideLetterBoxBars() {
    if (m_letterbox != 0) {
        Hide__14CLetterBoxBarsFv(m_letterbox);
    }
}
