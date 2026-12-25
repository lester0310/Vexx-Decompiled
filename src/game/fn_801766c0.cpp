// Vexx (GJXP51) - CPlayerObject::HandleCollisionToActor (suggested name)
// Address: 0x801766C0 - 0x80176FF4 (size 0x934)
// Symbol: HandleCollisionToActor__13CPlayerObjectFR6CActorR10CCollisionR18CCollisionResponse
//
// Built with -mps-float. Owns .rodata 0x8027A500-0x8027A510, so the float constants must stay literals.
// Class and member names are descriptive.

#include "game/actor.hpp"

static inline void Flatten(vector3& v, const vector3& normal) { v -= normal * v.Dot(normal); }
static inline void SetLength(vector3& v, float newLength) {
    float length = v.Length();
    v *= length > 0.0f ? newLength / length : 0.0f;
}

static inline CCollisionPart& PartOf(const CActor* actor, int part) { return *actor->m_collision->m_parts[part]; }
static inline int ModeOf(const CActor* actor) {
    if (actor->m_mode.IsNull()) return 0;
    return actor->m_mode->m_current;
}
static inline CBasicPhysics& PhysicsOf(CActor* actor) {
    if (actor->m_physics == 0) actor->AddPhysics();
    return *actor->m_physics;
}
static inline void SetVelocity(CActor* actor, const vector3& v) { PhysicsOf(actor).m_velocity = v; }
// Tests of an actor. The compiled code of this unit tells them apart from the members of CActor, which return 1 or 0.
static inline bool IsOfKind(const CActor* actor, int kind) {
    bool result = true;
    if (!(actor->m_kinds & kind)) {
        result = false;
    }
    return result;
}
static inline bool HasSetting(const CActor* actor, int setting) {
    bool result = true;
    if (!(actor->m_settings & setting)) {
        result = false;
    }
    return result;
}
static inline bool IsFiltered(const CActor* actor) {
    bool result = true;
    if (!(actor->m_privateSettings & 2)) {
        result = false;
    }
    return result;
}
static inline bool HasCollision(const CActor* actor) {
    bool result = true;
    if (!actor->m_collision.Get()) {
        result = false;
    }
    return result;
}
static inline bool CanCollide(const CActor* actor) {
    bool result = false;
    if (HasSetting(actor, CActor::kCollides) && actor->m_isActive && HasCollision(actor)) result = true;
    return result;
}

// The method table of CMiniGameReferee goes on after the one of CActor.
class CMiniGameReferee : public CActor {
public:
    virtual void Slot98();
    virtual void Slot99();
    virtual void PlayerTouched(CActor* player, CActor* other); // 100. INFERRED: the name
};

class CPlayerObject : public CActor {
public:
    const dynamic_cast_info_type* fn_800D221C() const;  // the first override: its unit gets the method table
    void HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response);
    void Fall(int);
    int SurfaceIsWall(vector3 normal) const;
    int HandleWallCollision(const CCollision& collision, CActor& other);
    void HandleKnockedBackSphereCollision(CActor& other, CCollision& collision, CCollisionResponse& response);
    int CheckForLeapingFromWaterToShore(const CCollision& collision);
    int NonFootSphereHittingGround(const CCollision& collision) const;
    int GrabLedge(CActor* ledge, const CCollision& collision);

    char unknown616[2456 - 616];
    int m_touchedSolid;     // 2456
    char pad99C[2468 - 2460];
    int m_touchedWithSeven; // 2468
    char pad9A8[2812 - 2472];
    float m_2812;
    float m_2816;
    int m_touchFrame;       // 2820
    float m_2824;
    char padB0C[2896 - 2828];
    int m_groundHits;       // 2896
    CCollision m_ground;    // 2900
    int m_touches;          // 3004
    int m_blockingTouches;  // 3008
    char padBC4[14340 - 3012];
    CActor* m_ledge;        // 14340
    char pad3808[14460 - 14344];
    float m_14460;

    void Restart() {
        m_2816 = 0.0f;
        m_2812 = 1.0f;
        m_touchFrame = m_level->m_frame;
    }
};

