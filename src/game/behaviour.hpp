#ifndef GAME_BEHAVIOUR_HPP
#define GAME_BEHAVIOUR_HPP
#pragma interface

// CBehaviour: something that an actor does for some time. CActorSpecialties keeps the behaviours of an actor in a CBehaviours.
#include "game/actor_parts.hpp"

class CBehaviour : public CGameClassAllocator {
public:
    CBehaviour(CActor* actor, int id);
    virtual ~CBehaviour();
    virtual void Start();
    virtual void Stop();
    virtual void End();
    virtual void Update(float dt);
    virtual int ParseProperty(CTextFileParser& parser);

    int m_id;         // 4
    CActor* m_actor;  // 8
    int m_isActive;   // 12
    int m_hasEnded;   // 16
    float m_time;     // 20
    // 24: table of virtual functions
};

#endif
