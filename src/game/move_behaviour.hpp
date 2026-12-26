#ifndef GAME_MOVE_BEHAVIOUR_HPP
#define GAME_MOVE_BEHAVIOUR_HPP
// CMoveBehaviour: moves an actor to a point or to another actor.
// Class and method names are from the PS2 build. INFERRED: the names of the values and of the members.

#pragma interface  // MoveBehaviour.cpp writes the method tables

#include "game/behaviour.hpp"

class CMoveBehaviour : public CBehaviour {
public:
    // Who moves, to what, and how
    class CMoveInfo {
    public:
        enum Who { kNobody, kSender, kReceiver, kSelf, kFingeredBySender, kFingeredByReceiver, kPlayer };
        enum Kind { kPosition, kStartPosition, kFollow, kAccelerate };
        enum Space { kLevel, kActor };

        CMoveInfo();
        CMoveInfo(int);  // the same values, for an object that gets others at once
        vector3 Destination(const CActor& actor, const CActor* target, int hotPoint) const;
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
    CMoveBehaviour(const CMoveInfo& info, CActor* who, CActor* target, int hotPoint);
    virtual ~CMoveBehaviour();
    virtual void Start();
    virtual void Stop();
    virtual void End();
    virtual void Update(float time);

    CMoveInfo m_info;       // 28
    CLinkedRef m_who;       // 72
    CLinkedRef m_target;    // 84
    int m_hotPoint;         // 96: of the target, or a negative number
    vector3 m_point;        // 100
    vector3 m_speeds;       // 112
    vector3 m_start;        // 124
    float m_gravityEffect;  // 136: of the actor before the move
    float m_timeToSpeed;    // 140
};

// Only used in place: the name keeps the compiler from writing a separate copy.
#pragma interface "move_behaviour_inlines"
inline CMoveBehaviour::CMoveInfo::CMoveInfo(int) : m_who(0), m_target(0), m_kind(0), m_time(0.0f), m_speed(0.0f) {
    m_offset.SetAll(0.0f);
    m_space = 0;
    m_flags = 0;
}
#pragma interface

#endif
