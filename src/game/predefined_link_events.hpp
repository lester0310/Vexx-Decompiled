#ifndef GAME_PREDEFINED_LINK_EVENTS_HPP
#define GAME_PREDEFINED_LINK_EVENTS_HPP
// The link events that every level can use: what a link does with an actor when its cause happens. Class and method names are from the PS2 build.
// The members are described by the property tables of the classes (the property names are quoted); their own names are ours.

// The class tables and most destructors are linked from the retail data, not emitted here.
#pragma interface
#include "game/x_std_string.hpp"
#include "game/actor.hpp"
#include "game/collision_record.hpp"
#include "game/color.hpp"
#include "game/general_clock.hpp"
#include "game/history_item.hpp"
#include "game/property_parser.hpp"
#include "game/sound_info.hpp"
#include "game/text_id.hpp"

extern "C" float x_frand__Fff(float low, float high);
#include "game/link_event.hpp"

class CMemoryUnitData;

typedef void (CActor::*ActorCall)();
typedef void (CActor::*ActorCallWithValue)(float);

// The numbers that events, machines and actors share in a level
class CCalculator {
public:
    // A text such as "x*2" in a form that is quick to compute
    class CCompiledCalculation {
    public:
        int AddOpcodesAndConstants(const char* text) __asm__("AddOpcodesAndConstants");

        x_std::string m_code;  // 0: INFERRED: the name
        int unknown4;
    };
    void Calculate(const CCompiledCalculation& calculation, float input);
    float Channel(int channel) const { return m_channels[channel]; }

    float m_channels[6];
};

// A value of an event: a fixed one (channel 0) or one that follows a channel of the calculator of the level. INFERRED: the name.
struct CEventValue {
    float Get(const CActor* actor) const {
        float value = 1.0f;
        switch (m_channel) {
        case 0:
            value = m_value;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            if (actor->m_level != 0) {
                value = actor->m_level->m_calculator->Channel(m_channel);
            }
            break;
        }
        return value;
    }

    float m_value;  // 0
    int m_channel;  // 4
};

// The behaviours that events start. behaviour.hpp and the files of the behaviours have the same classes, on their own form of an actor.
class CBehaviour : public CGameClassAllocator {
public:
    CBehaviour(CActor* actor, int id);
    virtual ~CBehaviour();
    virtual void Start();
    virtual void Stop();
    virtual void End();
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);

    int m_id;         // 4
    CActor* m_actor;  // 8
    int m_isActive;   // 12
    int m_hasEnded;   // 16
    float m_time;     // 20
    // 24: the method table
};
class CChannelChangeBehaviour : public CBehaviour {
public:
    // What to change, and how
    class CChangeInfo {
    public:
        CChangeInfo();
        virtual int ParseProperty(CTextFileParser& parser);

        int m_kind;                                        // 0: 0 set, 1 add, 2 scale
        CMachinePartFormula::OutputChannelType m_channel;  // 4
        int m_isPerSecond;                                 // 8
        float m_value;                                     // 12
        float m_minimum;                                   // 16
        float m_maximum;                                   // 20
        float m_duration;                                  // 24
        int m_curve;                                       // 28
        float m_bounce;                                    // 32
        float m_applied;                                   // 36
        // 40: the method table
    };
    CChannelChangeBehaviour(const CChangeInfo& info);
    virtual ~CChannelChangeBehaviour();

    CChangeInfo m_info;  // 28
    float m_start;       // 72
};
class CMoveBehaviour : public CBehaviour {
public:
    // Who moves, to what, and how
    class CMoveInfo {
    public:
        CMoveInfo();
        vector3 Destination(const CActor& who, const CActor* target, int hotPoint) const;
        void GetActors(CActor*& who, CActor*& target, CActor* itself, CActor* sender, CActor* receiver) const;
        virtual int ParseProperty(CTextFileParser& parser);

