#ifndef GAME_PLAYER_CLIMB_HPP
#define GAME_PLAYER_CLIMB_HPP
// CPlayerClimb, a member of the player at 3944.
//
// Class and function names are from the PS2 build. INFERRED: the names of the fields and helpers come from what the code does with them.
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
extern const float fPLAYER_MONKEYBAR_GRAB_LENGTH, fPLAYER_MONKEYBAR_Y_DANGLE_OFFSET, fPLAYER_MONKEYBAR_FORWARD_VELOCITY, fPLAYER_CLIMBING_REGRAB_DELAY;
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

class CPlayerClimb {
public:
    int ShimmyNotClimbing();
    Vec3 GetClimbingHandPosition(int hand);
    int IsClimbingHandStarted(int hand);
    void LimitArmsForClimbRight(Vec3& move);
    void LimitArmsForClimbUp(Vec3& move);
    void InitializeAClimbAnimationHandPositionsSlotForIK(PlayerMode mode);
    Vec3 ClimbGetNextHandDelta(int hand);
    void UpdateArmTrackingStatus();
    void SetClimbingMode();
    void SetMonkeyBarClimbingMode();
    int DoClimbingLeap();
    int CanIGrabAWall();
    int MoveActiveClimberProbe();
    void ConstrainArmReach(Vec3& place);
    void PositionPlayerBetweenClimberProbes();
    int CheckHandsAreNotTooFarApartReleaseIfTheyAre();
    void Setup(ClimbingPlayer* player);
    void Update(float elapsed);
    void LimitArmMovement(Vec3& move);
    int GetClimbHandPosSlotFromMode(PlayerMode mode);
    void InitializeClimbAnimationHandPositionsSlotsForIK();
    int GetRelativeHandPositionForAnim(Vec3& place, int hand);
    void SetupClimbers();
    void MonkeyBarIdleAdvance();
    void MonkeyBarForwardAdvance();

    Vec3 m_shoulders[2];              // 0
    Vec3 m_elbows[2];                 // 24
    Vec3 m_hands[2];                  // 48
    int m_barHand;                    // 72
    int unknown76;
    float m_elapsed;                  // 80
    int m_isActive;                   // 84
    int unknown88;
    ClimbAnimation m_animations[4];   // 92
    int m_animation;                  // 9708
    ClimbingPlayer* m_player;         // 9712
    int unknown9716;
    Matrix44 m_bone;                  // 9720
    char unknown9784[12];
    unsigned m_leapDirection;         // 9796
    float m_grabDelay;                // 9800
    ClimberProbe m_probes[2];         // 9804
    int unknown10340, unknown10344;
    float m_barTime;                  // 10348
    float m_blockedTime;              // 10352

    ClimberProbe& Probe(int hand) { return m_probes[hand]; }
    Vec3 Middle() const {
        const Vec3& from = m_probes[1].found;
        const Vec3& to = m_probes[0].found;
        return from + (to - from) * 0.5f;
    }
};

extern "C" {
extern const JoystickState m_joystick__13CInputManager[];
extern CDebugI lbl_80309C01;
void printValueAt(CDebugI&, const char*, float x, float y, ...) __asm__("sym_CDebugI_PrintToScreen_802269B0");

int isPressed(const void* actions, int action) __asm__("JustStarted__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction");
ModeAnimation* AnyModeAnimationFor__6CActorCFi(ClimbingPlayer*, PlayerMode mode);
Mesh* Mesh__6CActorCFv(ClimbingPlayer*);
float GetAnimationDuration__5CMeshCFi(Mesh*, int animation);
void ActivateOverrideBone__6CActorCFi(ClimbingPlayer*, int bone);
void DeactivateOverrideBone__6CActorCFi(ClimbingPlayer*, int bone);
void ClimbLeap__13CPlayerObjectF7vector3(ClimbingPlayer*, Vec3);
void ClimbLeapAway__13CPlayerObjectFv(ClimbingPlayer*);
int AttemptCliffGrab__13CPlayerObjectFv(ClimbingPlayer*);
int MovePlayerWhileShimmyingOrClimbing__13CPlayerObjectF7vector3f(ClimbingPlayer*, Vec3 place, float distance);

}

inline unsigned Joystick::Held() const { return m_joystick__13CInputManager[number].buttons; }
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
