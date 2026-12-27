#ifndef GAME_ACTOR_PROPERTY_PARTS_HPP
#define GAME_ACTOR_PROPERTY_PARTS_HPP
// Optional parts of an actor, as Actor.cpp uses them. Each class has a file of its own with its functions. Include it after actor.hpp and
// x_std_string.hpp. Class and function names are from the PS2 build. INFERRED: the member names.

class CActorShadow : public CGameClassAllocator {
public:
    CActorShadow();
    ~CActorShadow();
    int ParseProperty(CTextFileParser& parser);
    bool IsEmpty() const;
    static bool IsProperty(const CTextFileParser& parser);

    float m_length;    // 4
    float m_width;     // 8
    float m_strength;  // 12
    float m_height;    // 16
};
// Turns an actor from its movement
class CAutoSpin : public CGameClassAllocator {
public:
    struct CMode {
        int IsOn() const { return m_kind ? 1 : 0; }

        int m_kind;
        float m_speed, m_rate, m_maximum;
    };
    CAutoSpin();
    ~CAutoSpin();
    void Update(CActor& actor, float time, const vector3& movement);
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);

    CMode m_pitch;  // 4
    CMode m_yaw;    // 20
    CMode m_roll;   // 36
};
// Keys that the player has to press one after the other
class CActorKeySequence : public CGameClassAllocator {
public:
    CActorKeySequence();
    ~CActorKeySequence() {}
    int ParseProperty(CTextFileParser& parser);
    int IsEmpty() const;
    static bool IsProperty(const CTextFileParser& parser);

    int m_kind;              // 4
    int m_flags;             // 8
    x_std::string m_trigger;   // 12
    x_std::string m_sequence;  // 16
    int m_triggerKeys;       // 20
    int m_sequenceKeys;      // 24
    int m_wasMatched;        // 28
};
class CInterest : public CGameClassAllocator {
public:
    CInterest();
    int ParseProperty(CTextFileParser& parser);
    bool IsEmpty() const;
    static bool IsProperty(const CTextFileParser& parser);

    float m_interest;  // 4
};

#endif
