#ifndef GAME_BLOCKING_TIMER_HPP
#define GAME_BLOCKING_TIMER_HPP

#include "game/effect_timer.hpp"

// The virtual table is linked from the retail data section, not emitted by the unit.
#pragma interface

class CActor;
class CLevel;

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

#endif
