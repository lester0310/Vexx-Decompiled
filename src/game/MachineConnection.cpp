// Vexx (GJXP51) - CMachinePartFormula and CMachineConnection: machine parts that drive other actors
// INFERRED: the file name, from the class.
#pragma interface
#include "game/machine_parts.hpp"

extern "C" float x_frand__Fff(float low, float high);

// Room for the collisions that a movement finds
struct CCollisionSubspace {
    struct CActors {
        CActors() {
            m_first = m_items;
            m_last = m_first;
            m_end = m_first + 1000;
        }
        CActor** m_first;
        CActor** m_last;
        CActor** m_end;
        CActor* m_items[1000];
    };
    vector3 m_low;    // 0
    vector3 m_high;   // 12
    CActors m_actors; // 24
};

inline void Clear(vector3& v) { v.x = v.y = v.z = 0.0f; }
inline void Clear(radian3& v) {
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
}

inline void RemoveAlong(vector3& v, const vector3& axis) { v -= axis * Dot(v, axis); }
inline bool IsBetween(float value, float low, float high) { return value >= low && value <= high; }

inline void SetIdentity(quaternion& q) {
    q.x = q.y = q.z = 0.0f;
    q.w = 1.0f;
}

// Constant of a function that the original linker removed; nothing reads it.
extern const float lbl_8026C390 = 0.0f;

CMachineConnection::CMachineConnection() {
    m_type = 0;
    Clear(m_sourcePosition);
    Clear(m_targetPosition);
    Clear(m_sourceAngles);
    Clear(m_offset);
    m_target = 0;
    m_source = 0;
    m_sourcePoint = -1;
    m_targetPoint = -1;
    m_rodLength = 0.0f;
    Clear(m_connectPoint);
}

// The property table of CMachineConnection, which is empty. Nothing reads it.
extern const CProperty lbl_8026C398[] = {{0, 0, 0, 0}};

CMachinePartFormula::CMachinePartFormula() {
    m_timeLeft = 0.0f;
    m_sineScale = 0.0f;
    m_scalesByTime = 0;
    m_flags = 0;
    m_envelopes32 = 0;
    m_period = 0.0f;
    m_phase = 0.0f;
    m_targetChannel = 0;
    m_applyType = 0;
    m_minimum = 0.0f;
    m_maximum = 0.0f;
}

const int CMachinePartFormula::s_isAngle[kChannelCount] = {
    0,
    0, 0, 0, // kX
    0, 0, 0, // kLocalX
    1, 1, 1, // kAngleX, kAngleY, kAngleZ
};

float CMachinePartFormula::CEnvelope::Value(float value, float dt) const {
    float result;
    switch (m_type) {
    case kScale:
        result = m_size * value * dt;
        break;
    case kRampUp:
        result = m_size * value;
        if (m_count == 0)
            result *= m_time / m_period;
        break;
    case kSawtooth: {
        float part = m_time / m_period;
        result = m_size * value * part;
        break;
    }
    case kEaseUp:
        result = m_size * value;
        if (m_count == 0) {
            float part = m_time / m_period;
            result *= part * (2.0f - part);
        }
        break;
    case kSineOfValue:
        result = m_size * x_sin__Ff(value * 0.017453292f);
        break;
    case kSineOfTime:
        result = m_size * value * x_sin__Ff(m_time * 6.2831855f / m_period);
        break;
    case kCosineOfValue:
        result = m_size * x_cos__Ff(value * 0.017453292f);
        break;
    case kCosineOfTime:
        result = m_size * value * x_cos__Ff(m_time * 6.2831855f / m_period);
        break;
    case kGrow:
        result = m_growth * value;
        break;
    case kAbsolute:
        result = m_size * Absolute(value);
        break;
    case kRandom:
        result = m_size * value * x_frand__Fff(0.0f, 1.0f);
        break;
    case kNone:
    default:
        result = value;
        break;
    }
    return result;
}

float CMachinePartFormula::Update(float dt) {
    if (m_timeLeft > 0.0f) {
        float before = m_timeLeft;
        m_timeLeft -= dt;
        if (m_timeLeft <= 0.0f) {
            dt = before;
            m_timeLeft = -1.0f;
        }
    }
    if (m_period != 0.0f) {
        m_phase += dt / m_period;
        while (m_phase >= 1.0f)
            m_phase -= 1.0f;
    }
    for (int i = 0; i < 3; i++) {
        CEnvelope& envelope = m_envelopes[i];
        if (envelope.m_type) {
            bool isOver = false;
            envelope.m_time += dt;
            if (envelope.m_period > 0.0f) {
                while (envelope.m_time > envelope.m_period) {
                    envelope.m_count++;
                    envelope.m_time -= envelope.m_period;
                    isOver = true;
                }
            }
            if (isOver)
                envelope.Restart();
            if (envelope.m_type == CEnvelope::kGrow)
                envelope.m_growth *= envelope.m_size;
        }
    }
    return dt;
}

// Property names, type (4 = flags, 8 = integer, 13 = float, 14 = name from a list), field offset and unit scale
extern const CProperty MemberProperties__19CMachinePartFormula[] = {
    {"T", 13, 36, 0},    // m_timeLeft
    {"PF", 14, 40, 0},   // m_flags
    {"FE", 4, 32, 0},    // m_envelopes32
    {"AE", 4, 8, 0},     // m_a.m_envelopes
    {"BE", 4, 20, 0},    // m_b.m_envelopes
    {"Min", 13, 60, 0},  // m_minimum
    {"Max", 13, 64, 0},  // m_maximum
    {"A", 13, 4, 0},     // m_a.m_scale
    {"B", 13, 16, 0},    // m_b.m_scale
    {"S", 13, 24, 0},    // m_sineScale
    {"ScTi", 8, 28, 0},  // m_scalesByTime
    {"TaCh", 14, 52, 0}, // m_targetChannel
    {"App", 14, 56, 0},  // m_applyType
    {"ChA", 14, 0, 0},   // m_a.m_channel
    {"ChB", 14, 12, 0},  // m_b.m_channel
    {"P", 13, 44, 0},    // m_period
    {"E1", 14, 68, 0},   // m_envelopes[0]
    {"E1M", 13, 72, 0},
    {"E1P", 13, 76, 0},
    {"E2", 14, 92, 0}, // m_envelopes[1]
    {"E2M", 13, 96, 0},
    {"E2P", 13, 100, 0},
    {"E3", 14, 116, 0}, // m_envelopes[2]
    {"E3M", 13, 120, 0},
    {"E3P", 13, 124, 0},
    {0, 0, 0, 0},
};

inline float ToDegrees(float radians) { return radians * 57.295776f; }
inline float ToRadians(float degrees) { return degrees * 0.017453292f; }
// Between seconds per turn and degrees per second
inline float SpeedOfPeriod(float period) { return period == 0.0f ? 0.0f : 360.0f / period; }

// A zero vector stays zero.
inline void SetLength(vector3& v, float length) {
    float current = v.Length();
    float scale = current > 0.0f ? length / current : 0.0f;
    v *= scale;
}
// Sound categories count from 1 here and from 0 in the library.
inline void SetModulatorValue(int category, float value) {
    value = Clamp(value, 0.0f, 1.0f);
    AAA_CategorySetModulatorValue(category - 1, 0, value);
}
// Keeps an angle in a range that may cross zero. A range without a size does not limit it.
inline float ClampAngle(float angle, float low, float high) {
    if (low >= high)
        return angle;
    if (low >= 0.0f)
        return Clamp(x_ModAngle__Ff(angle), low, high);
    if (high <= 0.0f) {
        float negative = x_ModAngle__Ff(angle);
        if (negative != 0.0f)
            negative -= 6.2831855f;
        return Clamp(negative, low, high);
    }
    float signedAngle = x_ModAngle2__Ff(angle);
    float signedLow = x_ModAngle2__Ff(low);
    float signedHigh = x_ModAngle2__Ff(high);
    return Clamp(signedAngle, signedLow, signedHigh);
}
// Radians for the angle, degrees for the change and the limits
inline float AddToAngle(float angle, float change, float low, float high) {
    return ClampAngle(angle + ToRadians(change), ToRadians(low), ToRadians(high));
}
inline void AddWithin(float& number, float change, float low, float high) { number = Clamp(number + change, low, high); }
// Changes the part of a vector that is along a direction
inline void AddAlong(vector3& v, const vector3& direction, float change, float low, float high) {
    float along = Dot(v, direction);
    v += direction * (Clamp(along + change, low, high) - along);
}
inline float ModulatorValue(int category) {
    float value;
    AAA_CategoryGetModulatorValue(category - 1, 0, &value);
    return value;
}

