extern "C" {
extern void* _g_JinxedGame;
void fn_80043B9C(void*, int, int, int, int, int, int);
}

class CPlayerObject {
public:
    char pad[0x5b4];
    int m_healthIdx;

    void SetHealthInHistory(int val);
};

void CPlayerObject::SetHealthInHistory(int val) {
    fn_80043B9C(_g_JinxedGame, m_healthIdx, val, 0, 0, 1, 0);
}
