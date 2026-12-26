#ifndef GAME_TAKE_AWAY_CONTROL_AI_HPP
#define GAME_TAKE_AWAY_CONTROL_AI_HPP

// MiniGame::CTakeAwayUserControlAI: an opponent without a will of its own. It holds a player who may not move, until its state lets the player go.
// The two empty classes of the template say when that is, and what happens then. Names: from the PS2 build, but WaitForRespawnBehavior is INFERRED (only this version has it).
// Referee.cpp makes the three kinds. Their functions and method tables are in minigame_container_copies.cpp, with the small functions of other templates.
#include "game/player.hpp"
#include "game/fall_away_game.hpp"
#include "game/minigame_state.hpp"

namespace MiniGame {

struct WaitForRespawnBehavior {};
struct WaitForRoundStartBehavior {};
struct DefaultOnReleasePolicy {};

template <class Behavior, class OnReleasePolicy>
class CTakeAwayUserControlAI : public CJinxedMiniGameAI {
public:
    // Its only state
    class CStateHold : public CMiniGameState {
    public:
        virtual ~CStateHold();                                       // 1
        virtual void Setup(CStateMachine* machine);                  // 2
        virtual CState* Update(float time, CStateMachine* machine);  // 3
        virtual void Exit(CStateMachine* machine);                   // 4
    };

    CTakeAwayUserControlAI(CPlayerObject* player, OnReleasePolicy policy = OnReleasePolicy()) : CJinxedMiniGameAI(1), m_behavior(), m_policy(policy) { m_body = player; }
    virtual void Setup();              // 49
    virtual ~CTakeAwayUserControlAI(); // 91
    virtual int ShouldUpdate() const;  // 98
    virtual void StartAI();            // 99

    // The compiler copies an empty class as one byte.
    Behavior m_behavior;        // 744
    OnReleasePolicy m_policy;   // 745
};

typedef CTakeAwayUserControlAI<WaitForRespawnBehavior, DefaultOnReleasePolicy> CWaitForRespawnAI;
typedef CTakeAwayUserControlAI<WaitForRoundStartBehavior, DefaultOnReleasePolicy> CWaitForRoundStartAI;
typedef CTakeAwayUserControlAI<CFallAwayGameReferee::NoControlWhileFallingBehavior, CFallAwayGameReferee::RestorePlayerControl> CNoControlWhileFallingAI;

}

#endif
