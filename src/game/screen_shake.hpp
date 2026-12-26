#ifndef GAME_SCREEN_SHAKE_HPP
#define GAME_SCREEN_SHAKE_HPP
// CScreenShake: shakes the cameras for a time. Class and function names are from the PS2 build. Member names are descriptive; a member unknownN
// (N is its byte offset) has no evidence for a name yet. ScreenShake.cpp writes the method table.
#pragma interface
#include "game/actor.hpp"

class CScreenShake : public CActor {
public:
    enum ShakeKind { kRandomSteps, kWave };             // INFERRED: the names
    enum Direction { kSideways = 1, kUpAndDown = 2 };   // INFERRED: the names

    CScreenShake(float time, unsigned int kind, unsigned int directions, float magnitude, float edgeMagnitude, float radius, float frequency, float inTime,
                 float outTime);
    virtual void Update(float time);  // 2
    virtual ~CScreenShake();          // 91
    void Initialize(float time, unsigned int kind, unsigned int directions, float magnitude, float edgeMagnitude, float radius, float frequency, float inTime,
                    float outTime);

    int m_kind;                 // 616: ShakeKind
    int m_directions;           // 620: Direction
    float m_frequency;          // 624
    float m_shiftX, m_shiftY;   // 628: for the cameras
    float m_stepX, m_stepY;     // 636: where the random steps are
    float m_limitX, m_limitY;   // 644: where they turn back
    float m_speedX, m_speedY;   // 652
    float m_duration;           // 660: less than 0 for no end
    float unknown664, unknown668;
    float m_elapsedTime;        // 672
    int unknown676;
    float m_magnitude;          // 680
    float m_edgeMagnitude;      // 684: at the distance m_reach
    float m_reach;              // 688: farther cameras do not shake; 0 for all cameras
};

#endif
