// Vexx (GJXP51) - fn_8017d100
// Address: 0x8017D100 - 0x8017D548 (size 0x448)
// Symbol: ShouldGoToWallSneak__13CPlayerObjectCFR10CCollisionRC6CActor
//
// Built with -mps-float. Owns .rodata 0x8027A6F0-0x8027A700, so the float constants must stay literals.
// Member names are descriptive.

#include "game/player.hpp"

extern "C" float x_sqrt__Ff(float);

struct CLevel;

extern "C" {
bool FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int, const vector3&, const vector3&, float);

extern float lbl_8031E3C4; // height of the wall probe
extern float fPLAYER_MIN_WALL_SLOPE_NORMAL_Y; // steepest wall normal
}

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

static inline bool IsSteep(const vector3& normal) {
    if (Abs(normal.y) < fPLAYER_MIN_WALL_SLOPE_NORMAL_Y) {
        return true;
    }
    return false;
}

static inline const vector3& Normal(const CCollision* part) { return part->m_contact.m_normal; }

static inline bool FindWall(const CPlayerObject* self, CCollision& collision, vector3 start, const vector3& forward, float radius) {
    bool found = false;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            self->m_level, collision, self, 3, start, forward, radius)) {
        vector3 normal = Normal(&collision);
        if (IsSteep(normal)) {
            found = true;
        }
    }
    return found;
}

static inline bool HasSetting2(const CActor* actor, unsigned int mask) { return (actor->m_privateSettings & mask) != 0; }

static inline bool HasSettingOf(const CActor* actor, unsigned int mask) { return (actor->m_settings & mask) != 0; }

static inline bool HasCollision(const CActor* actor) { return actor->m_collision.Get() != 0; }

static inline bool IsCollidable(const CActor* actor) { return HasSettingOf(actor, 128) && actor->m_isActive && HasCollision(actor); }

static inline bool HasCategory(const CActor* actor, unsigned int mask) { return (actor->m_kinds & mask) != 0; }

static inline bool CollidesWith(const CActor* actor, const CActor* other) { return HasCategory(actor, other->m_collidesWith); }

static inline bool IsIgnoredBy(const CActor* actor, const CActor* other) { return HasCategory(actor, other->m_ignores | other->m_alsoIgnores); }

static inline bool CanCollide(const CActor* a, const CActor* b) {
    return IsCollidable(a) && IsCollidable(b) && CollidesWith(b, a) && !IsIgnoredBy(a, b) && !IsIgnoredBy(b, a) &&
           (!HasSetting2(a, 2) || a->ShouldCollideWith(*b)) && (!HasSetting2(b, 2) || b->ShouldCollideWith(*a));
}

static inline bool IsCarrying(const CPlayerObject* player) { return player->m_carried != 0; }

static inline bool IsClear(const CCollision::CFace* part, unsigned int mask) { return (part->m_flags & mask) == 0; }

static inline bool IsClimbable(const CCollision* part) { bool climbable = true;
    if (part->m_face) {
        climbable = IsClear(part->m_face, 32);
    }
    return climbable; }

static inline bool SetLength(vector3& v, float newLength) {
    float length = v.Length();
    v *= length > 0.0f ? newLength / length : 0.0f;
    return length > 0.0f;
}

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

static inline bool HasCategory2(const CActor* actor, unsigned int mask) { return (actor->unknown56 & mask) != 0; }

// Whether the player can use a wall it touched: the two actors collide, the player faces the wall, and
// a probe in front of it finds a steep enough surface.
int CPlayerObject::ShouldGoToWallSneak(CCollision& collision, const CActor& other) const {
    bool result = false;
    if (IsClimbable(&collision) && m_powerup != 2 && CanCollide(&other, this) && !HasCategory(&other, 32) && !IsCarrying(this) &&
        (HasCategory(&other, 2) || HasCategory(&other, 256)) && !HasCategory2(&other, 4) && unknown1980 == 0) {
        if (PlayerFacingWall(Normal(&collision), 0.17453292f)) {
            vector3 start = PositionOf(this);
            start.y += lbl_8031E3C4;
            vector3 forward = ForwardInWorld();
            SetLength(forward, 0.75f);
            if (FindWall(this, collision, start, forward, 0.0f)) {
                if (PlayerFacingWall(Normal(&collision), m_parameters.unknown1316[1] * 0.017453292f)) {
                    result = true;
                }
            }
        }
    }
    return result;
}
