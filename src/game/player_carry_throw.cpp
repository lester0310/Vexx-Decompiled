// Vexx (GJXP51) - player_carry_throw
// Address: 0x80183DDC - 0x8018409C (size 0x2C0)
// Symbol: GetInformationAboutSoundToBePlayed__13CPlayerObjectCFRUiR7vector3RC10CSoundInfo
//
// Owns .rodata 0x8027C1AC-0x8027C1B0, so the float constant must stay a literal.
// Despite the file name this does not throw anything. Member names are descriptive.

#include "game/player.hpp"

// Only the numbers are known.
enum EActionType {
    ACTION_NONE = 0,
    ACTION_LAST = 200
};

static inline int TrackingId(const CActorSpecialties* actor) {
    int id = 0;
    if (actor) {
        id = actor->unknown20;
    }
    return id;
}

static inline const vector3& PositionOf(const CPlayerObject* player) { return player->m_position; }

static inline const vector3& PositionOf(const CCollision* part) { return part->m_contact.m_touchPoint; }

static inline vector3 PositionOf(const CGroundInfo* part) { return part->m_touchPoint; }

static inline bool IsIdle(const CPlayerObject* player) { return player->m_mode.Get() == 0; }

static inline CCollision GrabTarget(const CPlayerObject* player) { return player->unknown13768; }

static inline EActionType ActionType(const CPlayerObject* player) { return IsIdle(player) ? ACTION_NONE : static_cast<EActionType>(player->m_mode->m_current); }

static inline int ActionSubtype(const CPlayerObject* player) { return IsIdle(player) ? 0 : player->m_mode->m_previous; }

static inline void Zero(vector3& v) { v.x = v.y = v.z = 0.0f; }

// Finds what the current action is attached to: its id, and an offset that depends on the action.
// Returns false when there is nothing to report.
int CPlayerObject::GetInformationAboutSoundToBePlayed(unsigned int& id, vector3& offset, const CSoundInfo&) const {
    bool found = false;
    switch (ActionType(this)) {
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 49:
    case 51:
    case 52:
    case 53: {
        const CCollision& grab = GrabTarget(this);
        offset = PositionOf(&grab) - PositionOf(this);
        if (grab.m_material) {
            id = grab.m_materialTypes;
            found = true;
        }
        break;
    }
    case 41:
        id = m_grip.unknown8;
        found = true;
        break;
    case 73:
    case 74:
    case 75:
    case 76:
    case 80: {
        CActorSpecialties* tracked = m_pole->m_specialties.Get();
        id = TrackingId(tracked);
        Zero(offset);
        found = true;
        break;
    }
    case 82:
    case 83:
        offset = PositionOf(this);
        id = unknown2608;
        found = true;
        break;
    case 102:
        if (ActionSubtype(this) == 37) {
            offset = PositionOf(this);
            id = unknown2608;
            found = true;
        }
        break;
    default: {
        CGroundInfo* tracked = m_specialties.Get() ? m_specialties->m_groundInfo : 0;
        if (tracked && tracked->m_material) {
            offset = PositionOf(tracked) - PositionOf(this);
            id = tracked->m_soundKind;
            found = true;
        }
        break;
    }
    }
    return found;
}