        int m_who;         // 0
        int m_target;      // 4
        int m_kind;        // 8
        float m_time;      // 12
        float m_speed;     // 16
        vector3 m_offset;  // 20
        int m_space;       // 32
        int m_flags;       // 36
        // 40: the method table
    };
    CMoveBehaviour(const CMoveInfo& info, CActor* who, CActor* target, int hotPoint);
    virtual ~CMoveBehaviour();

    CMoveInfo m_info;      // 28
    char unknown72[72];
};
class CTurnBehaviour : public CBehaviour {
public:
    // Who turns, to what, and how
    class CTurnInfo {
    public:
        CTurnInfo();
        void GetActors(CActor*& who, CActor*& target, CActor* itself, CActor* sender, CActor* receiver) const;
        void Turn(CActor& actor, const CActor* target) const;
        virtual int ParseProperty(CTextFileParser& parser);

        int m_who;         // 0
        int m_target;      // 4
        int m_kind;        // 8
        float m_time;      // 12
        float m_speed;     // 16
        vector3 m_offset;  // 20
        int m_space;       // 32
        int m_flags;       // 36
        // 40: the method table
    };
    CTurnBehaviour(const CTurnInfo& info, CActor* who, CActor* target);
    virtual ~CTurnBehaviour();

    CTurnInfo m_info;      // 28
    char unknown72[60];
};

// A part of a text of a widget that gets another value
class CTextSubstitution {
public:
    CTextSubstitution();
    CTextSubstitution(const CTextSubstitution& other) : m_kind(other.m_kind), m_from(other.m_from), m_to(other.m_to), m_value(other.m_value) {}
    int ParseProperty(CTextFileParser& parser);

    int m_kind;            // 0
    x_std::string m_from;  // 4
    x_std::string m_to;    // 8
    int m_value;           // 12
};

// How a face changes. INFERRED: the names of the members
class CMorphExpressionData {
public:
    void Clear() {
        m_morph = -1;
        m_mode = 0;
        m_strength = 0.0f;
        m_times[0] = 0.0f;
        m_times[1] = 0.0f;
        m_times[2] = 0.0f;
    }

    int m_morph;         // 0
    int m_mode;          // 4
    float m_strength;    // 8
    float m_times[3];    // 12: in frames, later in seconds
};

#ifdef TARGET_GC
#define EVENT_OFFSET(type, member, offset) \
    typedef char type##_##member##_is_at_##offset[(unsigned int)&reinterpret_cast<type*>(16)->member - 16 == offset ? 1 : -1]
#endif

// Removes the target from the level
class CLinkEventToDestroy : public CLinkEvent {
public:
    static CLinkEvent* Make();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    static const CProperty m_MemberProperties[];

    unsigned int m_flags;  // 44: property "F"
};

// Tells the source about the target
class CLinkEventToIntroduce : public CLinkEvent {
public:
    static CLinkEvent* Make();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
};

// Calls a function of the target
class CLinkEventToCallFunction : public CLinkEvent {
public:
    CLinkEventToCallFunction(ActorCall call);
    CLinkEventToCallFunction(ActorCallWithValue call);
    void ClearCalls();  // INFERRED: the name
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    ActorCall m_call;                    // 44
    ActorCallWithValue m_callWithValue;  // 52
    float m_value;                       // 60: property "P1F"
};

// INFERRED: the names of the members
class CLinkEventToStartOrStopTimer : public CLinkEvent {
public:
    CLinkEventToStartOrStopTimer(int starts);
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    int m_starts;     // 44
    float m_seconds;  // 48
};

// Loads or unloads a group of texts
class CTextLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CTextLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    unsigned int m_actions;  // 44: property "A"
    CTextId m_text;          // 48
};

// Changes the timer of the target
class CTimerLinkEvent : public CLinkEvent {
public:
    enum Action { kSet, kStop, kAdd, kSubtract, kAtLeast, kAtMost };  // INFERRED: the names

