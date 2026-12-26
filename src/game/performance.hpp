#ifndef GAME_PERFORMANCE_HPP
#define GAME_PERFORMANCE_HPP
#pragma interface
// CPerformance: a recorded movement that an actor plays back. Class, method and argument names are from the PS2 release. A comment "property"
// marks a member with a name from the property table of the class; the other member names are descriptive.
#include "game/x_std_string.hpp"
#include "game/actor.hpp"

// One recorded moment of the actor
struct CPerformanceSnapShot {
    vector3 m_position;    // 0
    radian3 m_angles;      // 12
    unsigned char m_mode;  // 24: for CActor::SetMode
};

// The recorded data and the place where the next read starts
class CPerformanceStream {
public:
    CPerformanceStream() : m_offset(0) {}

    int GetSnapShot(CPerformanceSnapShot& snapShot, float meters, float degrees);
    int ReadFlags();  // INFERRED: the name

    signed char ReadByte() {
        int offset = m_offset;
        signed char value;
        x_memcpy(&value, m_data.c_str() + offset, 1);
        m_offset += 1;
        return value;
    }
    float ReadFloat() {
        int offset = m_offset;
        float value;
        x_memcpy(&value, m_data.c_str() + offset, 4);
        m_offset += 4;
        return value;
    }

    x_std::string m_data;  // 0: property "Stream"
    int m_offset;          // 4
    int unknown8[7];
};

class CPerformance {
public:
    // INFERRED: the names
    enum BeginWith { kSetPlace, kMoveToPlace, kMoveToPlaceInMode };
    enum EndWith { kKeepMode, kRepeat, kEndInMode, kRemoveActor };
    enum AbortWith { kIgnore = 1, kRestart, kAbortInMode, kAbortAndRemoveActor };

    CPerformance();
    ~CPerformance();
    static CPerformance* CreateByParsing(CTextFileParser& parser);
    int ParseProperty(CTextFileParser& parser);  // INFERRED: the name

    int StartPlaying(CLevel& level);
    void StartPlaying(CActor* actor);
    int Update(float time);
    int AdvancePlaying(float time);
    int MoveToTarget(float time);
    int Blend(CActor& actor, float& left, float& lost, const CPerformanceSnapShot& target, float time);
    void SavePerformerSettings();
    void RestorePerformerSettings();
    void End();
    void Abort();

    // INFERRED: the names
    int StreamLength() const;
    int StreamOffset() const;
    int AbortsWith() const __asm__("SpeedUsedToDetermineWalkingMode__13CPlayerObjectFv");  // the retail symbol has a wrong name
    int IsAtEnd() const {
        int isAtEnd = 0;
        if (m_isPlaying == 0 || StreamOffset() >= StreamLength()) isAtEnd = 1;
        return isAtEnd;
    }
    int ReadSnapShot() { return m_stream->GetSnapShot(*m_snapShot, m_meters, m_degrees); }

    x_std::string m_name;          // 0
    CPerformanceStream* m_stream;  // 4
    float m_start;                 // 8: property "Start", the time before the performance begins
    float m_startLeft;             // 12
    float m_time;                  // 16: property "Time"
    float m_elapsed;               // 20
    float m_sampleLeft;            // 24: the time until the actor must be at m_snapShot
    CLinkedRef m_performer;        // 28
    int unknown40;
    int unknown44;
    int m_isPlaying;               // 48
    int unknown52;
    float m_sample;                // 56: property "Sample", the time between two snapshots
    float unknown60;
    float m_fall;                  // 64: property "Fall": the performance stops when the actor has fallen so far behind
    float m_degrees;               // 68: property "Degrees", the unit of the angles in the stream
    float m_meters;                // 72: property "Meters", the unit of the distances
    float m_fallen;                // 76: the time that the actor has lost
    float m_rate;                  // 80: property "Rate"
    CPerformanceSnapShot* m_snapShot;   // 84
    int m_hasArrived;              // 88: at m_snapShot
    CPerformanceSnapShot* unknown92;
    x_std::string unknown96;
    int unknown100;
    int unknown104;
    int unknown108;
    int unknown112;
    int m_beginWith;               // 116: property "BeginWith"
    int m_endWith;                 // 120: property "EndWith"
    int m_abortWith;               // 124: property "AbortWith"
    x_std::string m_beginMode;     // 128: property "BeginMode"
    x_std::string m_endMode;       // 132: property "EndMode"
    x_std::string m_abortMode;     // 136: property "AbortMode"
    int m_isInPlace;               // 140: MoveToTarget
    int m_isTurned;                // 144: MoveToTarget

    // What SavePerformerSettings keeps
    int m_oldMode;                 // 148
    int m_wasUpdated;              // 152
    int m_modeWasUpdated;          // 156
    int m_modeWasManaged;          // 160
    float m_oldGravity;            // 164
    unsigned int m_oldCollidesWith;  // 168
    float m_oldHold;               // 172
    int m_steppedBefore;           // 176
};

#endif
