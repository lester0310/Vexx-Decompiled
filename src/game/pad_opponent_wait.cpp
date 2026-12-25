// Vexx (GJXP51) - Opponent in the pad game: wait and jump
// Range: 0x801EFB08 - 0x801F01FC (1780 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x802879A0-0x802879C8, so the constants must stay literals.
#include "game/enemies_mascot.hpp"
#include "game/player_climb.hpp"

extern "C" {
// 0x801EFB08 (1460 bytes)
int Update__Q38MiniGame15CFallAwayGameAI17CStateChaseTargetFfP13CStateMachine(PadWait* self, PadOpponent* opponent, float elapsed) {
    ClimbingPlayer* player = opponent->player;
    PadGame* game = sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(opponent);
    PadBoard* board = game->board;
    int from = game->padOfPlayer[player->number];
    const float low = -0.001f;
    if ((!opponent->HasActions() && IsLow(player->position.y, low)) || (from >= 0 && board->pads[from].actor->position.y < low)) {
        fn_801F00BC(self, opponent);
        return 0;
    }
    if (player->carried == 0 && opponent->HasActions()) {
        int pad = opponent->pad;
        if (!board->pads[pad].actor->isOn) {
            const PadList& pads = board->pads;
            pad = 0;
            float best = FlatDistance(player, pads[0].actor);
            int count = pads.Count();
            for (int i = 1; i < count; i++) {
                if (pads[i].actor->isOn) {
                    float distance = FlatDistance(player, pads[i].actor);
                    if (distance < best) {
                        best = distance;
                        pad = i;
                    }
                }
            }
        }
        const Vec3& place = board->pads[pad].actor->Position();
        MoveTo__11CBaseVexxAIFRC7vector3(opponent, place);
        opponent->speed = FlatDistance(player, place) > lbl_8031ED18 ? lbl_8027D4E4 : lbl_8027D4E0;
        return 0;
    }
    if (opponent->HasActions())
        return 0;
    bool waited = false;
    if (self->time >= 0.0f) {
        self->time += elapsed;
        if (self->time < 0.2f)
            return 0;
        waited = true;
        self->time = -1.0f;
    }
    int jumps = 0;
    int next = fn_801EF838(opponent, jumps);
    if (from >= 0 && !board->pads[from].actor->isOn) {
        fn_801F00BC(self, opponent);
        return 0;
    }
    if (next < 0) {
        opponent->speed = lbl_8027D4E0;
        return 0;
    }
    if (next == opponent->pad && !waited) {
        opponent->speed = lbl_8027D4E4;
        if (jumps)
            opponent->actions.Add(TimedAction(0, FlatDistance(player, board->pads[opponent->pad].actor) * 0.0625f));
        return 0;
    }
    int previous = opponent->pad;
    opponent->previousPad = previous;
    opponent->pad = next;
    const Vec3& place = board->pads[next].actor->Position();
    if (jumps) {
        MoveTo__11CBaseVexxAIFRC7vector3(opponent, place);
        opponent->speed = lbl_8027D4E4;
        opponent->actions.Add(TimedAction(0, FlatDistance(player, place) * 0.0625f));
        return 0;
    }
    if (previous >= 0) {
        const float slow = 0.1f;
        Vec3 way = place;
        const Vec3& direction = opponent->direction;
        way -= board->pads[previous].actor->Position();
        way.y = 0.0f;
        NormalizeOrGrow(way);
        if (x_acos__Ff(Dot(way, direction)) > 0.5235988f) {
            if (opponent->speed > slow) {
                self->time = 0.0f;
                MoveTo__11CBaseVexxAIFRC7vector3(opponent, place);
                opponent->speed = slow;
                return 0;
            } else {
                MoveTo__11CBaseVexxAIFRC7vector3(opponent, place);
                opponent->speed = slow;
                return 0;
            }
            return 0;
        }
    }
    MoveTo__11CBaseVexxAIFRC7vector3(opponent, place);
    opponent->speed = lbl_8027D4E4;
    return 0;
}

// 0x801F00BC (320 bytes)
void fn_801F00BC(PadWait*, PadOpponent* opponent) {
    ClimbingPlayer* player = opponent->player;
    PadBoard* board = sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(opponent)->board;
    const PadList& pads = board->pads;
    int nearest = 0;
    float best = FlatDistance(player, pads[0].actor);
    int count = pads.Count();
    for (int i = 1; i < count; i++) {
        if (pads[i].actor->isOn) {
            float distance = FlatDistance(player, pads[i].actor);
            if (distance < best) {
                best = distance;
                nearest = i;
            }
        }
    }
    opponent->previousPad = opponent->pad;
    opponent->pad = nearest;
    MoveTo__11CBaseVexxAIFRC7vector3(opponent, board->pads[nearest].actor->Position());
    opponent->speed = lbl_8027D4E4;
    opponent->actions.Add(TimedAction(0, best * 0.0625f));
}
}
