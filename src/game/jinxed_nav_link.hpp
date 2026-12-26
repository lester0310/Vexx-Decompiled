#ifndef GAME_JINXED_NAV_LINK_HPP
#define GAME_JINXED_NAV_LINK_HPP
#pragma interface
#include "game/nav_link.hpp"
#pragma interface

// CGameNavLink: a connection between two places of the navigation graph, with the rules of this game. JinxedNavLink.cpp writes the class table;
// the destructor is in engine_bucket_allocator_bridge.cpp.
class CGameNavLink : public CNavLink {
public:
    virtual ~CGameNavLink();
    virtual int IsTwoWay() const;
    virtual int LastType() const;
};

#endif
