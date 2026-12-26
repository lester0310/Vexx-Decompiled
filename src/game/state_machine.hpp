#ifndef GAME_STATE_MACHINE_HPP
#define GAME_STATE_MACHINE_HPP

// The states of a state machine. Class names are from the PS2 build. The order of the virtual functions: the method tables of the retail game.
// minigame_ai_class.hpp has an older form of CState. Do not include both.
#include "game/minigame_referee.hpp"

// CStateMachine::CState
class CState {
public:
    virtual ~CState();                                           // 1
    virtual void Setup(CStateMachine* machine) = 0;              // 2
    virtual CState* Update(float time, CStateMachine* machine) = 0;  // 3: the next state, or 0
    virtual void Exit(CStateMachine* machine) = 0;               // 4
};

namespace MiniGame {

// CJinxedMiniGameAI::CMiniGameState. Method table: 0x802D0EC0
class CMiniGameState : public CState {
public:
    virtual ~CMiniGameState();                                                      // 1
    virtual void HandleDamage(CJinxedMiniGameAI* ai, CActor* attacker);             // 5
    virtual void HandleSuccessfulAttack(CJinxedMiniGameAI* ai, CPlayerObject* victim);  // 6
    virtual void HandleCollision(CJinxedMiniGameAI* ai, CActor* other);             // 7
};

}

#endif
