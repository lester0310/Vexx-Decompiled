#ifndef GAME_STATE_MACHINE_HPP
#define GAME_STATE_MACHINE_HPP

// CStateMachine: an actor that is in one of several states. Names: from the PS2 build. Order of the virtual functions: the method table.
// VexxAI.cpp has the method table and the functions, small ones too (#pragma implementation there).
#pragma interface

#include "game/actor.hpp"
#include "game/state_list.hpp"

// Method table: 0x802B5510
class CStateMachine : public CActor {
public:
    CStateMachine(unsigned int states);
    void AddState(unsigned int number, CState* state);
    void SetState(CState* state);

    virtual void Update(float time);                      // 2
    virtual void End();                                   // 55
    virtual ~CStateMachine() = 0;                         // 91
    virtual int ShouldUpdate() const;                     // 98

    CActor* m_body;              // 616: the actor that it moves
    CState* m_state;             // 620
    CState* m_previousState;     // 624
    CStateList m_states;           // 628
};

#endif
