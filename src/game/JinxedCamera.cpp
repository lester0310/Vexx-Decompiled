// Vexx (GJXP51) - CJinxedCamera: the camera of the game. It follows the player or goes to the view of the player
// Range: 0x801AB340 - 0x801ACD80 (6720 bytes, 50 functions). Built with -mps-float.
//
// The file name is from the PS2 build. Owns .rodata 0x80280DF0-0x80281010, so all constants must stay literals.
#pragma implementation "jinxed_camera.hpp"
#include "game/player.hpp"
#include "game/camera_math.hpp"
#include "game/free_follow_camera.hpp"
#include "game/mini_game_camera.hpp"

// INFERRED: nothing reads them. Retail has them here, perhaps of a source file that is otherwise gone.
static float lbl_802A7B98[3] __attribute__((aligned(8))) = {2.0f, 2.0f, 0.15f};

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80280D80[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80280DAC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80280DC8[] = "Filename not saved in release builds.";
}

// The switches of CJinxedGame that the camera reads
struct CameraSwitches {
    char unknown0[280];
    int m_showsLookAtPoint;         // 280
    char unknown284[16];
    int m_showsFollowBehavior;      // 300
    int m_showsFirstPerson;         // 304
    int m_followSwitch;             // 308
    int m_freezesLookAt;            // 312
    int unknown316;
    int m_ignoresInfluencers;       // 320
    char unknown324[32];
    int m_canLock;                  // 356
};

struct color {
    unsigned char r, g, b, a;
    color() {}
    color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        a = alpha;
        r = red;
        g = green;
        b = blue;
    }
    void Set(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        a = alpha;
        r = red;
        g = green;
        b = blue;
    }
};

extern "C" {
extern CameraSwitches* _g_JinxedGame;
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__13CPlayerObject;
int InterLevelPortal__7CPortalCFv(const CPortal* portal);
void DRAW_SetL2W__FPC7matrix4PC7matrix4(const matrix4* first, const matrix4* second);
void RenderSphereWireFrame__9RenderingFRC7vector3f5colorf(const vector3& center, float radius, color lines, float segments);
void SetLookatYBlendOverride__25CFreeFollowCameraBehaviorFf(CFreeFollowCameraBehavior* self, float value);
void SetPosition__25CFreeFollowCameraBehaviorFRC7vector3(CActor* self, const vector3& position);
}

// What the joystick does with the camera: the right stick turns it, the button 0x800 locks it or puts it behind the player
const CJinxedCameraAction CJinxedCamera::m_CameraJoystickActions[4] = {
    {0, 0, 4, 0, 2, 0, 0, 0, 0, 0, &CJinxedCamera::m_joystickX, 0},
    {0, 0, 4, 0, 3, &CJinxedCamera::HandleJoystickCameraControlAxes, &CJinxedCamera::HandleJoystickCameraControlAxes, 0, 0, 0, &CJinxedCamera::m_joystickY, 0},
    {0x800, 0, 4, 0, 4, &CJinxedCamera::HandleCameraChaseJustStarted, 0, 0, 0, 0, 0, 0},
    {0x800, 0, 4, 0, 4, &CJinxedCamera::HandleCameraLockInPlace, 0, 0, 0, 0, 0, 0},
};

// 16: the camera of a mini game, which looks at all players
static inline int IsMiniGame(const CLevel* level) { return level->Flags() & 16; }

// The same as FollowBehavior(), expanded
static inline CFreeFollowCameraBehavior* Follow(const CJinxedCamera* camera) {
    return static_cast<CFreeFollowCameraBehavior*>(camera->m_followBehavior.Get());
}

// 0x801AB340 (316 bytes)
void CJinxedCamera::Setup() {
    if (HasPrivateSetting(0x200))
        return;
    CThirdPersonCamera::Setup();
    if (!IsMiniGame(m_level)) {
        m_followBehavior.Link(new CFreeFollowCameraBehavior("FreeFollowCameraBehavior", 0, 0));
        m_level->SpawnActor(m_followBehavior.Get(), 0);
        FollowBehavior()->TurnOn();
        AddPublicSetting(PublicSettingType(0x20));
    } else {
        m_miniGameBehavior.Link(new CMiniGameCameraBehavior("MiniGameCameraBeh", 0, 0));
        m_level->SpawnActor(m_miniGameBehavior.Get(), 0);
        MiniGameBehavior()->TurnOn();
    }
}