    static CLinkEvent* Make();
    CTimerLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_action;     // 44: property "A"
    float m_seconds;  // 48: property "T"
};

// Shows or hides the target
class CLinkEventToActivate : public CLinkEvent {
public:
    CLinkEventToActivate(int isActive);
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_isActive;          // 44
    float m_seconds;         // 48: property "T"
    int m_continuesPending;  // 52: property "F"
};

class CLinkEventToChangeVisibility : public CLinkEvent {
public:
    CLinkEventToChangeVisibility(int isVisible);
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;

    int m_isVisible;  // 44
};

class CLinkEventToChangeCollision : public CLinkEvent {
public:
    CLinkEventToChangeCollision(int collides);
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;

    int m_collides;  // 44
};

class CLinkEventToTurnOnOrOff : public CLinkEvent {
public:
    CLinkEventToTurnOnOrOff(int isOn);
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;

    int m_isOn;  // 44
};

class CLinkEventToReset : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToReset();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
};

class CLinkEventToPlayAnimation : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToPlayAnimation(int animation);
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    int m_animation;  // 44
};

// Plays a sound, or changes one that plays
class CLinkEventToPlaySound : public CLinkEvent {
public:
    // INFERRED: the names of all these
    enum Placement { kAtTouchPoint = 1, kUsesMaterial = 2, kAtCarrier = 4, kIsSpecial = 8 };
    enum Action {
        kPlay = 1, kStop = 2, kPause = 4, kResume = 8, kRemove = 16, kSetVolume = 32, kSetPitch = 64, kSetPan = 128, kSuppress = 0x100,
        kUnsuppress = 0x200, kPauseAll = 0x400, kResumeAll = 0x800, kLoad = 0x1000, kPlayLoaded = 0x2000, kStopAll = 0x4000
    };
    enum Owner { kTarget, kLevel, kGame };

    static CLinkEvent* Make();
    CLinkEventToPlaySound();
    virtual ~CLinkEventToPlaySound();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);
    void DoApply(CSounds* sounds, CLevel* level, CActor* actor) const;
    static CActor::CTotalCount m_TotalSoundEvents;
    static const CProperty m_MemberProperties[];

    unsigned int m_placement;  // 44: property "F"
    unsigned int m_actions;    // 48: property "A"
    int m_slot;                // 52: property "SC"; 0 selects the sound by its description
    int m_owner;               // 56: property "LG"
    float m_fadeIn;            // 60: property "FI"
    float m_fadeOut;           // 64: property "FO"
    float m_volume;            // 68: property "VV"
    float m_pitch;             // 72: property "PiP"
    float m_pan;               // 76: property "PaP"
    int m_volumeMode;          // 80: property "VT"
    int m_pitchMode;           // 84: property "PiT"
    int m_panMode;             // 88: property "PaT"
    x_std::string m_hotPoint;  // 92: property "HPN"
    vector3 m_offset;          // 96: properties "OX", "OY" and "OZ"
    int m_distance;            // 108: property "DV"
    CSoundInfo m_sound;        // 112: property "SoundFile"
};

class CLinkEventToChangeMode : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToChangeMode();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_who;                    // 44: property "SpTa"; 2 selects the first player
    x_std::string m_oldMode;      // 48: property "Old"
    x_std::string m_newMode;      // 52: property "New"
    int m_usesParent;             // 56: property "UseP"
    x_std::string m_defaultMode;  // 60: property "DefM"
};

// Triggers the causes of the target that wait for a name
class CLinkEventToTriggerName : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToTriggerName();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    x_std::string m_name;  // 44: property "Name"
};

class CLinkEventToSetShadowParameters : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToSetShadowParameters();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_action;        // 44: property "A"
    float m_upperLimit;  // 48: property "UL"
    float m_lowerLimit;  // 52: property "LL"
};

