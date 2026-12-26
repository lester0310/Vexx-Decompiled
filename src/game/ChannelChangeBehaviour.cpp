// Vexx (GJXP51) - CChannelChangeBehaviour: changes one channel (a number such as an angle or a size) of an actor over time
// INFERRED: the file name, from the class.
// Range: 0x8010163C - 0x80101EA0 (2148 bytes, 9 functions)
//
// Owns .rodata 0x8026BF44-0x8026C074, so its constants must stay literals.
#pragma interface
#include "game/behaviour.hpp"

extern "C" {
extern const int lbl_8026C3AC[];       // for each channel: is it an angle?
float x_sin__Ff(float);
float x_cos__Ff(float);
float x_MinAngleDiff__Fff(float to, float from);

float GetChannel(CActor* actor, int channel) __asm__("ChannelValue__19CMachinePartFormulaFRC6CActorQ219CMachinePartFormula17OutputChannelType");
void SetChannel(CActor* actor, int channel, float value) __asm__("SetChannel__19CMachinePartFormulaFR6CActorQ219CMachinePartFormula17OutputChannelTypef");
void AddToChannel(CActor* actor, int channel, float value) __asm__("AddToChannel__19CMachinePartFormulaFR6CActorQ219CMachinePartFormula17OutputChannelTypef");
void AddToChannelWithin(CActor* actor, int channel, float value, float minimum, float maximum) __asm__("AddToChannel__19CMachinePartFormulaFR6CActorQ219CMachinePartFormula17OutputChannelTypefff");
}

// What to change, and how
class CChangeInfo {
public:
    enum Kind { kSet, kAdd, kScale };
    enum Curve { kLinear, kCosine, kSquare, kInverseSquare, kBounce };

    CChangeInfo();
    // The same values, for an object that gets others at once
    CChangeInfo(int)
        : m_kind(0), m_channel(0), m_target(0), m_value(0.0f), m_minimum(0.0f), m_maximum(0.0f), m_duration(0.0f), m_curve(0),
          m_bounce(0.0f) {}
    virtual int ParseProperty(CTextFileParser& parser);

    int m_kind;       // 0
    int m_channel;    // 4
    int m_target;     // 8
    float m_value;    // 12
    float m_minimum;  // 16
    float m_maximum;  // 20
    float m_duration; // 24
    int m_curve;      // 28
    float m_bounce;   // 32
    float m_applied;  // 36
};

class CChannelChangeBehaviour : public CBehaviour {
public:
    CChannelChangeBehaviour(const CChangeInfo& info);
    virtual ~CChannelChangeBehaviour();
    virtual void Start();
    virtual void Stop();
    virtual void End();
    virtual void Update(float dt);

private:
    CChangeInfo m_info; // 28
    float m_start;      // 72
};

inline float CosineBlend(float from, float to, float fraction) {
    return from + (1.0f - x_cos__Ff(fraction * 3.1415927f)) * 0.5f * (to - from);
}
inline float SquareBlend(float from, float to, float fraction) { return from + (to - from) * (fraction * fraction); }
inline float InverseSquareBlend(float from, float to, float fraction) {
    return from + (to - from) * (1.0f - (fraction - 1.0f) * (fraction - 1.0f));
}
// Falls from 1 to 0 in the first tenth of the time, then swings around 0 until the time is over.
inline float Bounce(float time, float duration, float strength) {
    const float fallPart = 0.1f;
    float swing = strength <= 0.0f ? 5.0f : strength * 5.0f;
    float fallTime = duration * fallPart;
    float value;
    if (time <= fallTime) {
        if (time <= 0.0f)
            value = 1.0f;
        else
            value = x_cos__Ff(time * 1.5707964f / fallTime);
    } else if (time >= duration) {
        value = 0.0f;
    } else {
        float swingTime = duration - fallTime;
        float speed = 6.2831855f / (2.0f * swingTime / 5.0f);
        float size = -1.0f / speed;
        value = size * x_sin__Ff(speed * (time - fallTime));
        value *= (swing * (duration - time) / swingTime);
    }
    return value;
}

CChannelChangeBehaviour::CChannelChangeBehaviour(const CChangeInfo& info) : CBehaviour(0, 0), m_info(0) {
    m_info = info;
    m_start = 0.0f;
}

