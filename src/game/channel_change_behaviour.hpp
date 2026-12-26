#ifndef GAME_CHANNEL_CHANGE_BEHAVIOUR_HPP
#define GAME_CHANNEL_CHANGE_BEHAVIOUR_HPP
// CChannelChangeBehaviour: changes one channel (a number such as an angle or a size) of an actor over time.
// Class and method names are from the PS2 build. INFERRED: the names of the values and of the members.

#pragma interface  // ChannelChangeBehaviour.cpp writes the method tables

#include "game/behaviour.hpp"

class CChannelChangeBehaviour : public CBehaviour {
public:
    // What to change, and how
    class CChangeInfo {
    public:
        enum Kind { kSet, kAdd, kScale };
        enum Curve { kLinear, kCosine, kSquare, kInverseSquare, kBounce };

        CChangeInfo();
        CChangeInfo(int);  // the same values, for an object that gets others at once
        virtual int ParseProperty(CTextFileParser& parser);
        static const CProperty MemberProperties[];

        int m_kind;                                        // 0: Kind
        CMachinePartFormula::OutputChannelType m_channel;  // 4
        int m_isPerSecond;                                 // 8
        float m_value;                                     // 12
        float m_minimum;                                   // 16
        float m_maximum;                                   // 20
        float m_duration;                                  // 24
        int m_curve;                                       // 28: Curve
        float m_bounce;                                    // 32
        float m_applied;                                   // 36
        // 40: the method table
    };
    CChannelChangeBehaviour(const CChangeInfo& info);
    virtual ~CChannelChangeBehaviour();
    virtual void Start();
    virtual void Stop();
    virtual void End();
    virtual void Update(float time);

    CChangeInfo m_info;  // 28
    float m_start;       // 72
};

// Only used in place: the name keeps the compiler from writing a separate copy.
#pragma interface "channel_change_behaviour_inlines"
inline CChannelChangeBehaviour::CChangeInfo::CChangeInfo(int)
    : m_kind(0), m_channel(static_cast<CMachinePartFormula::OutputChannelType>(0)), m_isPerSecond(0), m_value(0.0f), m_minimum(0.0f),
      m_maximum(0.0f), m_duration(0.0f), m_curve(0), m_bounce(0.0f) {}
#pragma interface

#endif