class CLinkEventToDisplayMessage : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToDisplayMessage();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    x_std::string m_text;  // 44: property "Text"
    float m_time;          // 48: property "Time"
    float m_scale;         // 52: property "Scale"
    int m_font;            // 56: property "Font"
    float m_screenX;       // 60: property "ScrX"
    float m_screenY;       // 64: property "ScrY"
    int m_horizontal;      // 68: property "Horz"
    int m_vertical;        // 72: property "Vert"
};

class CLinkEventToChangeMesh : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToChangeMesh(const char* fileName);
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    x_std::string m_fileName;  // 44: property "Fi"
};

class CLinkEventToChangeCounter : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToChangeCounter();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_action;   // 44: property "A"
    int m_counter;  // 48: property "N"; 0 selects all counters
    int m_value;    // 52: property "V"
};

class CLinkEventToChangeTimeOfDay : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToChangeTimeOfDay();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_action;     // 44: property "A"
    int m_days;       // 48: property "D"
    int m_hours;      // 52: property "H"
    int m_minutes;    // 56: property "M"
    float m_seconds;  // 60: property "S"
};

// Joins two regions
class CLinkEventToMerge : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToMerge();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);

    int m_type;  // 44: property "Type"
};

class CLinkEventToConnectChannels : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToConnectChannels();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    CMachinePartFormula m_formula;  // 44
};

class CLinkEventToDisconnectChannels : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToDisconnectChannels();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    unsigned int m_actions;  // 44: property "Co"
    int m_channel;           // 48: property "Ch"; 0 for all
};

class CLinkEventToAttach : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToAttach();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_type;                      // 44: property "Type", plus 1
    x_std::string m_sourceHotPoint;  // 48: property "Shp"
    x_std::string m_targetHotPoint;  // 52: property "Thp"
    unsigned int m_options;          // 56: property "F"; 1 copies the angles
    int m_action;                    // 60: property "A"; 0 attach, 1 detach, 4 attach the other way round
};

class CLinkEventToChangeChannel : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToChangeChannel();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    CChannelChangeBehaviour::CChangeInfo m_change;  // 44
    float m_random;                                 // 88: property "RV"; the value varies by this amount
    int m_calculatorChannel;                        // 92: property "M"
};

class CLinkEventToSpawnActor : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToSpawnActor();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);
    void DoAdditionalSpawnedActorSetup(CActor* spawned, const CActor* source, const CActor* target) const;
    void ApplyVelocity(vector3& velocity, const CActor* source, const CActor* target, const CActor* spawned) const;
    void ApplyRotation(radian3& angles, const CActor* source, const CActor* target) const;
    static const CProperty m_MemberProperties[];

    int m_offsetKind;        // 44: property "PKind"; 0 add, 1 add in the space of the source, 2 absolute
    vector3 m_offset;        // 48: properties "OffsetX", "OffsetY" and "OffsetZ"
    int m_angleKind;         // 60: property "RKind"; 0 of the source, 1 none, 2 absolute, 3 of the target
    radian3 m_angles;        // 64: properties "RotP", "RotY" and "RotR"
    int m_velocityKind;      // 76: property "VKind"; 0 world, 1 source space, 2 own space, 3 and 4 from the target
    vector3 m_velocity;      // 80: properties "VX", "VY" and "VZ"
    x_std::string m_name;    // 92: property "Name"
    x_std::string m_actor;   // 96: property "Actor"
    unsigned int m_options;  // 100: property "F"; 1 at the camera, 2 the angles of the particle surface
};

