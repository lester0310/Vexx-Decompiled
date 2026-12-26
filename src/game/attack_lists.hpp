#ifndef GAME_ATTACK_LISTS_HPP
#define GAME_ATTACK_LISTS_HPP

// The lists of CRecentPlayerAttacks, and a box. In a header of their own, because GCC would write out the inline functions of recent_player_attacks.hpp.
#pragma interface

#include "game/actor.hpp"

class CPlayerAttack;
class CPlayerObject;

struct CAttackBox {
    vector3 m_low;
    vector3 m_high;

    void Enclose(const vector3& start, float radius, const vector3& movement);
    void Set(const vector3& center, float radius) {
        m_low.x = center.x - radius;
        m_low.y = center.y - radius;
        m_low.z = center.z - radius;
        m_high.x = center.x + radius;
        m_high.y = center.y + radius;
        m_high.z = center.z + radius;
    }
};

struct CPlayerAttackDamageInfo {
    CPlayerObject* m_player;        // 0
    const CPlayerAttack* m_attack;  // 4
    int m_index;                    // 8: below 0 for an attack at a point
    vector3 m_localPosition;        // 12: relative to the player
    vector3 m_position;             // 24
    float m_time;                   // 36: that is left
};

struct CAttackAllocator {
    CAttackAllocator() {}
};
// The vectors of the library, with the functions that are used here
class CAttackInfos {
public:
    CAttackInfos(const CAttackAllocator& allocator = CAttackAllocator());
    ~CAttackInfos();
    void clear();
    void push_back(const CPlayerAttackDamageInfo& info);
    CPlayerAttackDamageInfo* erase(CPlayerAttackDamageInfo* info);
    CPlayerAttackDamageInfo* begin() const { return m_first; }
    CPlayerAttackDamageInfo* end() const { return m_last; }
    int empty() const { return m_last <= m_first; }

    int m_allocator;
    CPlayerAttackDamageInfo* m_first;
    CPlayerAttackDamageInfo* m_last;
    CPlayerAttackDamageInfo* m_end;
};
class CVictimList {
public:
    CVictimList(const CAttackAllocator& allocator = CAttackAllocator());
    ~CVictimList();
    void clear();
    void reserve(unsigned int count);
    void push_back(CActor* const& victim);
    CActor** begin() const { return m_first; }
    CActor** end() const { return m_last; }

    int m_allocator;
    CActor** m_first;
    CActor** m_last;
    CActor** m_end;
};

#endif
