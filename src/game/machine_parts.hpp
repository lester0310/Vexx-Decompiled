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
    void SetMatrix(const matrix4& matrix) __asm__("fn_802455A8");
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
    void Update(float dt);
    // Input channels. The first function gives values relative to a position and to angles.
    float ChannelValue(const CActor& actor, int channel, const vector3& position, const radian3& angles) const;
    float ChannelValue(const CActor& actor, int channel) const;
    float Value(const CActor& actor, const vector3& position, const radian3& angles, float dt) const;
    void ApplyValue(float value, CActor& actor, const vector3& position) const;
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
