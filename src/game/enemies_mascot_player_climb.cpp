// Vexx (GJXP51): enemies_mascot_player_climb
//
// CMascotInventory, CPlayerClimb (how the hands of the player hold a wall or a bar), and the opponent in a mini game with pads.
// INFERRED: names of helpers and fields, see the headers.
#include "game/enemies_mascot.hpp"
#include "game/player_climb.hpp"

// INFERRED: the items that the player has.
struct CMascotInventory {
    int word0;
    char* first;
    char* last;
    int word12;
    const void* table;              // 16
};

extern "C" {
extern const int lbl_802D0B28[];
void fn_80102474(CMascotInventory*, int);
void fn_801024FC(CMascotInventory*, int);
void fn_8010254C(CMascotInventory*, int, int);
void fn_801EB9A0(CMascotInventory*);
void fn_801EF3EC(int, int);

// 0x801EB928 (72 bytes)
CMascotInventory* sym_ct__16CMascotInventoryFv(CMascotInventory* self) {
    fn_80102474(self, 1);
    self->table = lbl_802D0B28;
    fn_801EB9A0(self);
    return self;
}

// 0x801EB970 (48 bytes)
void fn_801EB970(CMascotInventory* self, int mode) {
    self->table = lbl_802D0B28;
    fn_801024FC(self, mode);
}

// 0x801EB9A0 (56 bytes)
void fn_801EB9A0(CMascotInventory* self) {
    fn_8010254C(self, 1, self->last - self->first >> 3);
}

// 0x801EB9D8 (92 bytes)
int fn_801EB9D8(CPlayerClimb* self) {
    return self->player->ModeId() == kHang39 || self->player->ModeId() == kHang40 || self->player->ModeId() == kHang38;
}

// 0x801EBA34 (448 bytes)
Vec3 fn_801EBA34(CPlayerClimb* self, int hand) {
    if (self->player->ModeId() == kMonkeyBarIdleRight || self->player->ModeId() == kMonkeyBarIdleLeft || self->player->ModeId() == kMonkeyBarMove)
        return self->probes[hand].hold;
    if (fn_801EB9D8(self) == 1) {
        HeldPoints& held = self->player->held;
        return held.actors[hand]->ToWorld() * held.points[hand];
    }
    return self->player->climbers[hand]->Position();
}

// 0x801EBBF4 (168 bytes)
int fn_801EBBF4(CPlayerClimb* self, int hand) {
    if (self->player->ModeId() == kMonkeyBarIdleRight || self->player->ModeId() == kMonkeyBarIdleLeft || self->player->ModeId() == kMonkeyBarMove || fn_801EB9D8(self))
        return 1;
    return self->player->climbers[hand]->isHolding;
}

// 0x801EBC9C (740 bytes)
void fn_801EBC9C(CPlayerClimb* self, Vec3& move) {
    const float outer = 0.15f, inner = 0.02f, high = 0.4f, low = 0.05f, step = 0.1f, smallStep = 0.018f;
    Vec3 place = self->player->ToLocal() * fn_801EBA34(self, self->player->movingHand);
    place.y -= 0.55f;
    if (self->player->stickY < 0.0f)
        move.y += -self->player->stickY * 0.023f;
    if (self->player->stickY > 0.0f)
        move.y -= self->player->stickY * 0.023f;
    if (self->player->movingHand == 0) {
        if (place.x < -outer)
            move.x += step;
        else if (place.x > -inner)
            move.x -= step;
    } else {
        if (place.x > outer)
            move.x -= step;
        else if (place.x < inner)
            move.x += step;
    }
    if (place.y > high)
        move.y -= step;
    else if (place.y < -high)
        move.y += step;
    if (place.y > low)
        move.y -= smallStep;
    else if (place.y < -low)
        move.y += smallStep;
    if (place.z > high)
        move.z -= step;
    else if (place.z < -high)
        move.z += step;
}

// 0x801EBF80 (660 bytes)
void fn_801EBF80(CPlayerClimb* self, Vec3& move) {
    const float outer = 0.1f, inner = 0.04f, deep = 0.3f, step = 0.2f;
    Vec3 place = self->player->ToLocal() * fn_801EBA34(self, self->player->movingHand);
    place.y -= 0.55f;
    if (self->player->stickX < 0.0f)
        move.x -= self->player->stickX * 0.003f;
    if (self->player->stickX > 0.0f)
        move.x += self->player->stickX * 0.003f;
    if (self->player->movingHand == 0) {
        if (place.x < -outer)
            move.x += step;
        else if (place.x > -inner)
            move.x -= step;
    } else {
        if (place.x > outer)
            move.x -= step;
        else if (place.x < inner)
            move.x += step;
    }
    if (place.y > outer)
        move.y -= step;
    else if (place.y < -outer)
        move.y += step;
    if (place.z > deep)
        move.z -= step;
    else if (place.z < -deep)
        move.z += step;
}

// 0x801EC214 (5996 bytes)
void fn_801EC214() {
    // not written yet
}

// 0x801ED980 (772 bytes)
void fn_801ED980(CPlayerClimb* self, PlayerMode mode) {
    ModeAnimation* found = fn_800D00AC(self->player, mode);
    if (found) {
        int index = found->index;
        int slot = AnimationOfMode(mode);
        self->animations[slot].step = fn_800FB9A4(fn_800D2AE4(self->player), index) / 100.0f;
        float time = 0.0f;
        for (int i = 0; i < 100; i++) {
            Matrix44 bone;
            bone.Identity();
            fn_800D2AE4(self->player)->GetBoneMatrix(bone, 34, index, time);
            self->animations[slot].samples[i].hands[0] = bone.Translation();
            time += self->animations[slot].step;
            self->animations[slot].samples[i].hands[0].y -= 0.4f;
        }
        time = 0.0f;
        for (int i = 0; i < 100; i++) {
            Matrix44 bone;
            bone.Identity();
            fn_800D2AE4(self->player)->GetBoneMatrix(bone, 21, index, time);
            self->animations[slot].samples[i].hands[1] = bone.Translation();
            time += self->animations[slot].step;
            self->animations[slot].samples[i].hands[1].y -= 0.4f;
        }
    }
}

// 0x801EDC84 (772 bytes)
Vec3 fn_801EDC84(CPlayerClimb* self, int hand) {
    Vec3 move(0.0f, 0.0f, 0.0f);
    if (fn_801EF5C4(self, move, hand) && fn_801EBBF4(self, hand)) {
        Vec3 place = fn_801EBA34(self, hand);
        place = self->player->ToLocal() * place;
        move -= place;
        switch (self->player->CurrentMode()) {
            case kClimbUp:
                move.x = move.z = 0.0f;
                if (move.y < 0.0f)
                    move.Set(0.0f, 0.0f, 0.0f);
                break;
            case kHang39:
            case kClimbLeft:
                move.y = move.z = 0.0f;
                if (move.x > 0.0f)
                    move.Set(0.0f, 0.0f, 0.0f);
                break;
            case kHang40:
            case kClimbRight:
                move.y = move.z = 0.0f;
                if (hand == 0)
                    printValueAt(lbl_80309C01, "LH Move X= %f", 128.0f, 128.0f, move.x);
                else
                    printValueAt(lbl_80309C01, "RH Move X= %f", 128.0f, 148.0f, move.x);
                if (move.x < 0.0f)
                    move.Set(0.0f, 0.0f, 0.0f);
                break;
            case kMonkeyBarMove:
                move.x = move.y = 0.0f;
                if (move.z > 0.0f)
                    move.Set(0.0f, 0.0f, 0.0f);
                break;
        }
    }
    return move;
}

// 0x801EDF88 (320 bytes)
void fn_801EDF88(CPlayerClimb* self) {
    if (self->isActive || self->player->tracksArms) {
        fn_800D6328(self->player, 29);
        fn_800D6328(self->player, 30);
        fn_800D6328(self->player, 31);
        fn_800D6328(self->player, 32);
        fn_800D6328(self->player, 16);
        fn_800D6328(self->player, 17);
        fn_800D6328(self->player, 18);
        fn_800D6328(self->player, 19);
        if (self->isActive) {
            fn_800D6328(self->player, 49);
            fn_800D6328(self->player, 45);
        }
    } else {
        fn_800D62F0(self->player, 29);
        fn_800D62F0(self->player, 30);
        fn_800D62F0(self->player, 31);
        fn_800D62F0(self->player, 32);
        fn_800D62F0(self->player, 16);
        fn_800D62F0(self->player, 17);
        fn_800D62F0(self->player, 18);
        fn_800D62F0(self->player, 19);
        fn_800D62F0(self->player, 49);
        fn_800D62F0(self->player, 45);
    }
}

// 0x801EE0C8 (216 bytes)
void fn_801EE0C8(CPlayerClimb* self) {
    PlayerMode mode = kClimbIdle;
    if (self->player->stickY < 0.0f) {
        if (distance(self->player->stickX) < 0.5f)
            mode = kClimbUp;
        else if (self->player->stickX > 0.0f)
            mode = kClimbRight;
        else if (self->player->stickX < 0.0f)
            mode = kClimbLeft;
    } else if (self->player->stickY > 0.8f) {
        mode = kClimbDown;
    } else if (self->player->stickX > 0.0f) {
        mode = kClimbRight;
    } else if (self->player->stickX < 0.0f) {
        mode = kClimbLeft;
    }
    self->player->ChangeMode(mode);
}

// 0x801EE1A0 (304 bytes)
void fn_801EE1A0(CPlayerClimb* self) {
    PlayerMode mode = self->player->CurrentMode();
    if (mode == kMonkeyBarMove) {
        if (distance(self->player->stickY) < 0.5f && distance(self->player->stickX) < 0.5f) {
            mode = kMonkeyBarIdleRight;
            if (self->player->movingHand == 0)
                mode = kMonkeyBarIdleLeft;
        }
    } else if (distance(self->player->stickY) > 0.5f || distance(self->player->stickX) > 0.5f) {
        self->barHand = mode == kMonkeyBarIdleRight ? 0 : 1;
        mode = kMonkeyBarMove;
    }
    self->player->ChangeMode(mode);
}

// 0x801EE2D0 (724 bytes)
int fn_801EE2D0(CPlayerClimb* self) {
    if (!isPressed(self->player->actions, 0))
        return 0;
    Vec3 leap(0.0f, 0.0f, 0.0f);
    Joystick joystick = self->player->joystick;
    self->leapDirection = lbl_8031FB30[joystick.number].buttons & 0xF0000;
    if (self->player->ModeId() == kMonkeyBarIdleRight || self->player->ModeId() == kMonkeyBarIdleLeft || self->player->ModeId() == kMonkeyBarMove) {
        self->player->SetMode(kFall);
        self->player->SetVelocity(Vec3(0.0f, 0.0f, 0.0f));
        return 1;
    }
    switch (self->leapDirection) {
        case 0x40000:
            leap.Set(0.0f, self->player->jumps.up * 1.7f, 0.0f);
            break;
        case 0x80000:
            leap.Set(0.0f, 0.0f, 0.0f);
            break;
        case 0x10000:
            leap.Set(-self->player->jumps.side, self->player->jumps.sideUp, 0.0f);
            break;
        case 0x20000:
            leap.Set(self->player->jumps.side, self->player->jumps.sideUp, 0.0f);
            break;
        case 0x50000:
            leap.Set(-self->player->jumps.side, self->player->jumps.up, 0.0f);
            break;
        case 0x60000:
            leap.Set(self->player->jumps.side, self->player->jumps.up, 0.0f);
            break;
        case 0x90000:
            leap.Set(-self->player->jumps.side, 0.0f, 0.0f);
            break;
        case 0xA0000:
            leap.Set(self->player->jumps.side, 0.0f, 0.0f);
            break;
        default:
            fn_80198F9C(self->player);
            return 1;
    }
    fn_80198F18(self->player, leap);
    return 1;
}

// 0x801EE5A4 (472 bytes)
int fn_801EE5A4(CPlayerClimb* self) {
    if (self->grabDelay > 0.0f)
        return 0;
    self->probes[0].SetPosition(self->player->Position() + WorldDirection__6CActorCFRC7vector3(self->player, Vec3(-0.15f, 0.0f, 0.0f)));
    self->probes[1].SetPosition(self->player->Position() + WorldDirection__6CActorCFRC7vector3(self->player, Vec3(0.15f, 0.0f, 0.0f)));
    self->probes[0].Search();
    self->probes[1].Search();
    return self->probes[0].hasFound && self->probes[1].hasFound;
}

// 0x801EE77C (416 bytes)
int fn_801EE77C(CPlayerClimb* self) {
    int hand = self->player->movingHand;
    if (hand == 2)
        return 0;
    ClimberProbe& probe = self->probes[hand];
    Vec3 start = probe.position;
    start.y = self->player->position.y;
    Vec3 place(0.0f, 0.0f, lbl_802A7ABC * self->elapsed);
    place = start + WorldDirection__6CActorCFRC7vector3(self->player, place);
    fn_801EE91C(self, place);
    probe.SetPosition(place);
    probe.Search();
    if (probe.hasFound)
        return 1;
    if (probe.isBlocked && fn_80179684(self->player))
        return 0;
    self->probes[hand].SetPosition(start);
    return 0;
}

// 0x801EE91C (788 bytes)
void fn_801EE91C(CPlayerClimb* self, Vec3& place) {
    const float outer = 0.15f, inner = 0.05f, high = 0.4f, step = 0.08f;
    place = self->player->ToLocal() * place;
    if (self->player->movingHand == 0) {
        if (place.x < -outer)
            place.x += step;
        else if (place.x > -inner)
            place.x -= step;
    } else {
        if (place.x > outer)
            place.x -= step;
        else if (place.x < inner)
            place.x += step;
    }
    if (place.y > high)
        place.y -= step;
    else if (place.y < -high)
        place.y += step;
    if (place.z > high)
        place.z -= step;
    else if (place.z < -high)
        place.z += step;
    place = self->player->ToWorld() * place;
}

// 0x801EEC30 (488 bytes)
void fn_801EEC30(CPlayerClimb* self) {
    const float longest = 0.2f;
    Vec3 place;
    if (self->player->ModeId() == kMonkeyBarIdleRight)
        place = self->probes[0].found;
    else if (self->player->ModeId() == kMonkeyBarIdleLeft)
        place = self->probes[1].found;
    else
        place = self->Middle();
    place.y -= lbl_802A7AB8;
    if (!fn_801746A0(self->player, place, 0.02f)) {
        self->blockedTime += self->elapsed;
        if (self->blockedTime > longest && self->player->CurrentMode() == kMonkeyBarMove)
            self->player->SetMode(kFall);
    } else {
        self->blockedTime = 0.0f;
    }
}

// 0x801EEE18 (1492 bytes)
int fn_801EEE18(CPlayerClimb* self) {
    const float widest = 1.43f;
    float longest = 1.0f;
    if (self->player->ModeTime() < 0.3f)
        return 0;
    Vec3 left, right;
    if (self->player->ModeId() == kMonkeyBarIdleRight || self->player->ModeId() == kMonkeyBarIdleLeft || self->player->ModeId() == kMonkeyBarMove) {
        left = self->probes[0].found;
        right = self->probes[1].found;
        longest = 1.3f;
    } else if (fn_801EB9D8(self) == 1) {
        left = self->player->held.actors[0]->ToWorld() * self->player->held.points[0];
        right = self->player->held.actors[1]->ToWorld() * self->player->held.points[1];
    } else {
        left = self->player->climbers[0]->Position();
        right = self->player->climbers[1]->Position();
    }
    bool tooFar = false;
    Vec3 reach = left - right;
    if (Length(reach) > widest) {
        tooFar = true;
    } else {
        reach = left - self->player->Position();
        printValue(lbl_80309C01, "L Dist = %f", Length(reach));
        if (Length(reach) > longest) {
            tooFar = true;
        } else {
            reach = right - self->player->Position();
            printValue(lbl_80309C01, "R Dist = %f", Length(reach));
            if (Length(reach) > longest)
                tooFar = true;
        }
    }
    if (tooFar) {
        self->player->SetMode(kFall);
        Vec3 forward = ForwardInWorld__6CActorCFv(self->player);
        self->player->SetVelocity(Vec3(-forward.x * 4.0f, -forward.y * 4.0f, -forward.z * 4.0f));
        return 1;
    }
    return 0;
}

// 0x801EF3EC (40 bytes)
void fn_801EF3EC(int construct, int priority) {
    if (priority != 65535)
        return;
    if (construct == 0)
        return;
    lbl_8031ED0C = 0;
}

// 0x801EF414 (64 bytes)
void sym_CPlayerClimb_Setup(CPlayerClimb* self, ClimbingPlayer* player) {
    self->player = player;
    sym_CPlayerClimb_SetupClimbers(self);
    self->grabDelay = 0.0f;
    self->barTime = 0.0f;
}

// 0x801EF454 (88 bytes)
void fn_801EF454(CPlayerClimb* self, float elapsed) {
    fn_801EDF88(self);
    float delay = self->grabDelay;
    self->elapsed = elapsed;
    if (delay > 0.0f)
        self->grabDelay = delay - elapsed;
}

// 0x801EF4AC (88 bytes)
void fn_801EF4AC(CPlayerClimb* self, Vec3& move) {
    switch (self->animation) {
        case 0:
            fn_801EBF80(self, move);
            break;
        case 2:
            fn_801EBC9C(self, move);
            break;
        case 1:
            fn_801EBC9C(self, move);
            break;
    }
}

// 0x801EF504 (108 bytes)
int fn_801EF504(CPlayerClimb*, PlayerMode mode) {
    return AnimationOfMode(mode);
}

// 0x801EF570 (84 bytes)
void fn_801EF570(CPlayerClimb* self) {
    fn_801ED980(self, kClimbUp);
    fn_801ED980(self, kClimbLeft);
    fn_801ED980(self, kClimbRight);
    fn_801ED980(self, kMonkeyBarMove);
}

// 0x801EF5C4 (220 bytes)
int fn_801EF5C4(CPlayerClimb* self, Vec3& place, int hand) {
    if (self->animation <= 3 && hand != 2) {
        int sample = static_cast<int>(fn_800D2AE4(self->player)->AnimationTime() / self->animations[self->animation].step);
        if (sample <= 99) {
            place = self->animations[self->animation].samples[sample].hands[hand];
            return 1;
        }
    }
    place.Set(0.0f, 0.0f, 0.0f);
    return 0;
}

// 0x801EF6A0 (60 bytes)
void sym_CPlayerClimb_SetupClimbers(CPlayerClimb* self) {
    self->probes[0].player = self->player;
    self->probes[0].height = lbl_802A7AAC;
    self->probes[0].radius = 0.2f;
    self->probes[1].player = self->player;
    self->probes[1].height = lbl_802A7AAC;
    self->probes[1].radius = 0.2f;
}

// 0x801EF6DC (100 bytes)
void fn_801EF6DC(CPlayerClimb* self) {
    self->barTime = 0.0f;
    fn_801EEC30(self);
    fn_801EE1A0(self);
    if (fn_801EE2D0(self) != 0) {
        self->isActive = 0;
        self->grabDelay = lbl_802A7AC0;
    }
}

// 0x801EF740 (204 bytes)
void fn_801EF740(CPlayerClimb* self) {
    const float longest = 0.4f;
    fn_801EEC30(self);
    fn_801EE1A0(self);
    if (fn_801EE77C(self) == 1)
        self->barTime = 0.0f;
    if (fn_801EE2D0(self)) {
        self->isActive = 0;
        self->grabDelay = lbl_802A7AC0;
    }
    if (self->barTime > longest) {
        self->player->SetMode(kFall);
        self->isActive = 0;
        self->grabDelay = lbl_802A7AC0;
    }
    self->barTime += self->elapsed;
}

// 0x801EF80C (44 bytes)
void fn_801EF80C() {
    fn_801EF3EC(1, 65535);
}

// 0x801EF838 (720 bytes)
int fn_801EF838(PadOpponent* self, int& jumps) {
    PadGame* game = sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(self);
    ClimbingPlayer* player = self->player;
    int from = game->padOfPlayer[player->number];
    PadList& pads = game->board->pads;
    if (from < 0)
        return -1;
    if (self->pad >= 0 && pads[self->pad].actor->isOn && from != self->pad)
        return self->pad;
    int freeCount = 0, usedCount = 0;
    int* end = pads[from].neighbours.end();
    for (int* near = pads[from].neighbours.begin(); near != end; ++near) {
        int number = *near;
        PadUser* user = pads[number].user;
        if (pads[number].actor->isOn && (!user || !user->IsStanding()))
            self->freePads[freeCount++] = number;
        else
            self->usedPads[usedCount++] = number;
    }
    if (freeCount > 0) {
        int best = -1;
        float bestAngle = 0.0f;
        for (int i = 0; i < freeCount; i++) {
            int number = self->freePads[i];
            if (best < 0) {
                best = number;
                bestAngle = distance(fn_800D5650(player, pads[best].actor));
            } else {
                float angle = distance(fn_800D5650(player, pads[number].actor));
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
        int* end = pads[number].neighbours.end();
        for (int* near = pads[number].neighbours.begin(); near != end; ++near) {
            if (from != *near && pads[*near].actor->isOn && !pads[*near].user &&
                FlatDistance(pads[from].actor->position, pads[*near].actor->position) < 9.1f) {
                jumps = 1;
                return *near;
            }
        }
    }
    return -1;
}

inline int NearestPad(const PadList& pads, const ClimbingPlayer* player) {
    int nearest = 0;
    float best = FlatDistance(player->position, pads[0].actor->position);
    int count = pads.Count();
    for (int i = 1; i < count; i++) {
        if (pads[i].actor->isOn) {
            float distance = FlatDistance(player->position, pads[i].actor->position);
            if (distance < best) {
                best = distance;
                nearest = i;
            }
        }
    }
    return nearest;
}

// 0x801EFB08 (1460 bytes)
int fn_801EFB08(PadWait* self, PadOpponent* opponent, float elapsed) {
    ClimbingPlayer* player = opponent->player;
    PadGame* game = sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(opponent);
    PadBoard* board = game->board;
    int from = game->padOfPlayer[player->number];
    if ((!opponent->HasActions() && player->position.y < -0.001f) || (from >= 0 && board->pads[from].actor->position.y < -0.001f)) {
        fn_801F00BC(self, opponent);
        return 0;
    }
    if (player->carried == 0 && opponent->HasActions()) {
        PadList& pads = board->pads;
        int pad = opponent->pad;
        if (!pads[pad].actor->isOn)
            pad = NearestPad(pads, player);
        const Vec3& place = pads[pad].actor->Position();
        fn_8019BA54(opponent, place);
        opponent->speed = FlatDistance(player->Position(), place) > lbl_8031ED18 ? lbl_8027D4E4 : lbl_8027D4E0;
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
            opponent->actions.Add(TimedAction(0, FlatDistance(player->Position(), board->pads[opponent->pad].actor->Position()) * 0.0625f));
        return 0;
    }
    const float slow = 0.1f;
    int previous = opponent->pad;
    opponent->previousPad = previous;
    opponent->pad = next;
    const Vec3& place = board->pads[next].actor->Position();
    if (jumps) {
        fn_8019BA54(opponent, place);
        opponent->speed = lbl_8027D4E4;
        opponent->actions.Add(TimedAction(0, FlatDistance(player->Position(), place) * 0.0625f));
        return 0;
    }
    if (previous >= 0) {
        Vec3 way = place;
        way -= board->pads[previous].actor->Position();
        way.y = 0.0f;
        NormalizeOrGrow(way);
        if (x_acos__Ff(way.x * opponent->direction.x + way.y * opponent->direction.y + way.z * opponent->direction.z) > 0.523599f) {
            if (opponent->speed > slow) {
                self->time = 0.0f;
                fn_8019BA54(opponent, place);
            } else {
                fn_8019BA54(opponent, place);
            }
            opponent->speed = slow;
            return 0;
        }
    }
    fn_8019BA54(opponent, place);
    opponent->speed = lbl_8027D4E4;
    return 0;
}

// 0x801F00BC (320 bytes)
void fn_801F00BC(PadWait*, PadOpponent* opponent) {
    ClimbingPlayer* player = opponent->player;
    PadBoard* board = sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(opponent)->board;
    const PadList& pads = board->pads;
    int nearest = 0;
    float best = FlatDistance(player->position, pads[0].actor->position);
    int count = pads.Count();
    for (int i = 1; i < count; i++) {
        if (pads[i].actor->isOn) {
            float distance = FlatDistance(player->position, pads[i].actor->position);
            if (distance < best) {
                best = distance;
                nearest = i;
            }
        }
    }
    opponent->previousPad = opponent->pad;
    opponent->pad = nearest;
    fn_8019BA54(opponent, board->pads[nearest].actor->Position());
    opponent->speed = lbl_8027D4E4;
    opponent->actions.Add(TimedAction(0, best * 0.0625f));
}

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
    fn_8019B8A0(self, *self->wait);
}

// 0x801F0260 (128 bytes)
PadOpponent* fn_801F0260(PadOpponent* self) {
    fn_801F06D0(self, 1);
    self->table = lbl_802D0B98;
    createList(&self->freePads, 64, 0, ListAllocator());
    createList(&self->usedPads, 64, 0, ListAllocator());
    self->pad = -1;
    self->previousPad = -1;
    return self;
}

// 0x801F02E0 (92 bytes)
void fn_801F02E0(PadOpponent* self, int mode) {
    self->table = lbl_802D0B98;
    destroyList(&self->usedPads, 2);
    destroyList(&self->freePads, 2);
    fn_801F065C(self, mode);
}

// 0x801F033C (96 bytes)
void fn_801F033C(PadOpponent* self) {
    PadWait* wait = static_cast<PadWait*>(operator new(12));
    wait->time = -1.0f;
    wait->table = lbl_802D0B50;
    wait->word8 = -1.0f;
    fn_8019B83C(self, 0, wait);
}

// 0x801F039C (112 bytes)
void fn_801F039C(PadOpponent* self) {
    sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(self)->padOfPlayer[self->player->number] = -1;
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
void fn_801F048C(PadWait* self, int mode) {
    self->table = lbl_802D0B50;
    fn_801F0870(self, mode);
}

// 0x801F04BC (56 bytes)
void fn_801F04BC(PadWait* self, PadOpponent* opponent) {
    fn_801F04F8(self);
    link__t8safe_ptr1Z6CActorP6CActor(&opponent->target, 0);
}

// 0x801F04F4 (4 bytes)
void fn_801F04F4() {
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

// 0x801F0538 (252 bytes)
int fn_801F0538(PadOpponent* self) {
    ClimbingPlayer* player = self->player;
    if (player && fn_8019ED20(self->level->player, player) && player->ModeTime() > 0.45f && x_rand2__Fii(0, 29) == 0) {
        TimedActions& actions = self->actions;
        if (!actions.IsEmpty())
            actions.Clear();
        const float now = 0.0f;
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
void fn_801F065C(PadOpponent* self, int mode) {
    self->table = lbl_802D0F08;
    fn_8019B958(self, mode);
}

// 0x801F068C (56 bytes)
void fn_801F068C(PadOpponent* self) {
    Setup__6CActorFv(self);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 524288);
}
}
