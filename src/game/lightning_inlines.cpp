// Vexx (GJXP51) - separate copies of inline functions that were first used by the lightning (lightning.cpp)
// Range: 0x80242AA4 - 0x802439AC (18 functions)

#include "game/shared_inlines.hpp"

// 0x80242AA4 (68 bytes)
template <> void x_std::vector<CLightning::CBranch::CBranchNode, x_std::allocator<CLightning::CBranch::CBranchNode> >::clear() { eraseItems(0, size()); }

extern "C" {
// 0x80242AE8 (376 bytes)
void reserve__Q25x_std100vector_Q310CLightning7CBranch11CBranchNode_Q25x_std46allocator_Q310CLightning7CBranch11CBranchNode__FUi(Items48* self, unsigned int count) {
    // As `reserve` of x_vector.hpp, with the new size in its own variable: that decides the order of the saved registers.
    Item48* oldFirst = self->first;
    unsigned int space = self->capacity - oldFirst;
    if (space >= count)
        return;
    Item48* oldLast = self->last;
    unsigned int newSpace = count;
    if (newSpace < 128 / sizeof(Item48))
        newSpace = 128 / sizeof(Item48);
    newSpace = x_std::larger(newSpace, space + space);
    Item48* newFirst = Items48::allocateItems(newSpace);
    Item48* newLast = newFirst + (oldLast - oldFirst);
    self->capacity = newFirst + newSpace;
    self->first = newFirst;
    self->last = newLast;
    for (Item48 *to = newFirst, *from = oldFirst; to < newLast; ++to, ++from)
        Items48::construct(to, *from);
    for (Item48* item = oldFirst; item < oldLast; ++item)
        item->~Item48();
    Deallocate(oldFirst);
}
}

extern "C" {
// 0x80242C60 (1560 bytes)
void insert__Q25x_std100vector_Q310CLightning7CBranch11CBranchNode_Q25x_std46allocator_Q310CLightning7CBranch11CBranchNode__FUiUiPCQ310CLightning7CBranch11CBranchNode(Items48* self, unsigned int index, unsigned int count, const Item48* values) {
    // As `insertRange` of x_vector.hpp, but it copies through plain pointers.
    Item48* oldLast = self->last;
    Item48* oldFirst = self->first;
    unsigned int length = static_cast<unsigned int>(oldLast - oldFirst);
    if (count != 0) {
        unsigned int space = static_cast<unsigned int>(self->capacity - oldFirst);
        unsigned int newLength = length + count;
        unsigned int tail = length - index;
        if (space < newLength) {
            self->allocateNew(newLength);
            Items48::constructCopies(oldFirst, index, self->first);
            Items48::constructCopies(values, count, self->first + index);
            Items48::constructCopies(oldFirst + index, tail, self->first + (index + count));
            for (Item48* item = oldFirst; item < oldLast; ++item)
                item->~Item48();
            Deallocate(oldFirst);
        } else if (count >= tail) {
            unsigned int extra = count - tail;
            Items48::constructCopiesBackward(self->last - 1, tail, self->first + newLength - 1);
            Items48::constructCopies(values + tail, extra, self->first + (index + tail));
            Items48::copyItems(self->first + index, values, tail);
        } else {
            unsigned int rest = length - index - count;
            Items48::constructCopiesBackward(self->last - 1, count, self->first + newLength - 1);
            Items48::copyItemsBackward(self->last + (-1 - count), rest, self->last - 1);
            Items48::copyItems(self->first + index, values, count);
        }
        self->last = self->first + newLength;
    }
}
}

