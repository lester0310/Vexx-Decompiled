#ifndef GAME_PLAYER_CLIMB_HPP
#define GAME_PLAYER_CLIMB_HPP
// CPlayerClimb, a member of the player at 3944.
//
// INFERRED: the names of the fields and helpers come from what the code does with them.
#include "game/enemies_mascot.hpp"

// Where the hands are in one step of a climbing animation.
struct HandPositions {
    Vec3 hands[2];
};
struct ClimbAnimation {
    HandPositions samples[100];
    float step;                     // 2400: the time between two of them
};

extern "C" {
extern const float lbl_802A7AAC, fPLAYER_MONKEYBAR_Y_DANGLE_OFFSET, fPLAYER_MONKEYBAR_FORWARD_VELOCITY, fPLAYER_CLIMBING_REGRAB_DELAY;
}

// Looks for a wall or a bar near a hand.
struct ClimberProbe {
    float height;                   // 0
    float radius;                   // 4
    Vec3 position;                  // 8
    char pad20[24];
    Vec3 hold;                      // 44
    char pad56[176];
    ClimbingPlayer* player;         // 232
    Vec3 found;                     // 236
    char pad248[12];
    int hasFound;                   // 260
    int isBlocked;                  // 264

    const Vec3& Hold() const { return hold; }
    void Search() __asm__("Probe__13CClimberProbeFv");
    void Setup(ClimbingPlayer* owner, float wantedRadius, float wantedHeight) {
        player = owner;
        radius = wantedRadius;
        height = wantedHeight;
    }
    void SetPosition(Vec3 place) { position = place; }
};

struct CPlayerClimb {
    Vec3 shoulders[2];              // 0
    Vec3 elbows[2];                 // 24
    Vec3 hands[2];                  // 48
    int barHand;                    // 72
    int word76;
    float elapsed;                  // 80
    int isActive;                   // 84
    int word88;
    ClimbAnimation animations[4];   // 92
    int animation;                  // 9708
    ClimbingPlayer* player;         // 9712
    int word9716;
    Matrix44 bone;                  // 9720
    char pad9784[12];
    unsigned leapDirection;         // 9796
    float grabDelay;                // 9800
    ClimberProbe probes[2];         // 9804
    int word10340, word10344;
    float barTime;                  // 10348
    float blockedTime;              // 10352

    ClimberProbe& Probe(int hand) { return probes[hand]; }
    Vec3 Middle() const {
        const Vec3& from = probes[1].found;
        const Vec3& to = probes[0].found;
        return from + (to - from) * 0.5f;
    }
};

extern "C" {
extern const JoystickState lbl_8031FB30[];
extern CDebugI lbl_80309C01;
void printValueAt(CDebugI&, const char*, float x, float y, ...) __asm__("sym_CDebugI_PrintToScreen_802269B0");

int isPressed(const void* actions, int action) __asm__("JustStarted__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction");
ModeAnimation* fn_800D00AC(ClimbingPlayer*, PlayerMode mode);
Mesh* Mesh__6CActorCFv(ClimbingPlayer*);
float GetAnimationDuration__5CMeshCFi(Mesh*, int animation);
void fn_800D6328(ClimbingPlayer*, int bone);
void fn_800D62F0(ClimbingPlayer*, int bone);
void ClimbLeap__13CPlayerObjectF7vector3(ClimbingPlayer*, Vec3);
void fn_80198F9C(ClimbingPlayer*);
int AttemptCliffGrab__13CPlayerObjectFv(ClimbingPlayer*);
int MovePlayerWhileShimmyingOrClimbing__13CPlayerObjectF7vector3f(ClimbingPlayer*, Vec3 place, float distance);

int ShimmyNotClimbing__12CPlayerClimbFv(CPlayerClimb*);
Vec3 GetClimbingHandPosition__12CPlayerClimbF26ePlayerCurrentlyMovingHand(CPlayerClimb*, int hand);
int IsClimbingHandStarted__12CPlayerClimbF26ePlayerCurrentlyMovingHand(CPlayerClimb*, int hand);
void LimitArmsForClimbRight__12CPlayerClimbFR7vector3(CPlayerClimb*, Vec3& move);
void LimitArmsForClimbUp__12CPlayerClimbFR7vector3(CPlayerClimb*, Vec3& move);
void InitializeAClimbAnimationHandPositionsSlotForIK__12CPlayerClimbF13eMascotAIMode(CPlayerClimb*, PlayerMode mode);
void UpdateArmTrackingStatus__12CPlayerClimbFv(CPlayerClimb*);
void SetMonkeyBarClimbingMode__12CPlayerClimbFv(CPlayerClimb*);
int DoClimbingLeap__12CPlayerClimbFv(CPlayerClimb*);
int MoveActiveClimberProbe__12CPlayerClimbFv(CPlayerClimb*);
void ConstrainArmReach__12CPlayerClimbFR7vector3(CPlayerClimb*, Vec3& place);
void PositionPlayerBetweenClimberProbes__12CPlayerClimbFv(CPlayerClimb*);
int GetRelativeHandPositionForAnim__12CPlayerClimbFR7vector326ePlayerCurrentlyMovingHand(CPlayerClimb*, Vec3& place, int hand);
void sym_CPlayerClimb_SetupClimbers(CPlayerClimb*);
}

inline unsigned Joystick::Held() const { return lbl_8031FB30[number].buttons; }
inline int AnimationOfMode(PlayerMode mode) {
    switch (mode) {
        case kClimbUp: return 0;
        case kHang39:
        case kClimbLeft: return 1;
        case kHang40:
        case kClimbRight: return 2;
        case kMonkeyBarMove: return 3;
    }
    return 5;
}

#endif
