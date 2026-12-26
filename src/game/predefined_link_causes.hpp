#ifndef GAME_PREDEFINED_LINK_CAUSES_HPP
#define GAME_PREDEFINED_LINK_CAUSES_HPP
// The link causes that every level can use: what has to happen to an actor before a link starts its events. Class and method names are from the PS2
// build. The members are described by the property tables of the classes (the property names are quoted); their own names are ours.
// PredefinedLinkCauses.cpp writes the class tables (PredefinedLinkCauses_table). The destructors are in link_event_destructors.cpp.
#pragma interface
#include "game/x_std_string.hpp"
#include "game/actor.hpp"
#include "game/history_item.hpp"
#include "game/property_parser.hpp"
#include "game/link_cause.hpp"
#pragma interface

class CPerformanceGroup;

// Compares a value in the way that a designer chose
struct CValueTest {
    enum Type { kEqual, kNotEqual, kLess, kLessOrEqual, kGreater, kGreaterOrEqual };

    int m_type;   // 0
    int m_value;  // 4
};
// Selects actors. An empty field accepts every actor.
struct CActorFilter {
    unsigned int m_kinds;  // 0: property "Types" or "T"
    x_std::string m_file;  // 4: property "S", the file of the actor type
    x_std::string m_name;  // 8: property "N"
};
// Selects the materials of a surface
struct CMaterialFilter {
    unsigned int m_any;    // 0
    unsigned int m_only;   // 4
    unsigned int m_never;  // 8
};

// A counter of the actor changes
class CCounterValueLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CCounterValueLinkCause; }
    CCounterValueLinkCause();
    virtual ~CCounterValueLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    int m_counter;               // 20: property "N"
    CValueTest m_current;        // 24: properties "C" and "V"
    CValueTest m_previous;       // 32: properties "OC" and "OV"
};

// INFERRED: the name. Nothing in the game makes this cause
class CActorKindLinkCause : public CLinkCause {
public:
    virtual ~CActorKindLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    unsigned int m_kinds;        // 20: property "Types"
};

// The animation or the life of the actor reaches a time
class CTimeLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CTimeLinkCause; }
    CTimeLinkCause();
    virtual ~CTimeLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    float m_time;                // 20: property "Time"
};

// The clock of the level shows a time
class CTimeOfDayLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CTimeOfDayLinkCause; }
    CTimeOfDayLinkCause();
    virtual ~CTimeOfDayLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    int m_day;                   // 20: property "D"; below 0 for every day
    int m_hour;                  // 24: property "H"; below 0 for every hour
    int m_minute;                // 28: property "M"; below 0 for every minute
};

// The clock of the level enters or leaves a range
class CTimeOfDayRangeLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CTimeOfDayRangeLinkCause; }
    CTimeOfDayRangeLinkCause();
    virtual ~CTimeOfDayRangeLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    unsigned int m_transitions;  // 20: property "C"
    int m_day;                   // 24: property "D"; below 0 for every day
    int m_hour;                  // 28: property "H"; below 0 for every hour
    int m_minute;                // 32: property "M"
    int m_days;                  // 36: property "DC", the length of the range
    int m_hours;                 // 40: property "HC"
    int m_minutes;               // 44: property "MC"
};

// A value of the saved game is set
class CHistoryItemValueLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CHistoryItemValueLinkCause; }
    CHistoryItemValueLinkCause();
    virtual ~CHistoryItemValueLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    CHistoryItem m_item;         // 20: properties "HstF" and "Itm"; 0 for the item of the actor
    CValueTest m_value;          // 28: properties "Comp" and "Val"
    int m_onlyChanges;           // 36: property "IoS"
};

// The actor arrives at a node of its path, or leaves it
class CPathNodeLinkCause : public CLinkCause {
public:
    static CLinkCause* MakeWithArrival() { return new CPathNodeLinkCause(1); }
    static CLinkCause* MakeWithDeparture() { return new CPathNodeLinkCause(0); }
    CPathNodeLinkCause(int isArrival);
    virtual ~CPathNodeLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    int m_isArrival;             // 20
    int m_node;                  // 24: property "Node", from 1; below 0 for the last, 0 for all
    x_std::string m_path;        // 28: property "PN"; empty for all
};

// A group of performances ends
class CPerformanceEndedLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CPerformanceEndedLinkCause; }
    CPerformanceEndedLinkCause();
    virtual ~CPerformanceEndedLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static void Trigger(CPerformanceGroup& group, CActor& actor);
    static const CProperty m_MemberProperties[];
    static CPerformanceGroup* m_PerformanceGroupToCheck;

    x_std::string m_file;        // 20: property "Name"; empty for all
};

// A button of the controller
class CControllerButtonLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CControllerButtonLinkCause; }
    CControllerButtonLinkCause();
    virtual ~CControllerButtonLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    int ConditionIsTrue(const CJoystick& joystick) const;
    static const CProperty m_MemberProperties[];
    static int m_LastControllerNumberThatTriggeredCause;  // counted from 1

    enum Action { kPressed, kReleased, kHeld, kUp };

    int m_action;                // 20: property "C"
    unsigned int m_buttons;      // 24: property "B"
    unsigned int m_anyButtons;   // 28: property "Any"
    unsigned int m_heldButtons;  // 32: property "Down", must be down
    unsigned int m_upButtons;    // 36: property "Up", must be up
};

// A controller is connected or removed
class CControllerLinkCause : public CLinkCause {
public:
    // What the cause gets
    struct CDetails {
        void MakeAssignmentDetails(int isAssigned);
        void MakeConnectionDetails(unsigned int previous);

