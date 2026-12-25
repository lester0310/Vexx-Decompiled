// Vexx (GJXP51) - Span Area 1: fn_8019edd8
// Address: 0x8019EDD8 - 0x8019EE44 (size 0x6C)
// Symbol: DetermineAttackResult__Q28MiniGame16CMiniGameRefereeCFP13CPlayerObjectP13CPlayerObject (DetermineAttackResult__Q28MiniGame16CMiniGameRefereeCFP13CPlayerObjectP13CPlayerObject)



extern "C" {
int AttackModeToAttackStrLevel__Q28MiniGame16CMiniGameRefereeCFPC13CPlayerObject(void* self, int arg);

int DetermineAttackResult__Q28MiniGame16CMiniGameRefereeCFP13CPlayerObjectP13CPlayerObject(void* self, int a, int b) {
    int v1 = AttackModeToAttackStrLevel__Q28MiniGame16CMiniGameRefereeCFPC13CPlayerObject(self, a);
    int v2 = AttackModeToAttackStrLevel__Q28MiniGame16CMiniGameRefereeCFPC13CPlayerObject(self, b);
    if (v1 != 0 && v2 != 0) {
        if (v1 == v2)
            goto ret0;
        if (v1 > v2)
            return 1;
    }
    return 2;
ret0:
    return 0;
}
}
