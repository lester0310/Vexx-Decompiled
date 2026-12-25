// Vexx (GJXP51) - Span Area 1: fn_801bccf0
// Address: 0x801BCCF0 - 0x801BCD3C (size 0x4C)
// Symbol: EnterAttackOrNextBestMode__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraithFv (EnterAttackOrNextBestMode__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraithFv)



extern "C" {
void *Player__6CLevelCFi(void *, int);
void fn_801D3518(void *, void *);
void EnterAttackOrNextBestMode__17CBaseShadowWraithFv(void *);

void EnterAttackOrNextBestMode__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraithFv(void *self) {
    void *level = *(void **)((char *)self + 0x58);
    void *target = (char *)self + 0x520;
    void *player = Player__6CLevelCFi(level, 0);
    fn_801D3518(target, player);
    EnterAttackOrNextBestMode__17CBaseShadowWraithFv(self);
}
}
