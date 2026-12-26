#ifndef GAME_SIMPLE_LINK_CAUSE_HPP
#define GAME_SIMPLE_LINK_CAUSE_HPP
// CSimpleLinkCause: a cause that has only a type. LinkCause.cpp writes the class table. The functions are in nav_data_traversal.cpp.
#pragma interface
#include "game/link_cause.hpp"
#pragma interface

class CSimpleLinkCause : public CLinkCause {
public:
    CSimpleLinkCause();  // in LinkCause.cpp
    virtual ~CSimpleLinkCause();
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
};

#endif
