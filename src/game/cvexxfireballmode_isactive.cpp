extern "C" {
extern void* _g_JinxedGame;
int fn_80156684(void*);
}

class CVexxFireBallMode {
public:
    int IsActive();
};

int CVexxFireBallMode::IsActive() {
    return fn_80156684(_g_JinxedGame);
}
