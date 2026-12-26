#ifndef GAME_JINXED_NAV_LINK_HPP
#define GAME_JINXED_NAV_LINK_HPP
#pragma interface
#include "game/nav_types.hpp"

// CJinxedNavLink: a connection between two places of the navigation graph, with the rules of this game
class CJinxedNavLink : public CNavLink {
public:
    virtual int IsTwoWay();
    virtual int LastType();
};

#endif
