// Vexx (GJXP51) - CActorHealth: health of an actor
// INFERRED: the file name, from the class.
// Range: 0x800FE340 - 0x800FE3F4 (180 bytes, 3 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const CProperty m_MemberProperties__12CActorHealth[]; // Health, MaxHealth, MinDamage, a_tdk, HsTime
}

extern "C" {
extern const char lbl_8026B338[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026B364[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8026B380 = 0.0f;
extern const CProperty m_MemberProperties__12CActorHealth[] = {
    {"Health", 13, 4, 0},
    {"MaxHealth", 13, 8, 0},
    {"MinDamage", 13, 12, 0},
    {"a_tdk", 4, 16, 0},
    {"HsTime", 13, 20, 0},
    {0, 0, 0, 0},
};
}

CActorHealth::CActorHealth()
    : m_health(0.0f), m_maximumHealth(0.0f), m_minimumDamage(0.0f), m_damageKinds(0),
      m_hitStunTime(0.0f), m_hitStunLeft(0.0f) {}

int CActorHealth::ParseProperty(CTextFileParser& parser) { return ReadProperties(this, parser, m_MemberProperties__12CActorHealth); }

bool CActorHealth::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__12CActorHealth) != 0; }
