#ifndef GAME_LINK_EVENT_HPP
#define GAME_LINK_EVENT_HPP
// CLinkEvent: what a link does when its cause happens. Class and method names are from the PS2 release. Field names are inferred.
// The file that includes this needs CGameClassAllocator, x_std::string and x_frand__Fff first. The files have their own forms of them.
#pragma interface

class CActor;
class CLevel;
class CParticle;
class CTextFileParser;
template <class T> class CQuickVector;

class CLinkEvent : public CGameClassAllocator {
public:
    float delay;                                // 4
    float delayRange;                           // 8
    unsigned int targetNumber;                  // 12
    x_std::string mode;                         // 16
    x_std::string field14;                      // 20
    float chance;                               // 24: percent; below 0 for each repetition by itself
    x_std::string targetName;                   // 28
    mutable short hotPoint;                     // 32: -1 for none
    unsigned char type;                         // 34
    signed char repeat;                         // 35
    signed char state;                          // 36
    unsigned char target;                       // 37
    unsigned char hosts;                        // 38
    unsigned char source;                       // 39

    CLinkEvent();
    virtual ~CLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);
    void SetType(int value);
    int IsForState(int current) const;
    bool Happens() const;
    static CActor* FindSource(int type, CLevel& level, CActor* first, CActor* second, CActor* target);  // FindSource__10CLinkEventFQ210CLinkEvent17SpecialSourceTypeR6CLevelP6CActorP6CActorP6CActor
    static CActor* FindTarget(int type, unsigned int number, CLevel& level, CActor* first, CActor* second);  // FindTarget__10CLinkEventFQ210CLinkEvent17SpecialTargetTypeUiR6CLevelP6CActorP6CActor
    static int ParseEvents(CQuickVector<CLinkEvent*>& events, CTextFileParser& parser);  // ParseEvents__10CLinkEventFR27CQuickVector_P10CLinkEvent_R15CTextFileParser
    int IsUsedOnThisHost() const;
};

// Small functions that are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "link_event_inlines"
inline void CLinkEvent::SetType(int value) { type = value; }
inline int CLinkEvent::IsForState(int current) const { return state > 0 ? current == state : current <= -state; }
inline bool CLinkEvent::Happens() const { return chance >= 0.0f || -chance >= x_frand__Fff(0.0f, 100.0f); }
#pragma interface

#endif
