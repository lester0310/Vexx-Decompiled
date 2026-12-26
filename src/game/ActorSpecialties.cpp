// Vexx (GJXP51) - CActorSpecialties: the parts that only some actors have
// Range: 0x800FECCC - 0x800FF850 (2948 bytes, 10 functions)
//
// Each part exists only while it is needed. Reduce() removes the parts that no longer do anything; it keeps one of each of the
// common parts in reserve, so that the next actor that needs one gets it without an allocation.
#include "game/actor_parts.hpp"

class CGroundInfo {
public:
    ~CGroundInfo();
};
class CBehaviours {
public:
    ~CBehaviours();
};
class CCounter {
public:
    ~CCounter();
    int words[4];
};
class CCounters : public CGameClassAllocator {
public:
    CCounter m_counters;
};
class CAutoSpin {
public:
    ~CAutoSpin();
};
class CHistoryItem {
public:
    CHistoryItem() __asm__("__ct__12CHistoryItemFv");
    int words[2];
};
struct CPartMotion {
    char pad0[52];
    virtual ~CPartMotion(); // 52: table of virtual functions
};
struct CScript {
    char pad0[16];
    virtual ~CScript(); // 16: table of virtual functions
};
struct CBounce {
    int m_isActive;
    int words[28];
};
class CDamageBehaviour : public CGameClassAllocator {
public:
    ~CDamageBehaviour();
    int m_kinds; // 4
    int words[6];
};
struct CPlatformBehaviour {
    int DoesSomething() const __asm__("DoesSomething__18CPlatformBehaviourCFv");
    int words[61];
};
struct CPlainPart : public CGameClassAllocator {
    int words[1];
};
struct CPlainData {
    int words[1];
};

class CActorSpecialties : public CGameClassAllocator {
public:
    CActorSpecialties();
    ~CActorSpecialties();
    void AddSpin();
    void AddBounce(const CBounce& bounce);
    void AddDamage(const CDamageBehaviour& damage);
    void AddPlatform(const CPlatformBehaviour& platform);
    int Reduce();

