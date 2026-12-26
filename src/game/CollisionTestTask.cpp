// Vexx (GJXP51) - timed test for a collision between two points
// INFERRED: the file name, from the class.
// Range: 0x80218D2C - 0x8021914C
#include "game/collision_test_task.hpp"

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
extern DebugLines Show__13DebugSettings;

extern "C" {
vector3 WorldPosition__6CActorCFRC7vector3(const CActor*, const vector3&);
CCollision* FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, void* collision, const CActor*, int, const vector3&, const vector3&, float);
}

// 0x80218D2C
CCollisionTestTask::CCollisionTestTask() {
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

// 0x80218DE8: runs the test once, then ends the task
void CCollisionTestTask::Update(float) {
    if ((from.followsActor && from.actor.IsNull()) || (to.followsActor && to.actor.IsNull())) {
        hit = 0;
    } else {
        vector3 start = from.actor.IsNull() ? from.offset : WorldPosition__6CActorCFRC7vector3(from.actor.operator->(), from.offset);
        vector3 finish = to.actor.IsNull() ? to.offset : WorldPosition__6CActorCFRC7vector3(to.actor.operator->(), to.offset);
        hit = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, unknown84, from.actor.Get(), flags, start, finish - start, radius);
        if (Show__13DebugSettings.Active()) {
            vector3 end = hit ? start + (finish - start) * hitTime : finish;
            Color white(255, 255, 255, 255);
        }
    }
    End();
}

// 0x80219054
void CCollisionTestTask::Set(CLevel* level_, CActor* fromActor, const vector3& from_, CActor* toActor, const vector3& to_, float radius_, int flags_) {
    level = level_;
    from.Set(fromActor, from_);
    to.Set(toActor, to_);
    radius = radius_;
    flags = flags_;
    hit = 0;
    from.followsActor = fromActor != 0;
    to.followsActor = fromActor != 0;  // sic: the other actor would be right
}

// 0x80219124
void CCollisionTestTask::Restart() {
    hit = 0;
    CSimpleTask::Restart();
}

// Strings of the inline functions in x_debug.hpp, not used in this build, and the zero of the constructor. The compiler must not see its value
// above: with the number itself two instructions of the constructor change places.
extern "C" {
extern const char lbl_8028AEAC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028AED8[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028AEF4[] = "Filename not saved in release builds.";
extern const float s_zeroValue __asm__("lbl_8028AF1C") = 0.0f;
extern const char lbl_8028AF20[] = "Blocking on an async load for CRC=%x.\n";
}
