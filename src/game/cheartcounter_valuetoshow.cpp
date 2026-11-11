extern "C" {
extern void* _g_JinxedGame;
int fn_801567AC(void*);
}

class CHeartCounter {
public:
    int ValueToShow();
};

int CHeartCounter::ValueToShow() {
    return fn_801567AC(_g_JinxedGame);
}
