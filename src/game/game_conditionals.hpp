#ifndef GAME_GAME_CONDITIONALS_HPP
#define GAME_GAME_CONDITIONALS_HPP
// The link conditional that only Vexx has; predefined_link_conditionals.hpp has the ones of the engine. Class and method names are from the PS2 build. The
// members are described by the property table (the property names are quoted); their own names are ours. GameConditionals.cpp writes the class table
// (GameConditionals_table). The destructor is in engine_bucket_allocator_bridge.cpp.
#pragma interface
#include "game/x_std_string.hpp"
#include "game/creature_class.hpp"
#include "game/property_parser.hpp"
#include "game/link_conditional.hpp"
#pragma interface

// A value of a creature
class CVexxSpecialCaseLinkConditional : public CLinkConditional {
public:
    enum ValueType { kCopyNumber, kZone, kStunCount };
    enum Test { kNotZero, kZero, kEqual, kNotEqual, kLess, kLessOrEqual, kGreater, kGreaterOrEqual, kInRange, kOutOfRange };

    CVexxSpecialCaseLinkConditional();
    virtual ~CVexxSpecialCaseLinkConditional();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int IsTrue(CActor& target, CActor* first, CActor* second) const;
    static const CProperty MemberProperties[];

    int m_value;   // 28: property "V", a ValueType
    int m_test;    // 32: property "C", a Test
    float m_low;   // 36: property "V1"
    float m_high;  // 40: property "V2"
};

#endif