// Not read by any code
extern "C" const char lbl_80280F20[] = "Camera locked";
extern "C" const char lbl_80280F30[] = "Camera unlocked";

static inline int IsAtPortal(const CThirdPersonCamera* camera) {
    int isAtPortal = 1;
    if (!camera->m_portal)
        isAtPortal = 0;
    return isAtPortal;
}

// 0x801AB47C (248 bytes)
int CJinxedCamera::CanGoToFirstPerson() {
    int can = 0;
    if (!IsMiniGame(m_level) && !IsAtPortal(this) && m_focusActor.Get() && !(m_hasForcedPosition | m_hasForcedLookAt)
        && ActorCast<CPlayerObject, &m_dynamic_cast_info__13CPlayerObject>(m_focusActor.Get()))
        can = 1;
    return can;
}

// 0x801AB574 (488 bytes): back behind the player, if nothing is in the way
void CJinxedCamera::FirstPersonOff() {
    HandleUserInducedMovementEnding();
    m_firstPersonBlend.Setup(m_firstPersonBlend.m_value, 0.0f, 0.5f);
    if (FollowBehavior() && m_focusActor.Get()) {
        vector3 behind = m_focusActor.Get()->m_position;
        behind += m_focusActor.Get()->BackwardInWorld() * 4.0f;
        vector3 start = m_focusActor.Get()->m_position;
        vector3 end = behind;
        CCollision collision;
        if (m_level->FindClosestBlockingCollisionFromSphere(collision, m_focusActor.Get(), 3, start, end - start, 0.2f))
            ResetFollowCoordinates(1);
        else
            SetPosition__25CFreeFollowCameraBehaviorFRC7vector3(FollowBehavior(), behind);
    } else {
        ResetFollowCoordinates(1);
    }
}

// Retail makes a copy of the position for each use: a function of the player returned it by value.
static inline vector3 CopyOf(const vector3& v) { return v; }
// The debug build drew a sphere here.
static inline void DrawDebugSphere(const vector3&, const color&) {}

// 0x801AB75C (548 bytes)
void CJinxedCamera::AdvanceFirstPerson(float time) {
    m_firstPersonBlend.Update(time);
    if (m_firstPersonBlend.m_value == 0.0f || (m_hasForcedPosition | m_hasForcedLookAt))
        return;
    CActor* actor = m_level->Player(0);
    if (!actor)
        return;
    CPlayerObject* player = ActorCast<CPlayerObject, &m_dynamic_cast_info__13CPlayerObject>(actor);
    const vector3& eye = player->m_lookTarget;
    const vector3& target = player->m_lookPosition;
    if (_g_JinxedGame->m_showsFirstPerson) {
        color lines;
        lines.Set(255, 255, 0, 255);
        DrawDebugSphere(CopyOf(eye), lines);
        lines.Set(128, 128, 0, 255);
        DrawDebugSphere(CopyOf(target), lines);
    }
    AddPosition(CopyOf(eye), m_firstPersonBlend.m_value, Priority(4), 0, "F. Person");
    float rest = 1.0f - m_firstPersonBlend.m_value;
    SetPriorityAttenuation(Priority(1), rest);
    SetPriorityAttenuation(Priority(2), rest);
    SetPriorityAttenuation(Priority(3), rest);
    AddLookAtPosition(CopyOf(target), m_firstPersonBlend.m_value, Priority(4), 0, "F. Person");
    SetLookAtPriorityAttenuation(Priority(1), rest);
    SetLookAtPriorityAttenuation(Priority(2), rest);
    SetLookAtPriorityAttenuation(Priority(3), rest);
}

// A small push of the stick counts as none.
static inline void DeadZone(float& value) {
    const float limit = 0.3f;
    const float scale = 1.0f / (1.0f - limit);
    if (value > limit)
        value = (value - limit) * scale;
    else if (value < -limit)
        value = (value + limit) * scale;
    else
        value = 0.0f;
}

static inline bool CanTakeControl(const CThirdPersonCamera* camera) {
    bool result = false;
    if (camera->m_controlTime <= 0 || (camera->m_flags & 32))
        result = true;
    return result;
}

