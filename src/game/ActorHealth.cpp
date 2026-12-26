// Vexx (GJXP51) - CActorHealth: health of an actor
// INFERRED: the file name, from the class.
// Range: 0x800FE340 - 0x800FE3F4 (180 bytes, 3 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const CProperty m_MemberProperties__12CActorHealth[]; // Health, MaxHealth, MinDamage, a_tdk, HsTime
extern const float lbl_8026B414;       // 0.0
}

CActorHealth::CActorHealth()
    : m_health(lbl_8026B414), m_maximumHealth(lbl_8026B414), m_minimumDamage(lbl_8026B414), m_damageKinds(0),
      m_hitStunTime(lbl_8026B414), m_hitStunLeft(lbl_8026B414) {}

int CActorHealth::ParseProperty(CTextFileParser& parser) { return ReadProperties(this, parser, m_MemberProperties__12CActorHealth); }

bool CActorHealth::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__12CActorHealth) != 0; }
