extern "C" {
extern void* _g_JinxedGame;
int VexxPowerIsOn__11CJinxedGameCFv(void*);
}

class CVexxFireBallMode {
public:
    int IsActive();
};

int CVexxFireBallMode::IsActive() {
    return VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame);
}
