// Vexx (GJXP51) - timed test for a collision between two points
// INFERRED: the file name, from the class.
// Range: 0x80218D2C - 0x8021914C
#include "game/blocking_timer.hpp"

extern "C" float lbl_8028AF1C[];  // 0.0f

struct Color {
    unsigned char r, g, b, a;
    Color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) { a = a_; r = r_; g = g_; b = b_; }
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

// 0x80218DE8: runs the test once, then stops the timer
void BlockingTimer::Advance(float) {
    if ((from.followsActor && from.actor.IsNull()) || (to.followsActor && to.actor.IsNull())) {
        hit = 0;
    } else {
        Vec3 start = from.actor.IsNull() ? from.offset : WorldPosition__6CActorCFRC7vector3(from.actor.operator->(), from.offset);
        Vec3 finish = to.actor.IsNull() ? to.offset : WorldPosition__6CActorCFRC7vector3(to.actor.operator->(), to.offset);
        hit = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, unknown84, from.actor.Get(), flags, start, finish - start, radius);
        if (lbl_8030A908.Active()) {
            Vec3 end = hit ? start + (finish - start) * hitTime : finish;
            Color white(255, 255, 255, 255);
        }
    }
    Stop();
}

extern "C" {
// 0x80219054
void Set__18CCollisionTestTaskFP6CLevelP6CActorRC7vector3P6CActorRC7vector3fi(BlockingTimer* self, CLevel* level, CActor* fromActor_, const Vec3& from_, CActor* toActor_, const Vec3& to_,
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
