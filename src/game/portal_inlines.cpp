// Vexx (GJXP51) - separate copies of inline functions that were first used by the portals (portal.cpp)
// Range: 0x802439AC - 0x80244798 (28 functions)

#include "game/shared_inlines.hpp"

// 0x802439AC (104 bytes)
template <> void x_std::vector<safe_ptr<CActor>, x_std::allocator<safe_ptr<CActor> > >::clear() { eraseItems(0, size()); }

extern "C" {
// 0x80243A14 (216 bytes)
// CActorInfoList<CActor, CPortal::CNearbyActorInfo>::Reduce: entries of actors that are gone leave the list.
void sym_ReduceNearbyActors(x_std::inline_list<NearbyItem>* self) {
    for (x_std::inline_list<NearbyItem>::iterator it = self->begin(); it != self->end();) {
        if ((*it).actor.target == 0)
            it = self->erase(it);
        else
            ++it;
    }
}
}

extern "C" {
// 0x80243AEC (404 bytes)
ActorTime* Add__52CActorInfoList_6CActor_Q27CPortal16CNearbyActorInfo_FP6CActor(x_std::inline_list<ActorTimeItem>* self, ActorLink* actor) {
    ActorTime* info = 0;
    if (actor) {
        AppendTime(self, ActorTimeItem(ActorLink(actor), ActorTime()));
        info = &self->back().info;
    }
    return info;
}
}

extern "C" {
// 0x80243C80 (236 bytes)
bool Erase__52CActorInfoList_6CActor_Q27CPortal16CNearbyActorInfo_FPC6CActor(x_std::inline_list<ActorLink>* self, const ActorLink* actor) {
    bool found = false;
    for (x_std::inline_list<ActorLink>::iterator it = self->begin(); !found && it != self->end(); ++it) {
        if ((*it).target == actor) {
            found = true;
            self->erase(it);
        }
    }
    return found;
}
}