// 0x801AB980 (288 bytes)
void CJinxedCamera::HandleJoystickCameraControlAxes(float, float) {
    DeadZone(m_joystickX);
    DeadZone(m_joystickY);
    if (CanTakeControl(this)) {
        if (FollowBehavior()) {
            FollowBehavior()->m_userTurn = m_joystickX;
            FollowBehavior()->m_userHeight = m_joystickY;
        }
    } else {
        if (FollowBehavior()) {
            FollowBehavior()->m_userTurn = m_joystickX;
            FollowBehavior()->m_userHeight = m_joystickY;
        }
    }
}

// Not read by any code
extern "C" const char lbl_80280F74[] = "Camera Influenced";
extern "C" const float lbl_80280F88 = 0.0f;

// 0x801ABAA0 (368 bytes)
void CJinxedCamera::UpdateMicrophone() {
    CMicrophone* found = m_level->Microphone(0);
    if (found) {
        CActor* microphone = reinterpret_cast<CActor*>(found);
        vector3 position;
        position = LookAtPosition();
        if (m_microphoneActor.Get())
            position = m_microphoneActor->m_position;
        else if (m_focusActor.Get())
            position = m_focusActor.Get()->m_position;
        microphone->SetPosition(position);
        microphone->SetRotations(m_rotation.Angles());
        const vector3& velocity = m_physics ? m_physics->m_velocity : m_ZeroVector;
        if (!microphone->m_physics)
            microphone->AddPhysics();
        microphone->m_physics->m_velocity = velocity;
    }
}

// Does the player that the camera follows have an active joystick?
static inline int HasActiveJoystick(const CActor* actor) {
    int isActive = 0;
    if (actor->m_joystick && actor->JoystickIsActive())
        isActive = 1;
    return isActive;
}
static inline void StoreJoystick(CJinxedCameraJoystickHandler& handler, CJoystickNumber number) { handler.m_joystickNumber = number; }
static inline CJoystickNumber JoystickOf(const CActor* actor) {
    CJoystickNumber joystick;
    joystick.m_number = actor->LastJoystickId();
    return joystick;
}

// 0x801ABC10 (340 bytes)
void CJinxedCamera::Update(float time) {
    if (!m_wasUpdated) {
        m_wasUpdated = 1;
        KeepOutOfWalls();
    }
    if (FollowBehavior()) {
        FollowBehavior()->m_isShown = _g_JinxedGame->m_showsFollowBehavior;
        FollowBehavior()->unknown1768 = _g_JinxedGame->m_followSwitch;
    }
    m_isLookAtFrozen = _g_JinxedGame->m_freezesLookAt;
    unknown1424 = _g_JinxedGame->unknown316;
    SetIgnoreInfluencers(_g_JinxedGame->m_ignoresInfluencers);
    UpdateMicrophone();
    if (!IsMiniGame(m_level) && m_focusActor.Get() && HasActiveJoystick(m_focusActor.Get())) {
        StoreJoystick(m_joystickHandler, JoystickOf(m_focusActor.Get()));
        m_joystickHandler.Update(time, this);
    }
    AdvanceFirstPerson(time);
    CThirdPersonCamera::Update(time);
}

// 0x801ABD64 (268 bytes)
void CJinxedCamera::HandlePortalCrossed(CPortal* portal, CActor* other) {
    CThirdPersonCamera::HandlePortalCrossed(portal, other);
    if (InterLevelPortal__7CPortalCFv(portal)) {
        m_level->SetCamera(this);
        if (!IsMiniGame(m_level) && FollowBehavior()) {
            reinterpret_cast<CActor*>(portal)->m_level->RemoveActor(FollowBehavior());
            m_level->AddActor(FollowBehavior(), 0);
            FollowBehavior()->Update(1.0f / 60.0f);
            FollowBehavior()->HandlePortalCrossed(0, 0);
        }
    }
    if (FollowBehavior())
        FollowBehavior()->ZeroPreviousMovementsArray();
}

