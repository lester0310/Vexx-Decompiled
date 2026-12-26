#ifndef GAME_STATE_HPP
#define GAME_STATE_HPP

// One state of a state machine. minigame_ai_class.hpp has an older form of CState: do not include both.
// VexxAI.cpp has the method table and the functions, small ones too (#pragma implementation there).
#pragma interface

class CStateMachine;

// CStateMachine::CState. Method table: 0x802B54E0
class CState {
public:
    virtual ~CState();                                           // 1
    virtual void Setup(CStateMachine* machine) = 0;              // 2
    virtual CState* Update(float time, CStateMachine* machine) = 0;  // 3: the next state, or 0
    virtual void Exit(CStateMachine* machine) = 0;               // 4
};

#endif
