#ifndef GAME_PLATFORM_BEHAVIOUR_CLASS_HPP
#define GAME_PLATFORM_BEHAVIOUR_CLASS_HPP
// CPlatformBehaviour: what a platform does when an actor steps on it or off it. It can sag, tip, move or disappear. The file that includes this
// needs a complete vector3 first. The files have their own forms of that class and of CActor.
class CActor;
class CTextFileParser;

class CPlatformBehaviour {
public:
    // Moves down under the mass of the passengers
    class CSagInfo {
    public:
        enum Type { kNone, kLinear, kAccelerated };
        enum State { kAtRest, kHeld, kOverSagging, kSagged, kReturning, kWaiting };

        CSagInfo();
        int IsActive() const { return m_type != kNone; }
        void Update(float mass, float dt);

        int m_type;          // 0
        float m_max;         // 4
        float m_over;        // 8: farther than the wanted position first
        float m_mass;        // 12: for the maximum
        float m_time;        // 16
        float m_returnTime;  // 20
        float m_returnDelay; // 24
        int m_dom;           // 28
        float m_minSpeed;    // 32: a passenger must land with this speed
        int m_state;         // 36
        float m_position;    // 40
        float m_speed;       // 44
        float m_target;      // 48
        float m_delay;       // 52
    };
    // Turns about one axis under the weight of the passengers
    class CTipInfo {
    public:
        enum State { kAtRest, kOverTipping, kTipped, kReturning, kWaiting };

        CTipInfo();
        int IsActive() const { return m_type != CSagInfo::kNone; }
        void Update(float torque, float dt);

        int m_type;          // 0
        float m_max1;        // 4: radians
        float m_max2;        // 8: to the other side
        float m_over;        // 12
        float m_torque;      // 16: for the maximum
        float m_time;        // 20
        float m_returnTime;  // 24
        float m_returnDelay; // 28
        int m_dom;           // 32
        int m_state;         // 36
        float m_position;    // 40
        float m_speed;       // 44
        float m_target;      // 48
        float m_delay;       // 52
    };
    enum EmbarkResponse { kEmbarkNone, kEmbarkGo, kEmbarkStop, kEmbarkDisappear, kEmbarkAppear };
    enum DisembarkResponse { kLeaveNone, kLeaveStop, kLeaveGo, kLeaveGoToStart, kLeaveDisappear, kLeaveAppear };
    enum TimerFlags { kRestartsTimer = 1, kStopsOtherTimer = 2 };

    CPlatformBehaviour();
    int ParseProperty(CTextFileParser& parser);
    void Update(CActor& actor, float dt);
    void DoEmbarkationResponse(CActor& actor);
    void DoDisembarkationResponse(CActor& actor);
    int DoesSomething() const;
    static int IsProperty(const CTextFileParser& parser);
    void HandlePassengerEmbarks(CActor& platform, CActor* passenger);
    void HandlePassengerDisembarks(CActor& platform, CActor* passenger);
    int SagWasReached() const;
    int HasReturned() const;
    void SetPosition(const vector3& position) { m_position = position; }
    int TipsX() const { return m_tipX.m_type != CSagInfo::kNone; }
    int TipsZ() const { return m_tipZ.m_type != CSagInfo::kNone; }
    int IsTipping() const { return m_tipX.IsActive() || m_tipZ.IsActive(); }

    int m_isHeld;             // 0: at the start
    int m_isHidden;           // 4: this behaviour made the actor disappear
    vector3 m_start;          // 8
    vector3 m_startAngles;    // 20
    int m_embarks;            // 32
    int m_disembarks;         // 36
    float m_embarkDelay;      // 40
    float m_disembarkDelay;   // 44
    float m_embarkTimer;      // 48
    float m_disembarkTimer;   // 52
    int m_embarkTimerFlags;   // 56
    int m_disembarkTimerFlags; // 60
    vector3 m_position;       // 64
    CSagInfo m_sag;           // 76
    CTipInfo m_tipX;          // 132
    CTipInfo m_tipZ;          // 188
};

#endif
