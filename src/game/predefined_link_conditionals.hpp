#ifndef GAME_PREDEFINED_LINK_CONDITIONALS_HPP
#define GAME_PREDEFINED_LINK_CONDITIONALS_HPP
// The link conditionals that every level can use: the tests that decide whether a link does its work. Class and method names are from the PS2 build.
// The members are described by the property tables of the classes (the property names are quoted); their own names are ours.
// PredefinedLinkConditionals.cpp writes the class tables (PredefinedLinkConditionals_table). The destructors are in spatial_partition_trees.cpp.
#pragma interface
#include "game/x_std_string.hpp"
#include "game/actor.hpp"
#include "game/history_item.hpp"
#include "game/property_parser.hpp"
#include "game/link_conditional.hpp"
#pragma interface

// The mode of the actor (its animation)
class CActorModeLinkConditional : public CLinkConditional {
public:
    static CLinkConditional* Make() { return new CActorModeLinkConditional; }
    CActorModeLinkConditional();
    virtual ~CActorModeLinkConditional();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int IsTrue(CActor& target, CActor* first, CActor* second) const;
    static const CProperty MemberProperties[];

    int m_test;              // 28: property "C"; 0 for this mode, 1 for another one
    x_std::string m_mode;    // 32: property "M"
};

// What the actor touches
class CActorGroundLinkConditional : public CLinkConditional {
public:
    static CLinkConditional* Make() { return new CActorGroundLinkConditional; }
    CActorGroundLinkConditional();
    virtual ~CActorGroundLinkConditional();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int IsTrue(CActor& target, CActor* first, CActor* second) const;
    static const CProperty MemberProperties[];

    unsigned int m_any;      // 28: property "An"; one of these
    unsigned int m_all;      // 32: property "Al"; all of these
    unsigned int m_never;    // 36: property "Ne"; none of these
};

// The value of a machine channel of the actor
class CActorChannelLinkConditional : public CLinkConditional {
public:
    static CLinkConditional* Make() { return new CActorChannelLinkConditional; }
    CActorChannelLinkConditional();
    virtual ~CActorChannelLinkConditional();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int IsTrue(CActor& target, CActor* first, CActor* second) const;
    static const CProperty MemberProperties[];

    int m_test;              // 28: property "C"
    float m_low;             // 32: property "V1"
    float m_high;            // 36: property "V2"
    int m_channel;           // 40: property "Ch"
};

// A counter of the actor
class CActorCounterLinkConditional : public CLinkConditional {
public:
    static CLinkConditional* Make() { return new CActorCounterLinkConditional; }
    CActorCounterLinkConditional();
    virtual ~CActorCounterLinkConditional();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int IsTrue(CActor& target, CActor* first, CActor* second) const;
    static const CProperty MemberProperties[];

    int m_test;              // 28: property "C"
    int m_low;               // 32: property "V1"
    int m_high;              // 36: property "V2"
    int m_counter;           // 40: property "N", from 1
};

// The value that the game keeps for this actor
class CInstanceValueLinkConditional : public CLinkConditional {
public:
    static CLinkConditional* Make() { return new CInstanceValueLinkConditional; }
    CInstanceValueLinkConditional();
    virtual ~CInstanceValueLinkConditional();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int IsTrue(CActor& target, CActor* first, CActor* second) const;
    static const CProperty MemberProperties[];

    int m_test;              // 28: property "C"
    int m_low;               // 32: property "V1"
    int m_high;              // 36: property "V2"
};

// A value that the saved game keeps
class CHistoryLinkConditional : public CLinkConditional {
public:
    static CLinkConditional* Make() { return new CHistoryLinkConditional; }
    CHistoryLinkConditional();
    virtual ~CHistoryLinkConditional();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int IsTrue(CActor& target, CActor* first, CActor* second) const;
    static const CProperty MemberProperties[];

    int m_test;              // 28: property "C"
    int m_low;               // 32: property "V1"
    int m_high;              // 36: property "V2"
    unsigned char m_flags;   // 40: property "F"; 1 and 2 say that `m_low` and `m_high` are numbers of counters
    CHistoryItem m_item;     // 44: properties "H" and "N"; 0 for the item of the actor
};

// A counter of the actor. The same test as CActorCounterLinkConditional
class CCalculatorLinkConditional : public CLinkConditional {
public:
    static CLinkConditional* Make() { return new CCalculatorLinkConditional; }
    CCalculatorLinkConditional();
    virtual ~CCalculatorLinkConditional();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int IsTrue(CActor& target, CActor* first, CActor* second) const;
    static const CProperty MemberProperties[];

    int m_test;              // 28: property "C"
    int m_low;               // 32: property "V1"
    int m_high;              // 36: property "V2"
    int m_counter;           // 40: property "N", from 1
};

// A value of the whole game
class CSpecialValueLinkConditional : public CLinkConditional {
public:
    static CLinkConditional* Make() { return new CSpecialValueLinkConditional; }
    CSpecialValueLinkConditional();
    virtual ~CSpecialValueLinkConditional();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int IsTrue(CActor& target, CActor* first, CActor* second) const;
    static const CProperty MemberProperties[];

    int m_test;              // 28: property "C"
    float m_low;             // 32: property "V1"
    float m_high;            // 36: property "V2"
    int m_value;             // 40: property "V"; 0 for the number of controllers
};

// The controllers that are connected or in use
class CControllerLinkConditional : public CLinkConditional {
public:
    static CLinkConditional* Make() { return new CControllerLinkConditional; }
    CControllerLinkConditional();
    virtual ~CControllerLinkConditional();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int IsTrue(CActor& target, CActor* first, CActor* second) const;
    static const CProperty MemberProperties[];

    unsigned char m_test;         // 28: property "C"
    unsigned char m_controllers;  // 29: property "B", a bit for each controller
};

// The time of day of the level
class CTimeOfDayLinkConditional : public CLinkConditional {
public:
    static CLinkConditional* Make() { return new CTimeOfDayLinkConditional; }
    CTimeOfDayLinkConditional();
    virtual ~CTimeOfDayLinkConditional();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int IsTrue(CActor& target, CActor* first, CActor* second) const;
    static const CProperty MemberProperties[];

    int m_test;              // 28: property "C"
    int m_first;             // 32: property "T1", in minutes
    int m_second;            // 36: property "T2"
};

// The language and the video signal of the console
class CLanguageLinkConditional : public CLinkConditional {
public:
    static CLinkConditional* Make() { return new CLanguageLinkConditional; }
    CLanguageLinkConditional();
    virtual ~CLanguageLinkConditional();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int IsTrue(CActor& target, CActor* first, CActor* second) const;
    static const CProperty MemberProperties[];

    int m_test;                    // 28: property "C"; 0 for these languages, 1 for the others
    unsigned int m_languages;      // 32: property "L", a bit for each language
    unsigned char m_videoSignals;  // 36: property "V", a bit for each signal
};

// The state of a level
class CLevelLinkConditional : public CLinkConditional {
public:
    static CLinkConditional* Make() { return new CLevelLinkConditional; }
    CLevelLinkConditional();
    virtual ~CLevelLinkConditional();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int IsTrue(CActor& target, CActor* first, CActor* second) const;
    static const CProperty MemberProperties[];

    unsigned int m_tests;    // 28: property "C"
    x_std::string m_name;    // 32: property "LN"; empty for the level of the actor
};

#endif
