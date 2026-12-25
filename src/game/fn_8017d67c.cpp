// Vexx (GJXP51) - Span Area 1: fn_8017d67c
// Address: 0x8017D67C - 0x8017D990 (size 0x314)
// Symbol: ShouldDoWallKnockback__13CPlayerObjectCFRC10CCollisionRC6CActor

#include "game/player.hpp"

extern "C" {
    extern const float lbl_8027A708;
    float x_sqrt__Ff(float);
}

static inline bool IsLocked(const CPlayerObject* player) { return player->m_carried != 0; }

static inline bool HasFlag40(const CActor* actor, unsigned int m) { return (actor->m_settings & m) != 0; }

static inline bool HasFlag44(const CActor* actor, unsigned int m) { return (actor->m_privateSettings & m) != 0; }

static inline bool HasPtrA4(const CActor* actor) { return actor->m_collision.Get() != 0; }

static inline bool IsCollidable(const CActor* actor) { return HasFlag40(actor, 0x80) && actor->m_isActive != 0 && HasPtrA4(actor); }

static inline bool MatchesMask(const CActor* actor, unsigned int m) { return (actor->m_kinds & m) != 0; }

static inline bool HasIgnoreMask(const CActor* actor, unsigned int m) { return (m & (actor->m_ignores | actor->m_alsoIgnores)) != 0; }

static inline bool HasType(const CActor* actor, unsigned int m) { return (actor->m_kinds & m) != 0; }

static inline bool HasFlag38(const CActor* actor, unsigned int m) { return (actor->unknown56 & m) != 0; }

static inline const vector3& GetVelocity(const CActor* actor) {
    return actor->m_physics ? actor->m_physics->m_velocity : CActor::m_ZeroVector;
}

static inline int HasFlag(const CCollision::CFace* part, int m) { return (part->m_flags & m); }

int CPlayerObject::ShouldDoWallKnockback(const CCollision& col, const CActor& other) const {
    int ret = 0;
    int polyOk = 1;
    if (col.m_face != 0) {
        polyOk = !HasFlag(col.m_face, 0x20);
    }

    int success = 0;
    if (polyOk) {
        float angleLimit = m_parameters.fWallFacingAngle * lbl_8027A708;
        if (PlayerFacingWall(col.m_contact.m_normal, angleLimit)) {
            const vector3& vel = GetVelocity(this);
            float speed = x_sqrt__Ff(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
            if (speed >= m_parameters.fMinVelocity && unknown2464 > 10) {
                int canInteract = 0;
                if (IsCollidable(&other)
                    && IsCollidable(this)
                    && MatchesMask(this, other.m_collidesWith)
                    && !HasIgnoreMask(this, other.m_kinds)
                    && !HasIgnoreMask(&other, m_kinds)
                    && (!HasFlag44(&other, 2) || other.ShouldCollideWith(*this))
                    && (!HasFlag44(this, 2) || ShouldCollideWith(other))) {
                    canInteract = 1;
                }
                if (canInteract) {
                    if (!IsLocked(this)) {
                        if (HasType(&other, 2) || HasType(&other, 0x100)) {
                            if (!HasFlag38(&other, 4)) {
                                if (WallInFrontOfPlayer(col)) {
                                    success = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (success) {
        ret = 1;
    }
    return ret;
}
