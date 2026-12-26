#ifndef GAME_MINIGAME_REFEREE_HPP
#define GAME_MINIGAME_REFEREE_HPP

// The opponents that move the player, and the referees that keep the rules of the mini games. Class and function names are from the PS2 build. The order of
// the virtual functions: the method tables of the retail game. INFERRED: the names of the fields, except where a property is named.
#include "game/method_table.hpp"
#include "game/state_machine.hpp"

class CPlayerObject;

// Method table: 0x802B51C0
class CBaseVexxAI : public CStateMachine {
public:
    // CBaseVexxAI::AIPlayerAction: what the player does next, and for how long
    struct CStep {
        CStep(int kind, float seconds) __asm__("__ct__Q211CBaseVexxAI14AIPlayerActionFif");

        int m_kind;              // 0: a button
        float m_duration;        // 4
        float m_elapsed;         // 8
        int m_isDone;            // 12: the button was pressed
    };
    // An x_std::vector of them, and an x_std::safe_ptr. The functions are in VexxAI.cpp.
    struct CSteps : public VectorOf<CStep> {
        CSteps();
        ~CSteps();
    };
    struct CTarget : public ActorRef {
        CTarget(CActor* actor);
        ~CTarget();
    };

    CBaseVexxAI(unsigned int states);
    virtual void Update(float time);                      // 2
    virtual int CanCrossNavigationLink(const CNavLink& link, int option) const;  // 29
    virtual void Begin();                                 // 50
    virtual ~CBaseVexxAI() = 0;                           // 91
#ifdef TARGET_GC
    void Destroy(int mode);  // the compiled destructor, see VexxAI.cpp
#endif

    void MoveTo(const vector3& point);
    int NavigateToTarget(const vector3& point);                // walks to a point, with the navigation data of the level
    void Pathfind(const vector3& point);               // the same, when both ends have a node

    vector3 m_direction;       // 648
    vector3 m_place;           // 660: where it goes when it has no target
    float m_speed;             // 672
    CTarget m_target;          // 676
    CSteps m_steps;            // 688
    int unknown704[3];
    int m_targetNode;          // 716: of the navigation data
    int m_pathNode;            // 720: the node that m_path leads to
    int m_path[4];             // 724: the next nodes, or -1
};

namespace MiniGame {

class CMiniGameReferee;

// The player that the computer moves in a mini game
class CJinxedMiniGameAI : public CBaseVexxAI {
public:
    CJinxedMiniGameAI(unsigned int states);
    virtual void Setup();                                 // 49: Setup__Q28MiniGame17CJinxedMiniGameAIFv
    virtual ~CJinxedMiniGameAI();                         // 91
    virtual int ShouldUpdate() const;                     // 98: ShouldUpdate__Q28MiniGame17CJinxedMiniGameAICFv
    virtual void StartAI() = 0;                          // 99. Called when it gets its player, and at the start

    CMiniGameReferee* GetMiniGameRef() const;
    int GetUpFromStun();                                    // a player who is stunned gets up again
    void HandleDamage(CActor* attacker);                   // the player was hit
    void HandleSuccessfulAttack(CPlayerObject* victim);              // the player hit another one
    void HandleCollision(CActor* other);                      // the player touched something

};

// Method table: 0x802B68B8
class CMiniGameReferee : public CStateMachine {
public:
    CMiniGameReferee(unsigned int states);

    virtual void Update(float time);                      // 2
    virtual void Render();                                // 5
    virtual void HandleHey(CActor& caller, CActor* other, const char* message, float range);  // 43
    virtual int ParseProperty(CTextFileParser& parser);   // 46
    virtual void HandleBeingRemovedFromLevel();           // 48: HandleBeingRemovedFromLevel__Q28MiniGame16CMiniGameRefereeFv
    virtual void Setup();                                 // 49
    virtual void Begin();                                 // 50
    virtual void End();                                   // 55: End__Q28MiniGame16CMiniGameRefereeFv
    virtual ~CMiniGameReferee() = 0;                      // 91
    // Has the actor left the arena? INFERRED: the meaning, from the referee of the rings game
    virtual int HasActorFallenOutOfArena(CActor* actor) const;               // 99
    virtual void NotifyOfPlayerCollision(CPlayerObject* player, CActor* other);  // 100
    virtual int NotifyOfActionButtonPress(CPlayerObject* player);                // 101
    virtual int NoCollisionWith(const CPlayerObject* player, const CActor* other) const;  // 102
    virtual int NotifyOfPlayerDamage(CPlayerObject* player, float damage, int kind, CActor* source);  // 103
    virtual void NotifyOfAttackToOtherPlayer(CPlayerObject* player, float damage, int kind, CPlayerObject* other);  // 104
    virtual float DamageMultiplier(const CActor* actor) const;                   // 105
    virtual int RespawnPlayer(CPlayerObject* player);       // 106: puts the player above its start
    virtual void ResetHistoryToStartOfGame() const;       // 107
    virtual void KnockPlayerBack(CPlayerObject* player, const CActor* source, int option) const;  // 108
    virtual void* SpawnAI() const = 0;                    // 109

    int RoundOver();                                    // is the round over?
    int GameIsOver();                                    // is it over, with two players or fewer?
    void AssignRanks();                                   // finds m_best and m_worst
    void RenderTextOverActor(CActor* actor, const char* text);
    int IsPlayerKnockedBack(CActor* actor) const;
    int DetermineAttackResult(CPlayerObject* player, CPlayerObject* attacker) const;
    int AttackModeToAttackStrLevel(const CPlayerObject* player) const;
    void* TakeAwayControlWhileFalling(CPlayerObject* player);             // gives the player an opponent of the computer
    int GetScore(CActor* player);                      // the score
    void AddToScore(CPlayerObject* player, int points);  // adds to the score
    int IsPlayerStunned(CActor* actor) const;

    float m_knockUpStrong;         // 648: "KnockupStrong"
    float m_knockUpWeak;           // 652: "KnockupWeak"
    float m_uppercutKnockAway;     // 656: "UppercutKnockAway"
    float m_punch3KnockAway;       // 660: "Punch3KnockAway"
    float m_roundTime;             // 664: the round ends after 30 seconds
    CActor* m_best;                // 668: the player with the highest score
    CActor* m_worst;               // 672: the player with the lowest score
    int m_playerCount;             // 676: in m_players
    int m_activeCount;                // 680: in m_activePlayers
    int m_lastPlayer;              // 684: the number of the last player
    int unknown688;
    int m_scores[4];               // 692
    int m_isPlaying;               // 708
    int m_resetsHistory;           // 712
    int m_isNextRound;             // 716
    vector3 m_low;                 // 720: the limits of the level
    vector3 m_high;                // 732
    vector3 m_center;              // 744
    int m_joysticks[4];            // 756
    float m_outTime[4];            // 772: below 0 for a player who is not out
    CPlayerObject* m_players[4];   // 788
    CPlayerObject* m_activePlayers[4];  // 804: those in the arena
    int unknown820[4];
    CActor* m_opponents[4];        // 836
    CRegion* m_arena;              // 852
    CActor* m_vexx;                // 856: the player at the controls
    CActor* m_shadow;              // 860: drawn while m_vexx is alive
};

}

#endif
