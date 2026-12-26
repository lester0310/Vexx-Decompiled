#ifndef GAME_GAME_EVENTS_HPP
#define GAME_GAME_EVENTS_HPP
// The link events of this game: what a link of a level file can do beside the events of the engine. CGameEvent::CreateLinkEvent makes them.
// Class and function names are from the PS2 build. Member names are descriptive. The letters in the comments are the names of the properties.
#include "game/color.hpp"
#include "game/history_item.hpp"
#include "game/link_event.hpp"
#include "game/owned_string.hpp"
#include "game/player_attack.hpp"
#include "game/property_parser.hpp"
#include "game/sound_info.hpp"
#include "game/text_id.hpp"
#pragma interface

class CJinxedGame;

// "jatd": an attack without an attacker. A creature gets it as an attack of the player, the player as one of a creature.
class CLinkEventToApplyJinxAttackDamage : public CLinkEvent {
public:
    CLinkEventToApplyJinxAttackDamage();
    virtual ~CLinkEventToApplyJinxAttackDamage();  // this and the other destructors: with the shared copies of the library
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);

    static const CProperty m_MemberProperties[];
    static CPlayerAttack::PlayerAttackType m_LatestPlayerAttack;  // while the attack runs

    CPlayerAttack m_attack;  // 44
};

// "jimpulse": pushes the target forward
class CLinkEventToApplyJinxImpulse : public CLinkEvent {
public:
    CLinkEventToApplyJinxImpulse();
    virtual ~CLinkEventToApplyJinxImpulse();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    static const CProperty m_MemberProperties[];

    float m_impulse;  // 44: "I"
};

// "jmsg": shows a text
class CLinkEventToDisplayJinxMessage : public CLinkEvent {
public:
    CLinkEventToDisplayJinxMessage();
    virtual ~CLinkEventToDisplayJinxMessage();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    static const CProperty m_MemberProperties[];

    OwnedString m_message;    // 44: "vm_t"
    color m_color;            // 48: "vm_fc"
    color m_backgroundColor;  // 52: "vm_bc"
    CTextId m_textId;         // 56: "w_tmf" and "w_tmn", used without a message of its own
    int m_hasBackground;      // 64: "vm_b"
    int unknown68;            // 68: "dctl"
    int unknown72;            // 72: "fast"
    int unknown76;            // 76: "intr"
    int unknown80;            // 80: "autp"
    float m_time;             // 84: "T"
};

// "jacl": the player cannot steer in the air for some time
class CLinkEventToLockoutJinxAirControl : public CLinkEvent {
public:
    CLinkEventToLockoutJinxAirControl();
    virtual ~CLinkEventToLockoutJinxAirControl();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    static const CProperty m_MemberProperties[];

    float m_time;  // 44: "Time"
};

// "jnote"
class CJinxNotificationLinkEvent : public CLinkEvent {
public:
    CJinxNotificationLinkEvent();
    virtual ~CJinxNotificationLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    static const CProperty m_MemberProperties[];

    int m_flags;  // 44: "N"
};

// "jscase": what one place of the game needs
class CSpecialCaseLinkEvent : public CLinkEvent {
public:
    enum FindHeartType { kNextHeart, kPreviousHeart, kFirstMissingHeart };  // INFERRED: the names

    CSpecialCaseLinkEvent();
    virtual ~CSpecialCaseLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    void DeterminePauseMenuHintText(CActor* source, CActor* target) const;
    void DetermineNextOrPreviousAvailableWorld(CActor& actor, int isNext) const;
    void FindHeart(CActor& actor, FindHeartType type) const;
    void PutLevelsOnStandby() const;
    void AdjustCreditTextTimer(CActor& timer, CActor& text) const;

    static const CProperty m_MemberProperties[];

    int m_type;      // 44: "sc"
    float m_values[4];  // 48: "a" to "d"
};

// "jtimer": changes one of two timers of the player
class CVexxTimerLinkEvent : public CLinkEvent {
public:
    enum Timer { kSecondTimer, kDrowning };  // INFERRED: the names
    enum Action { kSet, kClear, kAdd, kSubtract, kAtLeast, kAtMost, kPause, kUnpause };  // INFERRED: the names

    CVexxTimerLinkEvent();
    virtual ~CVexxTimerLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    static const CProperty m_MemberProperties[];

    int m_timer;   // 44: "K", a Timer
    int m_action;  // 48: "A", an Action
    float m_time;  // 52: "T"
};

