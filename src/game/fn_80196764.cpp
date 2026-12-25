extern "C" {
extern unsigned int lbl_802A7A04;
extern void* _g_JinxedGame;

int VexxPowerLevel__11CJinxedGameCFv(void* game);
int VexxPowerLimit__11CJinxedGameCFv(void* game);

void HandleFlyModeJustStarted__13CPlayerObjectFff(void* actor)
{
    if (lbl_802A7A04 == 0)
        return;

    int current = VexxPowerLevel__11CJinxedGameCFv(_g_JinxedGame);
    int limit = VexxPowerLimit__11CJinxedGameCFv(_g_JinxedGame);
    if (current >= limit)
        return;

    char* p = static_cast<char*>(actor);
    void* physics = *reinterpret_cast<void**>(p + 0x144);
    unsigned int type = physics != 0
        ? *reinterpret_cast<unsigned int*>(physics)
        : 0;

    typedef void (*Callback)(void*, int);
    if (type == 0x1B) {
        char* vtable = *reinterpret_cast<char**>(p + 0x260);
        short thisOffset = *reinterpret_cast<short*>(vtable + 0x260);
        Callback callback = *reinterpret_cast<Callback*>(vtable + 0x264);
        callback(p + thisOffset, 1);
    } else {
        char* vtable = *reinterpret_cast<char**>(p + 0x260);
        short thisOffset = *reinterpret_cast<short*>(vtable + 0x260);
        Callback callback = *reinterpret_cast<Callback*>(vtable + 0x264);
        callback(p + thisOffset, 0x1B);
    }
}
}
