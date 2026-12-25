extern "C" {
extern void* _g_JinxedGame;
int HistoryItemValue__5CGameFUi(void*, int);
}

class CPlayerObject {
public:
    char pad[0x5b4];
    int m_healthIdx;

    int HealthInHistory();
};

int CPlayerObject::HealthInHistory() {
    return HistoryItemValue__5CGameFUi(_g_JinxedGame, m_healthIdx);
}
