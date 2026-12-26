#ifndef GAME_TURN_BEHAVIOUR_HPP
#define GAME_TURN_BEHAVIOUR_HPP
// CTurnBehaviour: turns an actor towards a point or another actor.
// Class and method names are from the PS2 build. INFERRED: the names of the values and of the members.

#pragma interface  // TurnBehaviour.cpp writes the method tables

#include "game/behaviour.hpp"

class CTurnBehaviour : public CBehaviour {
public:
    // Who turns, to what, and how
    class CTurnInfo {
    public:
        enum Who { kNobody, kSender, kReceiver, kSelf, kFingeredBySender, kFingeredByReceiver, kPlayer };
        enum Kind { kPosition, kStartPosition, kFollow };
        enum Space { kLevel, kActor };

        CTurnInfo();
        CTurnInfo(int);  // the same values, for an object that gets others at once
        vector3 PositionToTurnTowards(const CActor& actor, const CActor* target) const;
        void Turn(CActor& actor, const CActor* target) const;
        void GetActors(CActor*& who, CActor*& target, CActor* itself, CActor* sender, CActor* receiver) const;
        virtual int ParseProperty(CTextFileParser& parser);
        static const CProperty MemberProperties[];

        int m_who;         // 0: Who
        int m_target;      // 4: Who
        int m_kind;        // 8: Kind
        float m_time;      // 12
        float m_speed;     // 16
        vector3 m_offset;  // 20
        int m_space;       // 32: Space
        int m_flags;       // 36
        // 40: the method table
    };
    CTurnBehaviour(const CTurnInfo& info, CActor* who, CActor* target);
    virtual ~CTurnBehaviour();
    virtual void Start();
    virtual void Stop();
    virtual void End();
    virtual void Update(float time);

    CTurnInfo m_info;       // 28
    CLinkedRef m_who;       // 72
    CLinkedRef m_target;    // 84
    vector3 m_point;        // 96
    radian3 m_speeds;       // 108
    radian3 m_startAngles;  // 120
};

// Only used in place: the name keeps the compiler from writing a separate copy.
#pragma interface "turn_behaviour_inlines"
inline CTurnBehaviour::CTurnInfo::CTurnInfo(int) : m_who(0), m_target(0), m_kind(0), m_time(0.0f), m_speed(0.0f) {
    m_offset.SetAll(0.0f);
    m_space = 0;
    m_flags = 0;
}
#pragma interface

#endif
