#ifndef GAME_ANIM_LINK_HPP
#define GAME_ANIM_LINK_HPP
#pragma interface
// CAnimLinkToken and CAnimLink: which animation follows another one. Class and method names are from the PS2 build; member names are descriptive.
#include "game/library_vector.hpp"

class CAnimLink;

// Something that can be followed by others. The classes with the animations derive from it.
class CAnimLinkToken {
public:
    CAnimLinkToken();
    virtual ~CAnimLinkToken();
    virtual void Init();                         // 2
    virtual void AddLink(CAnimLinkToken* next);  // 3
    void CancelLink();

    CAnimLink* m_link;  // 0: what follows, or 0
    // 4: the method table
};

#pragma interface "anim_link_without_table"
class CAnimLink {
public:
    enum Order { kSame, kRandom, kInTurn };       // INFERRED: the names
    enum Flag { kIsVisited = 1, kIsCircular = 2 };  // INFERRED: the names
    LIBRARY_VECTOR(CTokens, CAnimLinkToken*, "Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__",
                   "Q25x_std28allocator_P14CAnimLinkToken_", "P14CAnimLinkToken");

    CAnimLink();
    ~CAnimLink();
    CAnimLinkToken* GetNext();
    int AddLink(CAnimLinkToken* next, unsigned int weight);
    void RemoveLinks();
    void CheckForCircularLinks();
    void ClearCircularLinks();
    int FindLink(const CAnimLink* wanted);
    void BreakLink(const CAnimLink* wanted);

    int m_order;           // 0: Order
    unsigned int m_index;  // 4: of the last or the next one
    int m_flags;           // 8: Flag
    CTokens m_links;       // 12: owns them
};

extern "C" void pop_back__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__Fv(CAnimLink::CTokens*);

#endif
