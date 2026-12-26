// Vexx (GJXP51) - separate copies of inline functions that were first used by the actor type data (actor_type_data.cpp)
// Range: 0x8023F9D4 - 0x80241EE4 (44 functions)

#include "game/shared_inlines.hpp"

extern "C" {
// 0x8023F9D4 (156 bytes)
void __dt__Q25x_std104vector_PQ214CActorTypeInfo16CModeInformation_Q25x_std48allocator_PQ214CActorTypeInfo16CModeInformation__Fv(PointerVector* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8023FA70 (156 bytes)
void __dt__Q25x_std94vector_PQ214CActorTypeInfo11CTransition_Q25x_std43allocator_PQ214CActorTypeInfo11CTransition__Fv(PointerVector* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8023FB0C (156 bytes)
void __dt__Q25x_std82vector_PQ214CActorTypeInfo6CMorph_Q25x_std37allocator_PQ214CActorTypeInfo6CMorph__Fv(PointerVector* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8023FBA8 (328 bytes)
void erase__Q25x_std86vector_Q214CCollisionPart9CPartInfo_Q25x_std39allocator_Q214CCollisionPart9CPartInfo__FUiUi(Vector40* self, unsigned int index, unsigned int count) {
    reinterpret_cast<MeshRecords*>(self)->erase(index, count);
}
}

extern "C" {
// 0x8023FCF0 (56 bytes)
void clear__Q25x_std72vector_19CAnimationVariation_Q25x_std32allocator_19CAnimationVariation__Fv(Vector16* self) { self->clearItems(); }
}

extern "C" {
// 0x8023FD28 (300 bytes)
void erase__Q25x_std110vector_Q314CActorTypeInfo11CTransition8CBlendTo_Q25x_std51allocator_Q314CActorTypeInfo11CTransition8CBlendTo__FUiUi(Vector28* self, unsigned int index, unsigned int count) {
    reinterpret_cast<StringRecords*>(self)->erase(index, count);
}
}

extern "C" {
// 0x8023FE54 (156 bytes)
void __dt__Q25x_std66vector_P15CAnimationLinks_Q25x_std29allocator_P15CAnimationLinks__Fv(PointerVector* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8023FEF0 (156 bytes)
void __dt__Q25x_std48vector_PC6CLevel_Q25x_std20allocator_PC6CLevel__Fv(PointerVector* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8023FF8C (440 bytes)
// vector<CCollisionPart::CPartInfo>::reserve
void sym_ReservePartInfos(MeshRecords* self, unsigned int count) { self->reserve(count); }
}

// 0x80240144 (292 bytes)
template <> void x_std::vector<const CLevel*, x_std::allocator<const CLevel*> >::reserve(unsigned int count) { reserveItems(count); }

// 0x80240268 (840 bytes)
template <> void x_std::vector<CActorTypeInfo::CModeInformation*, x_std::allocator<CActorTypeInfo::CModeInformation*> >::insert(unsigned int index, unsigned int count, CActorTypeInfo::CModeInformation* const& value) { insertItems(index, count, value); }

// 0x802405B0 (164 bytes)
template <> void x_std::vector<CActorTypeInfo::CModeInformation*, x_std::allocator<CActorTypeInfo::CModeInformation*> >::resize(unsigned int count, CActorTypeInfo::CModeInformation* value) {
    unsigned int length = size();
    if (count == 0)
        clearItems();
    else if (count > length)
        insert(length, count - length, value);
    else if (count < length)
        eraseItems(count, length - count);
}

extern "C" {
// 0x80240654 (360 bytes)
void reserve__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FUi(StringPairs* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x802407BC (316 bytes)
void reserve__Q25x_std72vector_19CAnimationVariation_Q25x_std32allocator_19CAnimationVariation__FUi(Vector16* self, unsigned int count) {
    reinterpret_cast<x_std::inline_vector<Item16>*>(self)->reserve(count);
}
}

// 0x802408F8 (840 bytes)
template <> void x_std::vector<CActorTypeInfo::CTransition*, x_std::allocator<CActorTypeInfo::CTransition*> >::insert(unsigned int index, unsigned int count, CActorTypeInfo::CTransition* const& value) { insertItems(index, count, value); }

// 0x80240C40 (164 bytes)
template <> void x_std::vector<CActorTypeInfo::CTransition*, x_std::allocator<CActorTypeInfo::CTransition*> >::resize(unsigned int count, CActorTypeInfo::CTransition* value) {
    unsigned int length = size();
    if (count == 0)
        clearItems();
    else if (count > length)
        insert(length, count - length, value);
    else if (count < length)
        eraseItems(count, length - count);
}

extern "C" {
// 0x80240CE4 (1424 bytes)
void insert__Q25x_std110vector_Q314CActorTypeInfo11CTransition8CBlendTo_Q25x_std51allocator_Q314CActorTypeInfo11CTransition8CBlendTo__FUiUiRCQ314CActorTypeInfo11CTransition8CBlendTo(StringRecords* self, unsigned int index, unsigned int count, const StringRecord& value) {
    self->insert(index, count, value);
}
}

// 0x80241274 (840 bytes)
template <> void x_std::vector<CActorTypeInfo::CMorph*, x_std::allocator<CActorTypeInfo::CMorph*> >::insert(unsigned int index, unsigned int count, CActorTypeInfo::CMorph* const& value) { insertItems(index, count, value); }

// 0x802415BC (164 bytes)
template <> void x_std::vector<CActorTypeInfo::CMorph*, x_std::allocator<CActorTypeInfo::CMorph*> >::resize(unsigned int count, CActorTypeInfo::CMorph* value) {
    unsigned int length = size();
    if (count == 0)
        clearItems();
    else if (count > length)
        insert(length, count - length, value);
    else if (count < length)
        eraseItems(count, length - count);
}

// 0x80241660 (292 bytes)
template <> void x_std::vector<CAnimationLinks*, x_std::allocator<CAnimationLinks*> >::reserve(unsigned int count) { reserveItems(count); }

extern "C" {
// 0x80241784 (40 bytes)
PointerVector* __ct__Q25x_std104vector_PQ214CActorTypeInfo16CModeInformation_Q25x_std48allocator_PQ214CActorTypeInfo16CModeInformation__FRCQ25x_std48allocator_PQ214CActorTypeInfo16CModeInformation_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x802417AC (40 bytes)
PointerVector* __ct__Q25x_std94vector_PQ214CActorTypeInfo11CTransition_Q25x_std43allocator_PQ214CActorTypeInfo11CTransition__FRCQ25x_std43allocator_PQ214CActorTypeInfo11CTransition_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x802417D4 (40 bytes)
PointerVector* __ct__Q25x_std82vector_PQ214CActorTypeInfo6CMorph_Q25x_std37allocator_PQ214CActorTypeInfo6CMorph__FRCQ25x_std37allocator_PQ214CActorTypeInfo6CMorph_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x802417FC (40 bytes)
PointerVector* __ct__Q25x_std86vector_Q214CCollisionPart9CPartInfo_Q25x_std39allocator_Q214CCollisionPart9CPartInfo__FRCQ25x_std39allocator_Q214CCollisionPart9CPartInfo_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x80241824 (140 bytes)
void erase__Q25x_std86vector_Q214CCollisionPart9CPartInfo_Q25x_std39allocator_Q214CCollisionPart9CPartInfo__FUiUi(Vector40* self, unsigned int index, unsigned int count);
void __dt__Q25x_std86vector_Q214CCollisionPart9CPartInfo_Q25x_std39allocator_Q214CCollisionPart9CPartInfo__Fv(Vector40* self, int flags) {
    erase__Q25x_std86vector_Q214CCollisionPart9CPartInfo_Q25x_std39allocator_Q214CCollisionPart9CPartInfo__FUiUi(self, 0, self->size());
    Deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

// 0x802418B0 (40 bytes)
CActorTypeInfo::CModeInformation::CModeInformation() {}

extern "C" {
// 0x802418D8 (108 bytes)
void __dt__Q25x_std72vector_19CAnimationVariation_Q25x_std32allocator_19CAnimationVariation__Fv(Vector16* self, int flags) {
    clear__Q25x_std72vector_19CAnimationVariation_Q25x_std32allocator_19CAnimationVariation__Fv(self);
    Deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80241944 (16 bytes)
void pop_back__Q25x_std82vector_PQ214CActorTypeInfo6CMorph_Q25x_std37allocator_PQ214CActorTypeInfo6CMorph__Fv(PointerVector* self) { self->popItem(); }
}

extern "C" {
// 0x80241954 (16 bytes)
void pop_back__Q25x_std104vector_PQ214CActorTypeInfo16CModeInformation_Q25x_std48allocator_PQ214CActorTypeInfo16CModeInformation__Fv(PointerVector* self) { self->popItem(); }
}

extern "C" {
// 0x80241964 (140 bytes)
void erase__Q25x_std110vector_Q314CActorTypeInfo11CTransition8CBlendTo_Q25x_std51allocator_Q314CActorTypeInfo11CTransition8CBlendTo__FUiUi(Vector28* self, unsigned int index, unsigned int count);
void __dt__Q25x_std110vector_Q314CActorTypeInfo11CTransition8CBlendTo_Q25x_std51allocator_Q314CActorTypeInfo11CTransition8CBlendTo__Fv(Vector28* self, int flags) {
    erase__Q25x_std110vector_Q314CActorTypeInfo11CTransition8CBlendTo_Q25x_std51allocator_Q314CActorTypeInfo11CTransition8CBlendTo__FUiUi(self, 0, self->size());
    Deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x802419F0 (16 bytes)
void pop_back__Q25x_std94vector_PQ214CActorTypeInfo11CTransition_Q25x_std43allocator_PQ214CActorTypeInfo11CTransition__Fv(PointerVector* self) { self->popItem(); }
}

extern "C" {
// 0x80241A00 (16 bytes)
void pop_back__Q25x_std66vector_P15CAnimationLinks_Q25x_std29allocator_P15CAnimationLinks__Fv(PointerVector* self) { self->popItem(); }
}

extern "C" {
// 0x80241A10 (228 bytes)
// vector<CCollisionPart::CPartInfo>::push_back
void sym_PushPartInfo(MeshRecords* self, const MeshRecord& value) {
    if (!(self->capacity > self->last))
        sym_ReservePartInfos(self, self->size() + 1);
    self->append(value);
}
}

// 0x80241AF4 (52 bytes)
namespace x_std {
template <> const CLevel** find<const CLevel**, const CLevel*>(const CLevel** first, const CLevel** last, const CLevel* const& value) { return findItem(first, last, value); }
}

// 0x80241B28 (16 bytes)
template <> void x_std::vector<const CLevel*, x_std::allocator<const CLevel*> >::pop_back() { --last; }

extern "C" {
// 0x80241B38 (148 bytes)
Item4* erase__Q25x_std48vector_PC6CLevel_Q25x_std20allocator_PC6CLevel__FPPC6CLevel(Vector4* self, Item4* position) {
    self->eraseItems(static_cast<unsigned int>(position - self->first), 1);
    return position;
}
}

extern "C" {
// 0x80241BCC (128 bytes)
void push_back__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FRC25CAnimationStreamFileNames(StringPairs* self, const StringPair& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std84vector_25CAnimationStreamFileNames_Q25x_std38allocator_25CAnimationStreamFileNames__FUi(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x80241C4C (136 bytes)
void reserve__Q25x_std72vector_19CAnimationVariation_Q25x_std32allocator_19CAnimationVariation__FUi(Vector16* self, unsigned int count);
void push_back__Q25x_std72vector_19CAnimationVariation_Q25x_std32allocator_19CAnimationVariation__FRC19CAnimationVariation(Vector16* self, const Item16& value) {
    if (!(self->capacity > self->last))
        reserve__Q25x_std72vector_19CAnimationVariation_Q25x_std32allocator_19CAnimationVariation__FUi(self, self->size() + 1);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) Item16(value);
    ++self->last;
}
}

extern "C" {
// 0x80241CD4 (40 bytes)
PointerVector* __ct__Q25x_std110vector_Q314CActorTypeInfo11CTransition8CBlendTo_Q25x_std51allocator_Q314CActorTypeInfo11CTransition8CBlendTo__FRCQ25x_std51allocator_Q314CActorTypeInfo11CTransition8CBlendTo_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x80241CFC (184 bytes)
void resize__Q25x_std110vector_Q314CActorTypeInfo11CTransition8CBlendTo_Q25x_std51allocator_Q314CActorTypeInfo11CTransition8CBlendTo__FUiQ314CActorTypeInfo11CTransition8CBlendTo(StringRecords* self, unsigned int count, StringRecord value) {
    unsigned int length = self->size();
    if (count == 0)
        erase__Q25x_std110vector_Q314CActorTypeInfo11CTransition8CBlendTo_Q25x_std51allocator_Q314CActorTypeInfo11CTransition8CBlendTo__FUiUi(reinterpret_cast<Vector28*>(self), 0, length);
    else if (count > length)
        insert__Q25x_std110vector_Q314CActorTypeInfo11CTransition8CBlendTo_Q25x_std51allocator_Q314CActorTypeInfo11CTransition8CBlendTo__FUiUiRCQ314CActorTypeInfo11CTransition8CBlendTo(self, length, count - length, value);
    else if (count < length)
        erase__Q25x_std110vector_Q314CActorTypeInfo11CTransition8CBlendTo_Q25x_std51allocator_Q314CActorTypeInfo11CTransition8CBlendTo__FUiUi(reinterpret_cast<Vector28*>(self), count, length - count);
}
}

extern "C" {
// 0x80241DB4 (40 bytes)
PointerVector* __ct__Q25x_std66vector_P15CAnimationLinks_Q25x_std29allocator_P15CAnimationLinks__FRCQ25x_std29allocator_P15CAnimationLinks_(PointerVector* self) { return self->init(); }
}

// 0x80241DDC (112 bytes)
template <> void x_std::vector<CAnimationLinks*, x_std::allocator<CAnimationLinks*> >::push_back(CAnimationLinks* const& value) { pushItem(value); }

// 0x80241E4C (40 bytes)
template <> x_std::vector<const CLevel*, x_std::allocator<const CLevel*> >::vector(const x_std::allocator<const CLevel*>& source) : alloc(source), first(0), last(0), capacity(0) {}

// 0x80241E74 (112 bytes)
template <> void x_std::vector<const CLevel*, x_std::allocator<const CLevel*> >::push_back(const CLevel* const& value) { pushItem(value); }
