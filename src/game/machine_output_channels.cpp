// Vexx (GJXP51) - CMachinePartFormula: reads and changes the output channels of an actor
// Five functions of 0x80102B1C - 0x8010C100. A channel is one number of an actor, such as an angle, a volume or a color part.
#pragma interface
#include "game/machine_output_types.hpp"

class CMachinePartFormula {
public:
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
        kTuning0, kTuning4, kTuning8, kTuning12, kTuning16, kTuning20 // 63
    };

    static float ChannelValue(const CActor& actor, OutputChannelType channel);
    static void SetChannel(CActor& actor, OutputChannelType channel, float value);
    static void AddToChannel(CActor& actor, OutputChannelType channel, float value);
    static void AddToChannel(CActor& actor, OutputChannelType channel, float value, float minimum, float maximum);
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
inline void SetModulatorValue(int category, float value) { AAA_CategorySetModulatorValue(category, 0, Clamp(value, 0.0f, 1.0f)); }
// Keeps an angle in a range that may cross zero. A range without a size does not limit it.
inline float ClampAngle(float angle, float low, float high) {
    if (low >= high)
        return angle;
    if (low >= 0.0f) {
        angle = x_ModAngle__Ff(angle);
        return Clamp(angle, low, high);
    }
    if (high <= 0.0f) {
        angle = x_ModAngle__Ff(angle);
        if (angle != 0.0f)
            angle -= 6.2831855f;
        return Clamp(angle, low, high);
    }
    angle = x_ModAngle2__Ff(angle);
    low = x_ModAngle2__Ff(low);
    high = x_ModAngle2__Ff(high);
    return Clamp(angle, low, high);
}
inline float ModulatorValue(int category) {
    float value;
    AAA_CategoryGetModulatorValue(category, 0, &value);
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
        value = actor.m_level->m_fog.m_thickness;
        break;
    case kFogNearest:
        value = actor.m_level->m_fog.m_nearest;
        break;
    case kFogFarthest:
        value = actor.m_level->m_fog.m_farthest;
        break;
    case kFogRed:
        value = actor.m_level->m_fog.m_color.r;
        break;
    case kFogGreen:
        value = actor.m_level->m_fog.m_color.g;
        break;
    case kFogBlue:
        value = actor.m_level->m_fog.m_color.b;
        break;
    case kFogGray:
        value = actor.m_level->m_fog.m_color.r;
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
        value = ModulatorValue(0);
        break;
    case kSoundCategory1:
        value = ModulatorValue(1);
        break;
    case kSoundCategory2:
        value = ModulatorValue(2);
        break;
    case kSoundCategory3:
        value = ModulatorValue(3);
        break;
    case kSoundCategory4:
        value = ModulatorValue(4);
        break;
    case kSoundCategory5:
        value = ModulatorValue(5);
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
        level.m_fog.SetThickness(value);
        break;
    case kFogNearest:
        level.m_fog.SetNearest(value);
        break;
    case kFogFarthest:
        level.m_fog.SetFarthest(value);
        break;
    case kFogRed:
        level.m_fog.SetRed(value);
        break;
    case kFogGreen:
        level.m_fog.SetGreen(value);
        break;
    case kFogBlue:
        level.m_fog.SetBlue(value);
        break;
    case kFogGray:
        level.m_fog.SetColor(value, value, value);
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
        SetModulatorValue(0, value);
        break;
    case kSoundCategory1:
        SetModulatorValue(1, value);
        break;
    case kSoundCategory2:
        SetModulatorValue(2, value);
        break;
    case kSoundCategory3:
        SetModulatorValue(3, value);
        break;
    case kSoundCategory4:
        SetModulatorValue(4, value);
        break;
    case kSoundCategory5:
        SetModulatorValue(5, value);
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
        CFog& fog = level.m_fog;
        fog.SetThickness(fog.m_thickness + value);
        break;
    }
    case kFogNearest: {
        CFog& fog = level.m_fog;
        fog.SetNearest(fog.m_nearest + value);
        break;
    }
    case kFogFarthest: {
        CFog& fog = level.m_fog;
        fog.SetFarthest(fog.m_farthest + value);
        break;
    }
    case kFogRed: {
        CFog& fog = level.m_fog;
        fog.SetRed(fog.m_color.r + value);
        break;
    }
    case kFogGreen: {
        CFog& fog = level.m_fog;
        fog.SetGreen(fog.m_color.g + value);
        break;
    }
    case kFogBlue: {
        CFog& fog = level.m_fog;
        fog.SetBlue(fog.m_color.b + value);
        break;
    }
    case kFogGray: {
        CFog& fog = level.m_fog;
        float gray = fog.m_color.r + value;
        fog.SetColor(gray, gray, gray);
        break;
    }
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
        SetModulatorValue(0, ModulatorValue(0) + value);
        break;
    case kSoundCategory1:
        SetModulatorValue(1, ModulatorValue(1) + value);
        break;
    case kSoundCategory2:
        SetModulatorValue(2, ModulatorValue(2) + value);
        break;
    case kSoundCategory3:
        SetModulatorValue(3, ModulatorValue(3) + value);
        break;
    case kSoundCategory4:
        SetModulatorValue(4, ModulatorValue(4) + value);
        break;
    case kSoundCategory5:
        SetModulatorValue(5, ModulatorValue(5) + value);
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
        {
            vector3 axis = actor.XAxisInWorld();
            float along = Dot(position, axis);
            position += axis * (Clamp(along + value, minimum, maximum) - along);
        }
        actor.AddMovementTowards(position);
        break;
    }
    case kLocalY: {
        vector3 position = actor.Position();
        {
            vector3 axis = actor.YAxisInWorld();
            float along = Dot(position, axis);
            position += axis * (Clamp(along + value, minimum, maximum) - along);
        }
        actor.AddMovementTowards(position);
        break;
    }
    case kLocalZ: {
        vector3 position = actor.Position();
        {
            vector3 axis = actor.ZAxisInWorld();
            float along = Dot(position, axis);
            position += axis * (Clamp(along + value, minimum, maximum) - along);
        }
        actor.AddMovementTowards(position);
        break;
    }
    case kAngleX: {
        radian3 angles = actor.Angles();
        angles.x = ClampAngle(actor.Angles().x + ToRadians(value), ToRadians(minimum), ToRadians(maximum));
        actor.TurnTo(angles);
        break;
    }
    case kAngleY: {
        radian3 angles = actor.Angles();
        angles.y = ClampAngle(actor.Angles().y + ToRadians(value), ToRadians(minimum), ToRadians(maximum));
        actor.TurnTo(angles);
        break;
    }
    case kAngleZ: {
        radian3 angles = actor.Angles();
        angles.z = ClampAngle(actor.Angles().z + ToRadians(value), ToRadians(minimum), ToRadians(maximum));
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
        {
            vector3& velocity = actor.EditVelocity();
            vector3 axis = actor.XAxisInWorld();
            float along = Dot(velocity, axis);
            velocity += axis * (Clamp(along + value, minimum, maximum) - along);
        }
        break;
    case kLocalVelocityY:
        {
            vector3& velocity = actor.EditVelocity();
            vector3 axis = actor.YAxisInWorld();
            float along = Dot(velocity, axis);
            velocity += axis * (Clamp(along + value, minimum, maximum) - along);
        }
        break;
    case kLocalVelocityZ:
        {
            vector3& velocity = actor.EditVelocity();
            vector3 axis = actor.ZAxisInWorld();
            float along = Dot(velocity, axis);
            velocity += axis * (Clamp(along + value, minimum, maximum) - along);
        }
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
        CFog& fog = level.m_fog;
        fog.SetThickness(Clamp(fog.m_thickness + value, minimum, maximum));
        break;
    }
    case kFogNearest: {
        CFog& fog = level.m_fog;
        fog.SetNearest(Clamp(fog.m_nearest + value, minimum, maximum));
        break;
    }
    case kFogFarthest: {
        CFog& fog = level.m_fog;
        fog.SetFarthest(Clamp(fog.m_farthest + value, minimum, maximum));
        break;
    }
    case kFogRed: {
        CFog& fog = level.m_fog;
        fog.SetRed(Clamp(fog.m_color.r + value, minimum, maximum));
        break;
    }
    case kFogGreen: {
        CFog& fog = level.m_fog;
        fog.SetGreen(Clamp(fog.m_color.g + value, minimum, maximum));
        break;
    }
    case kFogBlue: {
        CFog& fog = level.m_fog;
        fog.SetBlue(Clamp(fog.m_color.b + value, minimum, maximum));
        break;
    }
    case kFogGray: {
        CFog& fog = level.m_fog;
        float gray = Clamp(fog.m_color.r + value, minimum, maximum);
        fog.SetColor(gray, gray, gray);
        break;
    }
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
        SetModulatorValue(0, Clamp(ModulatorValue(0) + value, minimum, maximum));
        break;
    case kSoundCategory1:
        SetModulatorValue(1, Clamp(ModulatorValue(1) + value, minimum, maximum));
        break;
    case kSoundCategory2:
        SetModulatorValue(2, Clamp(ModulatorValue(2) + value, minimum, maximum));
        break;
    case kSoundCategory3:
        SetModulatorValue(3, Clamp(ModulatorValue(3) + value, minimum, maximum));
        break;
    case kSoundCategory4:
        SetModulatorValue(4, Clamp(ModulatorValue(4) + value, minimum, maximum));
        break;
    case kSoundCategory5:
        SetModulatorValue(5, Clamp(ModulatorValue(5) + value, minimum, maximum));
        break;
    case kTuning0:
        level.m_tuning->m_values[0] = Clamp(level.m_tuning->m_values[0] + value, minimum, maximum);
        break;
    case kTuning4:
        level.m_tuning->m_values[1] = Clamp(level.m_tuning->m_values[1] + value, minimum, maximum);
        break;
    case kTuning8:
        level.m_tuning->m_values[2] = Clamp(level.m_tuning->m_values[2] + value, minimum, maximum);
        break;
    case kTuning12:
        level.m_tuning->m_values[3] = Clamp(level.m_tuning->m_values[3] + value, minimum, maximum);
        break;
    case kTuning16:
        level.m_tuning->m_values[4] = Clamp(level.m_tuning->m_values[4] + value, minimum, maximum);
        break;
    case kTuning20:
        level.m_tuning->m_values[5] = Clamp(level.m_tuning->m_values[5] + value, minimum, maximum);
        break;
    }
}