float CMachinePartFormula::ChannelValue(const CActor& actor, OutputChannelType channel) {
    float value = 0.0f;
    switch (channel) {
    case kNone:
        break;
    case kX:
        value = actor.Position().x;
        break;
    case kY:
        value = actor.Position().y;
        break;
    case kZ:
        value = actor.Position().z;
        break;
    case kLocalX:
        value = 0.0f;
        break;
    case kLocalY:
        value = 0.0f;
        break;
    case kLocalZ:
        value = 0.0f;
        break;
    case kAngleX:
        value = ToDegrees(actor.Angles().x);
        break;
    case kAngleY:
        value = ToDegrees(actor.Angles().y);
        break;
    case kAngleZ:
        value = ToDegrees(actor.Angles().z);
        break;
    case kSpinX:
        value = SpeedOfPeriod(actor.SpinPeriodX());
        break;
    case kSpinY:
        value = SpeedOfPeriod(actor.SpinPeriodY());
        break;
    case kSpinZ:
        value = SpeedOfPeriod(actor.SpinPeriodZ());
        break;
    case kScaleX:
        value = actor.Scale().x;
        break;
    case kScaleY:
        value = actor.Scale().y;
        break;
    case kScaleZ:
        value = actor.Scale().z;
        break;
    case kScale:
        value = actor.Scale().x;
        break;
    case kAnimationMultiplier:
        value = actor.AnimationMultiplier();
        break;
    case kAlpha:
        value = actor.Alpha();
        break;
    case kVelocityX:
        value = actor.Velocity().x;
        break;
    case kVelocityY:
        value = actor.Velocity().y;
        break;
    case kVelocityZ:
        value = actor.Velocity().z;
        break;
    case kLocalVelocityX:
        value = Dot(actor.Velocity(), actor.XAxisInWorld());
        break;
    case kLocalVelocityY:
        value = Dot(actor.Velocity(), actor.YAxisInWorld());
        break;
    case kLocalVelocityZ:
        value = Dot(actor.Velocity(), actor.ZAxisInWorld());
        break;
    case kAngularVelocityX:
        value = ToDegrees(actor.m_angularPhysics->m_velocity.x);
        break;
    case kAngularVelocityY:
        value = ToDegrees(actor.m_angularPhysics->m_velocity.y);
        break;
    case kAngularVelocityZ:
        value = ToDegrees(actor.m_angularPhysics->m_velocity.z);
        break;
    case kClockRate:
        value = actor.m_level->m_clockRate;
        break;
    case kFractionOfDay:
        value = actor.m_level->m_clock->FractionOfDay();
        break;
    case kChannel30:
        value = 0.0f;
        break;
    case kChannel31:
        value = 0.0f;
        break;
    case kFogThickness:
        value = actor.m_level->m_properties.m_fog.m_thickness;
        break;
    case kFogNearest:
        value = actor.m_level->m_properties.m_fog.m_nearest;
        break;
    case kFogFarthest:
        value = actor.m_level->m_properties.m_fog.m_farthest;
        break;
    case kFogRed:
        value = actor.m_level->m_properties.m_fog.m_red;
        break;
    case kFogGreen:
        value = actor.m_level->m_properties.m_fog.m_green;
        break;
    case kFogBlue:
        value = actor.m_level->m_properties.m_fog.m_blue;
        break;
    case kFogGray:
        value = actor.m_level->m_properties.m_fog.m_red;
        break;
    case kStrength:
        value = actor.Strength();
        break;
    case kRed:
        value = actor.Color().r;
        break;
    case kGreen:
        value = actor.Color().g;
        break;
    case kBlue:
        value = actor.Color().b;
        break;
    case kGray:
        value = actor.Color().r;
        break;
    case kVolume1:
        value = actor.m_sounds ? actor.m_sounds->GetVolume(1) : 0.0f;
        break;
    case kVolume2:
        value = actor.m_sounds ? actor.m_sounds->GetVolume(2) : 0.0f;
        break;
    case kPitch1:
        value = actor.m_sounds ? actor.m_sounds->GetPitch(1) : 0.0f;
        break;
    case kPitch2:
        value = actor.m_sounds ? actor.m_sounds->GetPitch(2) : 0.0f;
        break;
    case kSpeed:
        value = actor.VelocityOutOfLine().Length();
        break;
    case kTuning24:
        value = actor.m_level->m_tuning->m_vector24.x;
        break;
    case kTuning28:
        value = actor.m_level->m_tuning->m_vector24.y;
        break;
    case kTuning32:
        value = actor.m_level->m_tuning->m_vector24.z;
        break;
    case kHealth:
        value = actor.Health();
        break;
    case kRumble:
        value = _g_Game->m_controllers->m_rumbleIntensity;
        break;
    case kMoveX:
        value = actor.Position().x;
        break;
    case kMoveY:
        value = actor.Position().y;
        break;
    case kMoveZ:
        value = actor.Position().z;
        break;
    case kSoundCategory0:
        value = ModulatorValue(1);
        break;
    case kSoundCategory1:
        value = ModulatorValue(2);
        break;
    case kSoundCategory2:
        value = ModulatorValue(3);
        break;
    case kSoundCategory3:
        value = ModulatorValue(4);
        break;
    case kSoundCategory4:
        value = ModulatorValue(5);
        break;
    case kSoundCategory5:
        value = ModulatorValue(6);
        break;
    case kTuning0:
        value = actor.m_level->m_tuning->m_values[0];
        break;
    case kTuning4:
        value = actor.m_level->m_tuning->m_values[1];
        break;
    case kTuning8:
        value = actor.m_level->m_tuning->m_values[2];
        break;
    case kTuning12:
        value = actor.m_level->m_tuning->m_values[3];
        break;
    case kTuning16:
        value = actor.m_level->m_tuning->m_values[4];
        break;
    case kTuning20:
        value = actor.m_level->m_tuning->m_values[5];
        break;
    default:
        value = 0.0f;
        break;
    }
    return value;
}

// From -pi to pi
inline float AngleDifference(float angle, float from) {
    float difference = x_ModAngle__Ff(angle) - x_ModAngle__Ff(from);
    if (difference > 3.1415927f)
        difference -= 6.2831855f;
    else if (difference < -3.1415927f)
        difference += 6.2831855f;
    return difference;
}
inline float SignedDegrees(float degrees) {
    while (degrees <= -180.0f)
        degrees += 360.0f;
    while (degrees > 180.0f)
        degrees -= 360.0f;
    return degrees;
}
// A stick's axis without the dead zone in the middle; 0 for an actor that no player controls
inline float JoystickAxis(const CActor& actor, int axis) {
    float value = 0.0f;
    if (actor.HasJoystick()) {
        const float size = 0.1f;
        value = actor.Joystick()->Axis(axis);
        if (value < -size)
            value = (value + size) / (1.0f - size);
        else if (value > size)
            value = (value - size) / (1.0f - size);
        else
            value = 0.0f;
    }
    return value;
}
inline float NotAbove(float value, float limit) {
    float result;
    if (value <= limit)
        result = value;
    else
        result = limit;
    return result;
}
inline float NotBelow(float value, float limit) {
    float result;
    if (value >= limit)
        result = value;
    else
        result = limit;
    return result;
}

float CMachinePartFormula::ChannelValue(const CActor& actor, InputChannelType channel, const vector3& position, const radian3& angles) const {
    float value = 0.0f;
    switch (channel) {
    case kInZero:
        value = 0.0f;
        break;
    case kInOne:
        value = 1.0f;
        break;
    case kInX:
        value = actor.Position().x - position.x;
        break;
    case kInY:
        value = actor.Position().y - position.y;
        break;
    case kInZ:
        value = actor.Position().z - position.z;
        break;
    case kInLocalX:
        value = Dot(actor.Position() - position, actor.XAxisInWorld());
        break;
    case kInLocalY:
        value = Dot(actor.Position() - position, actor.YAxisInWorld());
        break;
    case kInLocalZ:
        value = Dot(actor.Position() - position, actor.ZAxisInWorld());
        break;
    case kInAngleX:
        value = ToDegrees(AngleDifference(actor.Angles().x, angles.x));
        break;
    case kInAngleY:
        value = ToDegrees(AngleDifference(actor.Angles().y, angles.y));
        break;
    case kInAngleZ:
        value = ToDegrees(AngleDifference(actor.Angles().z, angles.z));
        break;
    case kInSpinX:
        value = SpeedOfPeriod(actor.SpinPeriodX());
        break;
    case kInSpinY:
        value = SpeedOfPeriod(actor.SpinPeriodY());
        break;
    case kInSpinZ:
        value = SpeedOfPeriod(actor.SpinPeriodZ());
        break;
    case kInScale:
        value = actor.Scale().x;
        break;
    case kInScaleY:
        value = actor.Scale().y;
        break;
    case kInScaleZ:
        value = actor.Scale().z;
        break;
    case kInScaleX:
        value = actor.Scale().x;
        break;
    case kInAnimationMultiplier:
        value = actor.AnimationMultiplier();
        break;
    case kInAlpha:
        value = actor.Alpha();
        break;
    case kInHasPassenger:
        value = actor.FirstPassenger() ? 1.0f : 0.0f;
        break;
    case kInPhase:
        value = m_phase;
        break;
    case kInVelocityX:
        value = actor.Velocity().x;
        break;
    case kInVelocityY:
        value = actor.Velocity().y;
        break;
    case kInVelocityZ:
        value = actor.Velocity().z;
        break;
    case kInLocalVelocityX:
        value = Dot(actor.Velocity(), actor.XAxisInWorld());
        break;
    case kInLocalVelocityY:
        value = Dot(actor.Velocity(), actor.YAxisInWorld());
        break;
    case kInLocalVelocityZ:
        value = Dot(actor.Velocity(), actor.ZAxisInWorld());
        break;
    case kInAngularVelocityX:
        value = ToDegrees(actor.m_angularPhysics->m_velocity.x);
        break;
    case kInAngularVelocityY:
        value = ToDegrees(actor.m_angularPhysics->m_velocity.y);
        break;
    case kInAngularVelocityZ:
        value = ToDegrees(actor.m_angularPhysics->m_velocity.z);
        break;
    case kInLeftStickX:
        value = JoystickAxis(actor, 0);
        break;
    case kInLeftStickY:
        value = -JoystickAxis(actor, 1);
        break;
    case kInRightStickX:
        value = JoystickAxis(actor, 2);
        break;
    case kInRightStickY:
        value = -JoystickAxis(actor, 3);
        break;
    case kInClockRate:
        value = actor.m_level->m_clockRate;
        break;
    case kInFractionOfDay:
        value = actor.m_level->m_clock->FractionOfDay();
        break;
    case kInFractionOfHour:
        value = actor.m_level->m_clock->FractionOfHour();
        break;
    case kInFractionOfMinute:
        value = actor.m_level->m_clock->FractionOfMinute();
        break;
    case kInFogThickness:
        value = actor.m_level->m_properties.m_fog.m_thickness;
        break;
    case kInFogNearest:
        value = actor.m_level->m_properties.m_fog.m_nearest;
        break;
    case kInFogFarthest:
        value = actor.m_level->m_properties.m_fog.m_farthest;
        break;
    case kInFogRed:
        value = actor.m_level->m_properties.m_fog.m_red;
        break;
    case kInFogGreen:
        value = actor.m_level->m_properties.m_fog.m_green;
        break;
    case kInFogBlue:
        value = actor.m_level->m_properties.m_fog.m_blue;
        break;
    case kInStrength:
        value = actor.Strength();
        break;
    case kInRed:
        value = actor.Color().r;
        break;
    case kInGreen:
        value = actor.Color().g;
        break;
    case kInBlue:
        value = actor.Color().b;
        break;
    case kInVolume1:
        value = actor.m_sounds ? actor.m_sounds->GetVolume(1) : 0.0f;
        break;
    case kInVolume2:
        value = actor.m_sounds ? actor.m_sounds->GetVolume(2) : 0.0f;
        break;
    case kInPitch1:
        value = actor.m_sounds ? actor.m_sounds->GetPitch(1) : 0.0f;
        break;
    case kInPitch2:
        value = actor.m_sounds ? actor.m_sounds->GetPitch(2) : 0.0f;
        break;
    case kInSpeed:
        value = actor.VelocityOutOfLine().Length();
        break;
    case kInSignedAngleX:
        value = SignedDegrees(ToDegrees(AngleDifference(actor.Angles().x, angles.x)));
        break;
    case kInSignedAngleY:
        value = SignedDegrees(ToDegrees(AngleDifference(actor.Angles().y, angles.y)));
        break;
    case kInSignedAngleZ:
        value = SignedDegrees(ToDegrees(AngleDifference(actor.Angles().z, angles.z)));
        break;
    case kInTuning24:
        value = actor.m_level->m_tuning->m_vector24.x;
        break;
    case kInTuning28:
        value = actor.m_level->m_tuning->m_vector24.y;
        break;
    case kInTuning32:
        value = actor.m_level->m_tuning->m_vector24.z;
        break;
    case kInHealth:
        value = actor.Health();
        break;
    case kInRumble:
        value = _g_Game->m_controllers->m_rumbleIntensity;
        break;
    case kInWorldX:
        value = actor.Position().x;
        break;
    case kInWorldY:
        value = actor.Position().y;
        break;
    case kInWorldZ:
        value = actor.Position().z;
        break;
    case kInSoundCategory0:
        value = ModulatorValue(1);
        break;
    case kInSoundCategory1:
        value = ModulatorValue(2);
        break;
    case kInSoundCategory2:
        value = ModulatorValue(3);
        break;
    case kInSoundCategory3:
        value = ModulatorValue(4);
        break;
    case kInSoundCategory4:
        value = ModulatorValue(5);
        break;
    case kInSoundCategory5:
        value = ModulatorValue(6);
        break;
    case kInTuning0:
        value = actor.m_level->m_tuning->m_values[0];
        break;
    case kInTuning4:
        value = actor.m_level->m_tuning->m_values[1];
        break;
    case kInTuning8:
        value = actor.m_level->m_tuning->m_values[2];
        break;
    case kInTuning12:
        value = actor.m_level->m_tuning->m_values[3];
        break;
    case kInTuning16:
        value = actor.m_level->m_tuning->m_values[4];
        break;
    case kInTuning20:
        value = actor.m_level->m_tuning->m_values[5];
        break;
    }
    switch (m_applyType) {
    case kApplyType0:
    case kAdd:
    case kSet:
        break;
    case kOnlyPositive:
        value = NotBelow(value, 0.0f);
        break;
    case kOnlyNegative:
        value = NotAbove(value, 0.0f);
        break;
    }
    return value;
}

