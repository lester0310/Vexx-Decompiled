// Vexx (GJXP51) - CPlayerClimb: bones of the arms and the grip of the hands
// Range: 0x801EC214 - 0x801EE1A0 (8076 bytes, 5 functions)
// Built with -mps-float. Owns .rodata 0x802877D0-0x80287868, so the constants must stay literals.
#include "game/enemies_mascot.hpp"
#include "game/player_climb.hpp"

extern "C" {
// 0x801EC214 (5996 bytes)
// Places the bones of an arm: the hand goes to its hold, and the elbow follows. Returns the matrix of the bone.
Matrix44* ClimbingArmIKResolve__12CPlayerClimbFPC7matrix4i26ePlayerCurrentlyMovingHand(CPlayerClimb* self, const Matrix44& matrix, int bone, int hand) {
    // The part of the animation in which a hand holds on: a hand that leads and a hand that follows.
    const float leadStart = 0.01f, leadEnd = 0.47f, followStart = 0.48f, followEnd = 0.79f;
    const float upEarly = 0.25f, upLate = 0.75f;
    const float barStart = 0.94f, barEnd = 0.93f;
    if (!self->isActive) {
        self->bone.Identity();
        return &self->bone;
    }
    int upperArm, elbow, foreArm, wrist;
    if (hand == 1) {
        upperArm = 16;
        elbow = 17;
        foreArm = 18;
        wrist = 19;
    } else {
        upperArm = 29;
        elbow = 30;
        foreArm = 31;
        wrist = 32;
    }
    Matrix44 local = matrix;
    Vec3 place = local.Translation();
    if (bone == upperArm) {
        if (IsClimbingHandStarted__12CPlayerClimbF26ePlayerCurrentlyMovingHand(self, hand)) {
            int offset = hand * sizeof(Vec3);          // computed before the call
            Vec3 hold = GetClimbingHandPosition__12CPlayerClimbF26ePlayerCurrentlyMovingHand(self, hand);
            *(Vec3*)((char*)self->hands + offset) = hold;
            if (self->player->ModeId() != kClimbIdle) {
                GetRelativeHandPositionForAnim__12CPlayerClimbFR7vector326ePlayerCurrentlyMovingHand(self, hold, hand);
                Vec3 held = self->player->ToLocal() * self->hands[hand];
                Vec3 difference = hold - held;
                float time = self->player->mesh->mesh->AnimationTime();
                float length = self->player->mesh->mesh->AnimationLength();
                float start, end;
                start = end = 0.0f;
                switch (self->player->ModeId()) {
                    case kClimbUp:
                        if (hand == 1) {
                            start = upLate;
                            end = upEarly;
                        } else {
                            start = upEarly;
                            end = upLate;
                        }
                        break;
                    case kHang39:
                    case kClimbLeft:
                        if (hand == 1) {
                            start = followStart;
                            end = followEnd;
                        } else {
                            start = leadStart;
                            end = leadEnd;
                        }
                        difference.y *= 0.2f;
                        break;
                    case kHang40:
                    case kClimbRight:
                        if (hand == 1) {
                            start = leadStart;
                            end = leadEnd;
                        } else {
                            start = followStart;
                            end = followEnd;
                        }
                        difference.y *= 0.2f;
                        break;
                    case kMonkeyBarMove:
                    case kMonkeyBarIdleRight:
                    case kMonkeyBarIdleLeft:
                        if (hand == 1) {
                            start = upEarly;
                            end = barEnd;
                        } else {
                            start = barStart;
                            end = upEarly;
                        }
                        difference.y *= 1.2f;
                        break;
                }
                float weight = 0.0f;
                if (start > end) {
                    float shift = length - start;
                    time += shift;
                    start = 0.0f;
                    end += shift;
                    if (time > length)
                        time -= length;
                }
                if (time >= start && time <= end) {
                    float half = (end - start) * 0.5f;
                    weight = time - start;
                    weight -= half;
                    weight = Magnitude(weight) / half;
                    weight *= weight;
                    weight *= weight;
                    weight = 1.0f - weight;
                }
                difference *= weight;
                difference = self->player->ToWorld().Turned(difference);
                if (self->player->movingHand == hand)
                    self->hands[hand] += difference;
            }
        } else {
            self->bone.Identity();
            return &self->bone;
        }
        self->shoulders[hand] = place;
        Vec3 reach = self->hands[hand] - self->shoulders[hand];
        self->elbows[hand] = place + reach * 0.2f;
        float length = Length(reach);
        if (length < 0.7f) {
            if (hand == 1)
                reach.RotateY(-1.5707964f);
            else
                reach.RotateY(1.5707964f);
            NormalizeOrGrow(reach);
            float missing = 0.7f - length;
            reach.Set(reach.x * missing * 0.2f, reach.y * missing * 0.2f, reach.z * missing * 0.2f);
        } else {
            reach.Set(0.0f, 0.0f, 0.0f);
        }
        self->elbows[hand] += reach;
    }
    Vec3 reach;
    if (bone == upperArm) {
        reach = self->elbows[hand] - self->shoulders[hand];
    } else if (bone == elbow) {
        reach = self->elbows[hand] - self->shoulders[hand];
        place = self->shoulders[hand] + reach * 0.2f;
    } else if (bone == foreArm) {
        reach = self->hands[hand] - self->elbows[hand];
        place = self->elbows[hand];
    } else if (bone == wrist) {
        reach = self->hands[hand] - self->elbows[hand];
        place = self->elbows[hand] + reach * 0.4f;
    }
    Matrix44 rest;
    rest.Identity();
    Matrix44 turn;
    turn.Identity();
    if (hand == 1) {
        rest.Rotate(Vec3(1.5707964f, 1.5707964f, 0.0f));
        turn.RotateZ(-x_atan2__Fff(reach.x, reach.z));
        float flat = x_sqrt__Ff(reach.x * reach.x + reach.z * reach.z);
        turn.PreRotateY(-x_atan2__Fff(reach.y, flat));
    } else {
        rest.Rotate(Vec3(-1.5707964f, -1.5707964f, 0.0f));
        turn.RotateZ(x_atan2__Fff(reach.x, reach.z));
        float flat = x_sqrt__Ff(reach.x * reach.x + reach.z * reach.z);
        turn.PreRotateY(-x_atan2__Fff(reach.y, flat));
    }
    turn = rest * turn;
    turn.SetTranslation(place);
    self->bone = local;
    self->bone.Invert();
    self->bone = self->bone * turn;
    return &self->bone;
}

// 0x801ED980 (772 bytes)
void InitializeAClimbAnimationHandPositionsSlotForIK__12CPlayerClimbF13eMascotAIMode(CPlayerClimb* self, PlayerMode mode) {
    ModeAnimation* found = fn_800D00AC(self->player, mode);
    if (found) {
        int index = found->index;
        int slot = AnimationOfMode(mode);
        self->animations[slot].step = GetAnimationDuration__5CMeshCFi(Mesh__6CActorCFv(self->player), index) / 100.0f;
        float time = 0.0f;
        int i;
        for (i = 0; i < 100; i++) {
            Matrix44 bone;
            bone.Identity();
            Mesh__6CActorCFv(self->player)->GetBoneMatrix(bone, 34, index, time);
            time += self->animations[slot].step;
            self->animations[slot].samples[i].hands[0] = bone.Translation();
            self->animations[slot].samples[i].hands[0].y -= 0.4f;
        }
        time = 0.0f;
        for (i = 0; i < 100; i++) {
            Matrix44 bone;
            bone.Identity();
            Mesh__6CActorCFv(self->player)->GetBoneMatrix(bone, 21, index, time);
            time += self->animations[slot].step;
            self->animations[slot].samples[i].hands[1] = bone.Translation();
            self->animations[slot].samples[i].hands[1].y -= 0.4f;
        }
    }
}

// 0x801EDC84 (772 bytes)
Vec3 ClimbGetNextHandDelta__12CPlayerClimbF26ePlayerCurrentlyMovingHand(CPlayerClimb* self, int hand) {
    Vec3 move(0.0f, 0.0f, 0.0f);
    if (GetRelativeHandPositionForAnim__12CPlayerClimbFR7vector326ePlayerCurrentlyMovingHand(self, move, hand) && IsClimbingHandStarted__12CPlayerClimbF26ePlayerCurrentlyMovingHand(self, hand)) {
        Vec3 place = GetClimbingHandPosition__12CPlayerClimbF26ePlayerCurrentlyMovingHand(self, hand);
        place = self->player->ToLocal() * place;
        move -= place;
        switch (self->player->CurrentMode()) {
            case kClimbUp:
                move.z = move.x = 0.0f;
                if (move.y < 0.0f)
                    move.Set(0.0f, 0.0f, 0.0f);
                break;
            case kHang39:
            case kClimbLeft:
                move.z = move.y = 0.0f;
                if (move.x > 0.0f)
                    move.Set(0.0f, 0.0f, 0.0f);
                break;
            case kHang40:
            case kClimbRight:
                move.z = move.y = 0.0f;
                if (hand == 0)
                    printValueAt(lbl_80309C01, "LH Move X= %f", 128.0f, 128.0f, move.x);
                else
                    printValueAt(lbl_80309C01, "RH Move X= %f", 128.0f, 148.0f, move.x);
                if (move.x < 0.0f)
                    move.Set(0.0f, 0.0f, 0.0f);
                break;
            case kMonkeyBarMove:
                move.y = move.x = 0.0f;
                if (move.z > 0.0f)
                    move.Set(0.0f, 0.0f, 0.0f);
                break;
        }
    }
    return move;
}

// 0x801EDF88 (320 bytes)
void UpdateArmTrackingStatus__12CPlayerClimbFv(CPlayerClimb* self) {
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
void SetClimbingMode__12CPlayerClimbFv(CPlayerClimb* self) {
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
}
