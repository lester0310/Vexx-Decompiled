#ifndef GAME_PLAYER_ATTACK_HPP
#define GAME_PLAYER_ATTACK_HPP

// CPlayerAttack: one attack of the player, or of a creature against the player. The numbers come from the level files. Class and function names are from
// the PS2 build. INFERRED: the member names, from the property names in the table and from the code.
#pragma interface

#include "game/actor.hpp"

class CPlayerObject;
struct CProperty;

class CPlayerAttack {
public:
    enum PlayerAttackType { kDefaultAttack };

    CPlayerAttack();
    int ParseProperty(CTextFileParser& parser);

    void ApplyPlayerAttack(const vector3& position, CPlayerObject& player, int index) const;
    void ApplyPlayerAttack(CActor& actor, const vector3& hit, int part, CPlayerObject& player) const;
    void ApplyCreatureAttack(const vector3& position, CActor* creature, CPlayerObject& player) const;
    void BounceVictimBack(CActor& victim, CActor* attacker, const vector3& from) const;
    void BouncePlayerBack(CPlayerObject& player, const vector3& from) const;

    static const CProperty MemberProperties[];

    float m_damage;          // 0: property "D"
    float m_radius;          // 4: property "radi"
    float m_obstacleRadius;  // 8: property "ocr"
    float m_push;            // 12: property "cbb"
    float m_lift;            // 16: property "cbu"
    int m_direction;         // 20: property "cnd"
    float m_playerPush;      // 24: property "pbb"; the player bounces back
    float m_playerDeceleration;  // 28: property "pbbd"
    PlayerAttackType m_type; // 32: property "type"
    int m_creatureType;      // 36: property "ctype"; 0 for an attack of the player
    int m_usesPoint;         // 40
    vector3 m_point;         // 44: properties "dx", "dy" and "dz"; relative to the player
    float m_time;            // 56: property "T"; how long the attack stays at its point
};

#endif
