#ifndef GAME_ACTOR_MOTION_HPP
#define GAME_ACTOR_MOTION_HPP
// CActorMotion and CGroundStepper, two of the optional parts of an actor. Include it after vector3 and CGameClassAllocator, which come from
// actor_components.hpp or actor_parts.hpp.
class CTextFileParser;

// Speeds and limits for the movement of an actor. The member names are from its property table.
class CActorMotion : public CGameClassAllocator {
public:
    CActorMotion();
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);

    int m_kind;                // 4: a set of flags; 1: moved by its physics, 0x20: swims, 0x80: flies
    float m_forwardSpeed;      // 8
    float m_backwardSpeed;     // 12
    float m_leftSpeed;         // 16
    float m_verticalSpeed;     // 20
    vector3 m_turnSpeeds;      // 24
    float m_stepHeight;        // 36
    float m_wallHeight;        // 40
    float m_fallHeight;        // 44
    float m_jumpHeight;        // 48
    float m_jumpDistance;      // 52
};

// Lets an actor step over small heights. INFERRED: the names of the members.
class CGroundStepper : public CGameClassAllocator {
public:
    CGroundStepper();
    void SetMaxStepSlope(float angle);

    int m_isUsed;         // 4: CActor::UseStep
    float m_up;           // 8
    float m_down;         // 12
    float m_height;       // 16
    float m_slope;        // 20
    float m_slopeCosine;  // 24
};

#endif