float CMachinePartFormula::ChannelValue(const CActor& actor, InputChannelType channel) {
    float value;
    switch (channel) {
    case kInZero:
        value = 0.0f;
        break;
    case kInOne:
        value = 1.0f;
        break;
    case kInX:
        value = actor.Position().x - actor.StartPosition().x;
        break;
    case kInY:
        value = actor.Position().y - actor.StartPosition().y;
        break;
    case kInZ:
        value = actor.Position().z - actor.StartPosition().z;
        break;
    case kInLocalX:
        value = Dot(actor.Position() - actor.StartPosition(), actor.XAxisInWorld());
        break;
    case kInLocalY:
        value = Dot(actor.Position() - actor.StartPosition(), actor.YAxisInWorld());
        break;
    case kInLocalZ:
        value = Dot(actor.Position() - actor.StartPosition(), actor.ZAxisInWorld());
        break;
    case kInAngleX:
        value = ToDegrees(AngleDifference(actor.Angles().x, 0.0f));
        break;
    case kInAngleY:
        value = ToDegrees(AngleDifference(actor.Angles().y, 0.0f));
        break;
    case kInAngleZ:
        value = ToDegrees(AngleDifference(actor.Angles().z, 0.0f));
        break;
    case kInSpinX:
        value = SpeedOfPeriod(actor.SpinPeriodX());
        break;
    case kInSpinY:
        value = SpeedOfPeriod(actor.SpinPeriodY());
        break;
    case kInSpinZ:
        value = SpeedOfPeriod(actor.SpinPeriodZ());
        break;
    case kInScale:
        value = actor.Scale().x;
        break;
    case kInScaleY:
        value = actor.Scale().y;
        break;
    case kInScaleZ:
        value = actor.Scale().z;
        break;
    case kInScaleX:
        value = actor.Scale().x;
        break;
    case kInAnimationMultiplier:
        value = actor.AnimationMultiplier();
        break;
    case kInAlpha:
        value = actor.Alpha();
        break;
    case kInHasPassenger:
        value = actor.FirstPassenger() ? 1.0f : 0.0f;
        break;
    case kInPhase:
        value = 0.0f;
        break;
    case kInVelocityX:
        value = actor.Velocity().x;
        break;
    case kInVelocityY:
        value = actor.Velocity().y;
        break;
    case kInVelocityZ:
        value = actor.Velocity().z;
        break;
    case kInLocalVelocityX:
        value = Dot(actor.Velocity(), actor.XAxisInWorld());
        break;
    case kInLocalVelocityY:
        value = Dot(actor.Velocity(), actor.YAxisInWorld());
        break;
    case kInLocalVelocityZ:
        value = Dot(actor.Velocity(), actor.ZAxisInWorld());
        break;
    case kInAngularVelocityX:
        value = ToDegrees(actor.m_angularPhysics->m_velocity.x);
        break;
    case kInAngularVelocityY:
        value = ToDegrees(actor.m_angularPhysics->m_velocity.y);
        break;
    case kInAngularVelocityZ:
        value = ToDegrees(actor.m_angularPhysics->m_velocity.z);
        break;
    case kInLeftStickX:
        value = JoystickAxis(actor, 0);
        break;
    case kInLeftStickY:
        value = -JoystickAxis(actor, 1);
        break;
    case kInRightStickX:
        value = JoystickAxis(actor, 2);
        break;
    case kInRightStickY:
        value = -JoystickAxis(actor, 3);
        break;
    case kInClockRate:
        value = actor.m_level->m_clockRate;
        break;
    case kInFractionOfDay:
        value = actor.m_level->m_clock->FractionOfDay();
        break;
    case kInFractionOfHour:
        value = actor.m_level->m_clock->FractionOfHour();
        break;
    case kInFractionOfMinute:
        value = actor.m_level->m_clock->FractionOfMinute();
        break;
    case kInFogThickness:
        value = actor.m_level->m_properties.m_fog.m_thickness;
        break;
    case kInFogNearest:
        value = actor.m_level->m_properties.m_fog.m_nearest;
        break;
    case kInFogFarthest:
        value = actor.m_level->m_properties.m_fog.m_farthest;
        break;
    case kInFogRed:
        value = actor.m_level->m_properties.m_fog.m_red;
        break;
    case kInFogGreen:
        value = actor.m_level->m_properties.m_fog.m_green;
        break;
    case kInFogBlue:
        value = actor.m_level->m_properties.m_fog.m_blue;
        break;
    case kInStrength:
        value = actor.Strength();
        break;
    case kInRed:
        value = actor.Color().r;
        break;
    case kInGreen:
        value = actor.Color().g;
        break;
    case kInBlue:
        value = actor.Color().b;
        break;
    case kInVolume1:
        value = actor.m_sounds ? actor.m_sounds->GetVolume(1) : 0.0f;
        break;
    case kInVolume2:
        value = actor.m_sounds ? actor.m_sounds->GetVolume(2) : 0.0f;
        break;
    case kInPitch1:
        value = actor.m_sounds ? actor.m_sounds->GetPitch(1) : 0.0f;
        break;
    case kInPitch2:
        value = actor.m_sounds ? actor.m_sounds->GetPitch(2) : 0.0f;
        break;
    case kInSpeed:
        value = actor.VelocityOutOfLine().Length();
        break;
    case kInSignedAngleX:
        value = SignedDegrees(ToDegrees(AngleDifference(actor.Angles().x, 0.0f)));
        break;
    case kInSignedAngleY:
        value = SignedDegrees(ToDegrees(AngleDifference(actor.Angles().y, 0.0f)));
        break;
    case kInSignedAngleZ:
        value = SignedDegrees(ToDegrees(AngleDifference(actor.Angles().z, 0.0f)));
        break;
    case kInTuning24:
        value = actor.m_level->m_tuning->m_vector24.x;
        break;
    case kInTuning28:
        value = actor.m_level->m_tuning->m_vector24.y;
        break;
    case kInTuning32:
        value = actor.m_level->m_tuning->m_vector24.z;
        break;
    case kInHealth:
        value = actor.Health();
        break;
    case kInRumble:
        value = _g_Game->m_controllers->m_rumbleIntensity;
        break;
    case kInWorldX:
        value = actor.Position().x;
        break;
    case kInWorldY:
        value = actor.Position().y;
        break;
    case kInWorldZ:
        value = actor.Position().z;
        break;
    case kInSoundCategory0:
        value = ModulatorValue(1);
        break;
    case kInSoundCategory1:
        value = ModulatorValue(2);
        break;
    case kInSoundCategory2:
        value = ModulatorValue(3);
        break;
    case kInSoundCategory3:
        value = ModulatorValue(4);
        break;
    case kInSoundCategory4:
        value = ModulatorValue(5);
        break;
    case kInSoundCategory5:
        value = ModulatorValue(6);
        break;
    case kInTuning0:
        value = actor.m_level->m_tuning->m_values[0];
        break;
    case kInTuning4:
        value = actor.m_level->m_tuning->m_values[1];
        break;
    case kInTuning8:
        value = actor.m_level->m_tuning->m_values[2];
        break;
    case kInTuning12:
        value = actor.m_level->m_tuning->m_values[3];
        break;
    case kInTuning16:
        value = actor.m_level->m_tuning->m_values[4];
        break;
    case kInTuning20:
        value = actor.m_level->m_tuning->m_values[5];
        break;
    default:
        value = 0.0f;
        break;
    }
    return value;
}

// The new value of a channel: `value` itself or added to the old one, within limits
inline float Applied(float old, float value, float low, float high, bool isSet) {
    float result;
    if (isSet) {
        result = value;
        if (low < high)
            result = Clamp(value, low, high);
    } else if (low < high) {
        result = Clamp(old + value, low, high);
    } else {
        result = old + value;
    }
    return result;
}
inline void Apply(float& number, float value, float low, float high, bool isSet) {
    number = Applied(number, value, low, high, isSet);
}

