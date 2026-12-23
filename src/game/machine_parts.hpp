#ifndef GAME_MACHINE_PARTS_HPP
#define GAME_MACHINE_PARTS_HPP

// Machine parts: an actor that moves, turns or changes with the values ("channels") of another actor.
// Class, function and enum names are from the PS2 build; member names are descriptive or come from the property names in the level files.
#include "game/actor_parts.hpp"
#include "game/actor_ref.hpp"

typedef vector3 radian3; // three angles in radians
struct CCollisionSubspace;

// Member functions of CActor that other units do not declare
vector3 WorldPosition(const CActor& actor, const vector3& position) __asm__("WorldPosition__6CActorCFRC7vector3");
void Move(CActor& actor, CCollisionSubspace& space) __asm__("Move__6CActorFR18CCollisionSubspace");

struct matrix4 {
    vector3 Position() const { return vector3(m_values[12], m_values[13], m_values[14]); }
    float m_values[16];
};

// value = envelope(FE, (scale time) * (A * ChannelValue(ChA) + B * ChannelValue(ChB)))
class CMachinePartFormula {
public:
    // How to use the value on the target
    enum ApplyType { kSet, kAdd, kAddWithin, kOnlyPositive, kOnlyNegative };

    // One of the two parts of the sum
    struct CTerm {
        CTerm() : m_channel(0), m_scale(0.0f), m_envelopes(0) {}
        int m_channel;   // 0
        float m_scale;   // 4
        int m_envelopes; // 8: flags
    };

    // Changes a value over time
    class CEnvelope {
    public:
        enum Type {
            kNone,
            kScale,
            kRampUp,
            kSawtooth,
            kEaseUp,
            kSineOfValue,
            kSineOfTime,
            kCosineOfValue,
            kCosineOfTime,
            kGrow,
            kAbsolute,
            kRandom
        };

        CEnvelope() : m_type(0), m_size(0.0f), m_period(0.0f), m_time(0.0f), m_count(0), m_growth(0.0f) {}
        float Value(float value, float dt) const;
        void Restart() {
            m_time = 0.0f;
            if (m_type == kGrow)
                m_growth = 1.0f;
        }

        int m_type;     // 0
        float m_size;   // 4
        float m_period; // 8
        float m_time;   // 12: in this period
        int m_count;    // 16: periods that are over
        float m_growth; // 20
    };

    CMachinePartFormula();
    void Update(float dt);
    // Input channels. The first function gives values relative to a position and to angles.
    float ChannelValue(const CActor& actor, int channel, const vector3& position, const radian3& angles) const;
    float ChannelValue(const CActor& actor, int channel) const;
    float Value(const CActor& actor, const vector3& position, const radian3& angles, float dt) const;
    void ApplyValue(float value, CActor& actor, const vector3& position) const;
    int ParseProperty(CTextFileParser& parser);
    void ApplyEnvelopes(float& value, const int& envelopes, float dt) const {
        if (envelopes) {
            if (envelopes & 1)
                value = m_envelopes[0].Value(value, dt);
            if (envelopes & 2)
                value = m_envelopes[1].Value(value, dt);
            if (envelopes & 4)
                value = m_envelopes[2].Value(value, dt);
        }
    }

    CTerm m_a;                // 0: "ChA", "A", "AE"
    CTerm m_b;                // 12: "ChB", "B", "BE"
    float m_sineScale;        // 24: "S"
    int m_scalesByTime;       // 28: "ScTi"
    int m_envelopes32;        // 32: "FE", of the sum
    float m_timeLeft;         // 36: "T"
    int m_flags;              // 40: "PF"
    float m_period;           // 44: "P"
    float m_phase;            // 48: from 0 to 1 in each period
    int m_targetChannel;      // 52: "TaCh"
    int m_applyType;          // 56: "App"
    float m_minimum;          // 60: "Min"
    float m_maximum;          // 64: "Max"
    CEnvelope m_envelopes[3]; // 68: "E1", "E2", "E3"
};

class CMachineConnection {
public:
    enum ConnectionType {
        kChannel,
        kWeld,
        kFollow,
        kType3,
        kType4,
        kWheelToRodToWheel,
        kWheelToRodToPiston
    };

    CMachineConnection();
    ~CMachineConnection();
    static void ConnectMachineParts(CActor& source, CActor& target, int sourcePoint, int targetPoint, int type,
                                    const CMachinePartFormula& formula);
    void Update();
    vector3 SourceConnectPoint() const;
    vector3 TargetConnectPoint() const;

private:
    void ApplyWeldConnection();
    void ApplyWheelToRodToWheelConnection();
    void ApplyWheelToRodToPistonConnection();

    int m_type;                    // 0
    vector3 m_sourcePosition;      // 4: after the last update
    radian3 m_sourceAngles;        // 16: after the last update
    vector3 m_targetPosition;      // 28: after the last update
    vector3 m_offset;              // 40: of the target, in the space of the source
    quaternion m_rotation;         // 52: of the target, in the space of the source
    CMachinePartFormula m_formula; // 68
    ActorRef m_target;             // 208
    ActorRef m_source;             // 220
    int m_sourcePoint;             // 232: hot point, or -1
    int m_targetPoint;             // 236: hot point, or -1
    vector3 m_connectPoint;        // 240: in the space of the actor without a hot point
    float m_value252;              // 252
};

#endif
