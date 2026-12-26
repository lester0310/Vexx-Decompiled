#ifndef GAME_BEHAVIOUR_HPP
#define GAME_BEHAVIOUR_HPP
// CBehaviour: something that an actor does for some time. CActorSpecialties keeps the behaviours of an actor in a CBehaviours.
// Class and method names are from the PS2 build.

#pragma interface  // Behaviour.cpp writes the method table

#include "game/actor.hpp"
#include "game/property_parser.hpp"

class CBehaviour : public CGameClassAllocator {
public:
    CBehaviour(CActor* actor, int id);
    virtual ~CBehaviour();                               // 1
    virtual void Start();                                // 2
    virtual void Stop();                                 // 3
    virtual void End();                                  // 4
    virtual void Update(float time);                     // 5
    virtual int ParseProperty(CTextFileParser& parser);  // 6

    int m_id;         // 4
    CActor* m_actor;  // 8
    int m_isActive;   // 12
    int m_hasEnded;   // 16
    float m_time;     // 20
    // 24: table of virtual functions
};

#endif