void CMachinePartFormula::ApplyValue(float value, CActor& actor, const vector3& position) const {
    bool isSet = m_applyType == kSet;
    switch (m_targetChannel) {
    case kNone:
        break;
    case kX:
    case kY:
    case kZ: {
        vector3 target = actor.Position();
        if (isSet) {
            if (m_minimum < m_maximum)
                value = Clamp(value, m_minimum, m_maximum);
            switch (m_targetChannel) {
            case kX:
                target.x = position.x + value;
                break;
            case kY:
                target.y = position.y + value;
                break;
            case kZ:
                target.z = position.z + value;
                break;
            }
        } else if (m_minimum < m_maximum) {
            const vector3& start = actor.m_startPosition;
            switch (m_targetChannel) {
            case kX:
                target.x = Clamp(target.x + value, start.x + m_minimum, start.x + m_maximum);
                break;
            case kY:
                target.y = Clamp(target.y + value, start.y + m_minimum, start.y + m_maximum);
                break;
            case kZ:
                target.z = Clamp(target.z + value, start.z + m_minimum, start.z + m_maximum);
                break;
            }
        } else {
            switch (m_targetChannel) {
            case kX:
                target.x += value;
                break;
            case kY:
                target.y += value;
                break;
            case kZ:
                target.z += value;
                break;
            }
        }
        actor.Movement() += target - actor.Position();
        break;
    }
    case kLocalX:
    case kLocalY:
    case kLocalZ: {
        vector3 axis;
        switch (m_targetChannel) {
        case kLocalX:
            axis = actor.XAxisInWorld();
            break;
        case kLocalY:
            axis = actor.YAxisInWorld();
            break;
        case kLocalZ:
            axis = actor.ZAxisInWorld();
            break;
        default:
            axis.Set(0.0f, 0.0f, 0.0f);
            break;
        }
        if (isSet) {
            if (m_minimum < m_maximum)
                value = Clamp(value, m_minimum, m_maximum);
            float along = Dot(actor.Position() - position, axis);
            actor.Movement() += axis * (value - along);
        } else if (m_minimum < m_maximum) {
            const vector3& start = actor.m_startPosition;
            float along = Dot(actor.Position() - start, axis);
            float step = Clamp(along + value, m_minimum, m_maximum) - along;
            actor.Movement() += axis * step;
        } else {
            actor.Movement() += axis * value;
        }
        break;
    }
    case kAngleX:
    case kAngleY:
    case kAngleZ: {
        radian3 turn(0.0f, 0.0f, 0.0f);
        value *= 0.017453292f;
        if (isSet) {
            radian3 angles = actor.Angles();
            if (m_minimum < m_maximum) {
                float low = ToRadians(m_minimum);
                float high = ToRadians(m_maximum);
                switch (m_targetChannel) {
                case kAngleX:
                    angles.x = ClampAngle(value, low, high);
                    break;
                case kAngleY:
                    angles.y = ClampAngle(value, low, high);
                    break;
                case kAngleZ:
                    angles.z = ClampAngle(value, low, high);
                    break;
                }
            } else {
                switch (m_targetChannel) {
                case kAngleX:
                    angles.x = value;
                    break;
                case kAngleY:
                    angles.y = value;
                    break;
                case kAngleZ:
                    angles.z = value;
                    break;
                }
            }
            turn.x = x_MinAngleDiff__Fff(angles.x, actor.Angles().x);
            turn.y = x_MinAngleDiff__Fff(angles.y, actor.Angles().y);
            turn.z = x_MinAngleDiff__Fff(angles.z, actor.Angles().z);
        } else if (m_minimum < m_maximum) {
            radian3 angles = actor.Angles();
            float low = ToRadians(m_minimum);
            float high = ToRadians(m_maximum);
            switch (m_targetChannel) {
            case kAngleX:
                angles.x = ClampAngle(x_ModAngle2__Ff(angles.x) + value, low, high);
                break;
            case kAngleY:
                angles.y = ClampAngle(x_ModAngle2__Ff(angles.y) + value, low, high);
                break;
            case kAngleZ:
                angles.z = ClampAngle(x_ModAngle2__Ff(angles.z) + value, low, high);
                break;
            }
            turn.x = x_MinAngleDiff__Fff(angles.x, actor.Angles().x);
            turn.y = x_MinAngleDiff__Fff(angles.y, actor.Angles().y);
            turn.z = x_MinAngleDiff__Fff(angles.z, actor.Angles().z);
        } else {
            switch (m_targetChannel) {
            case kAngleX:
                turn.x = value;
                break;
            case kAngleY:
                turn.y = value;
                break;
            case kAngleZ:
                turn.z = value;
                break;
            }
        }
        actor.Turn(0, &turn, 0, 1, 0, 0);
        break;
    }
    case kAngularVelocityX:
    case kAngularVelocityY:
    case kAngularVelocityZ: {
        value *= 0.017453292f;
        float& speed = m_targetChannel == kAngularVelocityX   ? actor.AngularVelocity().x
                       : m_targetChannel == kAngularVelocityY ? actor.AngularVelocity().y
                                                              : actor.AngularVelocity().z;
        if (isSet) {
            if (m_minimum < m_maximum)
                speed = Clamp(value, ToRadians(m_minimum), ToRadians(m_maximum));
            else
                speed = value;
        } else {
            if (m_minimum < m_maximum)
                speed = Clamp(speed + value, ToRadians(m_minimum), ToRadians(m_maximum));
            else
                speed = speed + value;
        }
        break;
    }
    case kSpinX:
        {
            float speed = Applied(SpeedOfPeriod(actor.SpinPeriodX()), value, m_minimum, m_maximum, isSet);
            actor.Specialties().EditSpinPeriods().x = SpeedOfPeriod(speed);
        }
        break;
    case kSpinY:
        {
            float speed = Applied(SpeedOfPeriod(actor.SpinPeriodY()), value, m_minimum, m_maximum, isSet);
            actor.Specialties().EditSpinPeriods().y = SpeedOfPeriod(speed);
        }
        break;
    case kSpinZ:
        {
            float speed = Applied(SpeedOfPeriod(actor.SpinPeriodZ()), value, m_minimum, m_maximum, isSet);
            actor.Specialties().EditSpinPeriods().z = SpeedOfPeriod(speed);
        }
        break;
    case kScaleX:
    case kScaleY:
    case kScaleZ:
    case kScale: {
        vector3 scale = actor.Scale();
        float& part = m_targetChannel == kScaleX   ? scale.x
                      : m_targetChannel == kScaleY ? scale.y
                      : m_targetChannel == kScaleZ ? scale.z
                                                   : scale.x;
        ApplyTo(part, value, isSet);
        if (m_targetChannel == kScale)
            scale.Set(part, part, part);
        actor.SetScale(scale);
        break;
    }
    case kAnimationMultiplier:
        actor.SetAnimationMultiplier(Applied(actor.AnimationMultiplier(), value, m_minimum, m_maximum, isSet), 0);
        break;
    case kAlpha:
        actor.SetAlpha(Applied(actor.Alpha(), value, m_minimum, m_maximum, isSet));
        break;
    case kVelocityX:
    case kVelocityY:
    case kVelocityZ: {
        vector3 velocity = actor.Velocity();
        float& part = m_targetChannel == kVelocityX ? velocity.x : m_targetChannel == kVelocityY ? velocity.y : velocity.z;
        ApplyTo(part, value, isSet);
        actor.EditVelocity() = velocity;
        break;
    }
    case kLocalVelocityX:
    case kLocalVelocityY:
    case kLocalVelocityZ: {
        vector3 velocity = actor.UnscaledLocalDirection(actor.Velocity());
        float& part = m_targetChannel == kLocalVelocityX ? velocity.x : m_targetChannel == kLocalVelocityY ? velocity.y : velocity.z;
        ApplyTo(part, value, isSet);
        actor.EditVelocity() = actor.UnscaledWorldDirection(velocity);
        break;
    }
    case kClockRate: {
        CLevel& level = *actor.m_level;
        float rate = level.m_clockRate;
        rate = AppliedTo(rate, value, isSet);
        level.m_clockRate = rate;
        break;
    }
    case kFractionOfDay: {
        CLevel& level = *actor.m_level;
        float fraction = level.m_clock->FractionOfDay();
        fraction = AppliedTo(fraction, value, isSet);
        level.SetClockFractionOfDay(fraction);
        break;
    }
    case kFogThickness: {
        CLevel& level = *actor.m_level;
        float thickness = Applied(level.m_properties.m_fog.m_thickness, value, m_minimum, m_maximum, isSet);
        level.m_properties.m_fog.SetThickness(thickness);
        break;
    }
    case kFogNearest: {
        CLevel& level = *actor.m_level;
        float nearest = Applied(level.m_properties.m_fog.m_nearest, value, m_minimum, m_maximum, isSet);
        level.m_properties.m_fog.SetNearest(nearest);
        break;
    }
    case kFogFarthest: {
        CLevel& level = *actor.m_level;
        float farthest = Applied(level.m_properties.m_fog.m_farthest, value, m_minimum, m_maximum, isSet);
        level.m_properties.m_fog.SetFarthest(farthest);
        break;
    }
    case kFogRed: {
        CLevel& level = *actor.m_level;
        float red = Applied(level.m_properties.m_fog.m_red, value, m_minimum, m_maximum, isSet);
        level.m_properties.m_fog.SetRed(red);
        break;
    }
    case kFogGreen: {
        CLevel& level = *actor.m_level;
        float green = Applied(level.m_properties.m_fog.m_green, value, m_minimum, m_maximum, isSet);
        level.m_properties.m_fog.SetGreen(green);
        break;
    }
    case kFogBlue: {
        CLevel& level = *actor.m_level;
        float blue = Applied(level.m_properties.m_fog.m_blue, value, m_minimum, m_maximum, isSet);
        level.m_properties.m_fog.SetBlue(blue);
        break;
    }
    case kFogGray: {
        CLevel& level = *actor.m_level;
        float gray = Applied(level.m_properties.m_fog.Gray(), value, m_minimum, m_maximum, isSet);
        level.m_properties.m_fog.SetGray(gray);
        break;
    }
    case kStrength: {
        float strength = Applied(actor.Strength(), value, m_minimum, m_maximum, isSet);
        actor.SetStrength(strength);
        break;
    }
    case kRed: {
        fcolor3 color = actor.Color();
        Apply(color.r, value, m_minimum, m_maximum, isSet);
        actor.SetColor(color);
        break;
    }
    case kGreen: {
        fcolor3 color = actor.Color();
        Apply(color.g, value, m_minimum, m_maximum, isSet);
        actor.SetColor(color);
        break;
    }
    case kBlue: {
        fcolor3 color = actor.Color();
        Apply(color.b, value, m_minimum, m_maximum, isSet);
        actor.SetColor(color);
        break;
    }
    case kGray: {
        fcolor3 color = actor.Color();
        color.SetAll(Applied(color.r, value, m_minimum, m_maximum, isSet));
        actor.SetColor(color);
        break;
    }
    case kVolume1:
    case kVolume2: {
        CSounds* sounds = actor.m_sounds;
        int sound = m_targetChannel == kVolume1 ? 1 : 2;
        if (sounds)
            sounds->ChangeVolume(sound, Applied(sounds->GetVolume(sound), value, m_minimum, m_maximum, isSet), 0.0f, 0);
        break;
    }
    case kPitch1:
    case kPitch2: {
        CSounds* sounds = actor.m_sounds;
        int sound = m_targetChannel == kPitch1 ? 1 : 2;
        if (sounds)
            sounds->ChangePitch(sound, Applied(sounds->GetPitch(sound), value, m_minimum, m_maximum, isSet), 0.0f, 0);
        break;
    }
    case kSpeed:
        {
            float speed = Applied(actor.VelocityOutOfLine().Length(), value, m_minimum, m_maximum, isSet);
            SetLength(actor.EditVelocity(), speed);
        }
        break;
    case kTuning24: {
        vector3& numbers = actor.m_level->m_tuning->Vector24();
        numbers.x = Applied(numbers.x, value, m_minimum, m_maximum, isSet);
        break;
    }
    case kTuning28: {
        vector3& numbers = actor.m_level->m_tuning->Vector24();
        numbers.y = Applied(numbers.y, value, m_minimum, m_maximum, isSet);
        break;
    }
    case kTuning32: {
        vector3& numbers = actor.m_level->m_tuning->Vector24();
        numbers.z = Applied(numbers.z, value, m_minimum, m_maximum, isSet);
        break;
    }
    case kHealth:
        actor.SetHealth(Applied(actor.Health(), value, m_minimum, m_maximum, isSet), 1, 1);
        break;
    case kRumble: {
        float intensity = Applied(_g_Game->m_controllers->m_rumbleIntensity, value, m_minimum, m_maximum, isSet);
        _g_Game->m_controllers->SetRumbleIntensity(intensity);
        break;
    }
    case kMoveX: {
        float old = actor.Position().x;
        float step = Applied(old, value, m_minimum, m_maximum, isSet) - old;
        actor.Movement().x += step;
        break;
    }
    case kMoveY: {
        float old = actor.Position().y;
        float step = Applied(old, value, m_minimum, m_maximum, isSet) - old;
        actor.Movement().y += step;
        break;
    }
    case kMoveZ: {
        float old = actor.Position().z;
        float step = Applied(old, value, m_minimum, m_maximum, isSet) - old;
        actor.Movement().z += step;
        break;
    }
    case kSoundCategory0:
    case kSoundCategory1:
    case kSoundCategory2:
    case kSoundCategory3:
    case kSoundCategory4:
    case kSoundCategory5: {
        int category = m_targetChannel - kSoundCategory0 + 1;
        SetModulatorValue(category, Applied(ModulatorValue(category), value, m_minimum, m_maximum, isSet));
        break;
    }
    case kTuning0: {
        float& number = actor.m_level->m_tuning->m_values[0];
        Apply(number, value, m_minimum, m_maximum, isSet);
        break;
    }
    case kTuning4: {
        float& number = actor.m_level->m_tuning->m_values[1];
        Apply(number, value, m_minimum, m_maximum, isSet);
        break;
    }
    case kTuning8: {
        float& number = actor.m_level->m_tuning->m_values[2];
        Apply(number, value, m_minimum, m_maximum, isSet);
        break;
    }
    case kTuning12: {
        float& number = actor.m_level->m_tuning->m_values[3];
        Apply(number, value, m_minimum, m_maximum, isSet);
        break;
    }
    case kTuning16: {
        float& number = actor.m_level->m_tuning->m_values[4];
        Apply(number, value, m_minimum, m_maximum, isSet);
        break;
    }
    case kTuning20: {
        float& number = actor.m_level->m_tuning->m_values[5];
        Apply(number, value, m_minimum, m_maximum, isSet);
        break;
    }
    case kChannel30:
    case kChannel31:
        break;
    }
}

