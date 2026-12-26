#ifndef GAME_MACHINE_PARTS_HPP
#define GAME_MACHINE_PARTS_HPP

// Machine parts: an actor that moves, turns or changes with the values ("channels") of another actor.
// Class, function and enum names are from the PS2 build; member names are descriptive or come from the property names in the level files.
#include "game/machine_output_types.hpp"

struct CProperty {
    const char* m_name;
    int m_kind;
    int m_offset;
    const float* m_scale;
};

class CTextFileParser {
public:
    int GetProperty(void* object, const CProperty* properties) __asm__("GetProperty__15CTextFileParserFPvPC9CProperty");

#define SLOT(n) virtual void Slot##n();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10)
    virtual int IsName(const char* name);
#undef SLOT
};

// x_std::safe_ptr<CActor>: a pointer that becomes 0 when the actor is deleted. The library has its functions.
class ActorRef {
public:
    ActorRef() __asm__("__t8safe_ptr1Z6CActor");
    ~ActorRef() __asm__("_._t8safe_ptr1Z6CActor");
    CActor* Link(CActor* actor) __asm__("link__t8safe_ptr1Z6CActorP6CActor");
    ActorRef& operator=(CActor* actor) {
        Link(actor);
        return *this;
    }
    CActor* operator->() const __asm__("__rf__17safe_ptrCFv");
    operator CActor*() const __asm__("__opP6CActor__Ct8safe_ptr1Z6CActor");

private:
    void* m_links[2];
    void* m_target; // 8
};

// A quaternion that can be made from angles or from a matrix
struct CRotation : quaternion {
    CRotation() {}
    CRotation(const quaternion& other) : quaternion(other) {}
    CRotation(const radian3& angles) {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        w = 1.0f;
        SetAngles(angles);
    }
    CRotation(const matrix4& matrix) { SetMatrix(matrix); }
    void Conjugate() { w = -w; }
    void SetAngles(const radian3& angles) __asm__("__ct__10quaternionFRC7radian3");
    void SetMatrix(const matrix4& matrix) __asm__("SetMatrix__10quaternionFRC7matrix4");
};
inline CRotation operator*(const quaternion& a, const quaternion& b) {
    CRotation product;
    product.w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    product.x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
    product.y = a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z;
    product.z = a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x;
    return product;
}
inline CRotation RotationOf(const CActor& actor) {
    if (actor.m_rotation.m_isQuaternion)
        return actor.m_rotation.m_quaternion;
    return CRotation(actor.m_rotation.m_angles);
}

