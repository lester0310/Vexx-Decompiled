// Vexx (GJXP51) - CDamageBehaviour: damage that an actor does to the actors that touch it
// INFERRED: the file name, from the class.
// Range: 0x80102078 - 0x80102330 (696 bytes, 7 functions)
//
// Negative damage heals.
#include "game/actor_parts.hpp"

extern "C" {
extern const CProperty m_MemberProperties__16CDamageBehaviour[]; // ad_ty, ad_td, ad_ed, ad_ti, ad_rt, ad_dk
extern const float lbl_8026C1FC;       // 0.0
extern const float lbl_8026C200;       // 0.0
}

class CTarget;

class CDamageInfo {
public:
    CDamageInfo(float amount, int kind);
    void SetSource(const CTarget* source) { m_source = source; }

    float m_amount;
    int m_kind;
    const CTarget* m_source; // 8
    int words[3];
};

// The part of CActor that this unit uses.
class CTarget {
public:
    bool CanBeHurt() const { return !m_isInvulnerable; }
    bool IsAnyOf(int kinds) const { return (m_kinds & kinds) != 0; }

    char pad0[52];
    int m_kinds;                    // 52
    char pad56[8];
    unsigned int m_unknownFlags : 18;    // 64
    unsigned int m_isInvulnerable : 1;
    unsigned int m_otherFlags : 13;
    char pad68[540];
    // 608: table of virtual functions
#define SLOT(n) virtual void Slot##n();
#define SLOTS(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOTS(1) SLOTS(2) SLOTS(3) SLOTS(4)
    SLOT(50) SLOT(51) SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56) SLOT(57)
    virtual void AddHealth(float amount, int, int);
    virtual void TakeDamage(const CDamageInfo& damage, int);
#undef SLOTS
#undef SLOT
};

class CDamageBehaviour : public CGameClassAllocator {
public:
    CDamageBehaviour();
    ~CDamageBehaviour();
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);
    void ApplyEntryDamage(CTarget& source, CTarget& target);
    void Apply(CTarget& source, CTarget& target, float dt);
    bool DoesDamageTo(const CTarget& target) const;

private:
    bool IsReady() const { return m_timeLeft <= 0.0f; }

    int m_targetKinds;       // 4
    int m_damageKind;        // 8
    float m_touchDamage;     // 12
    float m_entryDamage;     // 16
    int m_isPerSecond;       // 20
    float m_repeatTime;      // 24
    float m_timeLeft;        // 28
};

extern "C" {
extern const char lbl_8026C0BC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026C0E8[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8026C104 = 0.0f;
extern const char lbl_8026C108[] = "Filename not saved in release builds.";
extern const CProperty m_MemberProperties__16CDamageBehaviour[] = {
    {"ad_ty", 4, 4, 0},
    {"ad_td", 13, 12, 0},
    {"ad_ed", 13, 16, 0},
    {"ad_ti", 8, 20, 0},
    {"ad_rt", 13, 24, 0},
    {"ad_dk", 4, 8, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8026C1D0[] = "Blocking on an async load for CRC=%x.\n";
}

CDamageBehaviour::CDamageBehaviour()
    : m_targetKinds(0), m_touchDamage(0.0f), m_entryDamage(0.0f), m_isPerSecond(0),
      m_repeatTime(0.0f), m_timeLeft(0.0f) {
    m_damageKind = 0;
}

CDamageBehaviour::~CDamageBehaviour() {}

int CDamageBehaviour::ParseProperty(CTextFileParser& parser) { return ReadProperties(this, parser, m_MemberProperties__16CDamageBehaviour); }

bool CDamageBehaviour::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__16CDamageBehaviour) != 0; }

void CDamageBehaviour::ApplyEntryDamage(CTarget& source, CTarget& target) {
    float amount = m_entryDamage;
    if (amount < lbl_8026C1FC) {
        target.AddHealth(-amount, 1, 0);
        m_timeLeft = m_repeatTime;
    } else if (amount > lbl_8026C1FC && target.CanBeHurt()) {
        CDamageInfo damage(amount, m_damageKind);
        damage.SetSource(&source);
        target.TakeDamage(damage, 1);
        m_timeLeft = m_repeatTime;
    }
}

void CDamageBehaviour::Apply(CTarget& source, CTarget& target, float dt) {
    float amount = m_touchDamage;
    if (m_isPerSecond)
        amount *= dt;
    if (amount < lbl_8026C200) {
        target.AddHealth(-amount, 1, 0);
        m_timeLeft = m_repeatTime;
    } else if (amount > lbl_8026C200 && target.CanBeHurt()) {
        CDamageInfo damage(amount, m_damageKind);
        damage.SetSource(&source);
        target.TakeDamage(damage, 1);
        m_timeLeft = m_repeatTime;
    }
}

extern "C" {
extern const float lbl_8026C1FC = 0.0f;
extern const float lbl_8026C200 = 0.0f;
}

bool CDamageBehaviour::DoesDamageTo(const CTarget& target) const {
    return IsReady() && target.IsAnyOf(m_targetKinds);
}
