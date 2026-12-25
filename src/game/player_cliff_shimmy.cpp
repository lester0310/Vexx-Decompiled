// Vexx (GJXP51) - 0x80168B1C - 0x80168DB8 (size 0x29C)
//
// Per-frame camera handling: relaxes the height tracking rate and carries the
// camera along when the player stands on a moving platform or is being pushed.
// PS2 name: CPlayerObject::ManageCamera(float) (medium confidence)
// Built with -mps-float. Owns .rodata 0x80279EF8-0x80279F10, so the float
// constants must stay literals.

#include "game/player.hpp"

extern "C" CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const ActorRef*);

struct CJinxedCamera {
    char pad0[72];
    vector3 m_position;   // 72
    char pad54[1320 - 84];
    float m_blendTime;    // 1320
    char pad52C[1476 - 1324];
    unsigned int m_flags; // 1476
};

extern "C" {
extern const float lbl_8026D6B8; // length of one tick

void FloatBlend__FffRffi(float* value, int ticks, float current, float target, float rate);
void AddFollowAdditionalMovement(CJinxedCamera*, const vector3&);
int UserMovingCamera__13CJinxedCameraCFv(CJinxedCamera*);
void fn_801AC6D0(CJinxedCamera*, float);
}

static inline float Min(float a, float b) { return a <= b ? a : b; }

static inline void Approach(float& value, float target, float rate, int ticks) { FloatBlend__FffRffi(&value, ticks, value, target, rate); }

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

static inline const vector3& LastPosition(const CActor* actor) { return actor->m_lastPosition; }

static inline bool HasCategory(const CActor* actor, unsigned int mask) { return (actor->m_kinds & mask) != 0; }

static inline bool HasState(const CActor* actor, unsigned int mask) { return (actor->m_privateSettings & mask) != 0; }

static inline int ActionType(const CActor* actor) { return actor->m_mode.Get() != 0 ? actor->m_mode->m_current : 0; }

static inline CActor* Platform(const CActor* actor) { return actor->m_associates.Get() != 0 ? __opP6CActor__Ct8safe_ptr1Z6CActor(&actor->m_associates->m_carrier) : 0; }

void CPlayerObject::ManageCamera(float elapsed) {
    if (HasState(this, 0x80000)) {
        CJinxedCamera* camera = GetBlendedCamera();
        if (camera) {
            camera->m_blendTime = 0.07f;
        }
    }
    if (m_slowTrackingTime > 0.0f || HasAnyModeFlags(0x200000)) {
        m_trackingRate = 0.1f;
    } else {
        Approach(m_trackingRate, 1.0f, 0.2f, (int)(elapsed / lbl_8026D6B8));
    }
    m_slowTrackingTime -= elapsed;
    UpdateCameraTrackingPosition(elapsed);
    if (Platform(this) && !HasCategory(Platform(this), 2)) {
        vector3 movement = PositionOf(this);
        movement -= LastPosition(this);
        AddFollowAdditionalMovement(GetJinxedCamera(), movement);
        fn_801AC6D0(GetJinxedCamera(), 0.5f);
    } else if (!IsOnWaterSurface() && (RunningUphill() > 0.1f || RunningDownhill() > 0.1f) && !UserMovingCamera__13CJinxedCameraCFv(GetJinxedCamera())) {
        vector3 movement = PositionOf(this);
        movement -= LastPosition(this);
        movement.x = 0.0f;
        movement.z = 0.0f;
        AddFollowAdditionalMovement(GetJinxedCamera(), movement);
        fn_801AC6D0(GetJinxedCamera(), 0.5f);
    }
}
