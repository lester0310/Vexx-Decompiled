// Vexx (GJXP51) - CPlayerClimb: jumps and update
// Range: 0x801EE2D0 - 0x801EF414 (4420 bytes, 7 functions)
// Built with -mps-float. Owns .rodata 0x80287870-0x802878E4, so the constants must stay literals.
#include "game/enemies_mascot.hpp"
#include "game/player_climb.hpp"

extern "C" {
// 0x801EE2D0 (724 bytes)
int DoClimbingLeap__12CPlayerClimbFv(CPlayerClimb* self) {
    if (!isPressed(self->player->actions, 0))
        return 0;
    Joystick joystick = self->player->joystick;
    unsigned direction = joystick.Held() & 0xF0000;
    Vec3 leap(0.0f, 0.0f, 0.0f);
    self->leapDirection = direction;
    if (self->player->ModeId() == kMonkeyBarIdleRight || self->player->ModeId() == kMonkeyBarIdleLeft || self->player->ModeId() == kMonkeyBarMove) {
        self->player->SetMode(kFall);
        self->player->SetVelocity(Vec3(0.0f, 0.0f, 0.0f));
        return 1;
    }
    switch (direction) {
        case 0x40000:
            leap.Set(0.0f, self->player->jumps.Up() * 1.7f, 0.0f);
            break;
        case 0x80000:
            leap.Set(0.0f, 0.0f, 0.0f);
            break;
        case 0x10000:
            leap.Set(-self->player->jumps.Side(), self->player->jumps.SideUp(), 0.0f);
            break;
        case 0x20000:
            leap.Set(self->player->jumps.Side(), self->player->jumps.SideUp(), 0.0f);
            break;
        case 0x50000:
            leap.Set(-self->player->jumps.Side(), self->player->jumps.Up(), 0.0f);
            break;
        case 0x60000:
            leap.Set(self->player->jumps.Side(), self->player->jumps.Up(), 0.0f);
            break;
        case 0x90000:
            leap.Set(-self->player->jumps.Side(), 0.0f, 0.0f);
            break;
        case 0xA0000:
            leap.Set(self->player->jumps.Side(), 0.0f, 0.0f);
            break;
        default:
            fn_80198F9C(self->player);
            return 1;
    }
    ClimbLeap__13CPlayerObjectF7vector3(self->player, leap);
    return 1;
}

// 0x801EE5A4 (472 bytes)
int CanIGrabAWall__12CPlayerClimbFv(CPlayerClimb* self) {
    if (self->grabDelay > 0.0f)
        return 0;
    Vec3 place;
    place = self->player->Position() + WorldDirection__6CActorCFRC7vector3(self->player, Vec3(-0.15f, 0.0f, 0.0f));
    self->probes[0].SetPosition(place);
    place = self->player->Position() + WorldDirection__6CActorCFRC7vector3(self->player, Vec3(0.15f, 0.0f, 0.0f));
    self->probes[1].SetPosition(place);
    ClimberProbe& left = self->probes[0];
    ClimberProbe& right = self->probes[1];
    left.Search();
    right.Search();
    return left.hasFound && right.hasFound;
}

// 0x801EE77C (416 bytes)
int MoveActiveClimberProbe__12CPlayerClimbFv(CPlayerClimb* self) {
    if (self->player->movingHand == 2)
        return 0;
    int hand = self->player->movingHand;
    ClimberProbe& probe = self->probes[hand];
    Vec3 start = probe.position;
    start.y = self->player->position.y;
    Vec3 step = WorldDirection__6CActorCFRC7vector3(self->player, Vec3(0.0f, 0.0f, fPLAYER_MONKEYBAR_FORWARD_VELOCITY * self->elapsed));
    Vec3 place = start + step;
    ConstrainArmReach__12CPlayerClimbFR7vector3(self, place);
    probe.SetPosition(place);
    probe.Search();
    if (probe.hasFound)
        return 1;
    if (probe.isBlocked && AttemptCliffGrab__13CPlayerObjectFv(self->player))
        return 0;
    self->Probe(hand).SetPosition(start);
    return 0;
}

// 0x801EE91C (788 bytes)
void ConstrainArmReach__12CPlayerClimbFR7vector3(CPlayerClimb* self, Vec3& place) {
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
void PositionPlayerBetweenClimberProbes__12CPlayerClimbFv(CPlayerClimb* self) {
    const float longest = 0.2f;
    Vec3 place;
    if (self->player->ModeId() == kMonkeyBarIdleRight)
        place = self->probes[0].found;
    else if (self->player->ModeId() == kMonkeyBarIdleLeft)
        place = self->probes[1].found;
    else
        place = self->Middle();
    place.y -= fPLAYER_MONKEYBAR_Y_DANGLE_OFFSET;
    if (!MovePlayerWhileShimmyingOrClimbing__13CPlayerObjectF7vector3f(self->player, place, 0.02f)) {
        self->blockedTime += self->elapsed;
        if (self->blockedTime > longest && self->player->CurrentMode() == kMonkeyBarMove)
            self->player->SetMode(kFall);
    } else {
        self->blockedTime = 0.0f;
    }
}

// 0x801EEE18 (1492 bytes)
int CheckHandsAreNotTooFarApartReleaseIfTheyAre__12CPlayerClimbFv(CPlayerClimb* self) {
    const float widest = 1.43f;
    float longest = 1.0f;
    if (self->player->ModeTime() < 0.3f)
        return 0;
    Vec3 left, right;
    if (self->player->ModeId() == kMonkeyBarIdleRight || self->player->ModeId() == kMonkeyBarIdleLeft || self->player->ModeId() == kMonkeyBarMove) {
        left = self->probes[0].found;
        right = self->probes[1].found;
        longest = 1.3f;
    } else if (ShimmyNotClimbing__12CPlayerClimbFv(self) == 1) {
        left = self->player->held.Place(0);
        right = self->player->held.Place(1);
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
        self->player->SetVelocity(Opposite(ForwardInWorld__6CActorCFv(self->player), 4.0f));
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
}