class CLinkEventToSpawnParticle : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToSpawnParticle();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_follows;                                    // 44: property "FollowActor"
    int m_hasOffset;                                  // 48: property "UseOffset"
    int unknown52;                                    // 52
    int m_isOffsetRelative;                           // 56: property "OffsetRelative"
    int m_mimicsSource;                               // 60: property "MimmicSource"
    int m_addsSourceVelocity;                         // 64: property "AddSourceVelocity"
    vector3 m_offset;                                 // 68: properties "OffsetX", "OffsetY" and "OffsetZ"
    radian3 m_angles;                                 // 80: properties "OffsetPitch", "OffsetYaw" and "OffsetRoll"
    x_std::string m_particle;                         // 92: property "Name"
    x_std::string m_nickname;                         // 96: property "NN"
    x_std::string m_hotPointName;                     // 100: property "HPName"
    int m_killsAfter;                                 // 104: property "KillAfter"
    unsigned int m_options;                           // 108: property "F"; 1 in the container of the level, 4 at the player
    CActor::ParticleRelationshipType m_relationship;  // 112: property "AR"
};

class CLinkEventToBounceParticle : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToBounceParticle();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    float m_normalFactor;   // 44: property "NormM"
    float m_tangentFactor;  // 48: property "TangM"
};

class CLinkEventToShakeScreen : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToShakeScreen();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    float m_time;               // 44: property "Time"
    float m_inTime;             // 48: property "InTime"
    float m_outTime;            // 52: property "OutTime"
    unsigned int m_kind;        // 56: property "ShakeType"
    unsigned int m_directions;  // 60: property "ShakeDirections"
    float m_magnitude;          // 64: property "Magnitude"
    float m_radius;             // 68: property "Radius"
    float m_edgeMagnitude;      // 72: property "EdgeMagnitude"
    unsigned int m_affected;    // 76: property "Affect"
    float m_frequency;          // 80: property "Freq"
};

class CLinkEventToRumble : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToRumble();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    float m_time;        // 44: property "Time"
    float m_intensity;   // 48: property "Ints"
    float m_radius;      // 52: property "Rad"
    float m_edgeFactor;  // 56: property "EMlt"
    int m_who;           // 60: property "Who"; 0 everyone in the radius, 1 the first player, 2 the player whose button triggered the event
};

class CLinkEventToActivateRumbles : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToActivateRumbles();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_action;  // 44: property "Actn"
};

class CLinkEventToDamage : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToDamage();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    float m_damage;                // 44: property "Damage"
    int m_types;                   // 48: property "Types"
    float m_radius;                // 52: property "Radius"
    float m_edgeDamage;            // 56: property "EdgeDamage"
    int m_who;                     // 60: property "Who"
    int m_kind;                    // 64: property "Kind"
    x_std::string m_hotPointName;  // 68: property "HPN"
};

class CLinkEventToFlashScreen : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToFlashScreen();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    float m_time;             // 44: property "Time"
    float m_inTime;           // 48: property "FadeInTime"
    float m_outTime;          // 52: property "FadeOutTime"
    float m_red;              // 56: property "Red"
    float m_green;            // 60: property "Green"
    float m_blue;             // 64: property "Blue"
    float m_alpha;            // 68: property "Alpha"
    float m_radius;           // 72: property "Radius"
    unsigned int m_affected;  // 76: property "Affect"
};

class CLinkEventToForceImpulse : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToForceImpulse();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);
    void Apply(CActor* source, CLevel* level, const vector3& center) const;
    static const CProperty m_MemberProperties[];

    vector3 m_force;        // 44: properties "FrcX", "FrcY" and "FrcZ"; along the line from the center, up and to the side
    unsigned int m_types;   // 56: property "Types"; 0 for every actor
    float m_radius;         // 60: property "Rad"; 0 for no limit
    int m_kind;             // 64: property "Kind"
    float m_centerFactor;   // 68: property "Cntr"
    float m_edgeFactor;     // 72: property "Edge"
    int m_direction;        // 76: property "VDir"; 1 for a horizontal direction
    int m_nudge;            // 80: property "NudK"
    float m_nudgeStrength;  // 84: property "NudP"
};

