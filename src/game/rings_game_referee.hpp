#ifndef GAME_RINGS_GAME_REFEREE_HPP
#define GAME_RINGS_GAME_REFEREE_HPP

// The referee of the rings game. Names: see minigame_referee.hpp. It is not in that header, because player.hpp includes it, and safe_ptr.hpp
// clashes with the plain declarations of those functions in several files.
#include "game/minigame_referee.hpp"
#include "game/safe_ptr.hpp"

namespace MiniGame {

// The game in which the players collect rings. Method table: 0x802B7348
class CRingsGameReferee : public CMiniGameReferee {
public:
    CRingsGameReferee();

    virtual void Update(float time);                      // 2
    virtual int ParseProperty(CTextFileParser& parser);   // 46
    virtual void Setup();                                 // 49
    virtual ~CRingsGameReferee();                         // 91
    virtual int HasActorFallenOutOfArena(CActor* actor) const;               // 99: HasActorFallenOutOfArena__Q28MiniGame17CRingsGameRefereeCFP6CActor
    virtual void NotifyOfPlayerCollision(CPlayerObject* player, CActor* other);  // 100
    virtual int NotifyOfPlayerDamage(CPlayerObject* player, float damage, int kind, CActor* source);  // 103
    virtual void ResetHistoryToStartOfGame() const;       // 107
    virtual void* SpawnAI() const;                        // 109

    void CheckOutOfBoundRings();
    void SpawnRing(CActor* from);
    void CalculateRingsClosestToPlayers();
    void HandleRingCollision(CPlayerObject* player, CActor* ring);
    void ScatterPlayerRings(CPlayerObject* player, float percent);
    void PlayerLosesRings(CPlayerObject* player, int count);
    CActor* ChooseGoal(CStateMachine* opponent);         // where the opponent goes when it finds no ring
    CActor* GetRingClosestToPlayer(CActor* player);                  // the closest ring
    CActor* GetGoal(CStateMachine* opponent);         // the point that the opponent goes to
    void SetGoal(CStateMachine* opponent, CActor* point);

    // An x_std::string that goes away with its owner
    struct Name {
        Name();
        ~Name();
        const char* m_text;
    };

    CActor* m_points[6];          // 864: "VexxPoint1" to "VexxPoint6"
    CActor* m_goals[4];           // 888: for each player
    float m_ringsToLose;          // 904: "rtl", in percent
    float m_ringsToLose2;         // 908: "rtl2", for other attacks
    Name m_pickup;                // 912: "pkup", the geometry of a ring
    float m_spreadRadius;         // 916: "sprd"
    float m_excludeRadius;        // 920: "ExcludeRadius"
    int m_isTimerBased;           // 924: "TimerBasedSpawn"
    int m_minimumRings;           // 928: "MinRingCount"
    int m_ringsInWave;            // 932: "WaveRingCount"
    int m_maximumRings;           // 936: "MaxRingCount"
    float m_spawnInterval;        // 940: "SpawnInterval"
    float m_ringSpeed;            // 944: "rvbs"
    float m_ringSpeedRange;       // 948: "rvrg"
    float m_timeOut[4];           // 952: for each player; below 0 for a player in the game
    CActor* m_hole;               // 968: "ArenaHole"
    int m_ringCount;              // 972
    float m_spawnTime;            // 976
    int m_ringsAreGone;           // 980
    safe_ptr<CActor> m_closest[4];  // 984: the closest ring of each player
    CActor* m_wraithHeart;        // 1032: "wraithheart"
};

}

#endif