extern "C" {
// 0x80243D6C (156 bytes)
void __dt__Q25x_std48vector_P7CPortal_Q25x_std20allocator_P7CPortal__Fv(PointerVector* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

// 0x80243E08 (292 bytes)
template <> void x_std::vector<CPortal*, x_std::allocator<CPortal*> >::reserve(unsigned int count) { reserveItems(count); }

extern "C" {
// 0x80243F2C (156 bytes)
void __dt__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__Fv(Vector8* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80243FC8 (300 bytes)
void reserve__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FUi(Vector8* self, unsigned int count) {
    reinterpret_cast<x_std::inline_vector<Item8>*>(self)->reserve(count);
}
}

extern "C" {
// 0x802440F4 (208 bytes)
void reserve__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FUi(Vector8* self, unsigned int count);
// The vector gets `count` copies of a value.
void assign__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FUiRC10SortObject(Vector8* self, unsigned int count, const Item8& value) {
    self->clearItems();
    reserve__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FUi(self, count);
    for (; count != 0; --count) {
        if (!(self->capacity > self->last))
            reserve__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FUi(self, self->size() + 1);
        new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) Item8(value);
        ++self->last;
    }
}
}

// 0x802441C4 (108 bytes)
template <> x_std::vector<safe_ptr<CActor>, x_std::allocator<safe_ptr<CActor> > >::~vector() {
    clear();
    freeItems();
}

extern "C" {
// 0x80244230 (200 bytes)
void __dt__Q25x_std156list_Q25x_std54pair_17safe_ptr_6CActor__Q27CPortal16CNearbyActorInfo__Q25x_std75allocator_Q25x_std54pair_17safe_ptr_6CActor__Q27CPortal16CNearbyActorInfo___Fv(NodeList* self, int flags) {
    ClearList(self, static_cast<safe_ptr<CActor>*>(0));
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x802442F8 (44 bytes)
struct Node12 { void* f0; void* f4; void* f8; };
struct ListTail { void* f0; void* f4; Node12* tail; };
void pop_back__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___Fv(x_std::vector<safe_ptr<CActor>, x_std::allocator<safe_ptr<CActor> > >* self) { self->popItem(); }
}

// 0x80244324 (16 bytes)
template <> x_std::list<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, x_std::allocator<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::iterator x_std::list<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, x_std::allocator<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::begin() {
    iterator result = { root.links.next };
    return result;
}

// 0x80244334 (12 bytes)
template <> x_std::list<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, x_std::allocator<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::iterator x_std::list<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, x_std::allocator<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::end() {
    iterator result = { &root.links };
    return result;
}

// 0x80244340 (172 bytes)
template <> x_std::list<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, x_std::allocator<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::iterator x_std::list<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, x_std::allocator<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::erase(iterator position) {
    eraseItem(position);
    return position;
}

// 0x802443EC (12 bytes)
template <> CActor* CActorInfoList<CActor, CPortal::CNearbyActorInfo>::Actor(const x_std::list<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, x_std::allocator<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::iterator& it) { return ActorAt(it); }

// 0x802443F8 (12 bytes)
template <> CPortal::CNearbyActorInfo* CActorInfoList<CActor, CPortal::CNearbyActorInfo>::Info(const x_std::list<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, x_std::allocator<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::iterator& it) { return InfoAt(it); }

extern "C" {
// 0x80244404 (56 bytes)
void clear__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__Fv(Vector8* self) { self->clearItems(); }
}

extern "C" {
// 0x8024443C (40 bytes)
PointerVector* __ct__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FRCQ25x_std23allocator_10SortObject_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x80244464 (120 bytes)
void reserve__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FUi(Vector8* self, unsigned int count);
void push_back__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FRC10SortObject(Vector8* self, const Item8& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FUi(self, self->size() + 1);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) Item8(value);
    ++self->last;
}
}

extern "C" {
// 0x802444DC (72 bytes)
Vector8* __ct__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FUiRC10SortObjectRCQ25x_std23allocator_10SortObject_(Vector8* self, unsigned int count, const Item8& value) {
    self->init();
    assign__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FUiRC10SortObject(self, count, value);
    return self;
}
}

extern "C" {
// 0x80244524 (40 bytes)
PointerVector* __ct__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FRCQ25x_std30allocator_17safe_ptr_6CActor__(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x8024454C (56 bytes)
ListHeader* __ct__Q25x_std156list_Q25x_std54pair_17safe_ptr_6CActor__Q27CPortal16CNearbyActorInfo__Q25x_std75allocator_Q25x_std54pair_17safe_ptr_6CActor__Q27CPortal16CNearbyActorInfo___FRCQ25x_std75allocator_Q25x_std54pair_17safe_ptr_6CActor__Q27CPortal16CNearbyActorInfo__(ListHeader* self) { return self->init(); }
}

extern "C" {
// 0x80244584 (180 bytes)
void clear__Q25x_std156list_Q25x_std54pair_17safe_ptr_6CActor__Q27CPortal16CNearbyActorInfo__Q25x_std75allocator_Q25x_std54pair_17safe_ptr_6CActor__Q27CPortal16CNearbyActorInfo___Fv(NodeList* self) {
    ClearList(self, static_cast<safe_ptr<CActor>*>(0));
}
}

extern "C" {
// 0x80244638 (40 bytes)
PointerVector* __ct__Q25x_std48vector_P7CPortal_Q25x_std20allocator_P7CPortal__FRCQ25x_std20allocator_P7CPortal_(PointerVector* self) { return self->init(); }
}

// 0x80244660 (52 bytes)
namespace x_std {
template <> CPortal** find<CPortal**, CPortal*>(CPortal** first, CPortal** last, CPortal* const& value) { return findItem(first, last, value); }
}

// 0x80244694 (112 bytes)
template <> void x_std::vector<CPortal*, x_std::allocator<CPortal*> >::push_back(CPortal* const& value) { pushItem(value); }

extern "C" {
// 0x80244704 (148 bytes)
Item4* erase__Q25x_std48vector_P7CPortal_Q25x_std20allocator_P7CPortal__FPP7CPortal(Vector4* self, Item4* position) {
    self->eraseItems(static_cast<unsigned int>(position - self->first), 1);
    return position;
}
}