extern "C" {
// 0x80243278 (228 bytes)
void clear__Q25x_std100vector_Q310CLightning7CBranch11CBranchNode_Q25x_std46allocator_Q310CLightning7CBranch11CBranchNode__Fv(Items48* self);
ItemGroup* __ct__Q210CLightning7CBranchFRCQ210CLightning7CBranch(ItemGroup* self, const ItemGroup* other) {
    *reinterpret_cast<int*>(&self->items) = *reinterpret_cast<const int*>(&other->items);  // the allocator, as one word
    self->items.first = 0;
    self->items.last = 0;
    self->items.capacity = 0;
    reserve__Q25x_std100vector_Q310CLightning7CBranch11CBranchNode_Q25x_std46allocator_Q310CLightning7CBranch11CBranchNode__FUi(&self->items, other->items.size());
    const Item48* first = other->items.first;
    const Item48* last = other->items.last;
    clear__Q25x_std100vector_Q310CLightning7CBranch11CBranchNode_Q25x_std46allocator_Q310CLightning7CBranch11CBranchNode__Fv(&self->items);
    if (last > first)
        insert__Q25x_std100vector_Q310CLightning7CBranch11CBranchNode_Q25x_std46allocator_Q310CLightning7CBranch11CBranchNode__FUiUiPCQ310CLightning7CBranch11CBranchNode(&self->items, 0, last - first, first);
    self->center = other->center;
    self->words[0] = other->words[0];
    self->words[1] = other->words[1];
    self->words[2] = other->words[2];
    self->words[3] = other->words[3];
    self->words[4] = other->words[4];
    return self;
}
}

extern "C" {
// 0x8024335C (192 bytes)
void remove__Q25x_std54list_P10CLightning_Q25x_std24allocator_P10CLightning__FRCP10CLightning(NodeList* self, const int& value) { reinterpret_cast<x_std::inline_list<int>*>(self)->remove(value); }
}

// 0x8024341C (16 bytes)
template <> bool x_std::list<CLightning::CBranch, x_std::allocator<CLightning::CBranch> >::empty() const { return count == 0; }

extern "C" {
// 0x8024342C (260 bytes)
Items48* __ct__Q25x_std100vector_Q310CLightning7CBranch11CBranchNode_Q25x_std46allocator_Q310CLightning7CBranch11CBranchNode__FUiRCQ310CLightning7CBranch11CBranchNodeRCQ25x_std46allocator_Q310CLightning7CBranch11CBranchNode_(Items48* self, unsigned int count, const Item48& value) {
    self->init();
    clear__Q25x_std100vector_Q310CLightning7CBranch11CBranchNode_Q25x_std46allocator_Q310CLightning7CBranch11CBranchNode__Fv(self);
    reserve__Q25x_std100vector_Q310CLightning7CBranch11CBranchNode_Q25x_std46allocator_Q310CLightning7CBranch11CBranchNode__FUi(self, count);
    for (; count != 0; --count) {
        if (!(self->capacity > self->last))
            reserve__Q25x_std100vector_Q310CLightning7CBranch11CBranchNode_Q25x_std46allocator_Q310CLightning7CBranch11CBranchNode__FUi(self, self->size() + 1);
        self->append(value);
    }
    return self;
}
}

// 0x80243530 (108 bytes)
template <> x_std::vector<CLightning::CBranch::CBranchNode, x_std::allocator<CLightning::CBranch::CBranchNode> >::~vector() {
    clear();
    freeItems();
}

extern "C" {
// 0x8024359C (56 bytes)
ListHeader* __ct__Q25x_std72list_Q210CLightning7CBranch_Q25x_std33allocator_Q210CLightning7CBranch__FRCQ25x_std33allocator_Q210CLightning7CBranch_(ListHeader* self) { return self->init(); }
}

// 0x802435D4 (16 bytes)
template <> x_std::list<CLightning::CBranch, x_std::allocator<CLightning::CBranch> >::iterator x_std::list<CLightning::CBranch, x_std::allocator<CLightning::CBranch> >::begin() {
    iterator result = { root.links.next };
    return result;
}