// value = envelope(FE, (scale time) * (A * ChannelValue(ChA) + B * ChannelValue(ChB)))
class CMachinePartFormula {
public:
    enum InputChannelType {
        kInZero, kInOne,
        kInX, kInY, kInZ,                               // 2: position, relative to where the actor started
        kInLocalX, kInLocalY, kInLocalZ,                // 5: the same along the actor's own axes
        kInAngleX, kInAngleY, kInAngleZ,                // 8: degrees, from -180 to 180
        kInSpinX, kInSpinY, kInSpinZ,                   // 11: degrees per second
        kInScale, kInScaleY, kInScaleZ, kInScaleX,      // 14
        kInAnimationMultiplier,                         // 18
        kInAlpha,                                       // 19
        kInHasPassenger,                                // 20: 1 or 0
        kInPhase,                                       // 21: of the formula, from 0 to 1
        kInVelocityX, kInVelocityY, kInVelocityZ,       // 22
        kInLocalVelocityX, kInLocalVelocityY, kInLocalVelocityZ, // 25
        kInAngularVelocityX, kInAngularVelocityY, kInAngularVelocityZ, // 28: degrees per second
        kInLeftStickX, kInLeftStickY, kInRightStickX, kInRightStickY, // 31
        kInClockRate,                                   // 35
        kInFractionOfDay, kInFractionOfHour, kInFractionOfMinute, // 36
        kInFogThickness, kInFogNearest, kInFogFarthest, // 39
        kInFogRed, kInFogGreen, kInFogBlue,             // 42
        kInStrength,                                    // 45
        kInRed, kInGreen, kInBlue,                      // 46
        kInVolume1, kInVolume2, kInPitch1, kInPitch2,   // 49
        kInSpeed,                                       // 53
        kInSignedAngleX, kInSignedAngleY, kInSignedAngleZ, // 54: like 8 to 10, kept in the range again
        kInTuning24, kInTuning28, kInTuning32,          // 57
        kInHealth,                                      // 60
        kInRumble,                                      // 61
        kInWorldX, kInWorldY, kInWorldZ,                // 62: position in the level
        kInSoundCategory0, kInSoundCategory1, kInSoundCategory2, kInSoundCategory3, kInSoundCategory4, kInSoundCategory5, // 65
        kInTuning0, kInTuning4, kInTuning8, kInTuning12, kInTuning16, kInTuning20 // 71
    };
    enum OutputChannelType {
        kNone,
        kX, kY, kZ,                                     // 1: position in the level
        kLocalX, kLocalY, kLocalZ,                      // 4: position along the actor's own axes
        kAngleX, kAngleY, kAngleZ,                      // 7: degrees
        kSpinX, kSpinY, kSpinZ,                         // 10: degrees per second
        kScaleX, kScaleY, kScaleZ, kScale,              // 13
        kAnimationMultiplier,                           // 17
        kAlpha,                                         // 18
        kVelocityX, kVelocityY, kVelocityZ,             // 19
        kLocalVelocityX, kLocalVelocityY, kLocalVelocityZ, // 22
        kAngularVelocityX, kAngularVelocityY, kAngularVelocityZ, // 25: degrees per second
        kClockRate,                                     // 28
        kFractionOfDay,                                 // 29
        kChannel30, kChannel31,
        kFogThickness, kFogNearest, kFogFarthest,       // 32
        kFogRed, kFogGreen, kFogBlue, kFogGray,         // 35
        kStrength,                                      // 39
        kRed, kGreen, kBlue, kGray,                     // 40
        kVolume1, kVolume2, kPitch1, kPitch2,           // 44
        kSpeed,                                         // 48
        kTuning24, kTuning28, kTuning32,                // 49
        kHealth,                                        // 52
        kRumble,                                        // 53
        kMoveX, kMoveY, kMoveZ,                         // 54: like 1 to 3, for an actor that collides
        kSoundCategory0, kSoundCategory1, kSoundCategory2, kSoundCategory3, kSoundCategory4, kSoundCategory5, // 57
        kTuning0, kTuning4, kTuning8, kTuning12, kTuning16, kTuning20, // 63
        kChannelCount
    };
    // How to use the value on the target. kSet replaces the value of the channel, all others add to it.
    enum ApplyType { kApplyType0, kAdd, kSet, kOnlyPositive, kOnlyNegative };

    // One of the two parts of the sum
    struct CTerm {
        CTerm() : m_channel(kInZero), m_scale(0.0f), m_envelopes(0) {}
        InputChannelType m_channel; // 0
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
        void Start() {
            if (m_type != kNone)
                Restart();
        }

        int m_type;     // 0
        float m_size;   // 4
        float m_period; // 8
        float m_time;   // 12: in this period
        int m_count;    // 16: periods that are over
        float m_growth; // 20
    };

    CMachinePartFormula();
    float Update(float dt);
    // Input channels. The first function gives values relative to a position and to angles.
    float ChannelValue(const CActor& actor, InputChannelType channel, const vector3& position, const radian3& angles) const;
    static float ChannelValue(const CActor& actor, InputChannelType channel);
    float Value(const CActor& actor, const vector3& position, const radian3& angles, float dt) const;
    void ApplyValue(float value, CActor& actor, const vector3& position) const;
    // Output channels
    static float ChannelValue(const CActor& actor, OutputChannelType channel);
    static void SetChannel(CActor& actor, OutputChannelType channel, float value);
    static void AddToChannel(CActor& actor, OutputChannelType channel, float value);
    static void AddToChannel(CActor& actor, OutputChannelType channel, float value, float minimum, float maximum);
    int ParseProperty(CTextFileParser& parser);
    void StartEnvelopes() {
        for (int i = 0; i < 3; i++)
            m_envelopes[i].Start();
    }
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

    static const int s_isAngle[kChannelCount]; // for each output channel

    // The new value of a channel, like Applied() below, but these two read the limits only when they need them.
    float AppliedTo(float number, float value, bool isSet) const {
        if (isSet) {
            if (m_minimum < m_maximum)
                return Clamp(value, m_minimum, m_maximum);
            return value;
        }
        if (m_minimum < m_maximum)
            return Clamp(number + value, m_minimum, m_maximum);
        return number + value;
    }
    void ApplyTo(float& number, float value, bool isSet) const {
        if (isSet) {
            if (m_minimum < m_maximum)
                number = Clamp(value, m_minimum, m_maximum);
            else
                number = value;
        } else {
            if (m_minimum < m_maximum)
                number = Clamp(number + value, m_minimum, m_maximum);
            else
                number = number + value;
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
        kWheelToRod,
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
    float m_rodLength;              // 252
};

#endif
