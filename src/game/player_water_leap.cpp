// Vexx (GJXP51) - 0x80179238 - 0x80179508 (size 0x2D0)
//
// Grabs a pole from the water. Near the top the player leaps instead; otherwise
// this records both ends of the pole, turns the player and moves them onto it.
// PS2 name: CPlayerObject::GrabPole(CActor*)
// Owns .rodata 0x8027A5F0-0x8027A600, so the float constants must stay literals.

// Reserves ten vtable slots.

#include "game/player.hpp"

extern "C" {
extern const vector3 vPLAYER_OFFSET_FROM_HAND_MIDPT_WHEN_ON_POLE; // hand offset

void PlayAnyModeAnimationFrom__6CActorFi(CPlayerObject*, int sound);
float x_atan2__Fff(float y, float x);
}

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

void CPlayerObject::GrabPole(CActor* pole) {
    m_pole = pole;
    unknown2832 = 1;
    unknown2836 = 1;
    if (m_powerup == 1) {
        SetMode(129);
        LoseCurrentPowerup();
    }
    if (PositionOf(this).y >= PoleTopExtent(pole) - 0.25f) {
        SetMode(80);
        PlayAnyModeAnimationFrom__6CActorFi(this, 174);
        m_animationMode = 174;
        return;
    }
    vector3 position = PositionOf(this);
    position.y += 0.3f;
    SetPosition(position);
    unknown2712[0] = PositionOf(pole);
    unknown2712[0].y = PositionOf(this).y;
    unknown2712[0].y += Abs(vPLAYER_OFFSET_FROM_HAND_MIDPT_WHEN_ON_POLE.y);
    unknown2712[1] = PositionOf(pole);
    unknown2712[1].y = PositionOf(this).y;
    unknown2712[1].y += Abs(vPLAYER_OFFSET_FROM_HAND_MIDPT_WHEN_ON_POLE.y);
    unknown2712[0] -= PositionOf(m_pole);
    unknown2712[1] -= PositionOf(m_pole);
    vector3 toPole = PositionOf(pole);
    toPole -= PositionOf(this);
    radian3 rotations;
    GetRotations(&rotations);
    rotations.y = x_atan2__Fff(toPole.x, toPole.z) + 3.1415927f;
    SetRotations(rotations);
    m_poleYaw = ComputeRelativeToPoleYaw(m_pole);
    SetPosition(PositionBetweenHandsOnPole());
    SetMode(77);
}
