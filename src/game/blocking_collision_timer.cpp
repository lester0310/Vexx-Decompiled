// Vexx (GJXP51) - timed test for a collision between two points
// Range: 0x80218D2C - 0x8021914C
#include "game/effect_timer.hpp"

class CActor;
class CLevel;

extern "C" float lbl_8028AF1C[];  // 0.0f

struct Vec3 {
    float x, y, z;
    Vec3() {}
    void Set(float x_, float y_, float z_) {
        z = z_;
        y = y_;
        x = x_;
    }
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};
inline Vec3 operator-(const Vec3& a, const Vec3& b) { return Vec3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline Vec3 operator+(const Vec3& a, const Vec3& b) { return Vec3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Vec3 operator*(const Vec3& a, float scale) { return Vec3(a.x * scale, a.y * scale, a.z * scale); }

struct CCollision;
struct ActorPtr {
    int words[2];
    CActor* target;
    ActorPtr();
    int IsNull() const { return !target; }
    CActor* Link(CActor* actor) __asm__("link__t8safe_ptr1Z6CActorP6CActor");
    CActor* Get() const __asm__("__opP6CActor__Ct8safe_ptr1Z6CActor");
    CActor* operator->() const __asm__("__rf__17safe_ptrCFv");
};

// A point, on an actor or fixed in the world.
struct Anchor {
    ActorPtr actor;                 // 0
    int followsActor;               // 12
    Vec3 offset;                    // 16
    void Set(CActor* actor_, const Vec3& offset_) {
        actor.Link(actor_);
        offset = offset_;
    }
};

struct Color {
    unsigned char r, g, b, a;
    Color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) { a = a_; r = r_; g = g_; b = b_; }
};

struct BlockingTimer : Timer {
    CLevel* level;                  // 20
    Anchor from;                    // 24
    Anchor to;                      // 52
    float radius;                   // 80
    char unknown84[20];
    float hitTime;                  // 104
    char unknown108[80];
    CCollision* hit;                // 188
    int flags;                      // 192
    BlockingTimer();
    void Reset();
    void Advance(float elapsed);
    ~BlockingTimer();
};

struct DebugLines {
    int enabled;                    // 0
    int unknown4;
    int unknown8;                   // 8
    bool Active() const { return unknown8 && enabled; }
};
extern DebugLines lbl_8030A908;

extern "C" {
Vec3 WorldPosition__6CActorCFRC7vector3(const CActor*, const Vec3&);
CCollision* FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, void* collision, const CActor*, int, const Vec3&, const Vec3&, float);
}

// 0x80218D2C
BlockingTimer::BlockingTimer() {
    level = 0;
    from.actor.Link(0);
    from.followsActor = 0;
    float zero = lbl_8028AF1C[0];
    from.offset.Set(zero, zero, zero);
    to.actor.Link(0);
    to.followsActor = 0;
    to.offset.Set(zero, zero, zero);
    radius = zero;
    hit = 0;
    flags = 0;
}

// 0x80218DE8
void BlockingTimer::Advance(float) {
    if ((from.followsActor && from.actor.IsNull()) || (to.followsActor && to.actor.IsNull())) {
        hit = 0;
        return;
    }
    Vec3 start = from.actor.IsNull() ? from.offset : WorldPosition__6CActorCFRC7vector3(from.actor.operator->(), from.offset);
    Vec3 finish = to.actor.IsNull() ? to.offset : WorldPosition__6CActorCFRC7vector3(to.actor.operator->(), to.offset);
    hit = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        level, unknown84, from.actor.Get(), flags, start, finish - start, radius);
    if (lbl_8030A908.Active()) {
        Vec3 end = hit ? start + (finish - start) * hitTime : finish;
        Color white(255, 255, 255, 255);
        Stop();
    }
}

extern "C" {
// 0x80219054
void fn_80219054(BlockingTimer* self, CLevel* level, CActor* fromActor_, const Vec3& from_, CActor* toActor_, const Vec3& to_,
        float radius, int flags) {
    self->level = level;
    self->from.Set(fromActor_, from_);
    self->to.Set(toActor_, to_);
    self->radius = radius;
    self->flags = flags;
    self->hit = 0;
    self->from.followsActor = fromActor_ != 0;
    self->to.followsActor = fromActor_ != 0;
}
}

// 0x80219124
void BlockingTimer::Reset() {
    hit = 0;
    Timer::Reset();
}
