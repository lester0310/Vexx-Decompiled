// Vexx (GJXP51) - InterestManager
// Range: 0x8020EA20 - 0x8020F0EC.
#include "game/water_mesh_follow_types.hpp"

extern "C" {
extern const char lbl_8028A578[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028A5A4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028A5C0[] = "Filename not saved in release builds.";
}

// ---- Interest manager ----

template <class T> class CActorList : public x_std::list<safe_ptr<T> > {};
typedef CActorList<CActor> InterestList;
// Position in the list of all actors of a level.
struct ActorIterator {
    CActor* current;
    ActorIterator(CActor* actor) : current(actor) {}
    CActor* operator*() const { return current; }
    bool operator!=(const CActor* other) const { return current != other; }
};
class CInterestManager : public InterestList {
public:
    float bestInterest;                     // 20
    vector3 position;                       // 24
    int found;                              // 36
    CActor* actor;                          // 40
    safe_ptr<CActor> current;               // 44
    safe_ptr<CActor> previous;              // 56
    int unknown68;
    vector2 limits;                         // 72
    float limitScale;                       // 80
    int unknown84;
    float time;                             // 88
    CInterestManager();
};

extern "C" {
void _dt_safe_ptr(safe_ptr<CActor>*, int);
void _dt_InterestList(InterestList*, int);
void Add__19CActorList_6CActor_FP6CActor(InterestList*, CActor*);       // Add__19CActorList<6CActor>FP6CActor
void __pp__Q210CActorTree14CConstIteratorFv(ActorIterator*);               // to the next actor

void ProcessMasterList__16CInterestManagerFv(CInterestManager*);
float EvaluateInterestLevel__16CInterestManagerFP6CActorf(CInterestManager*, CActor*, float);

// 0x8020EA20: Initialize
void Initialize__16CInterestManagerFP6CActori7vector2i(CInterestManager* self, CActor* actor, int unknown68, vector2 limits, int unknown84) {
    self->unknown68 = unknown68;
    self->actor = actor;
    self->limits.Set(limits.x * 0.0174532924f, limits.y * 0.0174532924f);
    self->unknown84 = unknown84;
    self->clear();
    for (ActorIterator it(actor->level->m_actors->First()); it != 0; __pp__Q210CActorTree14CConstIteratorFv(&it)) {
        if ((*it)->Interest())
            Add__19CActorList_6CActor_FP6CActor(self, *it);
    }
}

// 0x8020EB00: Update
void Update__16CInterestManagerFf(CInterestManager* self, float) {
    self->bestInterest = 0.0f;
    self->found = 0;
    self->previous = self->current;
    ProcessMasterList__16CInterestManagerFv(self);
    if (self->found) {
        if (self->previous != self->current)
            self->time = 0.0f;
        vector3 from = self->actor->position;
        vector3 move = self->current->position;
        move = move - from;
        CCollision collision;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                self->actor->level, collision, self->actor, 3, from, move, 0.1f)) {
            CActor* blocker = collision.m_target;
            if (blocker != self->current)
                self->found = 0;
        }
    }
    if (self->found) {
        if (self->current)
            self->position = self->current->position;
    } else if (self->current) {
        self->current = static_cast<CActor*>(0);
        self->previous = static_cast<CActor*>(0);
    }
}

// 0x8020ECE0: ProcessMasterList
void ProcessMasterList__16CInterestManagerFv(CInterestManager* self) {
    CActor* best = 0;
    InterestList::iterator it;
    for (it = self->begin(); it != self->end();) {
        int gone = 0;
        CActor* actor = *it;
        if (actor) {
            if (actor->visible) {
                float interest = EvaluateInterestLevel__16CInterestManagerFP6CActorf(self, actor, actor->Interest()->distance);
                if (interest > self->bestInterest) {
                    self->bestInterest = interest;
                    best = actor;
                }
            }
        } else {
            gone = 1;
        }
        if (gone)
            it = self->erase(it);
        else
            ++it;
    }
    if (best) {
        self->current.link(best);
        self->found = 1;
    }
}

// 0x8020EE10: EvaluateInterestLevel
float EvaluateInterestLevel__16CInterestManagerFP6CActorf(CInterestManager* self, CActor* actor, float range) {
    if (actor == self->actor)
        return 0.0f;
    vector3 target = actor->position;
    vector3 offset;
    offset = target - self->actor->position;
    float distance = offset.Length();
    if (distance > range)
        return 0.0f;
    vector3 angles = self->actor->Angles();
    float horizontal = x_sqrt__Ff(offset.x * offset.x + offset.z * offset.z);
    float pitch = x_MinAngleDiff__Fff(-x_atan2__Fff(offset.y, horizontal), angles.x);
    float yaw = x_MinAngleDiff__Fff(x_atan2__Fff(offset.x, offset.z), angles.y + 3.14159274f);
    vector2 limits = self->limits;
    limits *= self->limitScale;
    if (yaw > limits.y)
        return 0.0f;
    if (yaw < -limits.y)
        return 0.0f;
    if (pitch > limits.x)
        return 0.0f;
    if (pitch < -limits.x)
        return 0.0f;
    return 1.0f - distance / range;
}

extern const char lbl_8028A600[] = "Blocking on an async load for CRC=%x.\n";
}

CInterestManager::CInterestManager() {
    actor = 0;
    current.link(0);
    bestInterest = 0.0f;
    limits.x = 1.57079637f;
    limits.y = 2.26892805f;
    limitScale = 1.0f;
}

extern "C" {
// 0x8020F08C: destructor of CInterestManager
void __dt__16CInterestManagerFv(CInterestManager* self, int inCharge) {
    _dt_safe_ptr(&self->previous, 2);
    _dt_safe_ptr(&self->current, 2);
    _dt_InterestList(self, 0);
    if (inCharge & 1)
        __builtin_delete(self);
}
}