    OwnedPtr<vector3> m_spin;                // 4
    OwnedPtr<CPlainPart> m_part8;            // 8
    OwnedPtr<CGroundInfo> m_ground;          // 12
    OwnedPtr<CBehaviours> m_behaviours;      // 16
    int m_word20;
    CHistoryItem m_history;                  // 24
    OwnedPtr<CPlainData> m_part32;           // 32
    OwnedPtr<CPartMotion> m_pathFollower;    // 36
    OwnedPtr<CActorShadow> m_shadow;         // 40
    OwnedPtr<CBounce> m_bounce;              // 44
    OwnedPtr<CDamageBehaviour> m_damage;     // 48
    OwnedPtr<CActorKeySequence> m_keys;      // 52
    int m_word56;
    int m_word60;
    OwnedPtr<CScript> m_script;              // 64
    OwnedPtr<CCounters> m_counters;          // 68
    OwnedPtr<CPlatformBehaviour> m_platform; // 72
    OwnedPtr<CAutoSpin> m_autoSpin;          // 76
    OwnedPtr<CPlainPart> m_part80;           // 80
    int m_word84;
};

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026B720[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026B74C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026B768[] = "";

extern "C" {

// Parts in reserve
vector3 *lbl_802A6350 = 0;
CBounce *lbl_802A6354 = 0;
CDamageBehaviour *lbl_802A6358 = 0;
CPlatformBehaviour *lbl_802A635C = 0;
CPlainPart *lbl_802A6360 = 0;
CActorDrawInfo *lbl_802A6364 = 0;

// Number of parts that were deleted because there already was one in reserve
int lbl_802A6368 = 0;
int lbl_802A636C = 0;
int lbl_802A6370 = 0;
int lbl_802A6374 = 0;
int lbl_802A6378 = 0;
}

vector3 lbl_8030A0B8(0.0f, 0.0f, 0.0f); // no spin

inline bool operator==(const vector3& a, const vector3& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

template <class T>
inline void DeleteReserve(T*& part) {
    delete part;
    part = 0;
}

extern "C" void fn_800FECCC() {
    DeleteReserve(lbl_802A6350);
    DeleteReserve(lbl_802A6354);
    DeleteReserve(lbl_802A6358);
    DeleteReserve(lbl_802A635C);
    DeleteReserve(lbl_802A6360);
    DeleteReserve(lbl_802A6364);
}

CActorSpecialties::CActorSpecialties() {
    m_word56 = 0;
    m_word60 = 0;
    m_word20 = 0;
    m_word84 = 0;
}

CActorSpecialties::~CActorSpecialties() {}

void CActorSpecialties::AddSpin() {
    if (!m_spin.Get()) {
        m_spin.Set(lbl_802A6350);
        lbl_802A6350 = 0;
        if (!m_spin.Get())
            m_spin.Set(new vector3(0.0f, 0.0f, 0.0f));
        else
            m_spin->Set(0.0f, 0.0f, 0.0f);
    }
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CActorSpecialties::AddBounce(const CBounce& bounce) {
    if (!m_bounce.Get()) {
        m_bounce.Set(lbl_802A6354);
        lbl_802A6354 = 0;
        if (!m_bounce.Get())
            m_bounce.Set(new CBounce(bounce));
        else
            *m_bounce = bounce;
    }
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CActorSpecialties::AddDamage(const CDamageBehaviour& damage) {
    if (!m_damage.Get()) {
        m_damage.Set(lbl_802A6358);
        lbl_802A6358 = 0;
        if (!m_damage.Get())
            m_damage.Set(new CDamageBehaviour(damage));
        else
            *m_damage = damage;
    }
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CActorSpecialties::AddPlatform(const CPlatformBehaviour& platform) {
    if (!m_platform.Get()) {
        m_platform.Set(lbl_802A635C);
        lbl_802A635C = 0;
        if (!m_platform.Get())
            m_platform.Set(new CPlatformBehaviour(platform));
        else
            *m_platform = platform;
    }
}

// Returns whether nothing is left.
int CActorSpecialties::Reduce() {
    int isEmpty = 1;
    if (m_platform.IsSet()) {
        if (m_platform->DoesSomething())
            isEmpty = 0;
        else {
            if (!lbl_802A635C) {
                lbl_802A635C = m_platform.Release();
            } else {
                ++lbl_802A6368;
                m_platform.Set(0);
            }
        }
    }
    if (m_spin.IsSet()) {
        if (*m_spin == lbl_8030A0B8) {
            if (!lbl_802A6350) {
                lbl_802A6350 = m_spin.Release();
            } else {
                ++lbl_802A636C;
                m_spin.Set(0);
            }
        } else {
            isEmpty = 0;
        }
    }
    if (m_part8.IsSet())
        isEmpty = 0;
    if (m_ground.IsSet())
        isEmpty = 0;
    if (m_behaviours.IsSet())
        isEmpty = 0;
    if (m_word20)
        isEmpty = 0;
    if (m_history.words[0])
        isEmpty = 0;
    if (m_part32.IsSet())
        isEmpty = 0;
    if (m_pathFollower.IsSet())
        isEmpty = 0;
    if (m_shadow.IsSet())
        isEmpty = 0;
    if (m_bounce.IsSet()) {
        if (m_bounce->m_isActive == 0) {
            if (!lbl_802A6354) {
                lbl_802A6354 = m_bounce.Release();
            } else {
                ++lbl_802A6370;
                m_bounce.Set(0);
            }
        } else {
            isEmpty = 0;
        }
    }
    if (m_damage.IsSet()) {
        if (m_damage->m_kinds == 0) {
            if (!lbl_802A6358) {
                lbl_802A6358 = m_damage.Release();
            } else {
                ++lbl_802A6374;
                m_damage.Set(0);
            }
        } else {
            isEmpty = 0;
        }
    }
    if (m_keys.IsSet())
        isEmpty = 0;
    if (m_word56)
        isEmpty = 0;
    if (m_word60)
        isEmpty = 0;
    if (m_script.IsSet())
        isEmpty = 0;
    if (m_counters.IsSet())
        isEmpty = 0;
    if (m_platform.IsSet()) {
        if (!m_platform->DoesSomething()) {
            if (!lbl_802A635C) {
                lbl_802A635C = m_platform.Release();
            } else {
                ++lbl_802A6378;
                m_platform.Set(0);
            }
        } else {
            isEmpty = 0;
        }
    }
    if (m_autoSpin.IsSet())
        isEmpty = 0;
    if (m_part80.IsSet())
        isEmpty = 0;
    if (m_word84)
        isEmpty = 0;
    return isEmpty;
}
