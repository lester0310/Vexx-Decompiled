// Vexx (GJXP51) - Mini games: the opponent, modes
// Range: 0x801F08D8 - 0x801F0ED0 (1528 bytes, 7 functions)
// Built with -mps-float. Owns .rodata 0x80287B1C-0x80287B50 and .bss 0x8031ED24-0x8031ED30, so the constants must stay literals.
#include "game/minigame_decls.hpp"

extern "C" {
// 0x801F08D8 (620 bytes)
int fn_801F08D8(AiChaseMode* self, MinigameAi* ai) {
    JinxedMinigame* game = aiGetMinigame(ai);
    if (ai->steps.HasSteps())
        return 0;
    if (fn_80198354(ai->body)) {
        clearSteps(ai->steps);
        AiSteps_Add(&ai->steps, AiStep(0, 0.1f));
    } else if (!fn_801F0538(ai) && !IsPlayerStunned__Q28MiniGame16CMiniGameRefereeCFP6CActor(game, ai->body)) {
        AiBody* body = ai->body;
        if (!body->isIt)
            return 0;
        AiBody* target = AiTarget_Get(&ai->target);
        if (target && target->IsTarget()) {
            float distance = aiFlatDistanceSquared(body, target);
            if (aiSquare(3.5f) < distance && distance < aiSquare(5.0f)) {
                if (aiAbs(fn_800D5650(body, target)) < 0.20943952f) {
                    AiBody* rival = game->rival;
                    if (rival) {
                        float angle = aiAbs(fn_800D5650(body, rival));
                        if (angle > 1.527163f && angle < 1.6144296f) {
                            MoveTo__11CBaseVexxAIFRC7vector3(ai, &target->position);
                            ai->speed = lbl_8027D4E4;
                            AiSteps_Add(&ai->steps, AiStep(7, 0.1f));
                            AiSteps_Add(&ai->steps, AiStep(0, 0.25f));
                            return 0;
                        }
                    }
                }
            }
        }
        if (fn_801F0B44(self, ai))
            return ai->modes->second;
        fn_801F0F94(self, ai);
        if (target) {
            fn_8019A6A0(ai, &target->position);
            ai->speed = lbl_8027D4E4;
        }
    }
    return 0;
}

// 0x801F0B44 (268 bytes)
int fn_801F0B44(AiChaseMode* self, MinigameAi* ai) {
    JinxedMinigame* game = aiGetMinigame(ai);
    AiBody* body = ai->body;
    AiBody* chased = game->chased;
    static float reach = aiSquare(0.85f);
    if (aiFlatDistanceSquared(body, chased) < reach) {
        int count = game->entryCount;
        for (int i = 0; i < count; ++i) {
            AiPawn* pawn = game->entries[i]->pawn;
            bool valid = pawn != 0;
            if (valid) {
                AiBody* chased = game->chased;
                if (chased == AiTarget_Get(&pawn->target))
                    return 0;
            }
        }
        if (x_rand2__Fii(0, 3))
            return 1;
    }
    return 0;
}

// 0x801F0C50 (448 bytes)
int Update__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHoldFfP13CStateMachine(AiChaseMode* self, MinigameAi* ai) {
    AiBody* chased = aiGetMinigame(ai)->chased;
    AiBody* body = ai->body;
    if (!chased->isIt || !body->isIt) {
        ai->speed = lbl_8027D4E0;
        if (x_rand2__Fii(0, 99) < 69) {
            AiSteps_Add(&ai->steps, AiStep(0, 0.35f));
            AiSteps_Add(&ai->steps, AiStep(9, 0.0f));
        } else if (!body->isIt) {
            AiSteps_Add(&ai->steps, AiStep(2, 0.0f));
        }
    } else if (x_rand2__Fii(0, 99) < 60) {
        AiSteps_Add(&ai->steps, AiStep(0, 0.25f));
        AiSteps_Add(&ai->steps, AiStep(9, 0.0f));
        ai->speed = lbl_8027D4E0;
    } else {
        ai->speed = lbl_8027D4E0;
        addThreeSteps(ai->steps, 1, 0.1f);
    }
    return ai->modes->first;
}

// 0x801F0E10 (40 bytes)
void fn_801F0E10(int argument0, int argument1) {
    if (argument1 != 65535) {
        return;
    }
    if (argument0 == 0) {
        return;
    }
    lbl_8031ED30 = 0;
}

// 0x801F0E38 (40 bytes)
void fn_801F0E38(Enemy* self) {
    SetState__13CStateMachineFPQ213CStateMachine6CState(self, self->field632->field0);
}

// 0x801F0E60 (64 bytes)
int __ct__Q28MiniGame12CRingsGameAIFv(Enemy* self) {
    __ct__Q28MiniGame17CJinxedMiniGameAIFUi(self, 2);
    self->field608 = reinterpret_cast<int>(&lbl_802D12C0);
    return reinterpret_cast<int>(self);
}

// 0x801F0EA0 (48 bytes)
void __dt__Q28MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_Fv(Enemy* self, int argument1) {
    self->field608 = reinterpret_cast<int>(&lbl_802D12C0);
    __dt__Q28MiniGame17CJinxedMiniGameAIFv(self, argument1);
}
}
