#ifndef GAME_LINK_EVENT_HELPERS_HPP
#define GAME_LINK_EVENT_HELPERS_HPP
// The classes that the predefined link events use: values from a calculator, behaviours of an actor, texts of a widget.
// They have a header of their own because other files write their tables and small functions (Calculator, Behaviour, ...).
#pragma interface
#include "game/x_std_string.hpp"
#include "game/actor.hpp"
#include "game/morph_expression_data.hpp"
#include "game/property_parser.hpp"
#include "game/channel_change_behaviour.hpp"
#include "game/move_behaviour.hpp"
#include "game/turn_behaviour.hpp"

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
