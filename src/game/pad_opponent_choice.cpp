// Vexx (GJXP51) - Opponent in the pad game: choice of a pad
// Range: 0x801EF838 - 0x801EFB08 (720 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80287998-0x802879A0, so the constants must stay literals.
#include "game/enemies_mascot.hpp"
#include "game/player_climb.hpp"

extern "C" {
// 0x801EF838 (720 bytes)
int fn_801EF838(PadOpponent* self, int& jumps) {
    PadGame* game = sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(self);
    ClimbingPlayer* player = self->player;
    PadBoard* board = game->board;
    int from = game->padOfPlayer[player->number];
    if (from < 0)
        return -1;
    if (self->pad >= 0 && board->pads[self->pad].actor->isOn && from != self->pad)
        return self->pad;
    int freeCount = 0, usedCount = 0;
    int* near;
    // The end of the list goes through `near` first: retail loads it into a scratch register and copies it.
    IntList::Iterator last(board->pads[from].neighbours.end());
    near = last.p;
    int* end = near;
    for (near = board->pads[from].neighbours.begin(); near != end; ++near) {
        PadUser* user = board->pads[*near].user;
        if (board->pads[*near].actor->isOn && (!user || !user->IsStanding()))
            self->freePads[freeCount++] = *near;
        else
            self->usedPads[usedCount++] = *near;
    }
    if (freeCount > 0) {
        int best = -1;
        float bestAngle = 0.0f;
        for (int i = 0; i < freeCount; i++) {
            int number = self->freePads[i];
            if (best < 0) {
                best = number;
                bestAngle = distance(fn_800D5650(player, board->pads[best].actor));
            } else {
                float angle = distance(fn_800D5650(player, board->pads[number].actor));
                if (angle < bestAngle) {
                    best = number;
                    bestAngle = angle;
                }
            }
        }
        return best;
    }
    for (int i = 0; i < usedCount; i++) {
        int number = self->usedPads[i];
        int* end = board->pads[number].neighbours.end();
        for (near = board->pads[number].neighbours.begin(); near != end; ++near) {
            if (from != *near && board->pads[*near].actor->isOn && !board->pads[*near].user &&
                FlatDistance(board->pads[from].actor->position, board->pads[*near].actor->position) < 9.1f) {
                jumps = 1;
                return *near;
            }
        }
    }
    return -1;
}
}
