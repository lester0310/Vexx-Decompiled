extern "C" {
extern void* _g_JinxedGame;
void fn_80043B9C(void*, int, int, int, int, int, int);
}

class CPlayerObject {
public:
    char pad[0x5b0];
    int m_livesIdx;

    void SetLivesLeft(int val);
};

void CPlayerObject::SetLivesLeft(int val) {
    fn_80043B9C(_g_JinxedGame, m_livesIdx, val, 0, 0, 1, 0);
}
