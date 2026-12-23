#ifndef GAME_ACTOR_REF_HPP
#define GAME_ACTOR_REF_HPP

// x_std::safe_ptr<CActor>: a pointer that becomes 0 when the actor is deleted. The library has its functions.
#include "game/camera_behaviors.hpp"

class ActorRef {
public:
    ActorRef() __asm__("__t8safe_ptr1Z6CActor");
    ~ActorRef() __asm__("_._t8safe_ptr1Z6CActor");
    CActor* Link(CActor* actor) __asm__("link__t8safe_ptr1Z6CActorP6CActor");
    ActorRef& operator=(CActor* actor) {
        Link(actor);
        return *this;
    }
    CActor* operator->() const __asm__("__rf__17safe_ptrCFv");
    CActor& operator*() const __asm__("__ml__17safe_ptrCFv");
    operator CActor*() const __asm__("__opP6CActor__Ct8safe_ptr1Z6CActor");
    bool IsSet() const { return m_target != 0; }
    bool IsEmpty() const { return m_target == 0; }

private:
    void* m_links[2];
    void* m_target; // 8
};

#endif
