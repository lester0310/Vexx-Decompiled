// Vexx (GJXP51) - fn_801777d0
// Address: 0x801777D0 - 0x80177D00 (size 0x530)
// Symbol: UpdateFPCameraPosition__13CPlayerObjectFv
//
// PS2 name: CPlayerObject::UpdateFPCameraPosition (medium)
// Built with -mps-float. Owns .rodata 0x8027A52C-0x8027A550, so the float constants must stay literals.
// Member names are descriptive.

#include "game/player.hpp"

extern "C" void x_sincos__FfRfRf(float angle, float& s, float& c);

struct CLevel;

extern "C" {
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const ActorRef*);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    CLevel*, CCollision&, const CActor*, int, const vector3& from, const vector3& move, float radius);
void* FluidRegionContaining__6CLevelCFRC7vector3(CLevel*, const vector3&);
vector3 LinearVector3Blend__FRC7vector3RC7vector3fi(const vector3& from, const vector3& to, float t, int); // LinearVector3Blend
}

static inline void RotateX(vector3& v, float angle) {
    float s, c;
    x_sincos__FfRfRf(angle, s, c);
    float newY = c * v.y - s * v.z;
    v.z = c * v.z + s * v.y;
    v.y = newY;
}

static inline void RotateY(vector3& v, float angle) {
    float s, c;
    x_sincos__FfRfRf(angle, s, c);
    float newX = c * v.x + s * v.z;
    v.z = c * v.z - s * v.x;
    v.x = newX;
}

static inline CActor* Actor(const CActorAssociates* part) { return __opP6CActor__Ct8safe_ptr1Z6CActor(&part->m_carrier); }

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

static inline int ModeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_current : 0; }

static inline bool HasFlag(const CActor* actor, unsigned int f) {
    bool set = true;
    if (!(actor->m_kinds & f)) {
        set = false;
    }
    return set;
}

static inline bool IsFixed(const CActor* actor) { return HasFlag(actor, 2); }

static inline CActor* GroundActor(const CActor* actor) { return actor->m_associates.Get() ? Actor(actor->m_associates.Get()) : 0; }

// Places the first-person camera: a point beside and in front of the head, pulled back to the head when a
// wall or fluid is in the way, with both camera points eased towards their goals.
void CPlayerObject::UpdateFPCameraPosition() {
    const float side = 0.75f;
    bool blocked = false;
    float height = 0.8f;
    if (unknown3036) {
        height = 0.7f;
    }
    vector3 offset(0.0f, 0.0f, side);
    float angle = 1.5707964f;
    if (ModeOf(this) == 53) {
        angle = -1.5707964f;
    }
    RotateY(offset, m_lookYaw + angle);
    vector3 moved(0.0f, 0.0f, 0.0f);
    if (GroundActor(this) && !IsFixed(GroundActor(this))) {
        const vector3& last = m_lastPosition;
        moved = PositionOf(this);
        float dx = moved.x - last.x;
        float dy = moved.y - last.y;
        float dz = moved.z - last.z;
        moved.x = dx;
        moved.y = dy;
        moved.z = dz;
    }
    vector3 target(0.0f, height, 1.5f);
    RotateX(target, m_lookPitch);
    RotateY(target, m_lookYaw);
    target += PositionOf(this);
    target += offset;
    vector3 head = PositionOf(this);
    head.y += height;
    vector3 end = target;
    vector3 move = end;
    move -= head;
    CCollision collision;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            m_level, collision, this, 3, head, move, 0.2f)
        || FluidRegionContaining__6CLevelCFRC7vector3(m_level, end)) {
        target = head;
        if (unknown3036) {
            target += offset;
        }
        blocked = true;
    }
    m_lookTarget = LinearVector3Blend__FRC7vector3RC7vector3fi(m_lookTarget, target, 0.2f, 1);
    m_lookTarget += moved;
    vector3 position(0.0f, 0.0f, -1.0f);
    RotateX(position, m_lookPitch);
    RotateY(position, m_lookYaw);
    position.y += height;
    position += PositionOf(this);
    if (!blocked || unknown3036) {
        position += offset;
    }
    m_lookPosition = LinearVector3Blend__FRC7vector3RC7vector3fi(m_lookPosition, position, 0.2f, 1);
}
