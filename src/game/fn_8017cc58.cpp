// Vexx (GJXP51) - 0x8017CC58 - 0x8017D100 (size 0x4A8)
// CPlayerObject::ShouldGrabWall(const CCollision&, const CActor&) const
// (name suggested by the PS2 build)
//
// Built with -mps-float. Owns .rodata 0x8027A6E8-0x8027A6F0 (0, pi / 180), so
// those constants must stay literals.

#include "game/player.hpp"

extern "C" float x_sqrt__Ff(float);

extern "C" {
extern const float fPLAYER_MIN_GRAB_WALL_SLOPE_NORMAL_Y;

}

static inline bool HasFlag44(const CActor* actor, unsigned int m) { return (actor->m_privateSettings & m) != 0; }

static inline bool HasFlag40(const CActor* actor, unsigned int m) { return (actor->m_settings & m) != 0; }

static inline bool HasPtrA4(const CActor* actor) { return actor->m_collision.Get() != 0; }

static inline bool IsCollidable(const CActor* actor) { return HasFlag40(actor, 0x80) && actor->m_isActive != 0 && HasPtrA4(actor); }

static inline bool MatchesMask(const CActor* actor, unsigned int m) { return (actor->m_kinds & m) != 0; }

static inline bool HasIgnoreMask(const CActor* actor, unsigned int m) { return (m & (actor->m_ignores | actor->m_alsoIgnores)) != 0; }

static inline bool CanInteract(CActor* self, CActor* other) {
    return IsCollidable(other)
        && IsCollidable(self)
        && MatchesMask(self, other->m_collidesWith)
        && !HasIgnoreMask(self, other->m_kinds)
        && !HasIgnoreMask(other, self->m_kinds)
        && (!HasFlag44(other, 2) || other->ShouldCollideWith(*self))
        && (!HasFlag44(self, 2) || self->ShouldCollideWith(*other));
}

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

static inline bool IsStickCentered(const CPlayerObject* player) { return player->m_stickX == 0.0f && player->m_stickY == 0.0f; }

static inline bool IsLocked(const CPlayerObject* player) { return player->m_carried != 0; }

static inline float FallSpeed(const CPlayerObject* player) { return player->m_mode.Get() ? player->m_mode->m_time : 0.0f; }

static inline bool HasFlag(const CActor* part, unsigned int m) { return (part->m_kinds & m) != 0; }

static inline int HasFlag(const CCollision::CFace* part, int m) { return part->m_flags & m; }

static inline bool HasType(const CActor* actor, unsigned int m) { return (actor->m_kinds & m) != 0; }

static inline const vector3& GetVelocity(const CActor* actor) {
    return actor->m_physics ? actor->m_physics->m_velocity : CActor::m_ZeroVector;
}

// Decides whether the player grabs the wall it has just hit.
int CPlayerObject::ShouldGrabWall(const CCollision& col, const CActor& other) const {
    if (!(HasFlag(col.m_target, 2) || HasFlag(col.m_target, 0x100))) {
        return 0;
    }
    vector3 velocity = unknown2136;
    velocity.y = 0.0f;

    int polyOk = 1;
    if (col.m_face != 0) {
        polyOk = !HasFlag(col.m_face, 0x20);
    }

    if (HasType(&other, 0x20)
        || unknown2124 != 0
        || (InFallingMode() && FallSpeed(this) > m_parameters.unknown748)
        || IsStickCentered(this)
        || velocity.Length() < m_parameters.fWallJumpMinVelocityToExecute
        || IsLocked(this)
        || Abs(GetVelocity(this).y) > m_parameters.fWallJumpMaxYVelocity
        || Abs(col.FaceNormal().y) < fPLAYER_MIN_GRAB_WALL_SLOPE_NORMAL_Y
        || !CanInteract(const_cast<CPlayerObject*>(this), const_cast<CActor*>(&other))
        || unknown2464 <= 9
        || !polyOk) {
        return 0;
    }
    if (!FeelAboutForWallGrabSuitability(col)) {
        return 0;
    }
    if (IsCollisionClimbable(col)) {
        return 0;
    }
    vector3 normal = col.m_contact.m_normal;
    normal.y = 0.0f;
    if (normal.Dot(m_heading) > 0.0f) {
        return 0;
    }
    if (velocity.Dot(normal) >= 0.0f) {
        return 0;
    }
    float angle = m_parameters.fWallJumpMaxAllowedAngleFromWallNormal * 0.017453292f;
    if (!PlayerFacingWall(normal, angle)) {
        return 0;
    }
    return 1;
}
