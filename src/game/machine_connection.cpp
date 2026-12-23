// Vexx (GJXP51) - CMachinePartFormula and CMachineConnection: machine parts that drive other actors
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

void CMachinePartFormula::Update(float dt) {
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
        static int hasWarned;
        if (!hasWarned) {
            _g_Game->LogWarning("Wheel->rod->wheel connection is not set up correctly");
            hasWarned = 1;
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
        static int hasWarned;
        if (!hasWarned) {
            _g_Game->LogWarning("Wheel->rod->piston connection is not set up correctly");
            hasWarned = 1;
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

// Property names, type (4 = flags, 8 = integer, 13 = float, 14 = name from a list), field offset and unit scale
extern const CProperty lbl_8026C54C[] = {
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

int CMachinePartFormula::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, lbl_8026C54C)) {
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
