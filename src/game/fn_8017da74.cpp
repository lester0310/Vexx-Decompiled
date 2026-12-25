// Vexx (GJXP51) - fn_8017da74
// Address: 0x8017DA74 - 0x8017DF58 (size 0x4E4)
// Symbol: HandleWallCollision__13CPlayerObjectFRC10CCollisionR6CActor
//
// Built with -mps-float. Owns .rodata 0x8027A710-0x8027A720, so the float constants must stay literals.
// Member names are descriptive.

#include "game/player.hpp"

extern "C" float x_sqrt__Ff(float);

struct CModeInfo {
    int m_mode;    // 0
    float m_speed; // 4
    char pad8[20 - 8];
};

extern "C" {
extern CModeInfo lbl_8031D470[194];

void fn_80197548(CPlayerObject*, float);
}

// Looks up a mode in the table of player modes.
static inline const CModeInfo* FindModeInfo(int mode) {
    for (int i = 0; i < 194; i++) {
        if (lbl_8031D470[i].m_mode == mode) {
            return &lbl_8031D470[i];
        }
    }
    return 0;
}

static inline const vector3& Normal(const CCollision* part) { return part->m_contact.m_normal; }

static inline bool IsClear(const CCollision::CFace* part, unsigned int mask) { return (part->m_flags & mask) == 0; }

static inline bool IsClimbable(const CCollision* part) {
    bool climbable = true;
    if (part->m_face) {
        climbable = IsClear(part->m_face, 32);
    }
    return climbable;
}

static inline void Negate(vector3& v) {
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
}

static inline bool SetLength(vector3& v, float newLength) {
    float length = v.Length();
    v *= length > 0.0f ? newLength / length : 0.0f;
    return length > 0.0f;
}

static inline bool HasCategory(const CActor* actor, unsigned int mask) { return (actor->m_kinds & mask) != 0; }

static inline bool IsCharacter(const CActor* actor) { bool character = true;
    if (!HasCategory(actor, 2) && !HasCategory(actor, 256)) {
        character = false;
    }
    return character; }

static inline int ModeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_current : 0; }

static inline radian3 Rotations(const CActor* actor) {
    if (actor->m_rotation.m_isQuaternion) {
        return CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    }
    return actor->m_rotation.m_angles;
}

static inline CBasicPhysics& PhysicsOf(CActor* actor) {
    if (actor->m_physics == 0) {
        actor->AddPhysics();
    }
    return *actor->m_physics;
}

// Reacts to a collision: grabs, bounces off a surface hit head-on while in modes 33 to 35, or starts one
// of the wall moves when walking. Returns whether the collision was handled.
int CPlayerObject::HandleWallCollision(const CCollision& collision, CActor& other) {
    bool handled = false;
    if (collision.m_material) {
        unknown2608 = collision.m_materialTypes;
    } else {
        unknown2608 = 0;
    }
    if (HasAnyModeFlags(0x4000000) && IsCharacter(collision.m_target) && GrabCliff(&other, collision, 1.0f)) {
        return true;
    }
    if (HasAnyModeFlags(0x2000000) && ShouldGrabWall(collision, other)) {
        GrabWall(collision);
        return true;
    }
    switch (ModeOf(this)) {
    case 33:
    case 34:
    case 35: {
        bool climbable = IsClimbable(&collision);
        bool headOn = false;
        vector3 forward = ForwardInWorld();
        if (forward.Dot(Normal(&collision)) <= 0.0f && (HasCategory(&other, 2) || HasCategory(&other, 256))) {
            headOn = true;
        }
        if (headOn) {
            radian3 rotations = Rotations(this);
            rotations.y += 3.1415927f;
            SetRotations(rotations);
            if (climbable) {
                ZeroPitchAndRoll();
                Negate(PhysicsOf(this).m_velocity);
                SetLength(PhysicsOf(this).m_velocity, 5.0f);
                SetMode(129);
                SetMode(98);
                PhysicsOf(this).m_velocity.y = 0.0f;
                m_powerup = 0;
                fn_80197548(this, FindModeInfo(33)->m_speed);
            }
            unknown2668 = 0;
            handled = true;
        }
        break;
    }
    default:
        if (InGroundWalkingMode()) {
            if (ShouldDoWallKnockback(collision, other)) {
                SetMode(96);
                handled = true;
            } else if (ShouldBeginPushing(collision, other)) {
                BeginPushing(collision, &other);
                SetPosition(unknown2204);
                handled = true;
            } else {
                CCollision wall = collision;
                if (ShouldGoToWallSneak(wall, other)) {
                    GoToWallSneak(wall);
                    handled = true;
                }
            }
        }
    }
    return handled;
}
