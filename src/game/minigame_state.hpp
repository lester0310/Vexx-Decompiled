#ifndef GAME_MINIGAME_STATE_HPP
#define GAME_MINIGAME_STATE_HPP

// The states of the opponents in the mini games. Class names are from the PS2 build.
#include "game/minigame_referee.hpp"
#include "game/state.hpp"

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
