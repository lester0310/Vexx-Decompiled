#ifndef GAME_ACTOR_MODE_DETAILS_HPP
#define GAME_ACTOR_MODE_DETAILS_HPP
// CActorModeDetails: more settings of one mode of an actor type, read from the properties below. CGame::CreateActorModeDetails makes it, so a game can have
// its own class for it. Class and function names are from the PS2 build. INFERRED: the names of the fields; what the values do is not known.
#include "game/property_parser.hpp"

// ActorModeDetails.cpp writes the method table (0x802AB388).
#pragma interface "actor_mode_details_class"
class CActorModeDetails {
#pragma interface
public:
    CActorModeDetails();
    static void* operator new(__SIZE_TYPE__ size);
    static void operator delete(void* pointer);
    virtual ~CActorModeDetails();                            // 1
    virtual int ParseProperty(CTextFileParser& parser);      // 2

    int m_animation;  // 0: "PfCo" less 1, or 8 for 0
    int m_filter;     // 4: "pfBu"
    int m_share;      // 8: "PfSh"
    int m_flags;      // 12: "Mf"
    // 16: table of virtual functions
};
#endif
