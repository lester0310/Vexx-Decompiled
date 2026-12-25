// Vexx (GJXP51) - Span Area 1: fn_8019a388
// Address: 0x8019A388 - 0x8019A3F4 (size 0x6C)
// Symbol: Setup__12CPlayerProxyFv (Setup__12CPlayerProxyFv)



extern "C" {
void* Player__6CLevelCFi(void* level, int index);
void Setup__6CActorFv(void* actor);
void fn_800D45D4(void* actor, int arg);
void fn_800D4588(void* actor, int arg);

void Setup__12CPlayerProxyFv(void* actor) {
    void* level = *(void**)((char*)actor + 0x58);
    void* player = Player__6CLevelCFi(level, 0);
    Setup__6CActorFv(actor);
    if (player != 0) {
        *(unsigned int*)((char*)actor + 0x34) &= ~8U;
    }
    fn_800D45D4(actor, 0);
    fn_800D4588(actor, 0);
}
}