void CMachinePartFormula::SetChannel(CActor& actor, OutputChannelType channel, float value) {
    CLevel& level = *actor.m_level;
    switch (channel) {
    case kNone:
        break;
    case kLocalX: {
        vector3 position = actor.Position();
        vector3 axis = actor.XAxisInWorld();
        position += axis * (value - Dot(position, axis));
        actor.SetMovementTowards(position);
        break;
    }
    case kLocalY: {
        vector3 position = actor.Position();
        vector3 axis = actor.YAxisInWorld();
        position += axis * (value - Dot(position, axis));
        actor.SetMovementTowards(position);
        break;
    }
    case kLocalZ: {
        vector3 position = actor.Position();
        vector3 axis = actor.ZAxisInWorld();
        position += axis * (value - Dot(position, axis));
        actor.SetMovementTowards(position);
        break;
    }
    case kAngleX: {
        radian3 angles = actor.Angles();
        angles.x = ToRadians(value);
        actor.TurnTo(angles);
        break;
    }
    case kAngleY: {
        radian3 angles = actor.Angles();
        angles.y = ToRadians(value);
        actor.TurnTo(angles);
        break;
    }
    case kAngleZ: {
        radian3 angles = actor.Angles();
        angles.z = ToRadians(value);
        actor.TurnTo(angles);
        break;
    }
    case kSpinX:
        actor.Specialties().EditSpinPeriods().x = SpeedOfPeriod(value);
        break;
    case kSpinY:
        actor.Specialties().EditSpinPeriods().y = SpeedOfPeriod(value);
        break;
    case kSpinZ:
        actor.Specialties().EditSpinPeriods().z = SpeedOfPeriod(value);
        break;
    case kScaleX: {
        vector3 scale = actor.Scale();
        scale.x = value;
        actor.SetScale(scale);
        break;
    }
    case kScaleY: {
        vector3 scale = actor.Scale();
        scale.y = value;
        actor.SetScale(scale);
        break;
    }
    case kScaleZ: {
        vector3 scale = actor.Scale();
        scale.z = value;
        actor.SetScale(scale);
        break;
    }
    case kScale:
        actor.SetScale(value, value, value);
        break;
    case kAnimationMultiplier:
        actor.SetAnimationMultiplier(value, 0);
        break;
    case kAlpha:
        actor.SetAlpha(value);
        break;
    case kVelocityX:
        actor.EditVelocity().x = value;
        break;
    case kVelocityY:
        actor.EditVelocity().y = value;
        break;
    case kVelocityZ:
        actor.EditVelocity().z = value;
        break;
    case kLocalVelocityX: {
        vector3& velocity = actor.EditVelocity();
        vector3 axis = actor.XAxisInWorld();
        velocity += axis * (value - Dot(velocity, axis));
        break;
    }
    case kLocalVelocityY: {
        vector3& velocity = actor.EditVelocity();
        vector3 axis = actor.YAxisInWorld();
        velocity += axis * (value - Dot(velocity, axis));
        break;
    }
    case kLocalVelocityZ: {
        vector3& velocity = actor.EditVelocity();
        vector3 axis = actor.ZAxisInWorld();
        velocity += axis * (value - Dot(velocity, axis));
        break;
    }
    case kAngularVelocityX:
        actor.AngularVelocity().x = ToRadians(value);
        break;
    case kAngularVelocityY:
        actor.AngularVelocity().y = ToRadians(value);
        break;
    case kAngularVelocityZ:
        actor.AngularVelocity().z = ToRadians(value);
        break;
    case kClockRate:
        level.m_clockRate = value;
        break;
    case kFractionOfDay:
        level.SetClockFractionOfDay(value);
        break;
    case kChannel30:
    case kChannel31:
        break;
    case kFogThickness:
        level.m_properties.m_fog.SetThickness(value);
        break;
    case kFogNearest:
        level.m_properties.m_fog.SetNearest(value);
        break;
    case kFogFarthest:
        level.m_properties.m_fog.SetFarthest(value);
        break;
    case kFogRed:
        level.m_properties.m_fog.SetRed(value);
        break;
    case kFogGreen:
        level.m_properties.m_fog.SetGreen(value);
        break;
    case kFogBlue:
        level.m_properties.m_fog.SetBlue(value);
        break;
    case kFogGray:
        level.m_properties.m_fog.SetGray(value);
        break;
    case kStrength:
        actor.SetStrength(value);
        break;
    case kRed: {
        fcolor3 color = actor.Color();
        color.r = value;
        actor.SetColor(color);
        break;
    }
    case kGreen: {
        fcolor3 color = actor.Color();
        color.g = value;
        actor.SetColor(color);
        break;
    }
    case kBlue: {
        fcolor3 color = actor.Color();
        color.b = value;
        actor.SetColor(color);
        break;
    }
    case kGray: {
        fcolor3 color = actor.Color();
        color.r = value;
        actor.SetColor(color);
        break;
    }
    case kVolume1:
        if (actor.m_sounds)
            actor.m_sounds->ChangeVolume(1, value, 0.0f, 0);
        break;
    case kVolume2:
        if (actor.m_sounds)
            actor.m_sounds->ChangeVolume(2, value, 0.0f, 0);
        break;
    case kPitch1:
        if (actor.m_sounds)
            actor.m_sounds->ChangePitch(1, value, 0.0f, 0);
        break;
    case kPitch2:
        if (actor.m_sounds)
            actor.m_sounds->ChangePitch(2, value, 0.0f, 0);
        break;
    case kSpeed:
        SetLength(actor.EditVelocity(), value);
        break;
    case kTuning24:
        actor.m_level->m_tuning->Vector24().x = value;
        break;
    case kTuning28:
        actor.m_level->m_tuning->Vector24().y = value;
        break;
    case kTuning32:
        actor.m_level->m_tuning->Vector24().z = value;
        break;
    case kHealth:
        actor.SetHealth(value, 1, 1);
        break;
    case kRumble:
        _g_Game->m_controllers->SetRumbleIntensity(value);
        break;
    case kX:
    case kMoveX: {
        vector3 position = actor.Position();
        position.x = value;
        actor.SetMovementTowards(position);
        break;
    }
    case kY:
    case kMoveY: {
        vector3 position = actor.Position();
        position.y = value;
        actor.SetMovementTowards(position);
        break;
    }
    case kZ:
    case kMoveZ: {
        vector3 position = actor.Position();
        position.z = value;
        actor.SetMovementTowards(position);
        break;
    }
    case kSoundCategory0:
        SetModulatorValue(1, value);
        break;
    case kSoundCategory1:
        SetModulatorValue(2, value);
        break;
    case kSoundCategory2:
        SetModulatorValue(3, value);
        break;
    case kSoundCategory3:
        SetModulatorValue(4, value);
        break;
    case kSoundCategory4:
        SetModulatorValue(5, value);
        break;
    case kSoundCategory5:
        SetModulatorValue(6, value);
        break;
    case kTuning0:
        actor.m_level->m_tuning->m_values[0] = value;
        break;
    case kTuning4:
        actor.m_level->m_tuning->m_values[1] = value;
        break;
    case kTuning8:
        actor.m_level->m_tuning->m_values[2] = value;
        break;
    case kTuning12:
        actor.m_level->m_tuning->m_values[3] = value;
        break;
    case kTuning16:
        actor.m_level->m_tuning->m_values[4] = value;
        break;
    case kTuning20:
        actor.m_level->m_tuning->m_values[5] = value;
        break;
    }
}

