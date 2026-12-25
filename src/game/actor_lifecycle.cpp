#include "actor_lifecycle.hpp"

extern "C" {
int HandleMessage__6CActorFP6CActoriPCvPCv() { return 0; }

void EndFollowingParticles__6CActorFv(LifeActor*);
void EndActor__6CLevelFP6CActor(void*, LifeActor*);
void fn_800D6524(LifeActor*);
void End__6CActorFv(LifeActor* a) {
    EndFollowingParticles__6CActorFv(a);
    if (!a->ended) {
        a->active = 0;
        a->ended = 1;
        if (a->level) EndActor__6CLevelFP6CActor(a->level, a);
        fn_800D6524(a);
    }
}

void AddTimers__6CActorFv(LifeActor*);
void SetTimer__6CActorFf(LifeActor* a, float value) {
    if (!a->timers) AddTimers__6CActorFv(a);
    a->timers->timer = value;
}

// Both retail hooks return immediately.
void HandleTimer__6CActorFv() {}
void HandleTimerN__6CActorFi() {}

void* __ct__6CLinksFv(void*);
void __dt__6CLinksFv(void*, int);
void AddLinks__6CActorFv(LifeActor* a) {
    if (!a->links) {
        void* links = __ct__6CLinksFv(__nw__19CGameClassAllocatorUi(24));
        if (a->links) __dt__6CLinksFv(a->links, 3);
        a->links = links;
    }
}

void* GetCurrentAnimationFile__5CMeshCFv(void*);
void* GetCurrentAnimationFile__6CActorFv(LifeActor* a) {
    return GetCurrentAnimationFile__5CMeshCFv(a->mesh());
}

extern const float lbl_80267C8C, lbl_80267C90, lbl_80267C94, lbl_80267C98;
float PreviousAnimationTime__6CActorCFv(const LifeActor* a) {
    return a->events ? a->events->animationStart : lbl_80267C8C;
}
float CurrentAnimationTime__6CActorCFv(const LifeActor* a) {
    return a->events ? a->events->animationEnd : lbl_80267C90;
}
float PreviousActorTime__6CActorCFv(const LifeActor* a) {
    return a->events ? a->events->previous : lbl_80267C94;
}
float CurrentActorTime__6CActorCFv(const LifeActor* a) {
    return a->events ? a->events->current : lbl_80267C98;
}
int ProcessingAnimationTimeLinks__6CActorCFv(const LifeActor* a) {
    return a->events ? a->events->mode == 2 : 0;
}
}
