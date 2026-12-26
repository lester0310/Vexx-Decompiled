#ifndef GAME_GAME_CAUSES_HPP
#define GAME_GAME_CAUSES_HPP

// The link causes of this game. CGameCause::CreateCause makes them. Class and function names are from the PS2 build. Member names are descriptive.
#include "game/link_types.hpp"
#pragma interface

// Vexx hits the actor
class CHitByVexxCause : public CLinkCause {
public:
    CHitByVexxCause();
    virtual ~CHitByVexxCause();  // with the other shared copies of the library
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;

    static const CProperty MemberProperties[];

    int m_attacks;  // 20: a bit for each attack, 0 for all
    int m_only;     // 24: 1 when no other cause of the actor fits, 2 when this one keeps the others away
    int m_kinds;    // 28: pairs of bits for the three properties of a hit; 0 for all
};

// A creature hits the actor
class CHitByCreatureCause : public CLinkCause {
public:
    CHitByCreatureCause();
    virtual ~CHitByCreatureCause();  // with the other shared copies of the library
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;

    static const CProperty MemberProperties[];

    int m_attacks;  // 20: a bit for each attack, 0 for all
    int m_only;     // 24: 1 when no other cause of the actor fits
    int m_kinds;    // 28: 1 or 2; 0 for all
};

// A countdown on the screen ends
class CVexxCountdownLinkCause : public CLinkCause {
public:
    CVexxCountdownLinkCause();
    virtual ~CVexxCountdownLinkCause();  // with the other shared copies of the library
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;

    static const CProperty MemberProperties[];

    x_std::string m_name;  // 20: of the countdown; empty for all
};

// A message on the screen changes its state
class CVexxMessageStateChangedCause : public CLinkCause {
public:
    CVexxMessageStateChangedCause();
    virtual ~CVexxMessageStateChangedCause();  // with the other shared copies of the library
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;

    static const CProperty MemberProperties[];

    int m_state;  // 20
};

// Vexx kills a creature
class CVexxKilledCreature : public CLinkCause {
public:
    CVexxKilledCreature();
    virtual ~CVexxKilledCreature();  // with the other shared copies of the library
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
};

#endif
