// Vexx (GJXP51) - CPlayerClimb: the player climbs on walls and hangs on monkey bars; the arms reach for the holds
// Range: 0x801EB9D8 - 0x801EF838 (15968 bytes, 28 functions). The file name is from the PS2 build.
// Built with -mps-float. Owns .rodata 0x802876FC-0x80287928, so the strings and constants must stay literals.
#include "game/enemies_mascot.hpp"
#include "game/player_climb.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8028768C[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_802876B4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802876E0[] = "OS HALTED in DebugHalt()\n";
}

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802876FC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80287728[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80287744[] = "Filename not saved in release builds.";
}

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031ED0C).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;

// 0x801EB9D8 (92 bytes)
int CPlayerClimb::ShimmyNotClimbing() {
    return m_player->ModeId() == kHang39 || m_player->ModeId() == kHang40 || m_player->ModeId() == kHang38;
}

// 0x801EBA34 (448 bytes)
Vec3 CPlayerClimb::GetClimbingHandPosition(int hand) {
    if (m_player->ModeId() == kMonkeyBarIdleRight || m_player->ModeId() == kMonkeyBarIdleLeft || m_player->ModeId() == kMonkeyBarMove)
        return m_probes[hand].Hold();
    if (ShimmyNotClimbing() == 1) {
        return m_player->held.Place(hand);
    }
    return m_player->Climber(hand)->Position();
}

// 0x801EBBF4 (168 bytes)
int CPlayerClimb::IsClimbingHandStarted(int hand) {
    if (m_player->ModeId() != kMonkeyBarIdleRight && m_player->ModeId() != kMonkeyBarIdleLeft && m_player->ModeId() != kMonkeyBarMove && !ShimmyNotClimbing())
        return m_player->Climber(hand)->isHolding;
    return 1;
}