// "jcntdwn.": a clock on the screen
class CVexxCountdownLinkEvent : public CLinkEvent {
public:
    // INFERRED: the names, from the texts that Apply prints
    enum Action { kStart = 1, kRestart = 2, kAdd = 4, kCancel = 8, kCancelAll = 16, kPause = 32, kUnpause = 64, kStoreTime = 128 };

    CVexxCountdownLinkEvent();
    virtual ~CVexxCountdownLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    CActor* StartTimer(CLevel& level, CActor* actor) const;

    static const CProperty m_MemberProperties[];

    int m_countsUp;         // 44: "K"
    int m_actions;          // 48: "A", bits of Action
    int m_formatFlags;      // 52: "F": 1 for minutes, 2 for zeros
    float m_time;           // 56: "T"
    OwnedString m_name;     // 60: "N"
    int m_digits;           // 64: "D"
    int m_decimals;         // 68: "DP"
    CHistoryItem m_result;  // 72: "hf" and "hi"
    OwnedString m_picture;  // 80: "BM"
    CSoundInfo m_sound;     // 84: "S"
};

// "jcnstr": allows or forbids actions of the player
class CVexxConstraintLinkEvent : public CLinkEvent {
public:
    CVexxConstraintLinkEvent();
    virtual ~CVexxConstraintLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    static const CProperty m_MemberProperties[];

    unsigned int m_allowed;    // 44: "A"; bit 0 for all, then a bit for each action
    unsigned int m_forbidden;  // 48: "D"; the same
};

// "jfeat": the camera of a fight, and the movements while the player waits
class CVexxFeaturesLinkEvent : public CLinkEvent {
public:
    CVexxFeaturesLinkEvent();
    virtual ~CVexxFeaturesLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    static const CProperty m_MemberProperties[];

    int m_flags;  // 44: "A"
};

// "jcrespawn.": replaces a creature with a new one, of its own type or of another
class CRespawnGameLinkEvent : public CLinkEvent {
public:
    enum Flags { kAtStart = 1, kWhenOutOfView = 2, kOnlyOtherType = 4 };  // INFERRED: the names

    CRespawnGameLinkEvent();
    virtual ~CRespawnGameLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    static const CProperty m_MemberProperties[];

    int m_flags;             // 44: "F", bits of Flags
    OwnedString m_typeName;  // 48: "R"
    OwnedString m_fileName;  // 52: the file of that type
};

// "jhud": the bars above and below the picture, and the counters
class CHudLinkEvent : public CLinkEvent {
public:
    CHudLinkEvent();
    virtual ~CHudLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    static const CProperty m_MemberProperties[];

    int m_flags;            // 44: "A"
    OwnedString m_picture;  // 48: "BM"
};

// "XBOX:DASH": on the GameCube it resets the console
class CLinkEventXBOXDashboard : public CLinkEvent {
public:
    CLinkEventXBOXDashboard();
    virtual ~CLinkEventXBOXDashboard();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    static const CProperty m_MemberProperties[];
};

// "jlspawn": an actor appears at the place of the target when the level is loaded again
class CSpawnOnLevelReloadLinkEvent : public CLinkEvent {
public:
    CSpawnOnLevelReloadLinkEvent();
    virtual ~CSpawnOnLevelReloadLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    static const CProperty m_MemberProperties[];

    OwnedString m_typeName;  // 44: "N"
    CHistoryItem m_history;  // 48: "hf" and "hi"
};

// "vcsh"
class CLinkEventToCheckSavedHearts : public CLinkEvent {
public:
    CLinkEventToCheckSavedHearts();
    virtual ~CLinkEventToCheckSavedHearts();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    static const CProperty m_MemberProperties[];
};

// "jcmd": sends a creature or the player to a place
class CCommandLinkEvent : public CLinkEvent {
public:
    CCommandLinkEvent();
    virtual ~CCommandLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    static const CProperty m_MemberProperties[];

    int m_command;       // 44: "Co": 0 to the fingered actor of the source, 1 to m_place
    OwnedString m_mode;  // 48: "M"
    vector3 m_place;     // 52: "X", "Y", "Z"
};

// "jlvl": the levels as a whole
class CVexxLevelEvent : public CLinkEvent {
public:
    CVexxLevelEvent();
    virtual ~CVexxLevelEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    static const CProperty m_MemberProperties[];

    int m_flags;  // 44: "A"
};

#endif
