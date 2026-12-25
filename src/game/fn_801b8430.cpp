// Vexx (GJXP51) - Bosses: constructor of the monster Yabu
// Address: 0x801B8430 - 0x801B8A18 (size 0x5E8)
#include "game/creature_bosses.hpp"

// x_std::make_pair
Bosses::CMonsterYabu::Range MakeRange(const float& first, const float& second) __asm__("fn_80254DE8");

namespace Bosses {

CMonsterYabu::CMonsterYabu(const char* name, const char* className, const char* geometryFileName)
    : CBaseYabu(name, className, geometryFileName),
      m_headTurn(
        vector3(-20.0f * 0.0174532924f, -60.0f * 0.0174532924f, 0.0f),
        vector3(20.0f * 0.0174532924f, 60.0f * 0.0174532924f, 0.0f)),
      unknown1600(7.0f, 2.0f),
      unknown1632(10.0f, 5.0f),
      unknown1680(0.0f),
      unknown1684(-1),
      unknown1688(-1.0f),
      unknown1692(-1),
      m_hitCount(0),
      m_repeats(-1),
      unknown1704(0),
      unknown1868(0.0f, 0.0f, 0.0f),
      m_attacksNext(0),
      m_wasInterrupted(0),
      m_isAlmostDead(0),
      m_isCharging(0) {
    unknown1192 = -1.0f;
    unknown944 = 1;
    m_animationSpeeds[0] = 2.25f;
    m_animationSpeeds[1] = 2.0f;
    m_animationSpeeds[2] = 1.5f;
    m_animationSpeeds[3] = 1.25f;
    m_animationSpeeds[4] = 1.0f;
    m_turningSpeeds[0] = 220.0f * 0.0174532924f;
    m_turningSpeeds[1] = 200.0f * 0.0174532924f;
    m_turningSpeeds[2] = 180.0f * 0.0174532924f;
    m_turningSpeeds[3] = 160.0f * 0.0174532924f;
    m_turningSpeeds[4] = 140.0f * 0.0174532924f;
    unknown1748[0] = 1.5f;
    unknown1748[1] = 1.75f;
    unknown1748[2] = 2.25f;
    unknown1748[3] = 2.5f;
    unknown1748[4] = 4.0f;
    m_waitTimes[0] = 0.75f;
    m_waitTimes[1] = 1.0f;
    m_waitTimes[2] = 1.5f;
    m_waitTimes[3] = 1.75f;
    m_waitTimes[4] = 6.0f;
    unknown1788[0] = MakeRange(3.0f, 1.0f);
    unknown1788[1] = MakeRange(4.0f, 1.0f);
    unknown1788[2] = MakeRange(6.0f, 2.0f);
    unknown1788[3] = MakeRange(7.0f, 2.0f);
    unknown1788[4] = MakeRange(10.0f, 2.0f);
    unknown1828[0] = MakeRange(7.0f, 3.0f);
    unknown1828[1] = MakeRange(10.0f, 3.0f);
    unknown1828[2] = MakeRange(12.0f, 3.0f);
    unknown1828[3] = MakeRange(16.0f, 3.0f);
    unknown1828[4] = MakeRange(18.0f, 5.0f);
}

}