void CMachinePartFormula::AddToChannel(CActor& actor, OutputChannelType channel, float value) {
    CLevel& level = *actor.m_level;
    switch (channel) {
    case kNone:
        break;
    case kX: {
        vector3 position = actor.Position();
        position.x += value;
        actor.AddMovementTowards(position);
        break;
    }
    case kY: {
        vector3 position = actor.Position();
        position.y += value;
        actor.AddMovementTowards(position);
        break;
    }
    case kZ: {
        vector3 position = actor.Position();
        position.z += value;
        actor.AddMovementTowards(position);
        break;
    }
    case kLocalX: {
        vector3 position = actor.Position();
        vector3 axis = actor.XAxisInWorld();
        actor.AddMovementAlong(position, axis, value);
        break;
    }
    case kLocalY: {
        vector3 position = actor.Position();
        vector3 axis = actor.YAxisInWorld();
        actor.AddMovementAlong(position, axis, value);
        break;
    }
    case kLocalZ: {
        vector3 position = actor.Position();
        vector3 axis = actor.ZAxisInWorld();
        actor.AddMovementAlong(position, axis, value);
        break;
    }
    case kAngleX: {
        radian3 angles = actor.Angles();
        angles.x += ToRadians(value);
        actor.TurnTo(angles);
        break;
    }
    case kAngleY: {
        radian3 angles = actor.Angles();
        angles.y += ToRadians(value);
        actor.TurnTo(angles);
        break;
    }
    case kAngleZ: {
        radian3 angles = actor.Angles();
        angles.z += ToRadians(value);
        actor.TurnTo(angles);
        break;
    }
    case kSpinX:
        actor.Specialties().EditSpinPeriods().x = SpeedOfPeriod(SpeedOfPeriod(actor.SpinPeriodX()) + value);
        break;
    case kSpinY:
        actor.Specialties().EditSpinPeriods().y = SpeedOfPeriod(SpeedOfPeriod(actor.SpinPeriodY()) + value);
        break;
    case kSpinZ:
        actor.Specialties().EditSpinPeriods().z = SpeedOfPeriod(SpeedOfPeriod(actor.SpinPeriodZ()) + value);
        break;
    case kScaleX: {
        vector3 scale = actor.Scale();
        scale.x += value;
        actor.SetScale(scale);
        break;
    }
    case kScaleY: {
        vector3 scale = actor.Scale();
        scale.y += value;
        actor.SetScale(scale);
        break;
    }
    case kScaleZ: {
        vector3 scale = actor.Scale();
        scale.z += value;
        actor.SetScale(scale);
        break;
    }
    case kScale: {
        float scale = actor.Scale().x + value;
        actor.SetScale(scale, scale, scale);
        break;
    }
    case kAnimationMultiplier:
        actor.SetAnimationMultiplier(actor.AnimationMultiplier() + value, 0);
        break;
    case kAlpha:
        actor.SetAlpha(actor.Alpha() + value);
        break;
    case kVelocityX:
        actor.EditVelocity().x += value;
        break;
    case kVelocityY:
        actor.EditVelocity().y += value;
        break;
    case kVelocityZ:
        actor.EditVelocity().z += value;
        break;
    case kLocalVelocityX:
        actor.EditVelocity() += actor.XAxisInWorld() * value;
        break;
    case kLocalVelocityY:
        actor.EditVelocity() += actor.YAxisInWorld() * value;
        break;
    case kLocalVelocityZ:
        actor.EditVelocity() += actor.ZAxisInWorld() * value;
        break;
    case kAngularVelocityX:
        actor.AngularVelocity().x += ToRadians(value);
        break;
    case kAngularVelocityY:
        actor.AngularVelocity().y += ToRadians(value);
        break;
    case kAngularVelocityZ:
        actor.AngularVelocity().z += ToRadians(value);
        break;
    case kClockRate:
        level.m_clockRate += value;
        break;
    case kFractionOfDay:
        level.SetClockFractionOfDay(level.m_clock->FractionOfDay() + value);
        break;
    case kChannel30:
    case kChannel31:
        break;
    case kFogThickness: {
        CFog& fog = level.m_properties.m_fog;
        fog.SetThickness(fog.m_thickness + value);
        break;
    }
    case kFogNearest: {
        CFog& fog = level.m_properties.m_fog;
        fog.SetNearest(fog.m_nearest + value);
        break;
    }
    case kFogFarthest: {
        CFog& fog = level.m_properties.m_fog;
        fog.SetFarthest(fog.m_farthest + value);
        break;
    }
    case kFogRed: {
        CFog& fog = level.m_properties.m_fog;
        fog.SetRed(fog.m_red + value);
        break;
    }
    case kFogGreen: {
        CFog& fog = level.m_properties.m_fog;
        fog.SetGreen(fog.m_green + value);
        break;
    }
    case kFogBlue: {
        CFog& fog = level.m_properties.m_fog;
        fog.SetBlue(fog.m_blue + value);
        break;
    }
    case kFogGray:
        level.m_properties.m_fog.SetGray(level.m_properties.m_fog.Gray() + value);
        break;
    case kStrength:
        actor.SetStrength(actor.Strength() + value);
        break;
    case kRed: {
        fcolor3 color = actor.Color();
        color.r += value;
        actor.SetColor(color);
        break;
    }
    case kGreen: {
        fcolor3 color = actor.Color();
        color.g += value;
        actor.SetColor(color);
        break;
    }
    case kBlue: {
        fcolor3 color = actor.Color();
        color.b += value;
        actor.SetColor(color);
        break;
    }
    case kGray: {
        fcolor3 color = actor.Color();
        color.SetAll(color.r + value);
        actor.SetColor(color);
        break;
    }
    case kVolume1: {
        CSounds* sounds = actor.m_sounds;
        if (sounds)
            sounds->ChangeVolume(1, sounds->GetVolume(1) + value, 0.0f, 0);
        break;
    }
    case kVolume2: {
        CSounds* sounds = actor.m_sounds;
        if (sounds)
            sounds->ChangeVolume(2, sounds->GetVolume(2) + value, 0.0f, 0);
        break;
    }
    // The original changes the volume here too, not the pitch.
    case kPitch1: {
        CSounds* sounds = actor.m_sounds;
        if (sounds)
            sounds->ChangeVolume(1, sounds->GetPitch(1) + value, 0.0f, 0);
        break;
    }
    case kPitch2: {
        CSounds* sounds = actor.m_sounds;
        if (sounds)
            sounds->ChangeVolume(2, sounds->GetPitch(2) + value, 0.0f, 0);
        break;
    }
    case kSpeed:
        SetLength(actor.EditVelocity(), actor.VelocityOutOfLine().Length() + value);
        break;
    case kTuning24:
        actor.m_level->m_tuning->Vector24().x += value;
        break;
    case kTuning28:
        actor.m_level->m_tuning->Vector24().y += value;
        break;
    case kTuning32:
        actor.m_level->m_tuning->Vector24().z += value;
        break;
    case kHealth:
        actor.SetHealth(actor.Health() + value, 1, 1);
        break;
    case kRumble:
        _g_Game->m_controllers->SetRumbleIntensity(_g_Game->m_controllers->m_rumbleIntensity + value);
        break;
    case kMoveX: {
        vector3 position = actor.Position();
        position.x += value;
        actor.SetMovementTowards(position);
        break;
    }
    case kMoveY: {
        vector3 position = actor.Position();
        position.y += value;
        actor.SetMovementTowards(position);
        break;
    }
    case kMoveZ: {
        vector3 position = actor.Position();
        position.z += value;
        actor.SetMovementTowards(position);
        break;
    }
    case kSoundCategory0:
        SetModulatorValue(1, ModulatorValue(1) + value);
        break;
    case kSoundCategory1:
        SetModulatorValue(2, ModulatorValue(2) + value);
        break;
    case kSoundCategory2:
        SetModulatorValue(3, ModulatorValue(3) + value);
        break;
    case kSoundCategory3:
        SetModulatorValue(4, ModulatorValue(4) + value);
        break;
    case kSoundCategory4:
        SetModulatorValue(5, ModulatorValue(5) + value);
        break;
    case kSoundCategory5:
        SetModulatorValue(6, ModulatorValue(6) + value);
        break;
    case kTuning0:
        level.m_tuning->m_values[0] += value;
        break;
    case kTuning4:
        level.m_tuning->m_values[1] += value;
        break;
    case kTuning8:
        level.m_tuning->m_values[2] += value;
        break;
    case kTuning12:
        level.m_tuning->m_values[3] += value;
        break;
    case kTuning16:
        level.m_tuning->m_values[4] += value;
        break;
    case kTuning20:
        level.m_tuning->m_values[5] += value;
        break;
    }
}

