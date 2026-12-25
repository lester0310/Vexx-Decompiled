// Vexx (GJXP51) - separate copies of the list members of the minigame camera: actors to follow
// Range: 0x80254298 - 0x80254848. Only the minigame camera (0x801ACDBC-0x801ADFD0) calls them.
#include "game/stl_containers.hpp"
#include "game/x_list.hpp"
#include "game/engine_runtime_tail_types.hpp"

extern "C" {
PlaceInfo* fn_80254298(ActorPlaceList* self, ActorLink* actor) {
    PlaceInfo* info = 0;
    if (actor) {
        self->push_back(ActorPlaceList::Item(ActorLink(actor), PlaceInfo()));
        info = &self->back().info;
    }
    return info;
}

bool fn_8025442C(LinkList* self, const ActorLink* actor) {
    bool found = false;
    for (LinkList::iterator it = self->begin(); !found && it != self->end(); ++it) {
        if ((*it).target == actor) {
            found = true;
            self->erase(it);
        }
    }
    return found;
}

void fn_80254518(LinkList* self) {
    for (LinkList::iterator it = self->begin(); it != self->end();) {
        if (!(*it).target)
            it = self->erase(it);
        else
            ++it;
    }
}

unsigned int CountMiniGameActors(const ActorFloatList* self) { return self->count; }

ActorFloatList::iterator fn_802545F8(ActorFloatList* self) { return self->begin(); }

ActorFloatList::iterator fn_80254608(ActorFloatList* self) { return self->end(); }

ActorLink* fn_80254614(const ActorFloatList::iterator& position) { return (*position).actor.target; }

float* GetMiniGameInfo(const ActorFloatList::iterator& position) { return &(*position).info; }

void fn_8025462C(LinkList* self) { self->clear(); }

void fn_802546E0(LinkList* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

ListHeader* fn_802547A8(ListHeader* self) { return self->init(); }

bool fn_802547E0(TargetList* self, const void* actor) {
    bool found = false;
    if (actor) {
        for (TargetList::iterator it = self->begin(); !found && it != self->end(); ++it)
            found = *it == actor;
    }
    return found;
}
}
