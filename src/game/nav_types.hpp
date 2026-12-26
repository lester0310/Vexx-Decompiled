#ifndef GAME_NAV_TYPES_HPP
#define GAME_NAV_TYPES_HPP

// The class tables are linked from the retail data section, not emitted here.
#pragma interface

// The navigation graph: CNavNode, CNavLink and CNavData.
#include "game/materials_paths_types.hpp"

#include "game/nav_node.hpp"
#include "game/nav_link.hpp"
#pragma interface

struct NodeList : List<CNavNode*> {
    NodeList(const ListAllocator& a = ListAllocator()) __asm__("__ct__Q25x_std50vector_P8CNavNode_Q25x_std21allocator_P8CNavNode__FRCQ25x_std21allocator_P8CNavNode_");
    ~NodeList();
    void push_back(CNavNode* const& node) __asm__("push_back__Q25x_std50vector_P8CNavNode_Q25x_std21allocator_P8CNavNode__FRCP8CNavNode");
};

struct LinkList : List<CNavLink*> {
    LinkList(const ListAllocator& a = ListAllocator()) __asm__("__ct__Q25x_std50vector_P8CNavLink_Q25x_std21allocator_P8CNavLink__FRCQ25x_std21allocator_P8CNavLink_");
    ~LinkList();
    void push_back(CNavLink* const& link) __asm__("AddLink__8CNavDataFP8CNavLink");
};

#include "game/nav_data.hpp"
#pragma interface

#endif