void CMachinePartFormula::AddToChannel(CActor& actor, OutputChannelType channel, float value, float minimum, float maximum) {
    CLevel& level = *actor.m_level;
    switch (channel) {
    case kNone:
        break;
    case kX: {
        vector3 position = actor.Position();
        position.x = Clamp(position.x + value, minimum, maximum);
        actor.AddMovementTowards(position);
        break;
    }
    case kY: {
        vector3 position = actor.Position();
        position.y = Clamp(position.y + value, minimum, maximum);
        actor.AddMovementTowards(position);
        break;
    }
    case kZ: {
        vector3 position = actor.Position();
        position.z = Clamp(position.z + value, minimum, maximum);
        actor.AddMovementTowards(position);
        break;
    }
    case kLocalX: {
        vector3 position = actor.Position();
        AddAlong(position, actor.XAxisInWorld(), value, minimum, maximum);
        actor.AddMovementTowards(position);
        break;
    }
    case kLocalY: {
        vector3 position = actor.Position();
        AddAlong(position, actor.YAxisInWorld(), value, minimum, maximum);
        actor.AddMovementTowards(position);
        break;
    }
    case kLocalZ: {
        vector3 position = actor.Position();
        AddAlong(position, actor.ZAxisInWorld(), value, minimum, maximum);
        actor.AddMovementTowards(position);
        break;
    }
    case kAngleX: {
        radian3 angles = actor.Angles();
        angles.x = AddToAngle(actor.Angles().x, value, minimum, maximum);
        actor.TurnTo(angles);
        break;
    }
    case kAngleY: {
        radian3 angles = actor.Angles();
        angles.y = AddToAngle(actor.Angles().y, value, minimum, maximum);
        actor.TurnTo(angles);
        break;
    }
    case kAngleZ: {
        radian3 angles = actor.Angles();
        angles.z = AddToAngle(actor.Angles().z, value, minimum, maximum);
        actor.TurnTo(angles);
        break;
    }
    case kSpinX:
        actor.Specialties().EditSpinPeriods().x = SpeedOfPeriod(Clamp(SpeedOfPeriod(actor.SpinPeriodX()) + value, minimum, maximum));
        break;
    case kSpinY:
        actor.Specialties().EditSpinPeriods().y = SpeedOfPeriod(Clamp(SpeedOfPeriod(actor.SpinPeriodY()) + value, minimum, maximum));
        break;
    case kSpinZ:
        actor.Specialties().EditSpinPeriods().z = SpeedOfPeriod(Clamp(SpeedOfPeriod(actor.SpinPeriodZ()) + value, minimum, maximum));
        break;
    case kScaleX: {
        vector3 scale = actor.Scale();
        scale.x = Clamp(actor.Scale().x + value, minimum, maximum);
        actor.SetScale(scale);
        break;
    }
    case kScaleY: {
        vector3 scale = actor.Scale();
        scale.y = Clamp(actor.Scale().y + value, minimum, maximum);
        actor.SetScale(scale);
        break;
    }
    case kScaleZ: {
        vector3 scale = actor.Scale();
        scale.z = Clamp(actor.Scale().z + value, minimum, maximum);
        actor.SetScale(scale);
        break;
    }
    case kScale: {
        float scale = Clamp(actor.Scale().x + value, minimum, maximum);
        actor.SetScale(scale, scale, scale);
        break;
    }
    case kAnimationMultiplier:
        actor.SetAnimationMultiplier(Clamp(actor.AnimationMultiplier() + value, minimum, maximum), 0);
        break;
    case kAlpha:
        actor.SetAlpha(Clamp(actor.Alpha() + value, minimum, maximum));
        break;
    case kVelocityX:
        actor.EditVelocity().x += value;
        break;
    case kVelocityY:
        actor.EditVelocity().y += value;
        break;
    case kVelocityZ:
        actor.EditVelocity().z += value;
        break;
    case kLocalVelocityX:
        AddAlong(actor.EditVelocity(), actor.XAxisInWorld(), value, minimum, maximum);
        break;
    case kLocalVelocityY:
        AddAlong(actor.EditVelocity(), actor.YAxisInWorld(), value, minimum, maximum);
        break;
    case kLocalVelocityZ:
        AddAlong(actor.EditVelocity(), actor.ZAxisInWorld(), value, minimum, maximum);
        break;
    case kAngularVelocityX:
        actor.AngularVelocity().x = Clamp(actor.AngularVelocity().x + ToRadians(value), minimum, maximum);
        break;
    case kAngularVelocityY:
        actor.AngularVelocity().y = Clamp(actor.AngularVelocity().y + ToRadians(value), minimum, maximum);
        break;
    case kAngularVelocityZ:
        actor.AngularVelocity().z = Clamp(actor.AngularVelocity().z + ToRadians(value), minimum, maximum);
        break;
    case kClockRate:
        level.m_clockRate = Clamp(level.m_clockRate + value, minimum, maximum);
        break;
    case kFractionOfDay:
        level.SetClockFractionOfDay(Clamp(level.m_clock->FractionOfDay() + value, minimum, maximum));
        break;
    case kChannel30:
    case kChannel31:
        break;
    case kFogThickness: {
        CFog& fog = level.m_properties.m_fog;
        fog.SetThickness(Clamp(fog.m_thickness + value, minimum, maximum));
        break;
    }
    case kFogNearest: {
        CFog& fog = level.m_properties.m_fog;
        fog.SetNearest(Clamp(fog.m_nearest + value, minimum, maximum));
        break;
    }
    case kFogFarthest: {
        CFog& fog = level.m_properties.m_fog;
        fog.SetFarthest(Clamp(fog.m_farthest + value, minimum, maximum));
        break;
    }
    case kFogRed: {
        CFog& fog = level.m_properties.m_fog;
        fog.SetRed(Clamp(fog.m_red + value, minimum, maximum));
        break;
    }
    case kFogGreen: {
        CFog& fog = level.m_properties.m_fog;
        fog.SetGreen(Clamp(fog.m_green + value, minimum, maximum));
        break;
    }
    case kFogBlue: {
        CFog& fog = level.m_properties.m_fog;
        fog.SetBlue(Clamp(fog.m_blue + value, minimum, maximum));
        break;
    }
    case kFogGray:
        level.m_properties.m_fog.SetGray(Clamp(level.m_properties.m_fog.Gray() + value, minimum, maximum));
        break;
    case kStrength:
        actor.SetStrength(Clamp(actor.Strength() + value, minimum, maximum));
        break;
    case kRed: {
        fcolor3 color = actor.Color();
        color.r = Clamp(color.r + value, minimum, maximum);
        actor.SetColor(color);
        break;
    }
    case kGreen: {
        fcolor3 color = actor.Color();
        color.g = Clamp(color.g + value, minimum, maximum);
        actor.SetColor(color);
        break;
    }
    case kBlue: {
        fcolor3 color = actor.Color();
        color.b = Clamp(color.b + value, minimum, maximum);
        actor.SetColor(color);
        break;
    }
    case kGray: {
        fcolor3 color = actor.Color();
        color.SetAll(Clamp(color.r + value, minimum, maximum));
        actor.SetColor(color);
        break;
    }
    case kVolume1: {
        CSounds* sounds = actor.m_sounds;
        if (sounds)
            sounds->ChangeVolume(1, Clamp(sounds->GetVolume(1) + value, minimum, maximum), 0.0f, 0);
        break;
    }
    case kVolume2: {
        CSounds* sounds = actor.m_sounds;
        if (sounds)
            sounds->ChangeVolume(2, Clamp(sounds->GetVolume(2) + value, minimum, maximum), 0.0f, 0);
        break;
    }
    // The original changes the volume here too, not the pitch.
    case kPitch1: {
        CSounds* sounds = actor.m_sounds;
        if (sounds)
            sounds->ChangeVolume(1, Clamp(sounds->GetPitch(1) + value, minimum, maximum), 0.0f, 0);
        break;
    }
    case kPitch2: {
        CSounds* sounds = actor.m_sounds;
        if (sounds)
            sounds->ChangeVolume(2, Clamp(sounds->GetPitch(2) + value, minimum, maximum), 0.0f, 0);
        break;
    }
    case kSpeed:
        SetLength(actor.EditVelocity(), Clamp(actor.VelocityOutOfLine().Length() + value, minimum, maximum));
        break;
    case kTuning24:
        actor.m_level->m_tuning->Vector24().x = Clamp(actor.m_level->m_tuning->Vector24().x + value, minimum, maximum);
        break;
    case kTuning28:
        actor.m_level->m_tuning->Vector24().y = Clamp(actor.m_level->m_tuning->Vector24().y + value, minimum, maximum);
        break;
    case kTuning32:
        actor.m_level->m_tuning->Vector24().z = Clamp(actor.m_level->m_tuning->Vector24().z + value, minimum, maximum);
        break;
    case kHealth:
        actor.SetHealth(Clamp(actor.Health() + value, minimum, maximum), 1, 1);
        break;
    case kRumble:
        _g_Game->m_controllers->SetRumbleIntensity(Clamp(_g_Game->m_controllers->m_rumbleIntensity + value, minimum, maximum));
        break;
    case kMoveX: {
        vector3 position = actor.Position();
        position.x = Clamp(position.x + value, minimum, maximum);
        actor.SetMovementTowards(position);
        break;
    }
    case kMoveY: {
        vector3 position = actor.Position();
        position.y = Clamp(position.y + value, minimum, maximum);
        actor.SetMovementTowards(position);
        break;
    }
    case kMoveZ: {
        vector3 position = actor.Position();
        position.z = Clamp(position.z + value, minimum, maximum);
        actor.SetMovementTowards(position);
        break;
    }
    case kSoundCategory0:
        SetModulatorValue(1, Clamp(ModulatorValue(1) + value, minimum, maximum));
        break;
    case kSoundCategory1:
        SetModulatorValue(2, Clamp(ModulatorValue(2) + value, minimum, maximum));
        break;
    case kSoundCategory2:
        SetModulatorValue(3, Clamp(ModulatorValue(3) + value, minimum, maximum));
        break;
    case kSoundCategory3:
        SetModulatorValue(4, Clamp(ModulatorValue(4) + value, minimum, maximum));
        break;
    case kSoundCategory4:
        SetModulatorValue(5, Clamp(ModulatorValue(5) + value, minimum, maximum));
        break;
    case kSoundCategory5:
        SetModulatorValue(6, Clamp(ModulatorValue(6) + value, minimum, maximum));
        break;
    case kTuning0:
        AddWithin(level.m_tuning->m_values[0], value, minimum, maximum);
        break;
    case kTuning4:
        AddWithin(level.m_tuning->m_values[1], value, minimum, maximum);
        break;
    case kTuning8:
        AddWithin(level.m_tuning->m_values[2], value, minimum, maximum);
        break;
    case kTuning12:
        AddWithin(level.m_tuning->m_values[3], value, minimum, maximum);
        break;
    case kTuning16:
        AddWithin(level.m_tuning->m_values[4], value, minimum, maximum);
        break;
    case kTuning20:
        AddWithin(level.m_tuning->m_values[5], value, minimum, maximum);
        break;
    }
}

float CMachinePartFormula::Value(const CActor& actor, const vector3& position, const radian3& angles, float dt) const {
    float result = 0.0f;
    float scaleA = m_a.m_scale;
    if (scaleA != 0.0f) {
        float value = scaleA * ChannelValue(actor, m_a.m_channel, position, angles);
        float sineScale = m_sineScale;
        if (sineScale != 0.0f)
            value = sineScale * x_sin__Ff(value * 0.017453292f);
        ApplyEnvelopes(value, m_a.m_envelopes, dt);
        result += value;
    }
    float scaleB = m_b.m_scale;
    if (scaleB != 0.0f) {
        float value = scaleB * ChannelValue(actor, m_b.m_channel, position, angles);
        ApplyEnvelopes(value, m_b.m_envelopes, dt);
        result += value;
    }
    if (m_scalesByTime)
        result *= dt;
    if (m_envelopes32) {
        if (m_envelopes32 & 1)
            result = m_envelopes[0].Value(result, dt);
        if (m_envelopes32 & 2)
            result = m_envelopes[1].Value(result, dt);
        if (m_envelopes32 & 4)
            result = m_envelopes[2].Value(result, dt);
    }
    return result;
}

void CMachineConnection::ConnectMachineParts(CActor& source, CActor& target, int sourcePoint, int targetPoint, int type,
                                             const CMachinePartFormula& formula) {
    bool isChannel = type == kChannel;
    if (!target.DrivingMachinePart() || isChannel) {
        CMachineConnection* connection = new CMachineConnection;
        connection->m_type = type;
        connection->m_sourcePosition = source.Position();
        connection->m_targetPosition = target.Position();
        connection->m_sourceAngles = source.Angles();
        connection->m_offset = source.LocalPosition(target.Position());
        connection->m_sourcePoint = sourcePoint;
        connection->m_targetPoint = targetPoint;
        SetIdentity(connection->m_rotation);
        if (connection->m_sourcePoint >= 0) {
            if (source.m_typeInfo->HasHotPoints() && source.m_typeInfo->HotPoint(connection->m_sourcePoint)->m_bone >= 0) {
                matrix4 matrix;
                source.GetHotPoint(connection->m_sourcePoint, matrix);
                CRotation pointRotation(matrix);
                CRotation rotation = pointRotation;
                rotation.Conjugate();
                connection->m_rotation = rotation * target.NetRotation();
            }
        } else if (connection->m_targetPoint < 0) {
            CRotation rotation = RotationOf(source);
            rotation.Conjugate();
            connection->m_rotation = target.NetRotation() * rotation;
        }
        CMachinePartFormula& ownFormula = connection->m_formula;
        connection->m_target = &target;
        connection->m_source = &source;
        ownFormula = formula;
        ownFormula.StartEnvelopes();
        if (isChannel) {
            source.AddChannelConnection(connection);
        } else {
            source.AddDrivenMachinePart(connection);
            target.SetDrivingMachinePart(&source);
        }
        if (connection->m_sourcePoint < 0)
            connection->m_connectPoint = source.LocalPosition(connection->TargetConnectPoint());
        if (connection->m_targetPoint < 0)
            connection->m_connectPoint = target.LocalPosition(connection->SourceConnectPoint());
    }
}

