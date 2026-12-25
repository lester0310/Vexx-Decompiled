// Vexx (GJXP51) - 0x8017FA6C - 0x8017FD6C (size 0x300)
//
// Turns the player's collision channels on for the current mode.
// PS2 name: CPlayerObject::SetCollisionForMode()
// Owns .rodata 0x8027A7E8-0x8027A7EC, so 1.75f must stay a literal.
// The two flags at +48/+49 are char: a bool field normalises the return value
// of HasAnyModeFlags, which retail does not do.

#include "game/player.hpp"

// A sphere of the player. INFERRED: the name.
class CSpherePart : public CCollisionPart {
public:
    char unknown50[2];
    // 52: table of virtual functions
    virtual void Slot1();
    virtual void SetRadius(float radius);  // 2. INFERRED: the name
};

extern "C" {
extern float lbl_802A7A28; // hand radius

void SetAllActive__18CCollisionGeometryFi(CCollisionGeometry*, int);
void fn_80168524(CPlayerObject*, int, int);
}

static inline void Set(CCollisionPart* part, char on) {
    part->m_isActive = part->m_isSolid = on;
}

static inline int ModeOf(const CPlayerObject* player) { return player->m_mode.Get() != 0 ? player->m_mode->m_current : 0; }

static inline CCollisionPart* Channel(const CCollisionGeometry* part, int index) { return part->m_parts.m_first[index]; }

static inline CCollisionPart* Channel(const CPlayerObject* player, int index) { return Channel(player->m_collision.Get(), index); }

void CPlayerObject::SetCollisionForMode() {
    SetAllActive__18CCollisionGeometryFi(m_collision.Get(), 0);
    switch (ModeOf(this)) {
    case 63:
    case 64:
        {
            CCollisionPart* c5 = Channel(this, 5);
            CCollisionPart* c6 = Channel(this, 6);
            CCollisionPart* c7 = Channel(this, 7);
            Set(c5, 1);
            Set(c6, 1);
            Set(c7, 1);
        }
        static_cast<CSpherePart*>(Channel(this, 7))->SetRadius(lbl_802A7A28);
        break;
    case 65:
    case 66:
    case 67:
    case 68:
    case 216:
    case 217:
    case 218:
    case 219:
        {
            CCollisionPart* c5 = Channel(this, 5);
            CCollisionPart* c6 = Channel(this, 6);
            CCollisionPart* c7 = Channel(this, 7);
            Set(c5, 1);
            Set(c6, 1);
            Set(c7, 1);
        }
        static_cast<CSpherePart*>(Channel(this, 7))->SetRadius(lbl_802A7A28 * 1.75f);
        break;
    case 38:
    case 39:
    case 40:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 49:
        fn_80168524(this, 1, 1);
        break;
    case 189:
        Set(Channel(this, 8), 1);
        break;
    case 102:
    case 103:
        Set(Channel(this, 1), 1);
        Set(Channel(this, 2), 1);
        Set(Channel(this, 8), 1);
        break;
    case 51:
        {
            CCollisionPart* c0 = Channel(this, 0);
            CCollisionPart* c1 = Channel(this, 1);
            CCollisionPart* c2 = Channel(this, 2);
            Set(c0, 1);
            Set(c1, 1);
            Set(c2, 0);
        }
        break;
    case 61:
        Set(Channel(this, 1), 1);
        Set(Channel(this, 2), 1);
        break;
    case 24:
    case 25:
    case 112:
        {
            CCollisionPart* c0 = Channel(this, 0);
            CCollisionPart* c1 = Channel(this, 1);
            Set(c0, 1);
            Set(c1, 1);
        }
        break;
    default:
        {
            CCollisionPart* c0 = Channel(this, 0);
            CCollisionPart* c1 = Channel(this, 1);
            CCollisionPart* c2 = Channel(this, 2);
            Set(c0, 1);
            Set(c1, 1);
            Set(c2, 1);
        }
        break;
    }
    CCollisionPart* channel = Channel(this, 3);
    channel->m_isSolid = 0;
    channel->m_isActive = HasAnyModeFlags(0x10000000);
}
