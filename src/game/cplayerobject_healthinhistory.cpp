extern "C" {
extern void* _g_JinxedGame;
int fn_80043CC8(void*, int);
}

class CPlayerObject {
public:
    char pad[0x5b4];
    int m_healthIdx;

    int HealthInHistory();
};

int CPlayerObject::HealthInHistory() {
    return fn_80043CC8(_g_JinxedGame, m_healthIdx);
}
