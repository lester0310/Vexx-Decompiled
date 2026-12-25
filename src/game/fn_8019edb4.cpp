// Vexx (GJXP51)
extern "C" {
bool IsPlayerKnockedBack__Q28MiniGame16CMiniGameRefereeCFP6CActor(void* dummy, char* actor) {
    char* target = *(char**)(actor + 0x144);
    int val = target ? *(int*)target : 0;
    return val == 0x66;
}
}