// 0x801ABE70 (212 bytes)
void CJinxedCamera::UseUnderwaterSwimCam(int isUsed) {
    if (m_followBehavior.Get()) {
        if (isUsed) {
            vector3 direction(0.0f, 0.0f, 4.0f);
            Follow(this)->MaintainVectorRelativeToFocusActor(direction, 0.1f, 90.0f, 1.0f);
            direction.Set(0.0f, 0.0f, -1.0f);
            Follow(this)->MaintainLookatVectorRelativeToFocusActor(direction);
        } else {
            Follow(this)->HaltMaintainingRelativeVector();
            Follow(this)->HaltMaintainingLookatRelativeVector();
        }
    }
}

// 0x801ABF44 (256 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CJinxedCamera::KeepOutOfWalls() {
    if (m_focusActor.Get()) {
        vector3 start = m_focusActor.Get()->CameraTrackingPosition();
        vector3 movement = m_position - start;
        CCollision collision;
        if (m_level->FindClosestBlockingCollisionFromSphere(collision, m_focusActor.Get(), 3, start, movement, 0.2f)) {
            SetPosition(collision.SourcePosition());
            ResetFollowCoordinates(1);
        }
    }
}

// Not read by any code: a text of an inline function that waits for a resource, and constants of functions that the original linker removed
extern "C" const char lbl_80280FAC[] = "Blocking on an async load for CRC=%x.\n";
extern "C" const float lbl_80280FD4 = 0.0f;  // the first copy of CJoystickHandler::Update reads it (minigame_container_copies)
extern "C" const float lbl_80280FD8 = 0.0f;

// Blocks of memory for the cameras, and a buffer of lines for debugging
struct BlockPool {
    int words[5];
};
struct LineSegments {
    int words[202];
};
extern "C" {
void* __ct__Q29Rendering28CBufferedLineSegmentVertexesFv(LineSegments* self);                  // constructor
void __dt__Q29Rendering28CBufferedLineSegmentVertexesFv(LineSegments* self, int flags);
void* __ct__9BlockPoolFii(BlockPool* self, int size, int count); // constructor
void __dt__9BlockPoolFv(BlockPool* self, int flags);           // destructor
void* Allocate__9BlockPoolFv(BlockPool* self);                     // a new block
void Free__9BlockPoolFPv(BlockPool* self, void* block);         // gives a block back
// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word.
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;  // 0x8031E780
LineSegments lbl_8031E788;
BlockPool s_CameraPool;

// 0x801AC044 (132 bytes): the initializer of the static objects. The compiler would write it at the end of the file
void __sinit_JinxedCamera_cpp(int isStart, unsigned int priority) {
    if (priority == 0xFFFF) {
        if (isStart) {
            staticObject.m_value = 0;
            __ct__Q29Rendering28CBufferedLineSegmentVertexesFv(&lbl_8031E788);
            __ct__9BlockPoolFii(&s_CameraPool, sizeof(CJinxedCamera), 3);
        } else {
            __dt__9BlockPoolFv(&s_CameraPool, 2);
            __dt__Q29Rendering28CBufferedLineSegmentVertexesFv(&lbl_8031E788, 2);
        }
    }
}
}

// 0x801AC0C8 (36 bytes)
void CJinxedCamera::SetMicrophoneActor(CActor* actor) { m_microphoneActor.Link(actor); }

CActor::dynamic_cast_info_type CJinxedCamera::m_dynamic_cast_info = {&CThirdPersonCamera::m_dynamic_cast_info};

// 0x801AC0EC (12 bytes)
const CActor::dynamic_cast_info_type* CJinxedCamera::dynamic_cast_info() const { return &m_dynamic_cast_info; }

// 0x801AC0F8 (140 bytes)
CJinxedCamera::CJinxedCamera(const char* name, const char* className, const char* geometryFileName) : CThirdPersonCamera(name, className, geometryFileName) {
    Initialize();
}

// 0x801AC184 (136 bytes)
CJinxedCamera::~CJinxedCamera() { EndBehaviors(); }

// 0x801AC20C (112 bytes)
void CJinxedCamera::Initialize() {
    m_followBehavior.Link(0);
    m_miniGameBehavior.Link(0);
    m_isFirstPerson = 0;
    m_joystickY = m_joystickX = 0.0f;
    m_joystickHandler.SetActions(m_CameraJoystickActions, 4);
    m_wasUpdated = 0;
}

