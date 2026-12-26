// Vexx (GJXP51) - separate copies of the list members of the minigame camera: actors to follow
// Range: 0x80254298 - 0x80254848. Only the minigame camera (0x801ACDBC-0x801ADFD0) calls them.
#include "game/stl_containers.hpp"
#include "game/x_list.hpp"
#include "game/engine_runtime_tail_types.hpp"

extern "C" {
PlaceInfo* Add__70CActorInfoList_6CActor_Q223CMiniGameCameraBehavior17ActorToFollowInfo_FP6CActor(ActorPlaceList* self, ActorLink* actor) {
    PlaceInfo* info = 0;
    if (actor) {
        Append(self, ActorPlaceList::Item(ActorLink(actor), PlaceInfo()));
        info = &self->back().info;
    }
    return info;
}

bool Erase__70CActorInfoList_6CActor_Q223CMiniGameCameraBehavior17ActorToFollowInfo_FPC6CActor(LinkList* self, const ActorLink* actor) {
    bool found = false;
    for (LinkList::iterator it = self->begin(); !found && it != self->end(); ++it) {
        if ((*it).target == actor) {
            found = true;
            self->erase(it);
        }
    }
    return found;
}

void Reduce__70CActorInfoList_6CActor_Q223CMiniGameCameraBehavior17ActorToFollowInfo_Fv(LinkList* self) {
    for (LinkList::iterator it = self->begin(); it != self->end();) {
        if (!(*it).target)
            it = self->erase(it);
        else
            ++it;
    }
}

unsigned int CountMiniGameActors(const ActorFloatList* self) { return self->count; }

ActorFloatList::iterator begin__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(ActorFloatList* self) { return self->begin(); }

ActorFloatList::iterator end__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(ActorFloatList* self) { return self->end(); }

ActorLink* Actor__70CActorInfoList_6CActor_Q223CMiniGameCameraBehavior17ActorToFollowInfo_FRCQ35x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___8iterator(const ActorFloatList::iterator& position) { return (*position).actor.target; }

float* GetMiniGameInfo(const ActorFloatList::iterator& position) { return &(*position).info; }

void clear__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(LinkList* self) { self->clear(); }

void __dt__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(LinkList* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

ListHeader* __ct__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___FRCQ25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__(ListHeader* self) { return self->init(); }

bool Has__70CActorInfoList_6CActor_Q223CMiniGameCameraBehavior17ActorToFollowInfo_FPC6CActor(TargetList* self, const void* actor) {
    bool found = false;
    if (actor) {
        for (TargetList::iterator it = self->begin(); !found && it != self->end(); ++it)
            found = *it == actor;
    }
    return found;
}
}
