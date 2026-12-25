// Vexx (GJXP51) - Opponent in the pad game: setup
// Range: 0x801F0538 - 0x801F06C4 (396 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x80287A74-0x80287A7C, so the constants must stay literals.
#include "game/enemies_mascot.hpp"
#include "game/player_climb.hpp"

extern "C" {
// 0x801F0538 (252 bytes)
int fn_801F0538(PadOpponent* self) {
    ClimbingPlayer* player = self->player;
    const float shortest = 0.45f;
    if (player && IsPlayerStunned__Q28MiniGame16CMiniGameRefereeCFP6CActor(self->level->player, player) && player->ModeTime() > shortest && x_rand2__Fii(0, 29) == 0) {
        TimedActions& actions = self->actions;
        if (!actions.IsEmpty())
            actions.Clear();
        float now = 0.0f;
        actions.Add(TimedAction(1, now));
        actions.Add(TimedAction(9, now));
        return 1;
    }
    return 0;
}

// 0x801F0634 (40 bytes)
void fn_801F0634(int construct, int priority) {
    if (priority != 65535)
        return;
    if (construct == 0)
        return;
    lbl_8031ED20 = 0;
}

// 0x801F065C (48 bytes)
void __dt__Q28MiniGame17CJinxedMiniGameAIFv(PadOpponent* self, int mode) {
    self->table = __vt__Q28MiniGame17CJinxedMiniGameAI;
    __dt__11CBaseVexxAIFv(self, mode);
}

// 0x801F068C (56 bytes)
void fn_801F068C(PadOpponent* self) {
    Setup__6CActorFv(self);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 524288);
}
}
