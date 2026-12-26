// Vexx (GJXP51) - CActorMotion: speeds and limits for the movement of an actor
// INFERRED: the file name, from the class.
// Range: 0x800FEAEC - 0x800FEBC0 (212 bytes, 3 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const CProperty m_MemberProperties__12CActorMotion[]; // smType, FSpeed, BSpeed, LSpeed, VSpeed, TSpeed, PSpeed, RSpeed, ...
}

extern "C" {
extern const char lbl_8026B4BC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026B4E8[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8026B504 = 0.0f;
extern const float lbl_8026B654;
extern const float lbl_8026B654;
extern const float lbl_8026B654;
extern const CProperty m_MemberProperties__12CActorMotion[] = {
    {"smType", 4, 4, 0},
    {"FSpeed", 13, 8, 0},
    {"BSpeed", 13, 12, 0},
    {"LSpeed", 13, 16, 0},
    {"VSpeed", 13, 20, 0},
    {"TSpeed", 13, 28, &lbl_8026B654},
    {"PSpeed", 13, 24, &lbl_8026B654},
    {"RSpeed", 13, 32, &lbl_8026B654},
    {"smStep", 13, 36, 0},
    {"smFall", 13, 44, 0},
    {"smJH", 13, 48, 0},
    {"smJD", 13, 52, 0},
    {"smWall", 13, 40, 0},
    {0, 0, 0, 0},
};
}

CActorMotion::CActorMotion()
    : m_kind(0), m_forwardSpeed(0.0f), m_backwardSpeed(0.0f), m_leftSpeed(0.0f), m_verticalSpeed(0.0f),
      m_turnSpeeds(0.0f, 0.0f, 0.0f), m_stepHeight(0.0f), m_wallHeight(0.0f),
      m_fallHeight(0.0f), m_jumpHeight(0.0f), m_jumpDistance(0.0f) {}

int CActorMotion::ParseProperty(CTextFileParser& parser) { return ReadProperties(this, parser, m_MemberProperties__12CActorMotion); }

bool CActorMotion::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__12CActorMotion) != 0; }

// No code of the game reads these
extern "C" {
extern const float lbl_8026B654 = 0.017453292f;
}
