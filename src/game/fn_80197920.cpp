typedef void (*VFn1)(void*, int);
struct VTableEntry1 {
    short delta;
    short dummy;
    VFn1 fn;
};

extern "C" {
extern void* _g_JinxedGame;
int VexxPowerIsOn__11CJinxedGameCFv(void*);

int AttemptToHandleFlareKick__13CPlayerObjectFv(char* self) {
    char* s = self;
    do {
        int arg = VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame) ? 0xd3 : 0x5b;
        char* vtable = *(char**)(s + 0x260);
        VTableEntry1* entry = (VTableEntry1*)(vtable + 0x260);
        entry->fn(s + entry->delta, arg);
    } while (0);
    return 1;
}
}
