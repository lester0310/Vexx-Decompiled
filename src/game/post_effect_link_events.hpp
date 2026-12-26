#ifndef GAME_POST_EFFECT_LINK_EVENTS_HPP
#define GAME_POST_EFFECT_LINK_EVENTS_HPP
// The link events that start and stop an effect on the whole screen. Class and method names are from the PS2 build. The members are described by the property
// tables of the classes (the property names are quoted); their own names are ours. PostEffectLinkEvents.cpp writes the class tables
// (PostEffectLinkEvents_table). The destructors are in link_event_destructors.cpp.
#pragma interface
#include "game/x_std_string.hpp"
#include "game/actor.hpp"
#include "game/property_parser.hpp"
#include "game/link_event.hpp"
#pragma interface

struct CEffectColor {
    unsigned char m_red, m_green, m_blue, m_alpha;
};

class CFullScreenPostEffectLinkEvent : public CLinkEvent {
public:
    enum Actions { kStart = 1, kStop = 2, kPause = 4, kUnpause = 8 };
    enum Flags { kKeepsOthers = 1 };

    CFullScreenPostEffectLinkEvent();
    virtual ~CFullScreenPostEffectLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Apply(CLevel& level) const;              // 5
    virtual void Start(CLevel& level) const = 0;          // 6
    virtual void Stop(CLevel& level) const;               // 7
    virtual void Pause(CLevel& level) const;              // 8
    virtual void Unpause(CLevel& level) const;            // 9
    virtual const char* EffectClassName() const = 0;      // 10
    static const CProperty MemberProperties[];

    unsigned int m_actions;  // 44: property "A"
    unsigned char m_flags;   // 48: property "gF"
};

// The picture is blurred away from the middle
class CRadialBlurPostEffectLinkEvent : public CFullScreenPostEffectLinkEvent {
public:
    static CLinkEvent* Make() { return new CRadialBlurPostEffectLinkEvent; }
    CRadialBlurPostEffectLinkEvent();
    virtual ~CRadialBlurPostEffectLinkEvent();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Apply(CLevel& level) const;
    virtual void Start(CLevel& level) const;
    virtual const char* EffectClassName() const;
    static const CProperty MemberProperties[];

    CEffectColor m_color;  // 52: property "C"
};

// The picture is blurred, with colored edges
class CPrismEdgedBlurPostEffectLinkEvent : public CFullScreenPostEffectLinkEvent {
public:
    static CLinkEvent* Make() { return new CPrismEdgedBlurPostEffectLinkEvent; }
    CPrismEdgedBlurPostEffectLinkEvent();
    virtual ~CPrismEdgedBlurPostEffectLinkEvent();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Apply(CLevel& level) const;
    virtual void Start(CLevel& level) const;
    virtual const char* EffectClassName() const;
    static const CProperty MemberProperties[];

    CEffectColor m_color;  // 52: property "C"
};

// The picture keeps a part of the last one
class CMotionBlurPostEffectLinkEvent : public CFullScreenPostEffectLinkEvent {
public:
    static CLinkEvent* Make() { return new CMotionBlurPostEffectLinkEvent; }
    CMotionBlurPostEffectLinkEvent();
    virtual ~CMotionBlurPostEffectLinkEvent();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Apply(CLevel& level) const;
    virtual void Start(CLevel& level) const;
    virtual const char* EffectClassName() const;
    static const CProperty MemberProperties[];

    float m_amount;        // 52: property "al"
};

// Does nothing: the game has no such effect
class CGaussianFilterPostEffectLinkEvent : public CFullScreenPostEffectLinkEvent {
public:
    static CLinkEvent* Make() { return new CGaussianFilterPostEffectLinkEvent; }
    CGaussianFilterPostEffectLinkEvent();
    virtual ~CGaussianFilterPostEffectLinkEvent();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Apply(CLevel& level) const;
    virtual void Start(CLevel& level) const;
    virtual const char* EffectClassName() const;
    static const CProperty MemberProperties[];

    float m_amount;        // 52: property "al"
    int m_width;           // 56: property "wd"
    int m_height;          // 60: property "ht"
};

// The picture moves like water
class CWaterWarpPostEffectLinkEvent : public CFullScreenPostEffectLinkEvent {
public:
    static CLinkEvent* Make() { return new CWaterWarpPostEffectLinkEvent; }
    CWaterWarpPostEffectLinkEvent();
    virtual ~CWaterWarpPostEffectLinkEvent();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Apply(CLevel& level) const;
    virtual void Start(CLevel& level) const;
    virtual const char* EffectClassName() const;
    static const CProperty MemberProperties[];

    CEffectColor m_color;  // 52: property "C"
    float unknown56;       // property "rs"
    float unknown60;       // property "ws"
};

// The picture is drawn into a hole, or out of it
class CSuckHolePostEffectLinkEvent : public CFullScreenPostEffectLinkEvent {
public:
    static CLinkEvent* Make() { return new CSuckHolePostEffectLinkEvent; }
    CSuckHolePostEffectLinkEvent();
    virtual ~CSuckHolePostEffectLinkEvent();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Apply(CLevel& level) const;
    virtual void Start(CLevel& level) const;
    virtual const char* EffectClassName() const;
    static const CProperty MemberProperties[];

    float m_x;             // 52: property "hx", as a part of the screen
    float m_y;             // 56: property "hy"
    int m_direction;       // 60: property "di"; 0 for inward
    float m_time;          // 64: property "T"
};

// Only used in place: the name keeps the compiler from writing a separate copy
#pragma interface "post_effect_link_event_inlines"
inline CFullScreenPostEffectLinkEvent::CFullScreenPostEffectLinkEvent() {
    m_actions = kStart;
    m_flags = 0;
}
#pragma interface

#endif
