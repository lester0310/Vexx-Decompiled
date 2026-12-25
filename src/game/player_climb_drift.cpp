// Vexx (GJXP51) - CPlayerClimb: place of a hand, and the movement on a wall or a bar
// Range: 0x801EB9D8 - 0x801EC214 (2108 bytes, 5 functions)
// Built with -mps-float. Owns .rodata 0x8028776C-0x802877C8, so the constants must stay literals.
#include "game/enemies_mascot.hpp"
#include "game/player_climb.hpp"

extern "C" {
// 0x801EB9D8 (92 bytes)
int ShimmyNotClimbing__12CPlayerClimbFv(CPlayerClimb* self) {
    return self->player->ModeId() == kHang39 || self->player->ModeId() == kHang40 || self->player->ModeId() == kHang38;
}

// 0x801EBA34 (448 bytes)
Vec3 GetClimbingHandPosition__12CPlayerClimbF26ePlayerCurrentlyMovingHand(CPlayerClimb* self, int hand) {
    if (self->player->ModeId() == kMonkeyBarIdleRight || self->player->ModeId() == kMonkeyBarIdleLeft || self->player->ModeId() == kMonkeyBarMove)
        return self->probes[hand].Hold();
    if (ShimmyNotClimbing__12CPlayerClimbFv(self) == 1) {
        return self->player->held.Place(hand);
    }
    return self->player->Climber(hand)->Position();
}

// 0x801EBBF4 (168 bytes)
int IsClimbingHandStarted__12CPlayerClimbF26ePlayerCurrentlyMovingHand(CPlayerClimb* self, int hand) {
    if (self->player->ModeId() != kMonkeyBarIdleRight && self->player->ModeId() != kMonkeyBarIdleLeft && self->player->ModeId() != kMonkeyBarMove && !ShimmyNotClimbing__12CPlayerClimbFv(self))
        return self->player->Climber(hand)->isHolding;
    return 1;
}

// 0x801EBC9C (740 bytes)
void LimitArmsForClimbRight__12CPlayerClimbFR7vector3(CPlayerClimb* self, Vec3& move) {
    Vec3 place = self->player->ToLocal() * GetClimbingHandPosition__12CPlayerClimbF26ePlayerCurrentlyMovingHand(self, self->player->movingHand);
    const float outer = 0.15f, inner = 0.02f, high = 0.4f, low = 0.05f, step = 0.1f, smallStep = 0.018f;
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
void LimitArmsForClimbUp__12CPlayerClimbFR7vector3(CPlayerClimb* self, Vec3& move) {
    Vec3 place = self->player->ToLocal() * GetClimbingHandPosition__12CPlayerClimbF26ePlayerCurrentlyMovingHand(self, self->player->movingHand);
    const float outer = 0.1f, inner = 0.04f, deep = 0.3f, step = 0.2f;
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
}
