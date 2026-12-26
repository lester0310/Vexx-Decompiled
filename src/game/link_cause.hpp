#ifndef GAME_LINK_CAUSE_HPP
#define GAME_LINK_CAUSE_HPP
// CLinkCause: what has to happen before a link starts its events. Class and method names are from the PS2 release. Field names are inferred.
// The file that includes this needs CGameClassAllocator and x_std::string first. The files have their own forms of them.
#pragma interface

class CActor;
class CParticle;
class CTextFileParser;

class CLinkCause : public CGameClassAllocator {
public:
    enum ConditionalFormulaType { kAll, kAny, kNone };

    x_std::string mode;                         // 4
    float rechargeTime;                         // 8
    short type;                                 // 12
    unsigned char hosts;                        // 14
    unsigned char formula;                      // 15

    CLinkCause();
    void SetType(int value);
    virtual ~CLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const = 0;
    virtual int ConditionIsTrue(const CParticle* particle, const void* data) const;
    int IsTriggeredOnThisHost() const;  // IsTriggeredOnThisHost__10CLinkCauseCFv
    int ModeMatches(const CActor& actor) const;  // ModeMatches__10CLinkCauseCFRC6CActor
    int ModeLength() const;
    int IsForActor(const CActor* actor) const;
    bool Recharges() const;
};

// Retail has no separate copy of these functions
#pragma interface "link_cause_inlines"
inline void CLinkCause::SetType(int value) { type = value; }
inline bool CLinkCause::Recharges() const { return rechargeTime != 0.0f; }
#pragma interface

#endif
