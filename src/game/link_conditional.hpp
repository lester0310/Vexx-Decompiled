#ifndef GAME_LINK_CONDITIONAL_HPP
#define GAME_LINK_CONDITIONAL_HPP
// CLinkConditional: a test of an actor that decides whether a link does its work. Class and method names are from the PS2 release. Field names are inferred.
// The file that includes this needs CGameClassAllocator and x_std::string first. The files have their own forms of them.
#pragma interface

class CActor;
class CTextFileParser;

class CLinkConditional : public CGameClassAllocator {
public:
    x_std::string name;                         // 4
    int type;                                   // 8
    int target;                                 // 12
    int source;                                 // 16
    int targetNumber;                           // 20

    CLinkConditional();
    virtual ~CLinkConditional();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int IsTrue(CActor& target, CActor* first, CActor* second) const;
    static CLinkConditional* CreateByParsing(CTextFileParser& parser);  // CreateByParsing__16CLinkConditionalFR15CTextFileParser
};

#endif