        int m_kind;               // 0: 0 for a connection, 1 and 2 for an assignment
        unsigned int m_previous;  // 4: the controllers that were connected before
    };

    static CLinkCause* Make() { return new CControllerLinkCause; }
    CControllerLinkCause();
    virtual ~CControllerLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    unsigned int m_changes;      // 20: property "C"
    unsigned int m_options;      // 24: property "Co"
};

// The actor collides
class CCollisionLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CCollisionLinkCause; }
    CCollisionLinkCause();
    virtual ~CCollisionLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    virtual int ConditionIsTrue(const CParticle* particle, const void* data) const;
    static const CProperty m_MemberProperties[];

    CActorFilter m_actor;        // 20: properties "Types", "S" and "N"
    CMaterialFilter m_materials; // 32: properties "MAny", "MOnly" and "MNever"
};

// Something happens to the level
class CLevelLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CLevelLinkCause; }
    CLevelLinkCause();
    virtual ~CLevelLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    int m_any;                   // 20: property "An", one of these bits
    int m_all;                   // 24: property "On", all of these bits
};

// The actor changes its mode
class CModeChangeLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CModeChangeLinkCause; }
    CModeChangeLinkCause();
    virtual ~CModeChangeLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    x_std::string m_old;         // 20: property "Old"; empty for all
    x_std::string m_new;         // 24: property "New"; empty for all
};

// The parent of the actor changes its mode
class CParentModeChangeLinkCause : public CModeChangeLinkCause {
public:
    static CLinkCause* Make() { return new CParentModeChangeLinkCause; }
    CParentModeChangeLinkCause();
    virtual ~CParentModeChangeLinkCause();
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
};

// An event with a name
class CNameLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CNameLinkCause; }
    CNameLinkCause();
    virtual ~CNameLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    x_std::string m_name;        // 20: property "Name"
};

// The actor is damaged
class CDamagedLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CDamagedLinkCause; }
    CDamagedLinkCause();
    virtual ~CDamagedLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    int m_condition;             // 20: property "HealthCondition"
    float m_health;              // 24: property "HealthValue"
    unsigned int m_actorKinds;   // 28: property "Types", of the attacker; 0 for all
    unsigned int m_kinds;        // 32: property "K", of the damage; 0 for all
    unsigned int m_notKinds;     // 36: property "nK", of the damage
};

// An actor enters or leaves the region
class CRegionEntryOrExitLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CRegionEntryOrExitLinkCause; }
    CRegionEntryOrExitLinkCause();
    virtual ~CRegionEntryOrExitLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    CActorFilter m_actor;        // 20
};

// An actor steps on the platform or leaves it
class CEmbarkationLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CEmbarkationLinkCause; }
    CEmbarkationLinkCause();
    virtual ~CEmbarkationLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    CActorFilter m_actor;        // 20
};

// The actor gets or loses the focus
class CFocusLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CFocusLinkCause; }
    CFocusLinkCause();
    virtual ~CFocusLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    unsigned int m_changes;      // 20: property "C"; 1 for getting it, 2 for losing it, 0 for all
};

// The actor makes another actor
class CActorSpawnedLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CActorSpawnedLinkCause; }
    CActorSpawnedLinkCause();
    virtual ~CActorSpawnedLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    CActorFilter m_actor;        // 20
};

// The actor drops something, or is dropped
class CDropLinkCause : public CLinkCause {
public:
    static CLinkCause* MakeForBeingDropped() { return new CDropLinkCause(1); }
    static CLinkCause* MakeForDropping() { return new CDropLinkCause(0); }
    CDropLinkCause(int isDropped);
    virtual ~CDropLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    int m_isDropped;             // 20
    CActorFilter m_actor;        // 24
};

// A sequence of keys is complete
class CKeySequenceLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CKeySequenceLinkCause; }
    CKeySequenceLinkCause();
    virtual ~CKeySequenceLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    int m_count;                 // 20: property "C"
};

// The platform reaches one of its places
class CPlatformLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CPlatformLinkCause; }
    CPlatformLinkCause();
    virtual ~CPlatformLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    unsigned int m_changes;      // 20: property "C"
};

// A sound of the actor plays
class CSoundLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CSoundLinkCause; }
    CSoundLinkCause();
    virtual ~CSoundLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    int m_action;                // 20: property "A"
    int m_count;                 // 24: property "SC", from 1
    int m_group;                 // 28: property "LG"
};

// A video ends
class CVideoStreamLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CVideoStreamLinkCause; }
    CVideoStreamLinkCause();
    virtual ~CVideoStreamLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    x_std::string m_file;        // 20: property "VN"; empty for all
};

// The memory card has done something
class CMemoryUnitCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CMemoryUnitCause; }
    CMemoryUnitCause();
    virtual ~CMemoryUnitCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    int m_action;                // 20: property "C"
    int m_state;                 // 24: property "S"
};

// The actor changes its status
class CStatusChangeLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CStatusChangeLinkCause; }
    CStatusChangeLinkCause();
    virtual ~CStatusChangeLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    unsigned int m_changes;      // 20: property "C"
};

// A test of a path ends
class CTestPathLinkCause : public CLinkCause {
public:
    static CLinkCause* Make() { return new CTestPathLinkCause; }
    CTestPathLinkCause();
    virtual ~CTestPathLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    static const CProperty m_MemberProperties[];

    x_std::string m_path;        // 20: property "P"; empty for all
};

#endif
