// Vexx (GJXP51) - player_carry_throw
// Address: 0x80183DDC - 0x8018409C (size 0x2C0)
// Symbol: GetInformationAboutSoundToBePlayed__13CPlayerObjectCFRUiR7vector3RC10CSoundInfo
//
// Owns .rodata 0x8027C1AC-0x8027C1B0, so the float constant must stay a literal.
// Despite the file name this does not throw anything. Member names are descriptive.

struct vector3 {
    float x, y, z;

    void Zero() { x = y = z = 0.0f; }
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};

inline vector3 operator-(const vector3& a, const vector3& b) {
    return vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

// Only the numbers are known.
enum EActionType {
    ACTION_NONE = 0,
    ACTION_LAST = 200
};

struct CAction {
    EActionType m_type; // 0
    int m_subtype;      // 4
};

// Copied whole from the player.
struct CGrabTarget {
    char pad0[24];
    vector3 m_position; // 24
    char pad24[80 - 36];
    int m_isValid;      // 80
    int m_id;           // 84
    char pad58[104 - 88];

    const vector3& Position() const { return m_position; }
};

struct CTrackedActor {
    char pad0[20];
    int m_id; // 20
};

static inline int TrackingId(const CTrackedActor* actor) {
    int id = 0;
    if (actor) {
        id = actor->m_id;
    }
    return id;
}

struct CTracked {
    char pad0[20];
    int m_isActive;     // 20
    char pad18[36 - 24];
    vector3 m_position; // 36
    int m_id;           // 48

    vector3 Position() const { return m_position; }
};

struct CTracker {
    char pad0[12];
    CTracked* m_current; // 12
};

struct CHeldActor {
    char pad0[524];
    CTrackedActor* m_tracked; // 524
};

struct CPlayerObject {
    char pad0[72];
    vector3 m_position;        // 72
    char pad54[324 - 84];
    CAction* m_action;         // 324
    char pad148[524 - 328];
    CTracker* m_tracker;       // 524
    char pad210[2608 - 528];
    int m_ownId;               // 2608
    char padA34[2704 - 2612];
    CHeldActor* m_held;        // 2704
    char padA94[13768 - 2708];
    CGrabTarget m_grab;        // 13768
    char pad3630[14348 - 13872];
    int m_poleId;              // 14348

    const vector3& Position() const { return m_position; }
    bool IsIdle() const { return m_action == 0; }
    CGrabTarget GrabTarget() const { return m_grab; }
    EActionType ActionType() const { return IsIdle() ? ACTION_NONE : m_action->m_type; }
    int ActionSubtype() const { return IsIdle() ? 0 : m_action->m_subtype; }
};

// Finds what the current action is attached to: its id, and an offset that depends on the action.
// Returns false when there is nothing to report.
extern "C" bool GetInformationAboutSoundToBePlayed__13CPlayerObjectCFRUiR7vector3RC10CSoundInfo(CPlayerObject* self, int& id, vector3& offset) {
    bool found = false;
    switch (self->ActionType()) {
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 49:
    case 51:
    case 52:
    case 53: {
        const CGrabTarget& grab = self->GrabTarget();
        offset = grab.Position() - self->Position();
        if (grab.m_isValid) {
            id = grab.m_id;
            found = true;
        }
        break;
    }
    case 41:
        id = self->m_poleId;
        found = true;
        break;
    case 73:
    case 74:
    case 75:
    case 76:
    case 80: {
        CTrackedActor* tracked = self->m_held->m_tracked;
        id = TrackingId(tracked);
        offset.Zero();
        found = true;
        break;
    }
    case 82:
    case 83:
        offset = self->Position();
        id = self->m_ownId;
        found = true;
        break;
    case 102:
        if (self->ActionSubtype() == 37) {
            offset = self->Position();
            id = self->m_ownId;
            found = true;
        }
        break;
    default: {
        CTracked* tracked = self->m_tracker ? self->m_tracker->m_current : 0;
        if (tracked && tracked->m_isActive) {
            offset = tracked->Position() - self->Position();
            id = tracked->m_id;
            found = true;
        }
        break;
    }
    }
    return found;
}
