extern "C" {
extern void* _g_JinxedGame;
int fn_80043CC8(void*, int);
}

class CPlayerObject {
public:
    char pad[0x5b0];
    int m_livesIdx;

    int LivesLeft();
};

int CPlayerObject::LivesLeft() {
    return fn_80043CC8(_g_JinxedGame, m_livesIdx);
}
