#ifndef GAME_RECENT_PLAYER_ATTACKS_HPP
#define GAME_RECENT_PLAYER_ATTACKS_HPP

// CRecentPlayerAttacks: the attacks of the player that still count, and the actors that they hit. CVexxFireBallMode: the fire balls of the gauntlets.
// CPlayerObject has one of each. Class and function names are from the PS2 build. Member names are descriptive.
#include "game/attack_lists.hpp"
#include "game/collision_record.hpp"
#include "game/player_attack.hpp"
#pragma interface

class CLevel;
class CPlayerObject;

class CRecentPlayerAttacks {
public:
    CRecentPlayerAttacks();
    ~CRecentPlayerAttacks();
    void Clear();
    void Update(float time, CLevel& level);
    int HasRecentVictim(CActor* victim) const;
    void AddRecentVictim(CActor* victim);
    void Add(CPlayerObject* player, const CPlayerAttack* attack, int index, const vector3& localPosition, const vector3& position);
    const CPlayerAttackDamageInfo* FindAttack(CCollision& collision, const CActor& player, const vector3& position, const CActor& victim) const;
    CPlayerAttackDamageInfo* Find(int index) const;
    CPlayerAttackDamageInfo* FindLastObstacleCheck() const;
    void BuildBoundingBox(CAttackBox& box) const;

    CAttackInfos m_attacks;  // 0
    CVictimList m_victims;      // 16
};

class CVexxFireBallMode {
public:
    struct CTargetData {
        CActor* m_actor;          // 0
        float m_angle;            // 4
        float m_distanceSquared;  // 8
        vector3 m_offset;         // 12: from the player
    };
    // Chooses between the targets: new ones come before the last ten
    struct CFireballTargetSearchPolicy {
        int EvaluateTarget(const CActor* player, const CTargetData& best, const CTargetData& target);

        CTargetData m_recent;       // 0: the best one of the last ten
        CVexxFireBallMode* m_mode;  // 24
    };
    // The actors around the player
    struct CTargetSearch : CFireballTargetSearchPolicy {
        CActor* m_player;            // 28
        float m_maximumAngle;        // 32
        float m_maximumDistanceSquared;  // 36
        CTargetData m_best;          // 40
    };

    CVexxFireBallMode();
    ~CVexxFireBallMode();
    void SetPlayer(CPlayerObject* player);
    void Activate(int isActive);
    int IsActive() const;
    void Update(float time);
    void LaunchFireBall();

    float m_usedPower;        // 0: below 1, until the next update
    float m_waitTime;         // 4: until the next fire ball
    float m_aimTime;          // 8
    CActor* m_lastTargets[10];  // 12
    int m_lastTargetCount;    // 52
    int m_isLeftHand;         // 56
    CPlayerObject* m_player;  // 60
    CTargetSearch m_search;   // 64
};

#endif
