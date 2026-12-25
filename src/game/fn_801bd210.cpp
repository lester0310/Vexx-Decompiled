// Vexx (GJXP51)
extern "C" {
void* Player__6CLevelCFi(void* level, int idx);
void SetTargets__10CGeneralAiFP6CActor(void* self, void* player);

void EnterApproachMode__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFv(char* self) {
    void* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    SetTargets__10CGeneralAiFP6CActor(self, player);
}
}
