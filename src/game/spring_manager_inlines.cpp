// Vexx (GJXP51) - separate copies of inline functions that were first used by the spring manager (spring_manager.cpp)
// Range: 0x80244F84 - 0x802451C4 (8 functions)

#include "game/shared_inlines.hpp"

// 0x80244F84 (16 bytes)
template <> x_std::list<CSpringManager::CRegisteredActor*, x_std::allocator<CSpringManager::CRegisteredActor*> >::iterator x_std::list<CSpringManager::CRegisteredActor*, x_std::allocator<CSpringManager::CRegisteredActor*> >::begin() {
    iterator result = { root.links.next };
    return result;
}

extern "C" {
// 0x80244F94 (12 bytes)
void end__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__Fv(ListNode** self, NodeList* list) {
    *self = &list->root;
}
}

// 0x80244FA0 (8 bytes)
template <> unsigned int x_std::list<CSpringManager::CRegisteredActor*, x_std::allocator<CSpringManager::CRegisteredActor*> >::size() const { return count; }

extern "C" {
// 0x80244FA8 (56 bytes)
ListHeader* __ct__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__FRCQ25x_std48allocator_PQ214CSpringManager16CRegisteredActor_(ListHeader* self) { return self->init(); }
}

// 0x80244FE0 (16 bytes)
template <> bool x_std::list<CSpringManager::CRegisteredActor*, x_std::allocator<CSpringManager::CRegisteredActor*> >::empty() const { return count == 0; }

extern "C" {
// 0x80244FF0 (168 bytes)
void __dt__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__Fv(NodeList* self, int flags) {
    ClearList(self, static_cast<int*>(0));
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x80245098 (144 bytes)
void push_front__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__FRCPQ214CSpringManager16CRegisteredActor(NodeList* self, const int& value) {
    IntNode* node = static_cast<IntNode*>(Allocate(sizeof(IntNode)));
    new (reinterpret_cast<x_std_PlacementNewDummy*>(&node->value)) int(value);
    self->pushFront(node);
}
}

extern "C" {
// 0x80245128 (156 bytes)
NodeIterator insert__Q25x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__FQ35x_std102list_PQ214CSpringManager16CRegisteredActor_Q25x_std48allocator_PQ214CSpringManager16CRegisteredActor__8iteratorRCPQ214CSpringManager16CRegisteredActor(NodeList* self, NodeIterator position, const int& value) {
    ListNode* place = position.position;
    IntNode* node = static_cast<IntNode*>(Allocate(sizeof(IntNode)));
    new (reinterpret_cast<x_std_PlacementNewDummy*>(&node->value)) int(value);
    ListNode* previous = place->previous;
    previous->next = node;
    node->previous = previous;
    place->previous = node;
    node->next = place;
    ++self->count;
    NodeIterator result;
    result.position = node;
    return result;
}
}
