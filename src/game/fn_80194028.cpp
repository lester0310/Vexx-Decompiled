// Vexx (GJXP51)
extern "C" {
void StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(void* self, int arg);

void GroundBlastSetup__13CPlayerObjectFR6CActor(char* self) {
    StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(self, 8);
    *(int*)(self + 0xB10) = 0;
}
}
