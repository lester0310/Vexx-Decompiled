// Vexx (GJXP51) - Mini games: the opponent, base part
// Range: 0x801F06C4 - 0x801F08D8 (532 bytes, 11 functions)
// Built with -mps-float. Owns .rodata 0x80287AA8-0x80287AAC, so the constants must stay literals.
#include "game/minigame_decls.hpp"

extern "C" {
// 0x801F06C4 (12 bytes)
int sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(Argument0_MiniGameCJinxedMiniGameAIGetMiniGameRef* argument0) {
    return argument0->field88->field940;
}

// 0x801F06D0 (60 bytes)
int __ct__Q28MiniGame17CJinxedMiniGameAIFUi(Enemy* self, int argument1) {
    __ct__11CBaseVexxAIFUi(self, argument1);
    self->field608 = reinterpret_cast<int>(&__vt__Q28MiniGame17CJinxedMiniGameAI);
    return reinterpret_cast<int>(self);
}

// 0x801F070C (140 bytes)
int fn_801F070C(MinigameAi* self) {
    int canAct = 0;
    JinxedMinigame* game = self->level->minigame;
    if (game->isPlaying && fn_8019E9F4(game) == 0 && !self->body->IsDead())
        canAct = 1;
    return canAct;
}

// 0x801F0798 (72 bytes)
void fn_801F0798(Enemy* self, int argument1) {
    if (self->field620 != 0) {
        self->field620->Slot5(self, argument1);
    }
}

// 0x801F07E0 (72 bytes)
void fn_801F07E0(Enemy* self, int argument1) {
    if (self->field620 != 0) {
        self->field620->Slot6(self, argument1);
    }
}

// 0x801F0828 (72 bytes)
void fn_801F0828(Enemy* self, int argument1) {
    if (self->field620 != 0) {
        self->field620->Slot7(self, argument1);
    }
}

// 0x801F0870 (48 bytes)
void __dt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFv(Argument0_fn_801F0870* argument0, int argument1) {
    argument0->field0 = reinterpret_cast<int>(&__vt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameState);
    __dt__Q213CStateMachine6CStateFv(argument0, argument1);
}

// 0x801F08A0 (4 bytes)
void HandleDamage__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFPQ28MiniGame17CJinxedMiniGameAIP6CActor() {
}

// 0x801F08A4 (4 bytes)
void HandleSuccessfulAttack__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFPQ28MiniGame17CJinxedMiniGameAIP13CPlayerObject() {
}

// 0x801F08A8 (4 bytes)
void HandleCollision__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFPQ28MiniGame17CJinxedMiniGameAIP6CActor() {
}

// 0x801F08AC (44 bytes)
void fn_801F08AC() {
    fn_801F0634(1, 65535);
}
}