// Property names, type (8 = integer, 13 = float, 14 = name from a list), field offset and unit scale
extern const CProperty MemberProperties__Q223CChannelChangeBehaviour11CChangeInfo[] = {
    {"TaCh", 14, 4, 0},  // m_channel
    {"App", 14, 0, 0},   // m_kind
    {"V", 13, 12, 0},    // m_value
    {"T", 8, 8, 0},      // m_target
    {"Min", 13, 16, 0},  // m_minimum
    {"Max", 13, 20, 0},  // m_maximum
    {"Time", 13, 24, 0}, // m_duration
    {"C", 14, 28, 0},    // m_curve
    {"CvM", 13, 32, 0},  // m_bounce
    {0, 0, 0, 0},
};

void CChannelChangeBehaviour::Update(float dt) {
    CBehaviour::Update(dt);
    CActor* actor = m_actor;
    float fraction = m_time / m_info.m_duration;
    bool isDone = m_info.m_duration - m_time <= 0.001f;

    switch (m_info.m_kind) {
    case CChangeInfo::kSet: {
        float value;
        if (isDone) {
            value = m_info.m_value;
        } else {
            float change;
            if (lbl_8026C3AC[m_info.m_channel])
                change = x_MinAngleDiff__Fff(m_info.m_value * 0.017453292f, m_start * 0.017453292f) * 57.295776f;
            else
                change = m_info.m_value - m_start;
            switch (m_info.m_curve) {
            case CChangeInfo::kLinear:
                value = m_start + fraction * change;
                break;
            case CChangeInfo::kCosine:
                value = m_start + CosineBlend(0.0f, change, fraction);
                break;
            case CChangeInfo::kSquare:
                value = m_start + SquareBlend(0.0f, change, fraction);
                break;
            case CChangeInfo::kInverseSquare:
                value = m_start + InverseSquareBlend(0.0f, change, fraction);
                break;
            case CChangeInfo::kBounce:
                value = m_start + change * (1.0f - Bounce(m_time, m_info.m_duration, m_info.m_bounce));
                break;
            default:
                value = 0.0f;
                break;
            }
        }
        SetChannel(actor, m_info.m_channel, value);
        break;
    }
    case CChangeInfo::kAdd: {
        float value;
        if (isDone) {
            value = m_info.m_value;
        } else {
            switch (m_info.m_curve) {
            case CChangeInfo::kLinear:
                value = fraction * m_info.m_value;
                break;
            case CChangeInfo::kCosine:
                value = CosineBlend(0.0f, m_info.m_value, fraction);
                break;
            case CChangeInfo::kSquare:
                value = SquareBlend(0.0f, m_info.m_value, fraction);
                break;
            case CChangeInfo::kInverseSquare:
                value = InverseSquareBlend(0.0f, m_info.m_value, fraction);
                break;
            case CChangeInfo::kBounce:
                value = m_info.m_value * (1.0f - Bounce(m_time, m_info.m_duration, m_info.m_bounce));
                break;
            default:
                value = 0.0f;
                break;
            }
        }
        value -= m_info.m_applied;
        m_info.m_applied += value;
        if (m_info.m_minimum < m_info.m_maximum)
            AddToChannelWithin(actor, m_info.m_channel, value, m_info.m_minimum, m_info.m_maximum);
        else
            AddToChannel(actor, m_info.m_channel, value);
        break;
    }
    case CChangeInfo::kScale: {
        float value = GetChannel(actor, m_info.m_channel) * m_info.m_value;
        if (m_info.m_minimum < m_info.m_maximum)
            SetChannel(actor, m_info.m_channel, value);
        else
            SetChannel(actor, m_info.m_channel, value);
        break;
    }
    }
    if (isDone)
        End();
}

// A message of an inline function, not used in this build.
extern const char lbl_8026C044[] = "Blocking on an async load for CRC=%x.\n";

CChangeInfo::CChangeInfo()
    : m_kind(0), m_channel(0), m_target(0), m_value(0.0f), m_minimum(0.0f), m_maximum(0.0f),
      m_duration(0.0f), m_curve(0), m_bounce(0.0f) {}

CChannelChangeBehaviour::~CChannelChangeBehaviour() {}

void CChannelChangeBehaviour::Start() {
    CBehaviour::Start();
    m_start = GetChannel(m_actor, m_info.m_channel);
    m_info.m_applied = 0.0f;
}

void CChannelChangeBehaviour::Stop() { CBehaviour::Stop(); }

void CChannelChangeBehaviour::End() { CBehaviour::End(); }

int CChangeInfo::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, MemberProperties__Q223CChannelChangeBehaviour11CChangeInfo)) {
        found = 1;
        if (parser.IsName("TaCh"))
            m_channel++;
    }
    return found;
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026C074[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026C0A0[] = "OS HALTED in DebugHalt()\n";
}