extern "C" {
extern const vector3 lbl_80309FDC; // up
int FollowBehavior__13CJinxedCameraCFv(const CLevel*);
}

// Whether one actor is stopped by another.
static inline bool Collides(CActor* actor, CActor* other) {
    bool result = false;
    if (CanCollide(actor) && CanCollide(other) && IsOfKind(other, actor->m_collidesWith) &&
        !IsOfKind(actor, other->m_ignores | other->m_alsoIgnores) && !IsOfKind(other, actor->m_ignores | actor->m_alsoIgnores) &&
        (!IsFiltered(actor) || actor->ShouldCollideWith(*other)) && (!IsFiltered(other) || other->ShouldCollideWith(*actor))) {
        result = true;
    }
    return result;
}

static inline bool IsFlatter(const vector3& a, const vector3& b) { return a.y > b.y; }

static inline bool IsNotFeet(int part) {
    bool result = false;
    if (part != 0) {
        result = true;
    }
    return result;
}

static inline bool IsLimb(int part) {
    bool result = false;
    if (IsNotFeet(part)) {
        result = true;
    }
    return result;
}

// Handles the player touching another actor. Parts: 0 feet, 3 hands, 7 and 8 special probes.
void CPlayerObject::HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response) {
    m_touches++;
    bool respond = true;
    if (Collides(this, &other)) {
        m_blockingTouches++;
    }
    m_14460 = 0.0f;
    bool slides = false;
    int part = collision.m_sourcePart;
    if (PartOf(this, part).m_isSolid && Collides(&other, this)) {
        slides = true;
    }
    if (FollowBehavior__13CJinxedCameraCFv(m_level) & 16) {
        static_cast<CMiniGameReferee*>(static_cast<CJinxedLevel*>(m_level)->m_referee)->PlayerTouched(this, &other);
    }
    if (m_touchFrame != m_level->m_frame) {
        Restart();
    }
    m_2824 = 0.05f;
    if (ModeOf(this) == 38 && &other != m_ledge && !IsOfKind(&other, 512)) {
        Fall(1);
        vector3 back = BackwardInWorld();
        SetLength(back, 1.0f);
        SetVelocity(this, back);
        return;
    }
    if (SurfaceIsWall(collision.FaceNormal())) {
        if (PartOf(this, collision.m_sourcePart).m_isSolid) {
            m_touchedSolid = 1;
        }
        if (HandleWallCollision(collision, other)) {
            return;
        }
    }
    CActor::HandleCollisionToActor(other, collision, response);
    if (slides) {
        vector3 velocity = collision.BouncedMovement();
        Flatten(velocity, collision.m_normal);
        response.m_hasVelocity = 1;
        response.m_velocity = velocity;
        response.m_isBlocked = 1;
    }
    if (part == 8) {
        HandleKnockedBackSphereCollision(other, collision, response);
        return;
    }
    if (part >= 0 && slides) {
        if (part == 7) {
            m_touchedWithSeven = 1;
            if (CheckForLeapingFromWaterToShore(collision)) {
                respond = false;
            }
        }
        if (part == 0 && !IsLimb(part)) {
            if (m_groundHits == 0) {
                m_ground = collision;
            } else if (IsFlatter(collision.FaceNormal(), m_ground.FaceNormal())) {
                m_ground = collision;
            }
            m_groundHits++;
            respond = true;
        } else if (part == 3) {
            if (lbl_80309FDC.Dot(collision.m_normal) >= 0.8f) {
                if (collision.m_targetEdge >= 0 && ModeOf(this) != 38 && ModeOf(this) != 39 && ModeOf(this) != 40 && ModeOf(this) != 41 && GrabLedge(&other, collision)) {
                    respond = false;
                }
            }
        } else if (ModeOf(this) != 41 && NonFootSphereHittingGround(collision)) {
            SetMode(98);
        }
    } else if (part == 3) {
        if (collision.m_targetEdge >= 0 && ModeOf(this) != 38 && ModeOf(this) != 39 && ModeOf(this) != 40 && ModeOf(this) != 41 && GrabLedge(&other, collision)) {
            respond = false;
        }
    }
    response.m_isBlocked = response.m_isBlocked && respond;
}
