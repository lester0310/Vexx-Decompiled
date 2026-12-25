// Vexx (GJXP51) - Span Area 1: bosses_csumo2
// Address: 0x801B3C10 - 0x801B3C8C (size 0x7C)
// Symbol: Bosses::CSumo2::EnterThrowRock (EnterThrowRock)

extern "C" {
extern const float lbl_80281EBC;
void ResetTargets__10CGeneralAiFv(void*);
void* Player__6CLevelCFi(void*, int);
void fn_801D3518(void*, void*);

void EnterPreAttackMode__Q26Bosses5CSumoFv(char* self) {
    char* physics = *(char**)(self + 0x144);
    bool hasPhysics = (physics != 0);
    if (hasPhysics) {
        *(int*)(physics + 0x24) = 1;
    }

    char* target = self + 0x558;
    ResetTargets__10CGeneralAiFv(self);
    *(float*)(self + 0x384) = lbl_80281EBC;
    void* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    fn_801D3518(target, player);
}
}
