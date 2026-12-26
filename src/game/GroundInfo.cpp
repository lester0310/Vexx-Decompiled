// Vexx (GJXP51) - CGroundInfo: what an actor stands on
// Range: 0x80122B8C - 0x80122DA0 (532 bytes, 3 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x8026E328-0x8026E3C4.
#include "game/actor.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026E328[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026E354[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026E370[] = "Filename not saved in release builds.";
// The same for the functions that wait for a resource
extern const char lbl_8026E398[] = "Blocking on an async load for CRC=%x.\n";

static inline bool HasAnyKind(const CActor* actor, int kinds) {
    bool has = true;
    if (!(actor->m_kinds & kinds)) has = false;
    return has;
}
static inline float SourceHeight(const CCollision& collision) { return collision.SourcePosition().y; }

// 0x80122B8C: keeps a collision if it is better ground than the last one
void CGroundInfo::Consider(const CCollision& collision) {
    CActor* actor = collision.m_target;
    if (actor && HasAnyKind(actor, m_kinds) && !HasAnyKind(actor, m_ignoredKinds)) {
        const vector3& normal = collision.m_contact.m_normal;
        if (normal.y >= m_lowestNormal) {
            bool isBetter = false;
            if (!m_isValid) {
                isBetter = true;
            } else {
                vector3 position = collision.SourcePosition();
                if (position.y < m_height) isBetter = true;
            }
            if (isBetter) {
                m_isValid = 1;
                m_normal = collision.m_contact.m_normal;
                m_touchPoint = collision.m_contact.m_touchPoint;
                m_soundKind = collision.m_materialTypes;
                m_actor.Link(collision.m_target);
                m_height = SourceHeight(collision);
                unknown68 = 0;
            }
        }
    }
}

static inline void Reset(CGroundInfo* ground) {
    ground->m_lowestNormal = 0.0f;
    ground->m_kinds = 3;
    ground->m_ignoredKinds = 0;
    ground->m_isValid = 0;
    ground->m_actor.Link(0);
}

CGroundInfo::CGroundInfo() {
    m_isActive = 1;
    Reset(this);
    unknown68 = 0;
    m_normal.Set(0.0f, 0.0f, 0.0f);
    m_soundKind = 0;
    m_height = 0.0f;
}

CGroundInfo::~CGroundInfo() {}