extern "C" {
// 0x802435E4 (144 bytes)
void push_back__Q25x_std54list_P10CLightning_Q25x_std24allocator_P10CLightning__FRCP10CLightning(NodeList* self, const int& value) {
    IntNode* node = static_cast<IntNode*>(Allocate(sizeof(IntNode)));
    new (reinterpret_cast<x_std_PlacementNewDummy*>(&node->value)) int(value);
    self->pushBack(node);
}
}

extern "C" {
// 0x80243674 (144 bytes)
void push_back__Q25x_std72list_Q210CLightning7CBranch_Q25x_std33allocator_Q210CLightning7CBranch__FRCQ210CLightning7CBranch(x_std::inline_list<ItemGroup>* self, const ItemGroup& value) {
    x_std::inline_list<ItemGroup>::node* node = x_std::inline_list<ItemGroup>::newNode();
    __ct__Q210CLightning7CBranchFRCQ210CLightning7CBranch(static_cast<ItemGroup*>(operator new(sizeof(ItemGroup), reinterpret_cast<x_std_PlacementNewDummy*>(&node->value))), &value);
    ListNode* entry = reinterpret_cast<ListNode*>(node);
    reinterpret_cast<NodeList*>(self)->pushBack(entry);
}
}

// 0x80243704 (12 bytes)
template <> x_std::list<CLightning::CBranch, x_std::allocator<CLightning::CBranch> >::iterator x_std::list<CLightning::CBranch, x_std::allocator<CLightning::CBranch> >::end() {
    iterator result = { &root.links };
    return result;
}

// 0x80243710 (164 bytes)
template <> x_std::list<CLightning::CBranch, x_std::allocator<CLightning::CBranch> >::iterator x_std::list<CLightning::CBranch, x_std::allocator<CLightning::CBranch> >::erase(iterator position) {
    eraseItem(position);
    return position;
}

extern "C" {
// 0x802437B4 (188 bytes)
void __dt__Q25x_std72list_Q210CLightning7CBranch_Q25x_std33allocator_Q210CLightning7CBranch__Fv(NodeList* self, int flags) {
    ClearList(self, static_cast<x_std::vector<CLightning::CBranch::CBranchNode, x_std::allocator<CLightning::CBranch::CBranchNode> >*>(0));
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x80243870 (108 bytes)
typedef void (*NodeFunction)(void*);
// Name from the official library, identified by use; not in the PS2 symbols.
NodeFunction for_each_Q35x_std72list_Q210CLightning7CBranch_Q25x_std33allocator_Q210CLightning7CBranch__8iterator_PFRQ210CLightning7CBranch_v___5x_stdFQ35x_std72list_Q210CLightning7CBranch_Q25x_std33allocator_Q210CLightning7CBranch__8iteratorQ35x_std72list_Q210CLightning7CBranch_Q25x_std33allocator_Q210CLightning7CBranch__8iteratorPFRQ210CLightning7CBranch_v(NodeIterator first, NodeIterator last, NodeFunction function) {
    for (; first != last; ++first)
        function(*first);
    return function;
}
}

extern "C" {
// 0x802438DC (160 bytes)
// The first connection in a list that starts or ends at an actor.
// Name from the official library, identified by use; not in the PS2 symbols.
ConnectionIterator find_if_Q35x_std54list_P10CLightning_Q25x_std24allocator_P10CLightning__8iterator_Q210CLightning9CConnects___5x_stdFQ35x_std54list_P10CLightning_Q25x_std24allocator_P10CLightning__8iteratorQ35x_std54list_P10CLightning_Q25x_std24allocator_P10CLightning__8iteratorQ210CLightning9CConnects(ConnectionIterator first, ConnectionIterator last, IsConnectedTo isWanted) {
    for (; first != last; ++first) {
        if (isWanted(*first))
            break;
    }
    return first;
}
}

extern "C" {
// 0x8024397C (48 bytes)
// Name INFERRED (not recovered): describes what the code does.
void __dt__7CPickupFv(CActor* self, int flags) {
    self->vptr = __vt__7CPickup;
    __dt__6CActorFv(self, flags);
}
}
