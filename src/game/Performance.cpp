// Vexx (GJXP51) - CPerformance: a recorded movement that an actor plays back
// Range: 0x80127848 - 0x80129BD0 (9096 bytes, 21 functions). Built with -mps-float.
#include "game/performance.hpp"
#include "game/collision_record.hpp"
#include "game/property_parser.hpp"

// No code of the game reads these
extern "C" {
extern const char lbl_8026F108[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026F134[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026F150[] = "Y";
extern const char lbl_8026F154[] = "S";
extern const float lbl_8026F158 = 0.0f;
extern const char lbl_8026F15C[] = "Filename not saved in release builds.";
extern const char lbl_8026F184[] = "Size";
extern const char lbl_8026F18C[] = "Start";
extern const char lbl_8026F194[] = "Time";
extern const char lbl_8026F19C[] = "Sample";
extern const char lbl_8026F1A4[] = "Rate";
extern const char lbl_8026F1AC[] = "Stream";
extern const char lbl_8026F1B4[] = "BeginWith";
extern const char lbl_8026F1C0[] = "EndWith";
extern const char lbl_8026F1C8[] = "AbortWith";
extern const char lbl_8026F1D4[] = "BeginMode";
extern const char lbl_8026F1E0[] = "EndMode";
extern const char lbl_8026F1E8[] = "AbortMode";
extern const char lbl_8026F1F4[] = "Degrees";
extern const char lbl_8026F1FC[] = "Meters";
extern const char lbl_8026F204[] = "Fall";
// The names of the properties
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
const char* lbl_802A64F0 __attribute__((aligned(8))) = lbl_8026F184;
const char* lbl_802A64F4 = lbl_8026F18C;
const char* lbl_802A64F8 = lbl_8026F194;
const char* lbl_802A64FC = lbl_8026F19C;
const char* lbl_802A6500 = lbl_8026F1A4;
const char* lbl_802A6504 = lbl_8026F1AC;
const char* lbl_802A6508 = lbl_8026F1B4;
const char* lbl_802A650C = lbl_8026F1C0;
const char* lbl_802A6510 = lbl_8026F1C8;
const char* lbl_802A6514 = lbl_8026F1D4;
const char* lbl_802A6518 = lbl_8026F1E0;
const char* lbl_802A651C = lbl_8026F1E8;
const char* lbl_802A6520 = lbl_8026F1F4;
const char* lbl_802A6524 = lbl_8026F1FC;
const char* lbl_802A6528 = lbl_8026F204;
extern const float lbl_8026F20C = 0.0f;
}

class CDebugIF;
class CGame;

extern "C" {
extern CGame* _g_Game;
extern CDebugIF lbl_80309C16;
void Print__7CDebugIFiPCce(CDebugIF*, int, const char*, ...);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
void* memset(void*, int, int, ...);
float x_MinAngleDiff__Fff(float, float);
void FirstActorByName__10CActorTreeCFPCc(CActor** found, CActorTree*, const char* name, ...);
}
const float& LargestFloat(const float& a, const float& b) __asm__("max__H1Zf_5x_stdRCX01T1_RCX01");
const float& SmallestFloat(const float& a, const float& b) __asm__("min_f___5x_stdFRCfRCf");

// 0x80127848 (1216 bytes)
// Reads one snapshot from the stream: the changes as scaled bytes, or the new values as floats. The bits of the first two bytes tell which values
// follow. Returns 0, and stays at the same place, if the kind is unknown.
int CPerformanceStream::GetSnapShot(CPerformanceSnapShot& snapShot, float meters, float degrees) {
    enum { kHasMore = 1, kChanges = 0, kValues = 0x40 };
    int start = m_offset;
    int isRead = 0;
    unsigned char flags[3];
    flags[0] = 0;
    flags[1] = 0;
    int header = ReadFlags();
    flags[0] = header & 0x3F;
    int kind = header & 0xC0;
    if ((header & kHasMore) == 0) {
        flags[1] = 0;
    } else {
        flags[1] = ReadFlags();
    }
    if (kind == kChanges) {
        if (flags[0] & 32) snapShot.m_position.x += (float)ReadByte() * meters;
        if (flags[0] & 16) snapShot.m_position.y += (float)ReadByte() * meters;
        if (flags[0] & 8) snapShot.m_position.z += (float)ReadByte() * meters;
        if (flags[0] & 4) snapShot.m_angles.x += (float)ReadByte() * degrees * 0.017453292f;
        if (flags[0] & 2) snapShot.m_angles.y += (float)ReadByte() * degrees * 0.017453292f;
        if (flags[1] & 128) snapShot.m_angles.z += (float)ReadByte() * degrees * 0.017453292f;
    } else if (kind == kValues) {
        if (flags[0] & 32) snapShot.m_position.x = ReadFloat();
        if (flags[0] & 16) snapShot.m_position.y = ReadFloat();
        if (flags[0] & 8) snapShot.m_position.z = ReadFloat();
        if (flags[0] & 4) snapShot.m_angles.x = ReadFloat();
        if (flags[0] & 2) snapShot.m_angles.y = ReadFloat();
        if (flags[1] & 128) snapShot.m_angles.z = ReadFloat();
    } else {
        goto fail;
    }
    if (flags[1] & 64) snapShot.m_mode = ReadByte();
    isRead = 1;
    goto end;
fail:
    m_offset = start;
    isRead = 0;
end:
    return isRead;
}

// The constructor reads its constants like variables: they are declared without `const` here and defined after it.
extern float zero __asm__("lbl_8026F21C");
extern float usualSample __asm__("lbl_8026F220");
extern float one __asm__("lbl_8026F224");
extern float usual60 __asm__("lbl_8026F228");
extern const float usualMeters __asm__("lbl_8026F22C");

// INFERRED: the name. Two members are set by reference in retail: that changes the order of the stores.
template <class T>
static inline void Assign(T& member, const T& value) {
    member = value;
}

// 0x80127D08 (272 bytes)
CPerformance::CPerformance() {
    m_start = zero;
    m_time = zero;
    m_sampleLeft = zero;
    m_elapsed = zero;
    m_performer.Link(0);
    unknown40 = 0;
    unknown44 = 0;
    m_isPlaying = 0;
    m_stream = new CPerformanceStream;
    Assign(m_sample, usualSample);
    Assign(m_fall, one);
    unknown60 = usual60;
    m_degrees = m_fall;
    m_meters = usualMeters;
    m_rate = m_fall;
    unknown108 = 0;
    unknown112 = 0;
    m_beginWith = kSetPlace;
    m_endWith = kKeepMode;
    m_abortWith = kIgnore;
    m_snapShot = new CPerformanceSnapShot;
    unknown92 = new CPerformanceSnapShot;
}

extern "C" {
extern const float lbl_8026F21C = 0.0f;
extern const float lbl_8026F220 = 0.0333f;
extern const float lbl_8026F224 = 1.0f;
extern const float lbl_8026F228 = 1.5f;
extern const float lbl_8026F22C = 0.01f;
}

// 0x80127E18 (276 bytes)
CPerformance::~CPerformance() {
    delete m_stream;
    m_stream = 0;
    delete m_snapShot;
    m_snapShot = 0;
    delete unknown92;
    unknown92 = 0;
}

// 0x80127F2C (464 bytes)
CPerformance* CPerformance::CreateByParsing(CTextFileParser& parser) {
    CPerformance* performance = new CPerformance;
    performance->m_name = parser.Value();
    Print__7CDebugIFiPCce(&lbl_80309C16, 0, "Loading performance '%s'...\n", performance->m_name.c_str());
    int depth = parser.Indentation();
    parser.GetNext();
    while (1) {
        if (parser.IsDone()) break;
        if (parser.Indentation() < depth + 1) break;
        if (performance->ParseProperty(parser)) {
            parser.GetNext();
        } else if (parser == lbl_802A6504) {
            x_std::string& data = performance->m_stream->m_data;
            data.resize(0, 0);
            const char* text = parser.RawData();
            data.append(text, parser.RawDataLength());
            parser.GetNext();
        } else {
            parser.NoteFailure("Performance property");
            parser.GetNext();
        }
    }
    return performance;
}

extern "C" const char lbl_8026F268[] = "Unable to find actor matching performance '%s'";

static inline bool IsSet(const CLinkedRef& actor) { return actor.m_target != 0; }
static inline int ModeOf(const CActor& actor) { return actor.m_mode.Get() ? actor.m_mode->m_current : 0; }
static inline bool IsUpdated(const CActor& actor) { return actor.HasPublicSettings(CActor::kNeverUpdates) == 0 && actor.m_isActive != 0; }
static inline bool ModeIsUpdated(const CActor& actor) { return actor.m_mode.IsSet() && actor.m_mode->m_isUpdated != 0 && actor.GetIsActive() != 0; }
static inline bool ModeIsManaged(const CActor& actor) { return actor.m_mode.IsSet() && actor.m_mode->m_isManaged != 0 && actor.GetIsActive() != 0; }
static inline float GravityOf(const CActor& actor) { return actor.m_physics ? actor.m_physics->m_gravity : 0.0f; }
static inline float HoldOf(const CActor& actor) { return actor.m_timers.Get() ? actor.m_timers->m_hold : 0.0f; }
static inline CGroundStepper* StepperOf(const CActor& actor) { return actor.m_specialties.Get() ? actor.m_specialties->m_stepper : 0; }
// The stepper through a method, as in retail
static inline CGroundStepper* EditStepper(const CActor& actor) { return actor.m_specialties.Get() ? actor.m_specialties->Stepper() : 0; }

// 0x801280FC (488 bytes)
void CPerformance::SavePerformerSettings() {
    if (!IsSet(m_performer)) return;
    m_oldMode = ModeOf(*m_performer.operator->());
    m_wasUpdated = IsUpdated(*m_performer.operator->());
    m_modeWasUpdated = ModeIsUpdated(*m_performer.operator->());
    m_modeWasManaged = ModeIsManaged(*m_performer.operator->());
    m_oldGravity = GravityOf(*m_performer.operator->());
    m_oldCollidesWith = m_performer->m_collidesWith;
    m_oldHold = HoldOf(*m_performer.operator->());
    m_steppedBefore = StepperOf(*m_performer.operator->()) != 0 && StepperOf(*m_performer.operator->())->m_isUsed != 0;
}

static inline int MovesByPhysics(const CActorMotion* motion) {
    int moves = 1;
    if ((motion->m_kind & 1) == 0) moves = 0;
    return moves;
}
// The performance moves the actor from now on: nothing else does. INFERRED: the name.
static inline void TakeControl(CLinkedRef& performer, int takesPhysics) {
    if (IsSet(performer)) {
        performer->SetModeUpdated(0);
        performer->SetNeverUpdates(1);
        if (takesPhysics != 0) {
            performer->UseStep(0);
            performer->SetGravityEffect(0.0f);
            performer->m_collidesWith &= ~2u;
        }
    }
}

// 0x801282E4 (724 bytes)
void CPerformance::StartPlaying(CActor* actor) {
    m_performer.Link(actor);
    m_stream->m_offset = 0;
    m_elapsed = 0.0f;
    m_fallen = 0.0f;
    m_hasArrived = 0;
    m_startLeft = m_start;
    m_isPlaying = 1;
    int takesPhysics = 1;
    m_performer->m_privateSettings |= 0x00040000u;
    SavePerformerSettings();
    m_sampleLeft = 0.0f;
    m_isInPlace = 0;
    m_isTurned = 0;
    if (ReadSnapShot() != 0) {
        switch (m_beginWith) {
        case kMoveToPlace:
        case kMoveToPlaceInMode:
            m_isInPlace = 0;
            m_isTurned = 0;
            if (m_beginWith == kMoveToPlaceInMode) actor->SetMode(m_beginMode.c_str());
            if (m_performer->m_motion != 0 && MovesByPhysics(m_performer->m_motion)) {
                takesPhysics = 0;
                if (StepperOf(*m_performer.operator->()) == 0) {
                    m_performer->UseStep(1);
                    EditStepper(*m_performer.operator->())->m_up = m_performer->m_motion->m_stepHeight;
                    EditStepper(*m_performer.operator->())->m_down = m_performer->m_motion->m_stepHeight;
                } else if (StepperOf(*m_performer.operator->())->m_isUsed == 0) {
                    m_performer->UseStep(1);
                }
            }
            break;
        case kSetPlace: {
            CPerformanceSnapShot* place = m_snapShot;
            m_isInPlace = 1;
            m_isTurned = 1;
            actor->SetPosition(place->m_position);
            actor->SetRotations(place->m_angles);
            actor->SetMode(place->m_mode);
            break;
        }
        }
    }
    TakeControl(m_performer, takesPhysics);
}

// 0x801285B8 (260 bytes)
void CPerformance::RestorePerformerSettings() {
    if (m_isPlaying != 0) {
        if (IsSet(m_performer)) {
            CLinkedRef& performer = m_performer;
            performer->SetModeUpdated(m_modeWasUpdated);
            performer->SetModeIsManaged(m_modeWasManaged);
            performer->SetNeverUpdates(m_wasUpdated == 0);
            performer->SetGravityEffect(m_oldGravity);
            performer->m_collidesWith = m_oldCollidesWith;
            performer->Hold(m_oldHold);
            if (m_steppedBefore != 0) performer->UseStep(m_steppedBefore);
            performer->m_privateSettings &= ~0x00040000u;
        }
        m_performer.Link(0);
        m_isPlaying = 0;
    }
}

// 0x801286BC (304 bytes)
void CPerformance::End() {
    if (IsSet(m_performer)) {
        CActor& actor = *m_performer;
        RestorePerformerSettings();
        switch (m_endWith) {
        case kKeepMode: {
            int mode = ModeOf(actor);
            actor.SetMode(0);
            actor.SetMode(mode);
            break;
        }
        case kRepeat:
            StartPlaying(&actor);
            break;
        case kEndInMode:
            actor.SetMode(0);
            actor.SetMode(m_endMode.c_str());
            break;
        case kRemoveActor:
            actor.End();
            break;
        }
    }
}

// 0x801287EC (240 bytes)
void CPerformance::Abort() {
    if (IsSet(m_performer)) {
        CActor& actor = *m_performer;
        switch (m_abortWith) {
        case kIgnore:
            break;
        case kRestart:
            RestorePerformerSettings();
            StartPlaying(&actor);
            break;
        case kAbortInMode:
            RestorePerformerSettings();
            actor.SetMode(0);
            actor.SetMode(m_abortMode.c_str());
            break;
        case kAbortAndRemoveActor:
            RestorePerformerSettings();
            actor.End();
            break;
        }
    }
}

static inline float Square(float v) { return v * v; }

// 0x801288DC (1048 bytes)
// Moves the actor towards `target`, where it must be after `time`. Uses up `left`; `lost` grows when something is in the way.
// Returns 1 when the actor has arrived.
int CPerformance::Blend(CActor& actor, float& left, float& lost, const CPerformanceSnapShot& target, float time) {
    int isDone = 0;
    int moves;
    if (time <= 0.001f || left >= time - 0.001f) isDone = 1;
    vector3 to(0.0f, 0.0f, 0.0f);
    vector3 from = actor.m_position;
    if (isDone) {
        to = target.m_position;
        actor.SetRotations(target.m_angles);
        moves = 1;
    } else {
        to = from;
        float part = left / time;
        radian3 angles = actor.m_rotation.Angles();
        float dx = m_snapShot->m_position.x - to.x;
        if (dx != 0.0f) to.x += dx * part;
        float dy = m_snapShot->m_position.y - to.y;
        if (dy != 0.0f) to.y += dy * part;
        float dz = m_snapShot->m_position.z - to.z;
        if (dz != 0.0f) to.z += dz * part;
        float turn = x_MinAngleDiff__Fff(m_snapShot->m_angles.x, angles.x);
        if (turn != 0.0f) angles.x += turn * part;
        turn = x_MinAngleDiff__Fff(m_snapShot->m_angles.y, angles.y);
        if (turn != 0.0f) angles.y += turn * part;
        turn = x_MinAngleDiff__Fff(m_snapShot->m_angles.z, angles.z);
        if (turn != 0.0f) angles.z += turn * part;
        actor.SetRotations(angles);
        moves = 1;
    }
    float used = isDone ? time : left;
    if (moves) {
        CCollisionResponse tries(1);
        vector3 movement = to - from;
        while (tries.m_isBlocked != 0 && tries.m_mode > 0) {
            CCollision collision;
            if (actor.Move(movement, collision, tries, 0) != 0) {
                tries.m_isBlocked = 0;
            } else {
                movement = collision.BouncedMovement();
            }
            tries.m_mode--;
        }
        vector3 missing = actor.m_position - to;
        if (missing.LengthSquared() <= Square(0.01f) || AbortsWith() == kIgnore) {
            actor.SetPosition(to);
            if (isDone) actor.SetMode(target.m_mode);
        } else {
            lost += used;
            isDone = 0;
            actor.SetPosition(from);
        }
    }
    float rest = left - time;
    float none = 0.0f;
    left = LargestFloat(rest, none);
    return isDone;
}

static inline vector3& EditVelocity(CActor& actor) {
    if (actor.m_physics == 0) actor.AddPhysics();
    return actor.m_physics->m_velocity;
}

// 0x80128CF4 (1056 bytes)
// Brings the actor to the first snapshot, then moves it from one snapshot to the next until the time is used up. Returns 1 when the performance is
// over.
int CPerformance::AdvancePlaying(float time) {
    int isOver = 0;
    CActor& actor = *m_performer;
    if (m_isInPlace == 0 || m_isTurned == 0) {
        if (MoveToTarget(time) != 0) {
            CPerformanceSnapShot* place = m_snapShot;
            actor.SetPosition(place->m_position);
            actor.SetRotations(place->m_angles);
            actor.SetMode(place->m_mode);
            TakeControl(m_performer, 1);
        } else {
            actor.UpdateDuringPerformance(time);
        }
        isOver = 0;
    } else if (IsAtEnd() && m_hasArrived != 0) {
        End();
        isOver = m_isPlaying == 0;
    } else {
        time *= m_rate;
        float wait = m_startLeft;
        if (wait > 0.0f) {
            wait -= time;
            m_startLeft = wait;
            if (m_start <= 0.0f) {
                time = -wait;
                m_startLeft = 0.0f;
            }
        }
        if (m_startLeft <= 0.0f) {
            float left = time;
            float lost = 0.0f;
            m_elapsed += time;
            m_hasArrived = Blend(actor, left, lost, *m_snapShot, m_sampleLeft);
            float used = time - left;
            if (m_hasArrived == 0 && lost > 0.0f) {
                lost += left;
                left = 0.0f;
            }
            float rest;
            float none;
            m_sampleLeft = m_hasArrived == 0 ? (rest = m_sampleLeft - used + lost, none = 0.0f, LargestFloat(rest, none)) : 0.0f;
            if (m_sampleLeft <= 0.0f) m_sampleLeft = m_sample;
            while (m_hasArrived != 0 && !IsAtEnd()) {
                m_hasArrived = 0;
                m_sampleLeft = m_sample;
                if (ReadSnapShot() != 0 && left > 0.0f) {
                    float before = left;
                    m_hasArrived = Blend(actor, left, lost, *m_snapShot, m_sampleLeft);
                    float rest = m_sampleLeft - (before - lost - left);
                    float none = 0.0f;
                    m_sampleLeft = LargestFloat(rest, none);
                }
            }
            m_fallen += lost;
            vector3& velocity = EditVelocity(actor);
            velocity.x = velocity.y = velocity.z = 0.0f;
            actor.UpdateDuringPerformance(time);
            float most = m_fall;
            if (m_fallen >= most) {
                if (m_abortWith != 0) {
                    if (m_abortWith != kIgnore) Abort();
                }
            }
        }
    }
    return isOver;
}

static inline float Absolute(float v) { return v < 0.0f ? -v : v; }
static inline float Clamp(float v, float low, float high) {
    if (v < low) return low;
    if (v > high) return high;
    return v;
}
static inline radian3& EditAngles(CActor& actor) {
    actor.m_oldParts |= CActor::kRotated;
    return actor.m_rotation.EditAngles();
}

// 0x80129114 (1148 bytes)
// Moves and turns the actor to the first snapshot, at its own speeds. Returns 1 when it is there.
int CPerformance::MoveToTarget(float time) {
    const float usualSpeed = 10.0f;
    const float usualTurnSpeed = 6.2831855f;
    const float nearDistance = 0.02f;
    const float nearAngle = 0.017453292f;
    CActor& actor = *m_performer;
    if (m_isInPlace == 0) {
        vector3 movement = m_snapShot->m_position - actor.m_position;
        float distance = movement.Length();
        if (distance <= nearDistance) {
            m_isInPlace = 1;
        } else {
            float speed = actor.m_motion != 0 && actor.m_motion->m_forwardSpeed != 0.0f ? actor.m_motion->m_forwardSpeed : usualSpeed;
            float step = speed * time;
            movement *= 1.0f / distance;
            movement *= SmallestFloat(distance, step);
            if (m_performer->m_motion != 0 && MovesByPhysics(m_performer->m_motion)) {
                EditVelocity(*m_performer.operator->()) *= 0.8f;
                m_performer->m_movement += movement;
            } else {
                vector3 next = actor.m_position + movement;
                actor.SetPosition(next);
            }
        }
    }
    if (m_isInPlace) actor.SetPosition(m_snapShot->m_position);
    if (m_isTurned == 0) {
        float yaw = m_isInPlace ? m_snapShot->m_angles.y : actor.WorldYawTo(m_snapShot->m_position);
        float turn = x_MinAngleDiff__Fff(yaw, actor.m_rotation.Angles().y);
        if (m_isInPlace && Absolute(turn) <= nearAngle) {
            m_isTurned = 1;
        } else {
            float speed = actor.m_motion != 0 && actor.m_motion->m_turnSpeeds.y != 0.0f ? actor.m_motion->m_turnSpeeds.y : usualTurnSpeed;
            float most = speed * time;
            float part = Clamp(turn, -most, most);
            EditAngles(actor).y += part;
        }
    }
    if (m_isTurned) EditAngles(actor).y = m_snapShot->m_angles.y;
    return m_isInPlace && m_isTurned;
}

extern "C" {
// Strings of the inline functions in x_debug.hpp, emitted by this file.
extern const char lbl_8026F2CC[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_8026F2F4[] = "";
extern const char lbl_8026F2F8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026F324[] = "OS HALTED in DebugHalt()\n";

}

static inline void ClearProperty(CProperty* entry, const int& size) { memset(entry, 0, size); }

struct CPropertyEntry : public CProperty {
    CPropertyEntry() { ClearProperty(this, 16); }
    CPropertyEntry& Set(const char* const& newName, const int& newKind, const int& newOffset) {
        name = newName;
        kind = newKind;
        offset = newOffset;
        return *this;
    }
};
enum PropertyKind { kFloat = 13, kChoice = 14, kString = 15 };  // INFERRED: the names

#define PERFORMANCE_OFFSET(member) ((unsigned int)&reinterpret_cast<CPerformance*>(16)->member - 16)

// The property table. Its constructor calls are 0x80129590 (1092 bytes) and 0x80129BA4 (44 bytes, the last function of the file).
static inline CPropertyEntry StartProperty() { return CPropertyEntry().Set(lbl_802A64F4, kFloat, PERFORMANCE_OFFSET(m_start)); }
static inline CPropertyEntry TimeProperty() { return CPropertyEntry().Set(lbl_802A64F8, kFloat, PERFORMANCE_OFFSET(m_time)); }
static inline CPropertyEntry SampleProperty() { return CPropertyEntry().Set(lbl_802A64FC, kFloat, PERFORMANCE_OFFSET(m_sample)); }
static inline CPropertyEntry MetersProperty() { return CPropertyEntry().Set(lbl_802A6524, kFloat, PERFORMANCE_OFFSET(m_meters)); }
static inline CPropertyEntry DegreesProperty() { return CPropertyEntry().Set(lbl_802A6520, kFloat, PERFORMANCE_OFFSET(m_degrees)); }
static inline CPropertyEntry RateProperty() { return CPropertyEntry().Set(lbl_802A6500, kFloat, PERFORMANCE_OFFSET(m_rate)); }
static inline CPropertyEntry BeginWithProperty() { return CPropertyEntry().Set(lbl_802A6508, kChoice, PERFORMANCE_OFFSET(m_beginWith)); }
static inline CPropertyEntry BeginModeProperty() { return CPropertyEntry().Set(lbl_802A6514, kString, PERFORMANCE_OFFSET(m_beginMode)); }
static inline CPropertyEntry EndWithProperty() { return CPropertyEntry().Set(lbl_802A650C, kChoice, PERFORMANCE_OFFSET(m_endWith)); }
static inline CPropertyEntry EndModeProperty() { return CPropertyEntry().Set(lbl_802A6518, kString, PERFORMANCE_OFFSET(m_endMode)); }
static inline CPropertyEntry AbortWithProperty() { return CPropertyEntry().Set(lbl_802A6510, kChoice, PERFORMANCE_OFFSET(m_abortWith)); }
static inline CPropertyEntry AbortModeProperty() { return CPropertyEntry().Set(lbl_802A651C, kString, PERFORMANCE_OFFSET(m_abortMode)); }
static inline CPropertyEntry FallProperty() { return CPropertyEntry().Set(lbl_802A6528, kFloat, PERFORMANCE_OFFSET(m_fall)); }
CPropertyEntry lbl_8030AB48[14] = {
    StartProperty(),
    TimeProperty(),
    SampleProperty(),
    MetersProperty(),
    DegreesProperty(),
    RateProperty(),
    BeginWithProperty(),
    BeginModeProperty(),
    EndWithProperty(),
    EndModeProperty(),
    AbortWithProperty(),
    AbortModeProperty(),
    FallProperty(),
    CPropertyEntry()
};

// The functions from here to the end are inline functions that retail emits between the static initializer and its stub. The pragmas make this file
// their home, so they are normal globals in .text and not linkonce copies.
#pragma implementation
#pragma interface

// 0x801299D4 (16 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline int CPerformance::StreamLength() const { return m_stream->m_data.length(); }

// 0x801299E4 (12 bytes)
// Name INFERRED (not recovered): describes what the code does.
inline int CPerformance::StreamOffset() const { return m_stream->m_offset; }

// 0x801299F0 (80 bytes)
inline int CPerformanceStream::ReadFlags() {
    int offset = m_offset;
    unsigned char value;
    x_memcpy(&value, m_data.c_str() + offset, 1);
    m_offset += 1;
    return value;
}

// 0x80129A40 (4 bytes): a method that does nothing. Nothing calls it.
extern "C" inline void fn_80129A40() {}

// 0x80129A44 (124 bytes)
// Finds the actor that has the name of the performance.
inline int CPerformance::StartPlaying(CLevel& level) {
    CActor* actor;
    int hasStarted = 1;
    FirstActorByName__10CActorTreeCFPCc(&actor, level.m_actors, m_name.c_str());
    if (actor == 0) {
        hasStarted = 0;
        LogWarning__5CGameFPCce(_g_Game, lbl_8026F268, m_name.c_str());
    } else {
        StartPlaying(actor);
    }
    return hasStarted;
}

// 0x80129AC0 (76 bytes)
// Returns 1 when the performance is over.
inline int CPerformance::Update(float time) {
    int isOver = 0;
    if (m_performer.m_target == 0) {
        isOver = 1;
    } else if (m_isPlaying != 0) {
        isOver = AdvancePlaying(time);
    }
    return isOver;
}

// 0x80129B0C (152 bytes)
// Name INFERRED (not recovered): describes what the code does.
inline int CPerformance::ParseProperty(CTextFileParser& parser) {
    int isKnown = 0;
    int size = 0;
    if (parser.GetProperty(this, lbl_8030AB48) != 0) {
        isKnown = 1;
    } else if (parser.Get(lbl_802A64F0, &size) != 0) {
        isKnown = 1;
        m_stream->m_data.reserve(size);
    }
    return isKnown;
}
