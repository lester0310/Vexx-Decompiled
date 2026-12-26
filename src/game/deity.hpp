#ifndef GAME_DEITY_HPP
#define GAME_DEITY_HPP
// CDeity: the actor that keeps the properties of a level. Class and function names are from the PS2 build.

#pragma interface  // Deity.cpp writes the method table

#include "game/actor.hpp"

class CDeity : public CActor {
public:
    static dynamic_cast_info_type m_dynamic_cast_info;

    CDeity(const char* name, const char* className);
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;  // 1
    virtual int ParseProperty(CTextFileParser& parser);               // 46
    virtual void HandleBeingAddedToLevel();                           // 47
    virtual ~CDeity();                                                // 91: in actor_type_list_inlines.cpp

    CLevelProperties m_properties;  // 616. INFERRED: the name
};
#endif