class CLinkEventToSetHotPoint : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToSetHotPoint();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_isOn;            // 44: property "State"
    x_std::string m_name;  // 48: property "Name"
};

class CLinkEventToChangeTexture : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToChangeTexture();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];
};

class CLinkEventToChangeHistoryItem : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToChangeHistoryItem();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_action;             // 44: property "Fnc"; 0 set, 1 add, 2 clear, 3 to 12 copy, 13 set the default item, 14 reset
    CHistoryItem m_item;      // 48: properties "HstF" and "Itm"; 0 for the item of the target
    int m_value;              // 56: property "Val"
    unsigned char m_options;  // 60: property "F"; 1 silent, 2 in the level of the target
};

class CCopyHistoryLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CCopyHistoryLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    CHistoryItem m_first;  // 44: properties "SF" and "S1"
    unsigned int m_last;   // 52: property "S2"; the number in the same file
    CHistoryItem m_to;     // 56: properties "TF" and "T1"
};

class CLinkEventToGotoAnimationFrame : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToGotoAnimationFrame();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    float m_time;  // 44: property "Time"
};

class CPerformanceGroupLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CPerformanceGroupLinkEvent();
    virtual ~CPerformanceGroupLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    x_std::string m_name;  // 44: property "Name"
    int m_action;          // 48: property "A"
};

class CLinkEventToFinger : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToFinger();
    virtual ~CLinkEventToFinger();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_kind;              // 44: property "K"; 0 fingers the actor, 1 to 5 make it a special actor of the level
    unsigned int m_options;  // 48: property "F"; 1 the other way round
    x_std::string m_actor;   // 52: property "N"
    x_std::string m_level;   // 56: property "L"
};

class CLinkEventToNotify : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToNotify();
    virtual ~CLinkEventToNotify();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_kind;               // 44: property "K"
    float m_range;            // 48: property "V"
    x_std::string m_message;  // 52: property "M"
};

class CLinkEventToChangePath : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToChangePath();
    virtual ~CLinkEventToChangePath();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    unsigned int m_actions;  // 44: property "Do"; 2 changes the path, the rest moves the actor along it
    int m_node;              // 48: property "Node"; -1 for the last one
    x_std::string m_path;    // 52: property "New"
};

class CLinkEventToChangeCamera : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToChangeCamera();
    virtual ~CLinkEventToChangeCamera();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    unsigned int m_actions;      // 44: property "Do"
    int m_priority;              // 48: property "Pri"
    float m_weight;              // 52: property "Wt"
    float m_radii[4];            // 56: properties "FR1", "FR2", "FR3" and "FR4"
    float m_lowest;              // 72: property "FVL"
    float m_highest;             // 76: property "FVU"
    float m_fieldOfView;         // 80: property "TFV"
    float m_fieldOfViewTime;     // 84: property "FVCT"
    float m_roll;                // 88: property "RDT"; in degrees
    int m_rollDirection;         // 92: property "RDR"
    float m_rollTime;            // 96: property "RTM"
    float m_height;              // 100: property "AYO"
    int m_followOption;          // 104: property "TGTA"
    vector3 m_direction;         // 108: properties "FV3X", "FV3Y" and "FV3Z"
    float m_directionValues[3];  // 120: properties "FV3MB", "FV3MT" and "FV3MYO"
};

class CPortalLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CPortalLinkEvent();
    virtual ~CPortalLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    unsigned int m_actions;  // 44: property "Do"
};

class CLinkEventToChangeLevel : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToChangeLevel();
    virtual ~CLinkEventToChangeLevel();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    unsigned int m_actions;  // 44: property "Do"
    x_std::string m_level;   // 48: property "LN"
    x_std::string m_entry;   // 52: property "EN"
    unsigned int m_options;  // 56: property "F"
    int m_type;              // 60: property "Ty"
    int m_subtype;           // 64: property "Su"
};

class CActorGroupLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CActorGroupLinkEvent();
    virtual ~CActorGroupLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    unsigned int m_actions;  // 44: property "A"; 1 and 4 update, 2 and 8 stop, 1 and 16 show, 2 and 32 hide, 64, 128
    x_std::string m_group;   // 48: property "G"; the name of the target when empty
};

class CTimeWarpLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CTimeWarpLinkEvent();
    virtual ~CTimeWarpLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    float m_duration;  // 44: property "D"
    float m_change;    // 48: property "C"
    float m_offset;    // 52: property "O"
};

class CLinkEventToChangeController : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToChangeController();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_action;        // 44: property "TAct"
    int m_playerAction;  // 48: property "PAct"
    int m_controller;    // 52: property "CNum"; 0 for the one of the player
};

class CFocusLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CFocusLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_action;            // 44: property "A"; 0 focus, 1 no focus, 2-5 above, below, left, right, 6 and 7 the state
    unsigned int m_options;  // 48: property "F"; 1 keep the controller, 2 wrap, 4 a focus for each controller
    float m_tolerance;       // 52: property "mt"
    int m_controller;        // 56: property "CN"
};

class CLinkEventToMove : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToMove();
    virtual ~CLinkEventToMove();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    CMoveBehaviour::CMoveInfo m_move;  // 44
    x_std::string m_hotPoint;          // 88: property "HP"
};

class CVelocityLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CVelocityLinkEvent();
    virtual ~CVelocityLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_who;               // 44: property "Ac"; see SelectActor
    int m_target;            // 48: property "To"
    int m_kind;              // 52: property "P"; 0 straight, 1 an arc, 2 an arc with a time that follows from the distance
    float m_time;            // 56: property "T"
    float m_speed;           // 60: property "S"
    int m_space;             // 64: property "ok"; 0 level, 1 and 2 target
    vector3 m_offset;        // 68: properties "X", "Y" and "Z"
    unsigned int m_options;  // 80: property "F"; 1 turns the actor
};

class CLinkEventToTurn : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToTurn();
    virtual ~CLinkEventToTurn();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    CTurnBehaviour::CTurnInfo m_turn;  // 44
};

class CPublicSettingsLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CPublicSettingsLinkEvent();
    virtual ~CPublicSettingsLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    unsigned int m_on;   // 44: property "on"
    unsigned int m_off;  // 48: property "off"
};

class CMaterialLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CMaterialLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    x_std::string m_material;  // 44: property "MN"
    unsigned int m_actions;    // 48: property "A"
    float m_alpha;             // 52: property "Al"
    int m_frame;               // 56: property "fn"
};

class CLinkEventToChangeFog : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToChangeFog();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    unsigned int m_changes;  // 44: property "A"
    CFog m_fog;              // 48
};

class CLinkEventToProcessSound : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToProcessSound();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    unsigned int m_categories;  // 44: property "C"
    CEventValue m_volume;       // 48: properties "V" and "Fnc"
};

class CLinkEventToChangeSoundProperties : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToChangeSoundProperties();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_soundId;   // 44: property "Id"
    int m_variable;  // 48: property "Vr"
    int m_value;     // 52: property "Vl"
};

class CLinkEventToChangeKeySequence : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToChangeKeySequence();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    unsigned int m_changes;    // 44: property "A"
    x_std::string m_sequence;  // 48: property "S"
};

class CLinkEventRegisterToSpringManager : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventRegisterToSpringManager();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_springId;   // 44: property "Id"
    float m_mass;     // 48: property "Mass"
    float m_damping;  // 52: property "Damping"
};

class CVideoStreamLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CVideoStreamLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_action;              // 44: property "A"
    x_std::string m_fileName;  // 48: property "VN"
    CEventValue m_volume;      // 52: properties "V" and "Fnc"
};

class CCalculatorLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CCalculatorLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    CCalculator::CCompiledCalculation m_calculation;  // 44: property "F"
    int m_input;                                      // 52: property "x"
    CHistoryItem m_item;                              // 56: properties "hf" and "hi"
    int m_counter;                                    // 64: property "co"
    int m_channel;                                    // 68: property "ch"
};

class CWidgetLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CWidgetLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    x_std::string m_text;    // 44: property "w_t"
    CTextId m_textId;        // 48: properties "w_tmf" and "w_tmn"
    float m_letterWidth;     // 56: property "w_fsx"; -1 for no change
    float m_letterHeight;    // 60: property "w_fsy"
    int m_font;              // 64: property "w_fon"
    float m_alpha;           // 68: property "w_ba"; -1 for no change
    color m_background;      // 72: property "w_bc"
    color m_color;           // 76: property "w_fc"
    color m_shadowColor;     // 80: property "w_fbc"
    x_std::string m_sprite;  // 84: property "w_bm"
};

class CWidgetSubstitutionLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CWidgetSubstitutionLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    unsigned int m_actions;            // 44: property "A"
    CTextSubstitution m_substitution;  // 48
};

class CMemoryUnitLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CMemoryUnitLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    void SetActions(int action, const char* fileName);
    static void RemoveMemoryUnitCallbacks(CLevel* level);
    static void MemoryUnitCallback(CMemoryUnitData& data, const void* call);
    static const CProperty m_MemberProperties[];

    int m_source;              // 44: property "U"; 0 the unit below, 1 the value of a history
    int m_action;              // 48: property "A"
    int m_unit;                // 52: property "V"
    CHistoryItem m_item;       // 56: properties "hf" and "hi"; 0 for the one of the target
    x_std::string m_fileName;  // 64: property "FNam"
};

class CLinkEventLightningStrike : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventLightningStrike();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    x_std::string m_sourceHotPoint;  // 44: property "shpn"
    x_std::string m_targetHotPoint;  // 48: property "thpn"
    x_std::string m_swoosh;          // 52: property "pfn"
    float m_waveHeight;              // 56: property "sws"
    float m_spread;                  // 60: property "sv"; in degrees
    float m_length;                  // 64: property "sl"
    float m_lengthSpread;            // 68: property "slv"
    int m_minimumSteps;              // 72: property "mbf"
    int m_lifetime;                  // 76: property "lt"
    int m_minimumLifetime;           // 80: property "minsbl"
    int m_maximumLifetime;           // 84: property "maxsbl"
    int m_minimumNodes;              // 88: property "minsbns"
    int m_maximumNodes;              // 92: property "maxsbns"
    int m_hasBranches;               // 96: property "sb"
    int m_starts;                    // 100: property "turnon"
};

class CLanguageLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLanguageLinkEvent();
    virtual ~CLanguageLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    unsigned int m_actions;  // 44: property "A"
    int m_language;          // 48: property "L"
};

class CInstanceValueLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CInstanceValueLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_action;  // 44: property "A"; 1 set, 2 add, 3 toggle, 4 nothing, 5 reset all
    int m_value;   // 48: property "V"
};

class CLinkEventToSetSoundMode : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventToSetSoundMode();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_mode;            // 44: property "M"
    int m_function;        // 48: property "Fnc"
    int m_usesHeadphones;  // 52: property "HpA"
};

class CLinkEventMorphExpression : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CLinkEventMorphExpression();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    mutable int m_isPrepared;              // 44: the index is known and the times are in seconds
    x_std::string m_name;                  // 48: property "N"
    mutable CMorphExpressionData m_morph;  // 52
};

// GameCube only: the PS2 build has no class with this one property. INFERRED: the name
class CFollowingParticlesLinkEvent : public CLinkEvent {
public:
    static CLinkEvent* Make();
    CFollowingParticlesLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual int ParseProperty(CTextFileParser& parser);
    static const CProperty m_MemberProperties[];

    int m_action;  // 44: property "A"
};

#endif
