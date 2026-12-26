#ifndef GAME_PREDEFINED_LINK_EVENTS_HPP
#define GAME_PREDEFINED_LINK_EVENTS_HPP
// The class tables and destructors are linked from the retail data, not emitted here.
#pragma interface
// The link events that every level can use: what a link does with an actor when its cause happens. Class and method names are from the PS2 build. The
// members are described by the property tables of the classes; their names are ours.
#include "game/x_std_string.hpp"
#include "game/actor.hpp"
#include "game/collision_record.hpp"
#include "game/general_clock.hpp"
#include "game/property_parser.hpp"
#include "game/sound_info.hpp"

extern "C" float x_frand__Fff(float low, float high);
#include "game/link_event.hpp"

class CTimerLinkEvent : public CLinkEvent {
public:
    enum Action { kSet, kStop, kAdd, kSubtract, kAtLeast, kAtMost };  // INFERRED: the names

    virtual void Apply(CActor* first, CActor* source, CActor* target) const;

    int m_action;     // 44: property "A"
    float m_seconds;  // 48: property "T"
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

    CLinkEventToPlaySound();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);
    void DoApply(CSounds* sounds, CLevel* level, CActor* actor) const;

    static int m_TotalSoundEvents[2];  // now, and the highest number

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
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;

    int m_who;                    // 44: property "SpTa"; 2 selects the first player
    x_std::string m_oldMode;      // 48: property "Old"
    x_std::string m_newMode;      // 52: property "New"
    int m_usesParent;             // 56: property "UseP"
    x_std::string m_defaultMode;  // 60: property "DefM"
};

class CLinkEventToChangeCounter : public CLinkEvent {
public:
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;

    int m_action;   // 44: property "A"
    int m_counter;  // 48: property "N"; 0 selects all counters
    int m_value;    // 52: property "V"
};

class CLinkEventToChangeTimeOfDay : public CLinkEvent {
public:
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;

    int m_action;     // 44: property "A"
    int m_days;       // 48: property "D"
    int m_hours;      // 52: property "H"
    int m_minutes;    // 56: property "M"
    float m_seconds;  // 60: property "S"
};

class CLinkEventToDisconnectChannels : public CLinkEvent {
public:
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;

    unsigned int m_actions;  // 44: property "Co"
    int m_channel;           // 48: property "Ch"; 0 for all
};

#endif
