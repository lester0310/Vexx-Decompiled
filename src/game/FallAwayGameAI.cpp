// Vexx (GJXP51) - MiniGame::CFallAwayGameAI: the opponent in the game with the pads that fall away
// Range: 0x801EF838 - 0x801F0538 (3328 bytes, 15 functions). The file name is from the PS2 build.
// Built with -mps-float. Owns .rodata 0x80287928-0x80287A04, so the constants must stay literals.
#include "game/enemies_mascot.hpp"
#include "game/player_climb.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80287928[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80287954[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80287970[] = "Filename not saved in release builds.";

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
                bestAngle = distance(YawTo__6CActorCFRC6CActor(player, board->pads[best].actor));
            } else {
                float angle = distance(YawTo__6CActorCFRC6CActor(player, board->pads[number].actor));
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

// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_802879C8[] = "Blocking on an async load for CRC=%x.\n";

// 0x801F01FC (60 bytes)
void fn_801F01FC(int construct, int priority) {
    if (priority != 65535)
        return;
    if (construct == 0)
        return;
    lbl_8031ED14 = 0;
    lbl_8031ED18 = Square(0.25f);
}

// 0x801F0238 (40 bytes)
void fn_801F0238(PadOpponent* self) {
    SetState__13CStateMachineFPQ213CStateMachine6CState(self, *self->wait);
}

// 0x801F0260 (128 bytes)
PadOpponent* __ct__Q28MiniGame15CFallAwayGameAIFv(PadOpponent* self) {
    __ct__Q28MiniGame17CJinxedMiniGameAIFUi(self, 1);
    self->table = __vt__Q28MiniGame15CFallAwayGameAI;
    createList(&self->freePads, 64, 0, ListAllocator());
    createList(&self->usedPads, 64, 0, ListAllocator());
    self->pad = -1;
    self->previousPad = -1;
    return self;
}

// 0x801F02E0 (92 bytes)
void __dt__Q28MiniGame15CFallAwayGameAIFv(PadOpponent* self, int mode) {
    self->table = __vt__Q28MiniGame15CFallAwayGameAI;
    destroyList(&self->usedPads, 2);
    destroyList(&self->freePads, 2);
    __dt__Q28MiniGame17CJinxedMiniGameAIFv(self, mode);
}

// Constants that only functions removed by the linker used. INFERRED: their type.
extern const float lbl_802879F4 = 0.0f;
extern const float lbl_802879F8 = -1.0f;

// 0x801F033C (96 bytes)
void Setup__Q28MiniGame15CFallAwayGameAIFv(PadOpponent* self) {
    PadWait* wait = static_cast<PadWait*>(operator new(12));
    wait->time = -1.0f;
    wait->table = __vt__Q38MiniGame15CFallAwayGameAI17CStateChaseTarget;
    wait->word8 = -1.0f;
    AddState__13CStateMachineFUiPQ213CStateMachine6CState(self, 0, wait);
}

// 0x801F039C (112 bytes)
void fn_801F039C(PadOpponent* self) {
    PadGame* game = sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(self);
    game->padOfPlayer[self->player->number] = -1;
    link__t8safe_ptr1Z6CActorP6CActor(&self->target, 0);
    self->speed = lbl_8027D4E0;
    self->pad = -1;
    self->previousPad = -1;
    fn_801F04F8(*self->wait);
}

// 0x801F040C (128 bytes)
int fn_801F040C(PadOpponent* self) {
    int isOut = 0;
    if (sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(self)->hasStarted != 0) {
        PadGame* game = sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(self);
        isOut = 0;
        if (fn_8019E9F4(game) == 0)
            isOut = sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(self)->IsOut(self->player) == 0;
    }
    return isOut;
}

// 0x801F048C (48 bytes)
void __dt__Q38MiniGame15CFallAwayGameAI17CStateChaseTargetFv(PadWait* self, int mode) {
    self->table = __vt__Q38MiniGame15CFallAwayGameAI17CStateChaseTarget;
    __dt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFv(self, mode);
}

// 0x801F04BC (56 bytes)
void Setup__Q38MiniGame15CFallAwayGameAI17CStateChaseTargetFP13CStateMachine(PadWait* self, PadOpponent* opponent) {
    fn_801F04F8(self);
    link__t8safe_ptr1Z6CActorP6CActor(&opponent->target, 0);
}

// 0x801F04F4 (4 bytes)
void Exit__Q38MiniGame15CFallAwayGameAI17CStateChaseTargetFP13CStateMachine() {
}

// 0x801F04F8 (20 bytes)
void fn_801F04F8(PadWait* self) {
    self->time = -1.0f;
    self->word8 = -1.0f;
}

// 0x801F050C (44 bytes)
void fn_801F050C() {
    fn_801F01FC(1, 65535);
}
}