// 0x801AC27C (60 bytes)
void CJinxedCamera::Begin() {
    if (!HasPrivateSetting(0x400))
        CActor::Begin();
}

// 0x801AC2B8 (144 bytes)
void CJinxedCamera::EndBehaviors() {
    if (m_followBehavior.Get())
        m_followBehavior->End();
    if (m_miniGameBehavior.Get())
        m_miniGameBehavior->End();
}

// 0x801AC348 (32 bytes)
void CJinxedCamera::TurnOn() { CActor::TurnOn(); }

// 0x801AC368 (52 bytes)
void CJinxedCamera::HandleCameraLockInPlace(float, float) {
    if (_g_JinxedGame->m_canLock)
        ToggleLockedState();
}

// 0x801AC39C (204 bytes): turns the camera behind the player
void CJinxedCamera::HandleCameraChaseJustStarted(float, float) {
    if (FollowBehavior() && m_focusActor.Get() && CanTakeControl(this))
        FollowBehavior()->SetDesiredYaw(m_focusActor.Get()->m_rotation.Angles().y, 1);
}

// 0x801AC468 (104 bytes)
void CJinxedCamera::FirstPersonOn() {
    m_isFirstPerson = 1;
    m_firstPersonBlend.Setup(0.0f, 1.0f, 0.5f);
    UserTakingControlOfCamera();
}

// 0x801AC4D0 (176 bytes)
void CJinxedCamera::Render() {
    CBlendedCamera::Render();
    if (!m_renderKind) {
        DRAW_SetL2W__FPC7matrix4PC7matrix4(0, 0);
        if (_g_JinxedGame->m_showsLookAtPoint) {
            color lines(255, 0, 0, 255);
            RenderSphereWireFrame__9RenderingFRC7vector3f5colorf(LookAtPosition(), 0.1f, lines, 12.0f);
        }
    }
}

// 0x801AC580 (32 bytes)
float CJinxedCamera::BounceBack(CActor& other, const CCollision& collision) { return CActor::BounceBack(other, collision); }

// 0x801AC5A0 (128 bytes)
void CJinxedCamera::SetFollowRadii(float radius1, float radius2, float radius3, float radius4) {
    if (FollowBehavior())
        FollowBehavior()->SetControlRadii(radius1, radius2, radius3, radius4);
}

// 0x801AC620 (60 bytes): does nothing with the value
void CJinxedCamera::SetFollowLookatYBlendOverride(float) {
    if (FollowBehavior())
        FollowBehavior();
}

// 0x801AC65C (116 bytes)
void CJinxedCamera::AddFollowAdditionalMovement(const vector3& movement) {
    if (FollowBehavior())
        FollowBehavior()->m_additionalMovement += movement;
}

// 0x801AC6D0 (80 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CJinxedCamera::SetLookatYBlendOverride(float value) {
    if (FollowBehavior())
        SetLookatYBlendOverride__25CFreeFollowCameraBehaviorFf(FollowBehavior(), value);
}

// 0x801AC720 (68 bytes)
void CJinxedCamera::DoResetFollowCoordinates() {
    if (FollowBehavior())
        SetPosition__25CFreeFollowCameraBehaviorFRC7vector3(FollowBehavior(), m_position);
}

// 0x801AC764 (96 bytes)
void CJinxedCamera::SetFollowVerticalDifferenceRangeOverride(float low, float high) {
    if (FollowBehavior())
        FollowBehavior()->SetVerticalDifferenceRangeOverride(low, high);
}

// 0x801AC7C4 (96 bytes)
void CJinxedCamera::SetFollowVerticalDifferenceRange(float low, float high) {
    if (FollowBehavior())
        FollowBehavior()->SetVerticalDifferenceRange(low, high);
}

// 0x801AC824 (80 bytes)
void CJinxedCamera::SetDistanceBelowToBeginVerticalBlendSpeedRampUp(float distance) {
    if (FollowBehavior())
        FollowBehavior()->SetDistanceBelowToBeginVerticalBlendSpeedRampUp(distance);
}

// 0x801AC874 (152 bytes)
void CJinxedCamera::AddActorToKeepInView(CActor* actor, int a, int b, int c) {
    if (!IsMiniGame(m_level)) {
        if (FollowBehavior()->AddActorToKeepInView(actor, a, b, c)) {
            FollowBehavior()->m_followDistance = m_parameters.m_followDistance;
            FollowBehavior();
        }
    } else {
        MiniGameBehavior()->AddActorToKeepInView(actor);
    }
}

