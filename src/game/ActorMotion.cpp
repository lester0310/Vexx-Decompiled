// Vexx (GJXP51) - CActorMotion: speeds and limits for the movement of an actor
// INFERRED: the file name, from the class.
// Range: 0x800FEAEC - 0x800FEBC0 (212 bytes, 3 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const CProperty m_MemberProperties__12CActorMotion[]; // smType, FSpeed, BSpeed, LSpeed, VSpeed, TSpeed, PSpeed, RSpeed, ...
extern const float lbl_8026B650;       // 0.0
}

CActorMotion::CActorMotion()
    : m_kind(0), m_forwardSpeed(lbl_8026B650), m_backwardSpeed(lbl_8026B650), m_leftSpeed(lbl_8026B650), m_verticalSpeed(lbl_8026B650),
      m_turnSpeeds(lbl_8026B650, lbl_8026B650, lbl_8026B650), m_stepHeight(lbl_8026B650), m_wallHeight(lbl_8026B650),
      m_fallHeight(lbl_8026B650), m_jumpHeight(lbl_8026B650), m_jumpDistance(lbl_8026B650) {}

int CActorMotion::ParseProperty(CTextFileParser& parser) { return ReadProperties(this, parser, m_MemberProperties__12CActorMotion); }

bool CActorMotion::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__12CActorMotion) != 0; }
