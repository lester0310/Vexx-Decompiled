// Vexx (GJXP51) - 0x80182058 - 0x8018228C (size 0x234)
//
// Updates the height the camera follows: blends the look-at and carry offsets,
// then lifts the camera when it is close above a moving player.
// PS2 name: CPlayerObject::UpdateCameraTrackingYCoordinate(float, float)
// Built with -mps-float. The constants stay in the shared .rodata.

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
extern const float lbl_8027BFD8; // 0.035f
extern const float lbl_8027BFDC; // 0.25f
extern const float lbl_8027BFE0; // 0.75f
extern const float lbl_8027BFE4; // 0.0f
extern const float lbl_8027BFE8; // 0.1f
extern const float lbl_8027BFEC; // 1.0f
extern const float lbl_8027BFF0; // 5.0f
extern const float lbl_8027BFF4; // 0.2f
}

static inline float Min(float a, float b) { return a <= b ? a : b; }

static inline void Approach(float& value, float target, float rate, int ticks) { FloatBlend__FffRffi(&value, ticks, value, target, rate); }

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

static inline const vector3& LastPosition(const CActor* actor) { return actor->m_lastPosition; }

static inline bool HasCategory(const CActor* actor, unsigned int mask) { return (actor->m_kinds & mask) != 0; }

static inline bool HasState(const CActor* actor, unsigned int mask) { return (actor->m_privateSettings & mask) != 0; }

static inline int ActionType(const CActor* actor) { return actor->m_mode.Get() != 0 ? actor->m_mode->m_current : 0; }

static inline CActor* Platform(const CActor* actor) { return actor->m_associates.Get() != 0 ? __opP6CActor__Ct8safe_ptr1Z6CActor(&actor->m_associates->m_carrier) : 0; }

void CPlayerObject::UpdateCameraTrackingYCoordinate(float desired, float elapsed) {
    float target = DesiredLookAtYCoordinateOffset(desired);
    float rate = lbl_8027BFD8;
    if (ActionType(this) == 56) {
        rate = lbl_8027BFDC;
    }
    int ticks = (int)(elapsed / lbl_8026D6B8);
    Approach(m_lookAtOffset, target, rate, ticks);
    float carry = lbl_8027BFE0;
    if (!unknown2124) {
        carry = lbl_8027BFE4;
    }
    Approach(m_carryOffset, carry, lbl_8027BFE8, ticks);
    if (m_trackingRate < lbl_8027BFEC) {
        Approach(m_trackingY, PositionOf(this).y + m_lookAtOffset + m_carryOffset, m_trackingRate, 1);
    } else {
        m_trackingY = PositionOf(this).y + m_lookAtOffset + m_carryOffset;
    }
    if (ActionType(this) == 27) {
        m_trackingY = PositionOf(this).y;
        GetBlendedCamera()->m_flags |= 16;
    }
    if (GetJinxedCamera() && !UserMovingCamera__13CJinxedCameraCFv(GetJinxedCamera()) && RunningDownhill() != lbl_8027BFE4) {
        const float& limit = lbl_8027BFF0;
        if (GetJinxedCamera()->m_position.y - PositionOf(this).y < limit) {
            float speed = Min(m_horizontalSpeed / CurrentRateOfDeceleration(), lbl_8027BFEC);
            float height = speed * lbl_8027BFF4 * RunningDownhill();
            AddFollowAdditionalMovement(GetJinxedCamera(), vector3(lbl_8027BFE4, height, lbl_8027BFE4));
        }
    }
}