void CMachineConnection::ApplyWeldConnection() {
    CActor* source = m_source;
    CActor* target = m_target;
    vector3 position;
    if (m_targetPoint < 0 && m_sourcePoint < 0) {
        position = source->WorldPosition(m_offset);
        target->SetRotation(m_rotation * RotationOf(*source));
    } else if (m_targetPoint >= 0 && m_sourcePoint >= 0) {
        matrix4 targetMatrix;
        matrix4 sourceMatrix;
        target->GetHotPoint(m_targetPoint, targetMatrix);
        source->GetHotPoint(m_sourcePoint, sourceMatrix);
        if (source->m_typeInfo->HasHotPoints()) {
            CRotation rotation;
            if (source->m_typeInfo->HotPoint(m_sourcePoint)->m_bone > 0) {
                CRotation pointRotation(sourceMatrix);
                rotation = m_rotation * pointRotation;
            } else
                rotation = RotationOf(*source);
            target->SetRotation(rotation);
            vector3 local = target->LocalPosition(targetMatrix.Position());
            vector3 point = sourceMatrix.Position();
            position = point - target->WorldDirection(local);
        }
    } else if (m_targetPoint >= 0) {
        matrix4 matrix;
        target->GetHotPoint(m_targetPoint, matrix);
        vector3 local = target->LocalPosition(matrix.Position());
        position = source->Position() - target->WorldDirection(local);
        target->TurnTo(source->Angles());
    } else {
        matrix4 matrix;
        source->GetHotPoint(m_sourcePoint, matrix);
        if (source->m_typeInfo->HasHotPoints()) {
            CRotation rotation;
            if (source->m_typeInfo->HotPoint(m_sourcePoint)->m_bone > 0) {
                CRotation pointRotation(matrix);
                rotation = m_rotation * pointRotation;
            } else
                rotation = RotationOf(*source);
            target->TurnTo(rotation);
            Clear(target->EditAngles());
        }
        position = matrix.Position();
    }
    vector3 step = position - target->Position();
    CCollisionResponse response(1);
    CCollision collision;
    target->Move(step, collision, response, 0);
}

// Each warning is written once.
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
static int g_hasWarnedOfWheelRod __attribute__((aligned(8))) = 0;
static int g_hasWarnedOfPistonRod = 0;

// The rod turns on a pin of the first wheel, and its other end moves a point of the second wheel around.
void CMachineConnection::ApplyWheelToRodToWheelConnection() {
    CActor* rod = m_source;
    CActor* wheel = m_target;
    CActor* drivingWheel = rod->DrivingMachinePart();
    CMachineConnection* toWheel = rod->FindMachineConnection(wheel);
    CMachineConnection* toRod;
    if (drivingWheel) {
        toRod = drivingWheel->FindMachineConnection(rod);
        if (toRod && toRod->m_type != kWheelToRod)
            toRod = 0;
    }
    if (!drivingWheel || !toRod || !toWheel) {
        if (!g_hasWarnedOfWheelRod) {
            _g_Game->LogWarning("Wheel->rod->wheel connection is not set up correctly");
            g_hasWarnedOfWheelRod = 1;
        }
        return;
    }
    matrix4 matrix;
    vector3 start = toRod->SourceConnectPoint();
    vector3 end = toWheel->TargetConnectPoint();
    if (m_rodLength == 0.0f) {
        rod->GetHotPoint(toWheel->m_sourcePoint, matrix);
        vector3 rodEnd = matrix.Position();
        rod->GetHotPoint(toRod->m_targetPoint, matrix);
        vector3 rodStart = matrix.Position();
        vector3 local = wheel->UnscaledLocalDirection(rodStart - rodEnd);
        m_rodLength = x_sqrt__Ff(local.x * local.x + local.z * local.z);
    }
    vector3 direction = wheel->Position() - drivingWheel->Position();
    vector3 localDirection = wheel->UnscaledLocalDirection(direction);
    int isParallel = 0;
    float square = localDirection.x * localDirection.x + localDirection.z * localDirection.z;
    float rodSquare = Square(m_rodLength);
    if (rodSquare <= 0.01f || IsBetween(square / rodSquare, Square(0.99f), Square(1.01f)))
        isParallel = 1;
    vector3 localEnd = wheel->UnscaledLocalPosition(end);
    localEnd.y = 0.0f;
    vector3 localStart = wheel->UnscaledLocalPosition(start);
    localStart.y = 0.0f;
    vector3 center;
    center.Set(0.0f, 0.0f, 0.0f);
    float rodLength = m_rodLength;
    float radius = x_sqrt__Ff(localEnd.x * localEnd.x + localEnd.z * localEnd.z);
    float distance = (center - localStart).Length();
    if (rodLength != 0.0f && distance != 0.0f) {
        float ratio = (Square(radius) + Square(distance) - Square(rodLength)) / (2.0f * radius * distance);
        vector3 along = (center - localStart) * (1.0f / distance);
        vector3 across(-along.z, 0.0f, along.x);
        float cosine = Clamp(ratio, -1.0f, 1.0f);
        float sine = x_sqrt__Ff(1.0f - Square(cosine));
        vector3 first = center - along * (radius * cosine) + across * (radius * sine);
        vector3 second = center - along * (radius * cosine) - across * (radius * sine);
        float firstSquare = (first - localEnd).LengthSquared();
        float secondSquare = (second - localEnd).LengthSquared();
        vector3 target;
        if (isParallel) {
            RemoveAlong(direction, wheel->YAxisInWorld());
            direction.Normalize();
            vector3 point = start;
            point += direction * m_rodLength;
            target = wheel->UnscaledLocalPosition(point);
        } else if (firstSquare <= secondSquare) {
            target = first;
        } else {
            target = second;
        }
        radian3 turn;
        turn.Set(0.0f, x_MinAngleDiff__Fff(target.Heading(), localEnd.Heading()), 0.0f);
        wheel->Turn(0, &turn, 0, 1, 0, 0);
        vector3 local = rod->LocalDirection(toWheel->TargetConnectPoint() - start);
        turn.Set(x_ModAngle2__Ff(3.1415927f - x_atan2__Fff(local.y, local.z)), 0.0f, 0.0f);
        rod->Turn(0, &turn, 0, 1, 0, 0);
        rod->GetHotPoint(toRod->m_targetPoint, matrix);
        vector3 rodStart = matrix.Position();
        rod->Move(start - rodStart, 0, 0);
    }
}

// The rod turns on a pin of the wheel, and its other end moves the piston along the Y axis of the piston.
void CMachineConnection::ApplyWheelToRodToPistonConnection() {
    CActor* rod = m_source;
    CActor* piston = m_target;
    CActor* wheel = rod->DrivingMachinePart();
    CMachineConnection* toPiston = rod->FindMachineConnection(piston);
    CMachineConnection* toRod;
    if (wheel) {
        toRod = wheel->FindMachineConnection(rod);
        if (toRod && toRod->m_type != kWheelToRod)
            toRod = 0;
    }
    if (!wheel || !toRod || !toPiston) {
        if (!g_hasWarnedOfPistonRod) {
            _g_Game->LogWarning("Wheel->rod->piston connection is not set up correctly");
            g_hasWarnedOfPistonRod = 1;
        }
        return;
    }
    matrix4 matrix;
    vector3 start = toRod->SourceConnectPoint();
    vector3 end = toPiston->TargetConnectPoint();
    if (m_rodLength == 0.0f) {
        rod->GetHotPoint(toPiston->m_sourcePoint, matrix);
        vector3 rodEnd = matrix.Position();
        rod->GetHotPoint(toRod->m_targetPoint, matrix);
        vector3 rodStart = matrix.Position();
        m_rodLength = piston->UnscaledLocalDirection(rodStart - rodEnd).Length();
    }
    vector3 localStart = piston->UnscaledLocalPosition(start);
    vector3 localEnd = piston->UnscaledLocalPosition(end);
    vector3 across = localStart - localEnd;
    across.y = 0.0f;
    float distance = across.Length();
    float square = Square(m_rodLength) - Square(distance);
    if (square >= 0.0f) {
        float middle = localStart.y;
        float height = x_sqrt__Ff(square);
        float low = middle - height;
        float high = middle + height;
        float y = Absolute(localEnd.y - low) <= Absolute(localEnd.y - high) ? low : high;
        y -= localEnd.y;
        vector3 step = piston->YAxisInWorld() * y;
        piston->Move(step, 0, 1);
        vector3 local = rod->LocalDirection(toPiston->TargetConnectPoint() - start);
        radian3 turn;
        turn.Set(3.1415927f - x_atan2__Fff(local.y, local.z), 0.0f, 0.0f);
        rod->Turn(0, &turn, 0, 1, 0, 0);
        rod->GetHotPoint(toRod->m_targetPoint, matrix);
        vector3 rodStart = matrix.Position();
        rod->Move(start - rodStart, 0, 0);
    }
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CMachineConnection::Update() {
    if (m_source && m_target) {
        CActor* source = m_source;
        CActor* target = m_target;
        switch (m_type) {
        case kWeld:
            ApplyWeldConnection();
            break;
        case kFollow: {
            vector3 position = source->WorldPosition(m_offset);
            vector3 step = position - target->Position();
            CCollisionSubspace space;
            target->m_movement = step;
            target->Move(space);
            break;
        }
        case kWheelToRodToWheel:
            ApplyWheelToRodToWheelConnection();
            break;
        case kWheelToRodToPiston:
            ApplyWheelToRodToPistonConnection();
            break;
        case kChannel:
        case kType3:
        case kWheelToRod:
            break;
        }
        m_targetPosition = target->Position();
        m_sourcePosition = source->Position();
        m_sourceAngles = source->Angles();
    }
}

CMachineConnection::~CMachineConnection() {}

int CMachinePartFormula::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, MemberProperties__19CMachinePartFormula)) {
        found = 1;
        if (parser.IsName("TaCh"))
            m_targetChannel++;
        else if (parser.IsName("App"))
            m_applyType++;
    }
    return found;
}

vector3 CMachineConnection::SourceConnectPoint() const {
    vector3 point;
    if (m_sourcePoint >= 0) {
        matrix4 matrix;
        m_source->GetHotPoint(m_sourcePoint, matrix);
        point = matrix.Position();
    } else {
        point = m_source->WorldPosition(m_connectPoint);
    }
    return point;
}

vector3 CMachineConnection::TargetConnectPoint() const {
    vector3 point;
    if (m_targetPoint >= 0) {
        matrix4 matrix;
        m_target->GetHotPoint(m_targetPoint, matrix);
        point = matrix.Position();
    } else {
        point = m_target->WorldPosition(m_connectPoint);
    }
    return point;
}

// The string and the constants of functions that the original linker removed; nothing reads them.
extern const char lbl_8026C884[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_8026C8AC = 0.5f;
extern const float lbl_8026C8B0 = 0.0f;
extern const float lbl_8026C8B4 = 1.0f;
extern const float lbl_8026C8B8 = 0.25f;
extern const float lbl_8026C8BC = 0.5f;
extern const float lbl_8026C8C0 = 0.0f;
extern const float lbl_8026C8C4 = 0.017453292f;
extern const float lbl_8026C8C8 = 57.295776f;
extern const float lbl_8026C8CC = 0.0f;
extern const float lbl_8026C8D0 = 6.2831855f;
extern const float lbl_8026C8D4 = 0.0f;
extern const float lbl_8026C8D8 = 1.0f;
extern const float lbl_8026C8DC = 0.0f;
extern const float lbl_8026C8E0 = 1.0f;
extern const float lbl_8026C8E4 = 1.0f;
