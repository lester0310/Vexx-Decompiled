// Vexx (GJXP51) - CPlayerClimb: setup and entry points
// Range: 0x801EF414 - 0x801EF838 (1060 bytes, 10 functions)
// Built with -mps-float. Owns .rodata 0x8028790C-0x80287928, so the constants must stay literals.
#include "game/enemies_mascot.hpp"
#include "game/player_climb.hpp"

extern "C" {
void fn_801EF3EC(int construct, int priority);

// 0x801EF414 (64 bytes)
void sym_CPlayerClimb_Setup(CPlayerClimb* self, ClimbingPlayer* player) {
    self->player = player;
    sym_CPlayerClimb_SetupClimbers(self);
    self->grabDelay = 0.0f;
    self->barTime = 0.0f;
}

// 0x801EF454 (88 bytes)
void Update__12CPlayerClimbFf(CPlayerClimb* self, float elapsed) {
    UpdateArmTrackingStatus__12CPlayerClimbFv(self);
    float delay = self->grabDelay;
    self->elapsed = elapsed;
    if (delay > 0.0f)
        self->grabDelay = delay - elapsed;
}

// 0x801EF4AC (88 bytes)
void LimitArmMovement__12CPlayerClimbFR7vector3(CPlayerClimb* self, Vec3& move) {
    switch (self->animation) {
        case 0:
            LimitArmsForClimbUp__12CPlayerClimbFR7vector3(self, move);
            break;
        case 2:
            LimitArmsForClimbRight__12CPlayerClimbFR7vector3(self, move);
            break;
        case 1:
            LimitArmsForClimbRight__12CPlayerClimbFR7vector3(self, move);
            break;
    }
}

// 0x801EF504 (108 bytes)
int GetClimbHandPosSlotFromMode__12CPlayerClimbF13eMascotAIMode(CPlayerClimb*, PlayerMode mode) {
    return AnimationOfMode(mode);
}

// 0x801EF570 (84 bytes)
void InitializeClimbAnimationHandPositionsSlotsForIK__12CPlayerClimbFv(CPlayerClimb* self) {
    InitializeAClimbAnimationHandPositionsSlotForIK__12CPlayerClimbF13eMascotAIMode(self, kClimbUp);
    InitializeAClimbAnimationHandPositionsSlotForIK__12CPlayerClimbF13eMascotAIMode(self, kClimbLeft);
    InitializeAClimbAnimationHandPositionsSlotForIK__12CPlayerClimbF13eMascotAIMode(self, kClimbRight);
    InitializeAClimbAnimationHandPositionsSlotForIK__12CPlayerClimbF13eMascotAIMode(self, kMonkeyBarMove);
}

// 0x801EF5C4 (220 bytes)
int GetRelativeHandPositionForAnim__12CPlayerClimbFR7vector326ePlayerCurrentlyMovingHand(CPlayerClimb* self, Vec3& place, int hand) {
    if (self->animation <= 3 && hand != 2) {
        int sample = static_cast<int>(Mesh__6CActorCFv(self->player)->AnimationTime() / self->animations[self->animation].step);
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
    self->probes[0].Setup(self->player, 0.2f, lbl_802A7AAC);
    self->probes[1].Setup(self->player, 0.2f, lbl_802A7AAC);
}

// 0x801EF6DC (100 bytes)
void MonkeyBarIdleAdvance__12CPlayerClimbFv(CPlayerClimb* self) {
    self->barTime = 0.0f;
    PositionPlayerBetweenClimberProbes__12CPlayerClimbFv(self);
    SetMonkeyBarClimbingMode__12CPlayerClimbFv(self);
    if (DoClimbingLeap__12CPlayerClimbFv(self) != 0) {
        self->isActive = 0;
        self->grabDelay = fPLAYER_CLIMBING_REGRAB_DELAY;
    }
}

// 0x801EF740 (204 bytes)
void MonkeyBarForwardAdvance__12CPlayerClimbFv(CPlayerClimb* self) {
    const float longest = 0.4f;
    PositionPlayerBetweenClimberProbes__12CPlayerClimbFv(self);
    SetMonkeyBarClimbingMode__12CPlayerClimbFv(self);
    if (MoveActiveClimberProbe__12CPlayerClimbFv(self) == 1)
        self->barTime = 0.0f;
    if (DoClimbingLeap__12CPlayerClimbFv(self)) {
        self->isActive = 0;
        self->grabDelay = fPLAYER_CLIMBING_REGRAB_DELAY;
    }
    if (self->barTime > longest) {
        self->player->SetMode(kFall);
        self->isActive = 0;
        self->grabDelay = fPLAYER_CLIMBING_REGRAB_DELAY;
    }
    self->barTime += self->elapsed;
}

// 0x801EF80C (44 bytes)
void fn_801EF80C() {
    fn_801EF3EC(1, 65535);
}
}
