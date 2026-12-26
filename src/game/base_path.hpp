#ifndef GAME_BASE_PATH_HPP
#define GAME_BASE_PATH_HPP
// CBasePath: the nodes of a path and the curve through them. CPath: a path of a level, with its name and settings. BasePath.cpp writes the class
// table. The file that includes this needs CPathNode, PathNodes and String first. INFERRED: the names of the members, Reset and ClearNodes.
#pragma interface

class CBasePath : public CGameClassAllocator {
public:
    int type;         // 4: 1 once, 2 loop, 3 there and back
    PathNodes nodes;  // 8
    float length;     // 24

    CBasePath();
    ~CBasePath();
    void Reset();
    void ClearNodes();
    void AddNode(CPathNode* node);
    int NodeCount() const;
    vector3 NodePosition(int index) const;
    vector3 NodeScale(int index) const;
    quaternion NodeOrientation(int index) const;
};

class CPath : public CBasePath {
public:
    int hasScales, hasTurns, word36;    // 28
    char unknown40[12];
    String name;                        // 52
    int id;                             // 56
    int isAbsolute;                     // 60
    int word64;
    // 68: the method table

    CPath();
    virtual ~CPath();                                   // 1
    virtual int ParseProperty(CTextFileParser& parser); // 2
};

// Retail has no separate copies of these functions
#pragma interface "base_path_inlines"
inline CBasePath::CBasePath() { Reset(); }
inline CBasePath::~CBasePath() { ClearNodes(); }
inline int CBasePath::NodeCount() const { return nodes.size(); }
inline quaternion CBasePath::NodeOrientation(int index) const { return ::Orientation(nodes[index]); }
#pragma interface

#endif