// 0x801AC90C (96 bytes)
void CJinxedCamera::RemoveActorToKeepInView(CActor* actor) {
    if (!IsMiniGame(m_level))
        FollowBehavior()->RemoveActorToKeepInView(actor);
    else
        MiniGameBehavior()->RemoveActorToKeepInView(actor);
}

// 0x801AC96C (84 bytes)
void CJinxedCamera::RemoveAllActorsToKeepInView() {
    if (!IsMiniGame(m_level))
        FollowBehavior()->RemoveAllActorsToKeepInView();
    else
        MiniGameBehavior()->RemoveAllActorsToKeepInView();
}

// 0x801AC9C0 (68 bytes)
void CJinxedCamera::HandleImpendingPortalCrossing(CPortal* portal) {
    if (InterLevelPortal__7CPortalCFv(portal))
        m_level->RemoveCamera(this);
}

// 0x801ACA04 (36 bytes)
CFreeFollowCameraBehavior* CJinxedCamera::FollowBehavior() const { return static_cast<CFreeFollowCameraBehavior*>(m_followBehavior.Get()); }

// 0x801ACA28 (36 bytes)
CMiniGameCameraBehavior* CJinxedCamera::MiniGameBehavior() const { return static_cast<CMiniGameCameraBehavior*>(m_miniGameBehavior.Get()); }

// 0x801ACA4C (72 bytes)
void CJinxedCamera::HaltYTravel() {
    if (Follow(this))
        Follow(this)->m_hasFixedHeight = 1;
}

// 0x801ACA94 (100 bytes)
bool CJinxedCamera::UserMovingCamera() const {
    bool isMoving = false;
    if (Follow(this))
        isMoving = Follow(this)->m_yawSpeed != 0.0f;
    return isMoving;
}

// 0x801ACAF8 (100 bytes)
void CJinxedCamera::SetFocusActor(CActor* actor, int option) {
    if (actor)
        StoreJoystick(m_joystickHandler, JoystickOf(actor));
    CThirdPersonCamera::SetFocusActor(actor, option);
}

// 0x801ACB5C (36 bytes)
void CJinxedCamera::FocusActorJustCameBackThroughPortal() { ResetFollowCoordinates(1); }

// 0x801ACB80 (68 bytes)
void CJinxedCamera::PlayerLanded() {
    if (Follow(this))
        Follow(this)->FocusActorLanded();
}

// 0x801ACBC4 (124 bytes)
void CJinxedCamera::FollowMaintainRelativeVectorToFocusActor(vector3 direction, float a, float b, float c) {
    if (Follow(this))
        Follow(this)->MaintainVectorRelativeToFocusActor(direction, a, b, c);
}

// 0x801ACC40 (68 bytes)
void CJinxedCamera::EndFollowMaintainRelativeVectorToFocusActor() {
    if (Follow(this))
        Follow(this)->HaltMaintainingRelativeVector();
}

// 0x801ACC84 (80 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CJinxedCamera::SetFollowUserRadius(float value) {
    if (Follow(this))
        Follow(this)->unknown1812 = value;
}

// 0x801ACCD4 (40 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void* CJinxedCamera::operator new(unsigned int) { return Allocate__9BlockPoolFv(&s_CameraPool); }

// 0x801ACCFC (44 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CJinxedCamera::operator delete(void* memory) { Free__9BlockPoolFPv(&s_CameraPool, memory); }

// 0x801ACD28 (44 bytes)
extern "C" void _GLOBAL__I_JinxedCamera_cpp() { __sinit_JinxedCamera_cpp(1, 0xFFFF); }

// 0x801ACD54 (44 bytes)
extern "C" void _GLOBAL__D_JinxedCamera_cpp() { __sinit_JinxedCamera_cpp(0, 0xFFFF); }

// Not read by any code of this file. The last one is for the copy of CJoystickHandler::SetActions in minigame_container_copies
extern "C" const float lbl_80280FFC[] = {0.0f, -0.3f, 1.0f, 0.1f, 90.0f};
extern "C" const float lbl_80281010 = 0.0f;
