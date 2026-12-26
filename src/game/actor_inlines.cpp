// Vexx (GJXP51) - separate copies of inline functions that were first used by the actor class (actor_*.cpp)
// Range: 0x8023EED8 - 0x8023F57C (19 functions)

#include "game/shared_inlines.hpp"

// 0x8023EED8 (12 bytes)
template <> CRegion* CActorList<CRegion>::Actor(const x_std::list<safe_ptr<CActor>, x_std::allocator<safe_ptr<CActor> > >::const_iterator& it) { return ActorAt(it); }

// 0x8023EEE4 (12 bytes)
template <> CLevel* CActorList<CLevel>::Actor(const x_std::list<safe_ptr<CActor>, x_std::allocator<safe_ptr<CActor> > >::const_iterator& it) { return ActorAt(it); }

// 0x8023EEF0 (16 bytes)
template <> x_std::list<CActor::CParticleOwnedByActor, x_std::allocator<CActor::CParticleOwnedByActor> >::iterator x_std::list<CActor::CParticleOwnedByActor, x_std::allocator<CActor::CParticleOwnedByActor> >::begin() {
    iterator result = { root.links.next };
    return result;
}

// 0x8023EF00 (12 bytes)
template <> x_std::list<CActor::CParticleOwnedByActor, x_std::allocator<CActor::CParticleOwnedByActor> >::iterator x_std::list<CActor::CParticleOwnedByActor, x_std::allocator<CActor::CParticleOwnedByActor> >::end() {
    iterator result = { &root.links };
    return result;
}

extern "C" {
// 0x8023EF0C (112 bytes)
void reserve__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FUi(Vector4* self, unsigned int count);
void push_back__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FRCP18CMachineConnection(Vector4* self, const Item4& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FUi(self, self->size() + 1);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) Item4(value);
    ++self->last;
}
}

// 0x8023EF7C (148 bytes)
template <> CMachineConnection** x_std::vector<CMachineConnection*, x_std::allocator<CMachineConnection*> >::erase(CMachineConnection** position) {
    eraseItems(static_cast<unsigned int>(position - first), 1);
    return position;
}

// 0x8023F010 (52 bytes)
namespace x_std {
template <> safe_ptr<CActor>* find<safe_ptr<CActor>*, CActor*>(safe_ptr<CActor>* first, safe_ptr<CActor>* last, CActor* const& value) { return findItem(first, last, value); }
}

extern "C" {
// 0x8023F044 (52 bytes)
void __ct__17safe_ptr_6CActor_FP6CActor(LinkNode* self, LinkNode* arg) {
    self->extra = arg;
    self->next = 0;
    self->prev = 0;
    if (arg == 0) {
        return;
    }
    LinkNode* nxt = arg->next;
    arg->next = self;
    self->next = nxt;
    self->prev = nxt->prev;
    nxt->prev = self;
}
}

extern "C" {
// 0x8023F078 (168 bytes)
void reserve__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FUi(WeakVector* self, unsigned int count);
void push_back__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FRC17safe_ptr_6CActor_(WeakVector* self, const WeakLink& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std68vector_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FUi(self, self->size() + 1);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) WeakLink(value);
    ++self->last;
}
}

extern "C" {
// 0x8023F120 (128 bytes)
void erase__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FUiUi(Vector8* self, unsigned int index, unsigned int count);
void __dt__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__Fv(Vector8* self, int flags) {
    erase__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FUiUi(self, 0, self->size());
    Deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8023F1A0 (40 bytes)
PointerVector* __ct__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FRCQ25x_std38allocator_25CAnimationStreamFileNames_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x8023F1C8 (172 bytes)
void insert__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FUiUiRC25CAnimationStreamFileNames(StringPairs* self, unsigned int index, unsigned int count, const StringPair& value);
void resize__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FUi25CAnimationStreamFileNames(StringPairs* self, unsigned int count, StringPair value) {
    unsigned int length = self->size();
    if (count == 0)
        erase__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FUiUi(reinterpret_cast<Vector8*>(self), 0, length);
    else if (count > length)
        insert__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FUiUiRC25CAnimationStreamFileNames(self, length, count - length, value);
    else if (count < length)
        erase__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FUiUi(reinterpret_cast<Vector8*>(self), count, length - count);
}
}

extern "C" {
// 0x8023F274 (140 bytes)
// The three bytes of a color as fractions
// Name INFERRED (not recovered): describes what the code does.
Color3 __ct__7fcolor3F5color(unsigned int color) {
    return Color3((color & 0xFF) / 255.0f, ((color >> 8) & 0xFF) / 255.0f, ((color >> 16) & 0xFF) / 255.0f);
}
}

// 0x8023F300 (88 bytes)
template <> void CInlineList<CActor, CActorSiblingLinks>::push_back(CActor* item) { pushItem(item); }

// 0x8023F358 (188 bytes)
template <> CInlineList<CActor, CActorSiblingLinks>::iterator CInlineList<CActor, CActorSiblingLinks>::erase(CActor* item, bool destroy) { return eraseItem(item, destroy); }

// 0x8023F414 (8 bytes)
template <> CActor* safe_ptr<CActor>::operator()() const { return target_8; }

// 0x8023F41C (52 bytes)
namespace x_std {
template <> safe_ptr<CActor>* find<safe_ptr<CActor>*, const CActor*>(safe_ptr<CActor>* first, safe_ptr<CActor>* last, const CActor* const& value) { return findItem(first, last, value); }
}

// 0x8023F450 (160 bytes)
template <> void x_std::list<CActor::CParticleOwnedByActor, x_std::allocator<CActor::CParticleOwnedByActor> >::push_back(const CActor::CParticleOwnedByActor& value) { pushItem(value); }

// 0x8023F4F0 (140 bytes)
template <> x_std::list<CActor::CParticleOwnedByActor, x_std::allocator<CActor::CParticleOwnedByActor> >::iterator x_std::list<CActor::CParticleOwnedByActor, x_std::allocator<CActor::CParticleOwnedByActor> >::erase(iterator position) {
    eraseItem(position);
    return position;
}
