// Vexx (GJXP51) - Span Area 1: fn_8019ee44
// Address: 0x8019EE44 - 0x8019EE80 (size 0x3C)
// Symbol: AttackModeToAttackStrLevel__Q28MiniGame16CMiniGameRefereeCFPC13CPlayerObject (AttackModeToAttackStrLevel__Q28MiniGame16CMiniGameRefereeCFPC13CPlayerObject)



extern "C" {
int AttackModeToAttackStrLevel__Q28MiniGame16CMiniGameRefereeCFPC13CPlayerObject(void *unused, void *entry) {
    unsigned int value = 0;
    unsigned int *valuePointer = *(unsigned int **)((char *)entry + 0x144);
    if (valuePointer != 0)
        value = *valuePointer;

    int ret = 0;
    if (value - 0x39U <= 2) {
        ret = 1;
    } else if (value == 0x3D) {
        ret = 2;
    }
    return ret;
}
}
