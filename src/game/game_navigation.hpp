#ifndef GAME_GAME_NAVIGATION_HPP
#define GAME_GAME_NAVIGATION_HPP
// The classes of this game for paths and navigation; each adds nothing to its base. JinxedGame.cpp writes the class tables. The destructors are in
// engine_audio_containers_suite.cpp (CGameNavLink: jinxed_nav_link.hpp).
// The file that includes this needs CPath, CPathNode, CNavNode, CNavLink and CNavData first.
#pragma interface

class CGamePath : public CPath {
public:
    CGamePath();
    virtual ~CGamePath();
};

class CGamePathNode : public CPathNode {
public:
    CGamePathNode();
    virtual ~CGamePathNode();
};

class CGameNavNode : public CNavNode {
public:
    CGameNavNode();
    virtual ~CGameNavNode();
};

class CGameNavData : public CNavData {
public:
    CGameNavData();
    virtual ~CGameNavData();
};

// Retail has no separate copies of these functions, and JinxedNavLink.cpp writes the table of CGameNavLink
#pragma interface "game_navigation_inlines"
class CGameNavLink : public CNavLink {
public:
    CGameNavLink();
    virtual ~CGameNavLink();
};
inline CGamePath::CGamePath() {}
inline CGamePathNode::CGamePathNode() {}
inline CGameNavNode::CGameNavNode() {}
inline CGameNavLink::CGameNavLink() {}
inline CGameNavData::CGameNavData() {}
#pragma interface

#endif
