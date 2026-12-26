#ifndef GAME_NAV_LINK_HPP
#define GAME_NAV_LINK_HPP
// CNavLink: a connection between two navigation nodes. NavLink.cpp writes the class table.
#pragma interface
#include "game/materials_paths_types.hpp"
#pragma interface

class CNavLink : public CGameClassAllocator {
public:
    int m_Type;                // 4 (the empty base takes the first word)
    int m_FromNode;            // 8
    int m_ToNode;              // 12
    safe_ptr<CActor> m_Actor;  // 16
    int m_Blocked;             // 28
    // 32: virtual table

    static CNavLink* CreateByParsing(CTextFileParser& parser);
    CNavLink();
    virtual ~CNavLink();
    virtual int IsTwoWay() const;
    virtual int IsNavigable() const;
    virtual int IsObstructedType() const;
    virtual int IsNegotiated() const;
    virtual int LastType() const;
    virtual int ParseProperty(CTextFileParser& parser);
    void Initialize();
    void SetType(int type);
    void SetNodes(int from, int to);
};

#endif