// 0x801EBC9C (740 bytes)
void CPlayerClimb::LimitArmsForClimbRight(Vec3& move) {
    Vec3 place = m_player->ToLocal() * GetClimbingHandPosition(m_player->movingHand);
    const float outer = 0.15f, inner = 0.02f, high = 0.4f, low = 0.05f, step = 0.1f, smallStep = 0.018f;
    place.y -= 0.55f;
    if (m_player->stickY < 0.0f)
        move.y += -m_player->stickY * 0.023f;
    if (m_player->stickY > 0.0f)
        move.y -= m_player->stickY * 0.023f;
    if (m_player->movingHand == 0) {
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
void CPlayerClimb::LimitArmsForClimbUp(Vec3& move) {
    Vec3 place = m_player->ToLocal() * GetClimbingHandPosition(m_player->movingHand);
    const float outer = 0.1f, inner = 0.04f, deep = 0.3f, step = 0.2f;
    place.y -= 0.55f;
    if (m_player->stickX < 0.0f)
        move.x -= m_player->stickX * 0.003f;
    if (m_player->stickX > 0.0f)
        move.x += m_player->stickX * 0.003f;
    if (m_player->movingHand == 0) {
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

extern "C" const float lbl_802877C8[] = {-0.05f, 0.05f};  // INFERRED: of code that left nothing else behind

// 0x801EC214 (5996 bytes)
// Places the bones of an arm: the hand goes to its hold, and the elbow follows. Returns the matrix of the bone.
extern "C" Matrix44* ClimbingArmIKResolve__12CPlayerClimbFPC7matrix4i26ePlayerCurrentlyMovingHand(CPlayerClimb* self, const Matrix44& matrix, int bone, int hand) {
    // The part of the animation in which a hand holds on: a hand that leads and a hand that follows.
    const float leadStart = 0.01f, leadEnd = 0.47f, followStart = 0.48f, followEnd = 0.79f;
    const float upEarly = 0.25f, upLate = 0.75f;
    const float barStart = 0.94f, barEnd = 0.93f;
    if (!self->m_isActive) {
        self->m_bone.Identity();
        return &self->m_bone;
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
        if (self->IsClimbingHandStarted(hand)) {
            // INFERRED: nothing reads this reference. Retail computes the place of the hand before the call, a trace of code that left no instructions.
            // A port can drop it.
            const Vec3& before = self->m_hands[hand];
            Vec3 hold = self->GetClimbingHandPosition(hand);
            self->m_hands[hand] = hold;
            if (self->m_player->ModeId() != kClimbIdle) {
                self->GetRelativeHandPositionForAnim(hold, hand);
                Vec3 held = self->m_player->ToLocal() * self->m_hands[hand];
                Vec3 difference = hold - held;
                float time = self->m_player->mesh->mesh->AnimationTime();
                float length = self->m_player->mesh->mesh->AnimationLength();
                float start, end;
                start = end = 0.0f;
                switch (self->m_player->ModeId()) {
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
                difference = self->m_player->ToWorld().Turned(difference);
                if (self->m_player->movingHand == hand)
                    self->m_hands[hand] += difference;
            }
        } else {
            self->m_bone.Identity();
            return &self->m_bone;
        }
        self->m_shoulders[hand] = place;
        Vec3 reach = self->m_hands[hand] - self->m_shoulders[hand];
        self->m_elbows[hand] = place + reach * 0.2f;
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
        self->m_elbows[hand] += reach;
    }
    Vec3 reach;
    if (bone == upperArm) {
        reach = self->m_elbows[hand] - self->m_shoulders[hand];
    } else if (bone == elbow) {
        reach = self->m_elbows[hand] - self->m_shoulders[hand];
        place = self->m_shoulders[hand] + reach * 0.2f;
    } else if (bone == foreArm) {
        reach = self->m_hands[hand] - self->m_elbows[hand];
        place = self->m_elbows[hand];
    } else if (bone == wrist) {
        reach = self->m_hands[hand] - self->m_elbows[hand];
        place = self->m_elbows[hand] + reach * 0.4f;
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
    self->m_bone = local;
    self->m_bone.Invert();
    self->m_bone = self->m_bone * turn;
    return &self->m_bone;
}

// 0x801ED980 (772 bytes)
void CPlayerClimb::InitializeAClimbAnimationHandPositionsSlotForIK(PlayerMode mode) {
    ModeAnimation* found = AnyModeAnimationFor__6CActorCFi(m_player, mode);
    if (found) {
        int index = found->index;
        int slot = AnimationOfMode(mode);
        m_animations[slot].step = GetAnimationDuration__5CMeshCFi(Mesh__6CActorCFv(m_player), index) / 100.0f;
        float time = 0.0f;
        int i;
        for (i = 0; i < 100; i++) {
            Matrix44 bone;
            bone.Identity();
            Mesh__6CActorCFv(m_player)->GetBoneMatrix(bone, 34, index, time);
            time += m_animations[slot].step;
            m_animations[slot].samples[i].hands[0] = bone.Translation();
            m_animations[slot].samples[i].hands[0].y -= 0.4f;
        }
        time = 0.0f;
        for (i = 0; i < 100; i++) {
            Matrix44 bone;
            bone.Identity();
            Mesh__6CActorCFv(m_player)->GetBoneMatrix(bone, 21, index, time);
            time += m_animations[slot].step;
            m_animations[slot].samples[i].hands[1] = bone.Translation();
            m_animations[slot].samples[i].hands[1].y -= 0.4f;
        }
    }
}

// 0x801EDC84 (772 bytes)
Vec3 CPlayerClimb::ClimbGetNextHandDelta(int hand) {
    Vec3 move(0.0f, 0.0f, 0.0f);
    if (GetRelativeHandPositionForAnim(move, hand) && IsClimbingHandStarted(hand)) {
        Vec3 place = GetClimbingHandPosition(hand);
        place = m_player->ToLocal() * place;
        move -= place;
        switch (m_player->CurrentMode()) {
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
void CPlayerClimb::UpdateArmTrackingStatus() {
    if (m_isActive || m_player->tracksArms) {
        ActivateOverrideBone__6CActorCFi(m_player, 29);
        ActivateOverrideBone__6CActorCFi(m_player, 30);
        ActivateOverrideBone__6CActorCFi(m_player, 31);
        ActivateOverrideBone__6CActorCFi(m_player, 32);
        ActivateOverrideBone__6CActorCFi(m_player, 16);
        ActivateOverrideBone__6CActorCFi(m_player, 17);
        ActivateOverrideBone__6CActorCFi(m_player, 18);
        ActivateOverrideBone__6CActorCFi(m_player, 19);
        if (m_isActive) {
            ActivateOverrideBone__6CActorCFi(m_player, 49);
            ActivateOverrideBone__6CActorCFi(m_player, 45);
        }
    } else {
        DeactivateOverrideBone__6CActorCFi(m_player, 29);
        DeactivateOverrideBone__6CActorCFi(m_player, 30);
        DeactivateOverrideBone__6CActorCFi(m_player, 31);
        DeactivateOverrideBone__6CActorCFi(m_player, 32);
        DeactivateOverrideBone__6CActorCFi(m_player, 16);
        DeactivateOverrideBone__6CActorCFi(m_player, 17);
        DeactivateOverrideBone__6CActorCFi(m_player, 18);
        DeactivateOverrideBone__6CActorCFi(m_player, 19);
        DeactivateOverrideBone__6CActorCFi(m_player, 49);
        DeactivateOverrideBone__6CActorCFi(m_player, 45);
    }
}

// 0x801EE0C8 (216 bytes)
void CPlayerClimb::SetClimbingMode() {
    PlayerMode mode = kClimbIdle;
    if (m_player->stickY < 0.0f) {
        if (distance(m_player->stickX) < 0.5f)
            mode = kClimbUp;
        else if (m_player->stickX > 0.0f)
            mode = kClimbRight;
        else if (m_player->stickX < 0.0f)
            mode = kClimbLeft;
    } else if (m_player->stickY > 0.8f) {
        mode = kClimbDown;
    } else if (m_player->stickX > 0.0f) {
        mode = kClimbRight;
    } else if (m_player->stickX < 0.0f) {
        mode = kClimbLeft;
    }
    m_player->ChangeMode(mode);
}

// 0x801EE1A0 (304 bytes)
void CPlayerClimb::SetMonkeyBarClimbingMode() {
    PlayerMode mode = m_player->CurrentMode();
    if (mode == kMonkeyBarMove) {
        if (distance(m_player->stickY) < 0.5f && distance(m_player->stickX) < 0.5f) {
            mode = kMonkeyBarIdleRight;
            if (m_player->movingHand == 0)
                mode = kMonkeyBarIdleLeft;
        }
    } else if (distance(m_player->stickY) > 0.5f || distance(m_player->stickX) > 0.5f) {
        if (mode == kMonkeyBarIdleRight)
            m_barHand = 0;
        else
            m_barHand = 1;
        mode = kMonkeyBarMove;
    }
    m_player->ChangeMode(mode);
}

// 0x801EE2D0 (724 bytes)
int CPlayerClimb::DoClimbingLeap() {
    if (!isPressed(m_player->actions, 0))
        return 0;
    Joystick joystick = m_player->joystick;
    unsigned direction = joystick.Held() & 0xF0000;
    Vec3 leap(0.0f, 0.0f, 0.0f);
    m_leapDirection = direction;
    if (m_player->ModeId() == kMonkeyBarIdleRight || m_player->ModeId() == kMonkeyBarIdleLeft || m_player->ModeId() == kMonkeyBarMove) {
        m_player->SetMode(kFall);
        m_player->SetVelocity(Vec3(0.0f, 0.0f, 0.0f));
        return 1;
    }
    switch (direction) {
        case 0x40000:
            leap.Set(0.0f, m_player->jumps.Up() * 1.7f, 0.0f);
            break;
        case 0x80000:
            leap.Set(0.0f, 0.0f, 0.0f);
            break;
        case 0x10000:
            leap.Set(-m_player->jumps.Side(), m_player->jumps.SideUp(), 0.0f);
            break;
        case 0x20000:
            leap.Set(m_player->jumps.Side(), m_player->jumps.SideUp(), 0.0f);
            break;
        case 0x50000:
            leap.Set(-m_player->jumps.Side(), m_player->jumps.Up(), 0.0f);
            break;
        case 0x60000:
            leap.Set(m_player->jumps.Side(), m_player->jumps.Up(), 0.0f);
            break;
        case 0x90000:
            leap.Set(-m_player->jumps.Side(), 0.0f, 0.0f);
            break;
        case 0xA0000:
            leap.Set(m_player->jumps.Side(), 0.0f, 0.0f);
            break;
        default:
            ClimbLeapAway__13CPlayerObjectFv(m_player);
            return 1;
    }
    ClimbLeap__13CPlayerObjectF7vector3(m_player, leap);
    return 1;
}

// 0x801EE5A4 (472 bytes)
int CPlayerClimb::CanIGrabAWall() {
    if (m_grabDelay > 0.0f)
        return 0;
    Vec3 place;
    place = m_player->Position() + WorldDirection__6CActorCFRC7vector3(m_player, Vec3(-0.15f, 0.0f, 0.0f));
    m_probes[0].SetPosition(place);
    place = m_player->Position() + WorldDirection__6CActorCFRC7vector3(m_player, Vec3(0.15f, 0.0f, 0.0f));
    m_probes[1].SetPosition(place);
    ClimberProbe& left = m_probes[0];
    ClimberProbe& right = m_probes[1];
    left.Search();
    right.Search();
    return left.hasFound && right.hasFound;
}

// 0x801EE77C (416 bytes)
int CPlayerClimb::MoveActiveClimberProbe() {
    if (m_player->movingHand == 2)
        return 0;
    int hand = m_player->movingHand;
    ClimberProbe& probe = m_probes[hand];
    Vec3 start = probe.position;
    start.y = m_player->position.y;
    Vec3 step = WorldDirection__6CActorCFRC7vector3(m_player, Vec3(0.0f, 0.0f, fPLAYER_MONKEYBAR_FORWARD_VELOCITY * m_elapsed));
    Vec3 place = start + step;
    ConstrainArmReach(place);
    probe.SetPosition(place);
    probe.Search();
    if (probe.hasFound)
        return 1;
    if (probe.isBlocked && AttemptCliffGrab__13CPlayerObjectFv(m_player))
        return 0;
    Probe(hand).SetPosition(start);
    return 0;
}

// 0x801EE91C (788 bytes)
void CPlayerClimb::ConstrainArmReach(Vec3& place) {
    const float outer = 0.15f, inner = 0.05f, high = 0.4f, step = 0.08f;
    place = m_player->ToLocal() * place;
    if (m_player->movingHand == 0) {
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
    place = m_player->ToWorld() * place;
}

// 0x801EEC30 (488 bytes)
void CPlayerClimb::PositionPlayerBetweenClimberProbes() {
    const float longest = 0.2f;
    Vec3 place;
    if (m_player->ModeId() == kMonkeyBarIdleRight)
        place = m_probes[0].found;
    else if (m_player->ModeId() == kMonkeyBarIdleLeft)
        place = m_probes[1].found;
    else
        place = Middle();
    place.y -= fPLAYER_MONKEYBAR_Y_DANGLE_OFFSET;
    if (!MovePlayerWhileShimmyingOrClimbing__13CPlayerObjectF7vector3f(m_player, place, 0.02f)) {
        m_blockedTime += m_elapsed;
        if (m_blockedTime > longest && m_player->CurrentMode() == kMonkeyBarMove)
            m_player->SetMode(kFall);
    } else {
        m_blockedTime = 0.0f;
    }
}

// 0x801EEE18 (1492 bytes)
int CPlayerClimb::CheckHandsAreNotTooFarApartReleaseIfTheyAre() {
    const float widest = 1.43f;
    float longest = 1.0f;
    if (m_player->ModeTime() < 0.3f)
        return 0;
    Vec3 left, right;
    if (m_player->ModeId() == kMonkeyBarIdleRight || m_player->ModeId() == kMonkeyBarIdleLeft || m_player->ModeId() == kMonkeyBarMove) {
        left = m_probes[0].found;
        right = m_probes[1].found;
        longest = 1.3f;
    } else if (ShimmyNotClimbing() == 1) {
        left = m_player->held.Place(0);
        right = m_player->held.Place(1);
    } else {
        left = m_player->climbers[0]->Position();
        right = m_player->climbers[1]->Position();
    }
    bool tooFar = false;
    Vec3 reach = left - right;
    if (Length(reach) > widest) {
        tooFar = true;
    } else {
        reach = left - m_player->Position();
        printValue(lbl_80309C01, "L Dist = %f", Length(reach));
        if (Length(reach) > longest) {
            tooFar = true;
        } else {
            reach = right - m_player->Position();
            printValue(lbl_80309C01, "R Dist = %f", Length(reach));
            if (Length(reach) > longest)
                tooFar = true;
        }
    }
    if (tooFar) {
        m_player->SetMode(kFall);
        m_player->SetVelocity(Opposite(ForwardInWorld__6CActorCFv(m_player), 4.0f));
        return 1;
    }
    return 0;
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_802878E4[] = "Blocking on an async load for CRC=%x.\n";

// 0x801EF3EC (40 bytes): the compiler made it in the original, for a static object that many files have
extern "C" void __sinit_PlayerClimb_cpp(int construct, int priority) {
    if (priority != 65535)
        return;
    if (construct == 0)
        return;
    staticObject.m_value = 0;
}

// 0x801EF414 (64 bytes)
void CPlayerClimb::Setup(ClimbingPlayer* player) {
    m_player = player;
    SetupClimbers();
    m_grabDelay = 0.0f;
    m_barTime = 0.0f;
}

// 0x801EF454 (88 bytes)
void CPlayerClimb::Update(float elapsed) {
    UpdateArmTrackingStatus();
    float delay = m_grabDelay;
    m_elapsed = elapsed;
    if (delay > 0.0f)
        m_grabDelay = delay - elapsed;
}

// 0x801EF4AC (88 bytes)
void CPlayerClimb::LimitArmMovement(Vec3& move) {
    switch (m_animation) {
        case 0:
            LimitArmsForClimbUp(move);
            break;
        case 2:
            LimitArmsForClimbRight(move);
            break;
        case 1:
            LimitArmsForClimbRight(move);
            break;
    }
}

// 0x801EF504 (108 bytes)
int CPlayerClimb::GetClimbHandPosSlotFromMode(PlayerMode mode) {
    return AnimationOfMode(mode);
}

// 0x801EF570 (84 bytes)
void CPlayerClimb::InitializeClimbAnimationHandPositionsSlotsForIK() {
    InitializeAClimbAnimationHandPositionsSlotForIK(kClimbUp);
    InitializeAClimbAnimationHandPositionsSlotForIK(kClimbLeft);
    InitializeAClimbAnimationHandPositionsSlotForIK(kClimbRight);
    InitializeAClimbAnimationHandPositionsSlotForIK(kMonkeyBarMove);
}

// 0x801EF5C4 (220 bytes)
int CPlayerClimb::GetRelativeHandPositionForAnim(Vec3& place, int hand) {
    if (m_animation <= 3 && hand != 2) {
        int sample = static_cast<int>(Mesh__6CActorCFv(m_player)->AnimationTime() / m_animations[m_animation].step);
        if (sample <= 99) {
            place = m_animations[m_animation].samples[sample].hands[hand];
            return 1;
        }
    }
    place.Set(0.0f, 0.0f, 0.0f);
    return 0;
}

// 0x801EF6A0 (60 bytes)
void CPlayerClimb::SetupClimbers() {
    m_probes[0].Setup(m_player, 0.2f, fPLAYER_MONKEYBAR_GRAB_LENGTH);
    m_probes[1].Setup(m_player, 0.2f, fPLAYER_MONKEYBAR_GRAB_LENGTH);
}

// 0x801EF6DC (100 bytes)
void CPlayerClimb::MonkeyBarIdleAdvance() {
    m_barTime = 0.0f;
    PositionPlayerBetweenClimberProbes();
    SetMonkeyBarClimbingMode();
    if (DoClimbingLeap() != 0) {
        m_isActive = 0;
        m_grabDelay = fPLAYER_CLIMBING_REGRAB_DELAY;
    }
}

// 0x801EF740 (204 bytes)
void CPlayerClimb::MonkeyBarForwardAdvance() {
    const float longest = 0.4f;
    PositionPlayerBetweenClimberProbes();
    SetMonkeyBarClimbingMode();
    if (MoveActiveClimberProbe() == 1)
        m_barTime = 0.0f;
    if (DoClimbingLeap()) {
        m_isActive = 0;
        m_grabDelay = fPLAYER_CLIMBING_REGRAB_DELAY;
    }
    if (m_barTime > longest) {
        m_player->SetMode(kFall);
        m_isActive = 0;
        m_grabDelay = fPLAYER_CLIMBING_REGRAB_DELAY;
    }
    m_barTime += m_elapsed;
}

// 0x801EF80C (44 bytes)
extern "C" void _GLOBAL__I_PlayerClimb_cpp() {
    __sinit_PlayerClimb_cpp(1, 65535);
}
