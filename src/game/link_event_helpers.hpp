#ifndef GAME_LINK_EVENT_HELPERS_HPP
#define GAME_LINK_EVENT_HELPERS_HPP
// The classes that the predefined link events use: values from a calculator, behaviours of an actor, texts of a widget.
// They have a header of their own because other files write their tables and small functions (Calculator, Behaviour, ...).
#pragma interface
#include "game/x_std_string.hpp"
#include "game/actor.hpp"
#include "game/morph_expression_data.hpp"
#include "game/property_parser.hpp"

class CMemoryUnitData;

typedef void (CActor::*ActorCall)();
typedef void (CActor::*ActorCallWithValue)(float);

// The numbers that events, machines and actors share in a level
class CCalculator {
public:
    // A text such as "x*2" in a form that is quick to compute
    class CCompiledCalculation {
    public:
        int AddOpcodesAndConstants(const char* text) __asm__("AddOpcodesAndConstants");

        x_std::string m_code;  // 0: INFERRED: the name
        int unknown4;
    };
    void Calculate(const CCompiledCalculation& calculation, float input);
    float Channel(int channel) const { return m_channels[channel]; }

    float m_channels[6];
};

// A value of an event: a fixed one (channel 0) or one that follows a channel of the calculator of the level. INFERRED: the name.
struct CEventValue {
    float Get(const CActor* actor) const {
        float value = 1.0f;
        switch (m_channel) {
        case 0:
            value = m_value;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            if (actor->m_level != 0) {
                value = actor->m_level->m_calculator->Channel(m_channel);
            }
            break;
        }
        return value;
    }

    float m_value;  // 0
    int m_channel;  // 4
};

// The behaviours that events start. behaviour.hpp and the files of the behaviours have the same classes, on their own form of an actor.
class CBehaviour : public CGameClassAllocator {
public:
    CBehaviour(CActor* actor, int id);
    virtual ~CBehaviour();
    virtual void Start();
    virtual void Stop();
    virtual void End();
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);

    int m_id;         // 4
    CActor* m_actor;  // 8
    int m_isActive;   // 12
    int m_hasEnded;   // 16
    float m_time;     // 20
    // 24: the method table
};
class CChannelChangeBehaviour : public CBehaviour {
public:
    // What to change, and how
    class CChangeInfo {
    public:
        CChangeInfo();
        virtual int ParseProperty(CTextFileParser& parser);

        int m_kind;                                        // 0: 0 set, 1 add, 2 scale
        CMachinePartFormula::OutputChannelType m_channel;  // 4
        int m_isPerSecond;                                 // 8
        float m_value;                                     // 12
        float m_minimum;                                   // 16
        float m_maximum;                                   // 20
        float m_duration;                                  // 24
        int m_curve;                                       // 28
        float m_bounce;                                    // 32
        float m_applied;                                   // 36
        // 40: the method table
    };
    CChannelChangeBehaviour(const CChangeInfo& info);
    virtual ~CChannelChangeBehaviour();

    CChangeInfo m_info;  // 28
    float m_start;       // 72
};
class CMoveBehaviour : public CBehaviour {
public:
    // Who moves, to what, and how
    class CMoveInfo {
    public:
        CMoveInfo();
        vector3 Destination(const CActor& who, const CActor* target, int hotPoint) const;
        void GetActors(CActor*& who, CActor*& target, CActor* itself, CActor* sender, CActor* receiver) const;
        virtual int ParseProperty(CTextFileParser& parser);

        int m_who;         // 0
        int m_target;      // 4
        int m_kind;        // 8
        float m_time;      // 12
        float m_speed;     // 16
        vector3 m_offset;  // 20
        int m_space;       // 32
        int m_flags;       // 36
        // 40: the method table
    };
    CMoveBehaviour(const CMoveInfo& info, CActor* who, CActor* target, int hotPoint);
    virtual ~CMoveBehaviour();

    CMoveInfo m_info;      // 28
    char unknown72[72];
};
class CTurnBehaviour : public CBehaviour {
public:
    // Who turns, to what, and how
    class CTurnInfo {
    public:
        CTurnInfo();
        void GetActors(CActor*& who, CActor*& target, CActor* itself, CActor* sender, CActor* receiver) const;
        void Turn(CActor& actor, const CActor* target) const;
        virtual int ParseProperty(CTextFileParser& parser);

        int m_who;         // 0
        int m_target;      // 4
        int m_kind;        // 8
        float m_time;      // 12
        float m_speed;     // 16
        vector3 m_offset;  // 20
        int m_space;       // 32
        int m_flags;       // 36
        // 40: the method table
    };
    CTurnBehaviour(const CTurnInfo& info, CActor* who, CActor* target);
    virtual ~CTurnBehaviour();

    CTurnInfo m_info;      // 28
    char unknown72[60];
};

// A part of a text of a widget that gets another value
class CTextSubstitution {
public:
    CTextSubstitution();
    CTextSubstitution(const CTextSubstitution& other) : m_kind(other.m_kind), m_from(other.m_from), m_to(other.m_to), m_value(other.m_value) {}
    int ParseProperty(CTextFileParser& parser);

    int m_kind;            // 0
    x_std::string m_from;  // 4
    x_std::string m_to;    // 8
    int m_value;           // 12
};
#endif
