extern "C" {
extern void* _g_JinxedGame;
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, int, int, int, int, int, int);
}

class CPlayerObject {
public:
    char pad[0x5b0];
    int m_livesIdx;

    void SetLivesLeft(int val);
};

void CPlayerObject::SetLivesLeft(int val) {
    SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, m_livesIdx, val, 0, 0, 1, 0);
}
